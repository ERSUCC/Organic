#include "utils.h"

Utils* Utils::get()
{
    static Utils* instance;

    if (!instance)
    {
        instance = new Utils();
    }

    return instance;
}

void Utils::deinit()
{
    static Utils* instance;

    delete instance;

    instance = nullptr;
}

void Utils::printUsage()
{
    std::cout << "Usage: organic [--version] [--info] [--time <num>] [--fast-forward <num>] [--export <path>] [--channels <num>]\n";
    std::cout << "               [--sample-rate <num>] [--buffer-length <num>] [--seed <num>] <path>\n";
}

void Utils::printVersion()
{
    std::cout << "Organic v" << ORGANIC_VERSION << "\n";
}

void Utils::printInfo(const std::optional<std::string>& input, const std::optional<std::string>& output)
{
    Utils* utils = Utils::get();

    std::cout << "Organic v" << ORGANIC_VERSION << "\n";
    std::cout << "Channels: " << utils->channels << "\n";
    std::cout << "Sample Rate: " << utils->sampleRate << "\n";
    std::cout << "Buffer Length: " << utils->bufferLength << "\n";
    std::cout << "Random Seed: " << utils->seed << "\n";

    if (input)
    {
        std::cout << "Input Device: " << input.value() << "\n";
    }

    if (output)
    {
        std::cout << "Output Device: " << output.value() << "\n";
    }

    utils->firstPrint = false;
}

void Utils::setWarnLevel(const WarnLevel& level)
{
    Utils::get()->warnLevel = level;
}

void Utils::argumentWarning(const std::string& message)
{
    const Utils* utils = Utils::get();

    if (utils->warnLevel == WarnLevel::Suppress)
    {
        return;
    }

    if (utils->warnLevel == WarnLevel::Error)
    {
        throw OrganicArgumentException(message);
    }

    printWarning("Argument warning:\n    " + message);
}

void Utils::parseWarning(const std::string& message, const SourceLocation& location)
{
    const Utils* utils = Utils::get();

    if (utils->warnLevel == WarnLevel::Suppress)
    {
        return;
    }

    if (utils->warnLevel == WarnLevel::Error)
    {
        throw OrganicParseException(message, location);
    }

    printWarning("Parse warning in " + location.source->description() + " at line " + std::to_string(location.line) + " character " + std::to_string(location.character) + ":\n    " + message);
}

void Utils::printWarning(const std::string& text)
{
    Utils* utils = Utils::get();

    if (!utils->firstPrint)
    {
        std::cout << "\n";
    }

    else
    {
        utils->firstPrint = false;
    }

    std::cout << "\x1b[38;2;210;210;50m" << text << "\x1b[49;;m\n";
}

void Utils::printError(const std::string& text)
{
    Utils* utils = Utils::get();

    if (!utils->firstPrint)
    {
        std::cout << "\n";
    }

    else
    {
        utils->firstPrint = false;
    }

    std::cout << "\x1b[38;2;255;128;128m" << text << "\x1b[49;;m\n";
}

void Utils::setSeed(const std::optional<size_t>& seed)
{
    this->seed = seed.value_or(std::chrono::high_resolution_clock::now().time_since_epoch().count());

    rng = std::mt19937_64(this->seed);
}

Profiler::Profiler(const double frequency) :
    frequency(frequency)
{
    reset();
}

void Profiler::start()
{
    startTime = clock.now();
}

void Profiler::report()
{
    static std::mutex lock;

    elapsed += clock.now() - startTime;
    count++;

    if ((clock.now() - reportTime).count() >= frequency * 1e9)
    {
        lock.lock();

        std::cout << elapsed.count() / count << "\n";

        lock.unlock();

        reset();
    }
}

void Profiler::reset()
{
    reportTime = clock.now();
    elapsed = std::chrono::nanoseconds(0);
    count = 0;
}
