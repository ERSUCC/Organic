#include "organic.h"

Organic::Organic(const ProgramOptions& options) :
    options(options), inputManager(new Engine::InputManager())
{
    utils = Utils::get();

    utils->channels = options.channels.value_or(2);
    utils->sampleRate = options.sampleRate.value_or(44100);
    utils->bufferLength = options.bufferLength.value_or(128);
    utils->timeStep = 1000.0 / utils->sampleRate;

    utils->setSeed(options.seed);
}

Organic::~Organic()
{
    delete program;
    delete inputManager;

    Utils::deinit();

    Engine::Defaults::deinit();
}

void Organic::init()
{
    const Path& path = options.programPath.value();

    const FileProvider* source = FileProvider::create(path);

    if (!source)
    {
        throw OrganicFileException("Could not read \"" + path.string() + "\".");
    }

    const Parser::Program* program = nullptr;

    Parser::TypeResolver* resolver = new Parser::TypeResolver();

    TokenTransformer* transformer = new TokenTransformer(path, inputManager);

    try
    {
        program = Parser::Parser::parseSource(source);

        program->resolveTypes(resolver);

        this->program = program->transform(transformer);
    }

    catch (const OrganicException& ex)
    {
        delete program;
        delete transformer;
        delete resolver;
        delete source;

        throw;
    }

    delete program;
    delete transformer;
    delete resolver;
    delete source;
}

void Organic::start()
{
    if (options.exportPath)
    {
        startExport();
    }

    else if (options.recordPath)
    {
        startRecord();
    }

    else
    {
        startPlayback();
    }
}

void Organic::stop()
{
    std::unique_lock unique(lock);

    if (running)
    {
        running = false;

        signal.notify_one();
    }
}

void Organic::startPlayback()
{
    RtAudio audio(audioApi(), std::bind(&Organic::audioError, this, std::placeholders::_2));

    preparePlayback(audio, std::bind(&Organic::processAudio, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));

    std::unique_lock unique(lock);

    if (options.time.has_value())
    {
        std::cv_status status;

        do
        {
            status = signal.wait_for(unique, std::chrono::milliseconds((long long)options.time.value()));
        } while (running && status != std::cv_status::timeout);
    }

    else
    {
        do
        {
            signal.wait(unique);
        } while (running);
    }

    unique.unlock();

    cleanupPlayback(audio);
}

void Organic::startExport()
{
    if (inputManager->active())
    {
        Utils::argumentWarning("The specified program uses audio input, which is not compatible with the \"--export\" option. Did you mean to use \"--record\" instead?");
    }

    if (options.info.value_or(false))
    {
        Utils::printInfo(std::nullopt, std::nullopt);
    }

    const size_t steps = (options.time.value() / 1000) * utils->sampleRate;
    const size_t frames = steps * utils->channels;

    double* samples = (double*)malloc(sizeof(double) * frames);

    program->start(0);

    for (size_t i = 0; i < steps; i++)
    {
        utils->time = i * utils->timeStep;

        program->processAudioSources(samples + i * utils->channels);
    }

    writeSamples(options.exportPath.value(), samples, frames, true);
}

void Organic::startRecord()
{
    size_t frames = std::numeric_limits<size_t>::max();

    if (options.time.has_value())
    {
        frames = (options.time.value() / 1000) * utils->sampleRate * utils->channels;
    }

    std::vector<double> samples;

    RtAudio audio(audioApi(), std::bind(&Organic::audioError, this, std::placeholders::_2));

    preparePlayback(audio, std::bind(&Organic::recordAudio, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, &samples, frames));

    std::unique_lock unique(lock);

    std::cv_status status;

    do
    {
        signal.wait(unique);
    } while (running);

    unique.unlock();

    cleanupPlayback(audio);

    writeSamples(options.recordPath.value(), samples.data(), samples.size(), false);
}

void Organic::preparePlayback(RtAudio& audio, RtAudioCallback callback)
{
    const std::vector<unsigned int>& ids = audio.getDeviceIds();

    if (ids.size() < 1)
    {
        throw OrganicAudioException("No available audio devices detected.");
    }

    RtAudio::StreamParameters outParams;

    outParams.deviceId = audio.getDefaultOutputDevice();
    outParams.nChannels = utils->channels;

    RtAudio::StreamParameters inParams;
    RtAudio::StreamParameters* inParamsRef = nullptr;

    if (inputManager->active())
    {
        inParams.deviceId = audio.getDefaultInputDevice();
        inParams.nChannels = utils->channels;

        inParamsRef = &inParams;
    }

    if (audio.openStream(&outParams, inParamsRef, RTAUDIO_FLOAT64, utils->sampleRate, &utils->bufferLength, callback))
    {
        throw OrganicAudioException(audio.getErrorText());
    }

    if (options.info.value_or(false))
    {
        const std::string output = audio.getDeviceInfo(outParams.deviceId).name;

        if (inputManager->active())
        {
            Utils::printInfo(audio.getDeviceInfo(inParams.deviceId).name, output);
        }

        else
        {
            Utils::printInfo(std::nullopt, output);
        }
    }

    program->start(0);

    if (options.fastForward)
    {
        const size_t frames = utils->sampleRate * options.fastForward.value() / 1000;

        double* buffer = (double*)malloc(sizeof(double) * utils->channels);

        for (size_t i = 0; i < frames; i++)
        {
            utils->time = i * utils->timeStep;

            program->processAudioSources(buffer);
        }

        free(buffer);
    }

    if (audio.startStream())
    {
        if (audio.isStreamOpen())
        {
            audio.closeStream();
        }

        throw OrganicAudioException(audio.getErrorText());
    }

    handleInterrupt(this);
}

