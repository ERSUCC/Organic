#pragma once

#include <chrono>
#include <condition_variable>
#include <cstdlib>
#include <functional>
#include <limits>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

#include <RtAudio.h>
#include <sndfile.hh>

#include "exception.h"
#include "flags.h"
#include "input.h"
#include "object.h"
#include "parse.h"
#include "path.h"
#include "program.h"
#include "resolve.h"
#include "token.h"
#include "transform.h"
#include "utils.h"

struct Organic
{
    Organic(const ProgramOptions& options);
    ~Organic();

    void init();
    void start();
    void stop();

private:
    void startPlayback();
    void startExport();
    void startRecord();

    void preparePlayback(RtAudio& audio, RtAudioCallback callback);
    void cleanupPlayback(RtAudio& audio);

    void writeSamples(const Path& path, double* samples, const size_t length, const bool freeSamples) const;

    int processAudio(void* output, void* input, const unsigned int frames);
    int recordAudio(void* output, void* input, const unsigned int frames, std::vector<double>* data, const size_t length);

    void audioError(const std::string& message) const;

    void handleInterrupt(Organic* organic);

    RtAudio::Api audioApi() const;

    const ProgramOptions options;

    Engine::InputManager* inputManager;

    Utils* utils;

    Engine::Program* program = nullptr;

    std::condition_variable signal;
    std::mutex lock;

    bool running = true;

};
