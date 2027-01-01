#pragma once

#define _USE_MATH_DEFINES

#if defined(_WIN32)
    #include <math.h>
#else
    #include <cmath>
#endif

#include <chrono>
#include <exception>
#include <iostream>
#include <limits>
#include <mutex>
#include <optional>
#include <random>
#include <stddef.h>
#include <string>

#include "exception.h"
#include "location.h"

enum struct WarnLevel
{
    Suppress,
    Display,
    Error
};

struct Utils
{
    static Utils* get();

    static void deinit();

    static void printUsage();
    static void printVersion();
    static void printInfo(const std::optional<std::string>& input, const std::optional<std::string>& output);
    static void setWarnLevel(const WarnLevel& level);

    static void argumentWarning(const std::string& message);
    static void parseWarning(const std::string& message, const SourceLocation& location);

    static void printWarning(const std::string& text);
    static void printError(const std::string& text);

    void setSeed(const std::optional<size_t>& seed);

    static constexpr double pi = M_PI;
    static constexpr double twoPi = M_PI * 2;
    static constexpr double e = M_E;
    static constexpr double infinity = std::numeric_limits<double>::infinity();
    static constexpr double sqrt2 = M_SQRT2;

    unsigned int channels;
    unsigned int sampleRate;
    unsigned int bufferLength;

    size_t seed;

    double time = 0;
    double timeStep;

    std::mt19937_64 rng;

private:
    static Utils* instance;

    WarnLevel warnLevel = WarnLevel::Display;

    bool firstPrint = true;

};

struct Profiler
{
    Profiler(const double frequency);

    void start();
    void report();

private:
    void reset();

    static std::mutex lock;

    const double frequency;

    std::chrono::high_resolution_clock clock;

    std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
    std::chrono::time_point<std::chrono::high_resolution_clock> reportTime;

    std::chrono::duration<std::chrono::high_resolution_clock::rep, std::chrono::high_resolution_clock::period> elapsed;

    size_t count;

};