void Organic::cleanupPlayback(RtAudio& audio)
{
    if (audio.isStreamRunning())
    {
        audio.stopStream();
    }

    if (audio.isStreamOpen())
    {
        audio.closeStream();
    }
}

void Organic::writeSamples(const Path& path, double* samples, const size_t length, const bool freeSamples) const
{
    double max = 0;

    for (size_t i = 0; i < length; i++)
    {
        const double mag = fabs(samples[i]);

        if (mag > max)
        {
            max = mag;
        }
    }

    if (max > 1)
    {
        for (size_t i = 0; i < length; i++)
        {
            samples[i] /= max;
        }
    }

    SndfileHandle* file = new SndfileHandle(path.string(), SFM_WRITE, SF_FORMAT_WAV | SF_FORMAT_PCM_24, utils->channels, utils->sampleRate);

    const sf_count_t written = file->write(samples, length);

    if (freeSamples)
    {
        free(samples);
    }

    if (written != length)
    {
        const std::string error = file->strError();

        delete file;

        throw OrganicFileException("Could not write output file: " + error);
    }

    delete file;
}

int Organic::processAudio(void* output, void* input, const unsigned int frames)
{
    for (size_t i = 0; i < frames; i++)
    {
        if (inputManager->active())
        {
            inputManager->processAudio((double*)input + i * utils->channels);
        }

        program->processAudioSources((double*)output + i * utils->channels);

        utils->time += utils->timeStep;
    }

    return 0;
}

int Organic::recordAudio(void* output, void* input, const unsigned int frames, std::vector<double>* data, const size_t length)
{
    if (data->size() >= length)
    {
        stop();

        return 0;
    }

    for (size_t i = 0; i < frames; i++)
    {
        if (inputManager->active())
        {
            inputManager->processAudio((double*)input + i * utils->channels);
        }

        double* buffer = (double*)output;

        program->processAudioSources(buffer + i * utils->channels);

        for (size_t j = 0; j < utils->channels; j++)
        {
            data->push_back(buffer[i * utils->channels + j]);
        }

        utils->time += utils->timeStep;

        if (data->size() >= length)
        {
            stop();

            return 0;
        }
    }

    return 0;
}

void Organic::audioError(const std::string& message) const
{
    throw OrganicAudioException(message);
}

#ifdef _WIN32

#include <Windows.h>

Organic* instance = nullptr;

BOOL WINAPI handler(DWORD control)
{
    if (control == CTRL_C_EVENT && instance)
    {
        instance->stop();

        return TRUE;
    }

    return FALSE;
}

void Organic::handleInterrupt(Organic* organic)
{
    instance = organic;

    SetConsoleCtrlHandler(&handler, true);
}

#else

#include <signal.h>

Organic* instance = nullptr;

void handler(int sig)
{
    if (instance)
    {
        instance->stop();
    }
}

void Organic::handleInterrupt(Organic* organic)
{
    instance = organic;

    struct sigaction action = { 0 };

    action.sa_handler = &handler;

    sigaction(SIGINT, &action, nullptr);
}

#endif

#ifdef __linux__

#include <pipewire/pipewire.h>

RtAudio::Api Organic::audioApi() const
{
    pw_init(nullptr, nullptr);

    pw_main_loop* loop = pw_main_loop_new(nullptr);

    if (!loop)
    {
        pw_deinit();

        return RtAudio::Api::LINUX_ALSA;
    }

    pw_context* context = pw_context_new(pw_main_loop_get_loop(loop), nullptr, 0);

    if (!context)
    {
        pw_main_loop_destroy(loop);
        pw_deinit();

        return RtAudio::Api::LINUX_ALSA;
    }

    pw_core* core = pw_context_connect(context, nullptr, 0);

    if (!core)
    {
        pw_context_destroy(context);
        pw_main_loop_destroy(loop);
        pw_deinit();

        return RtAudio::Api::LINUX_ALSA;
    }

    pw_core_disconnect(core);
    pw_context_destroy(context);
    pw_main_loop_destroy(loop);
    pw_deinit();

    return RtAudio::Api::LINUX_PIPE;
}

#else

RtAudio::Api Organic::audioApi() const
{
    return RtAudio::Api::UNSPECIFIED;
}

#endif
