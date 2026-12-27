#pragma once

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <random>
#include <stddef.h>
#include <string>

#include "effect.h"
#include "input.h"
#include "object.h"
#include "resource.h"

namespace Engine {

struct AudioSource : public ValueObject
{
    AudioSource(ValueObject* volume, ValueObject* pan, MultiList* effects);
    AudioSource();
    ~AudioSource();

    ValueObject* clone() const override;

    void fillBuffer(double* buffer);

protected:
    ValueObject* volume;
    ValueObject* pan;

    MultiList* effects;

    double* effectBuffer;

};

struct Phase : public ValueObject
{
    double getValue() const override;

    void setDelta(const double delta);

protected:
    void init() override;
    void reinit() override;
    void compute() override;

private:
    double phase = 0;
    double delta = 0;
    double lastUpdate = -1;

};

struct Oscillator : public AudioSource
{
    Oscillator(ValueObject* volume, ValueObject* pan, MultiList* effects, ValueObject* frequency);
    ~Oscillator();

protected:
    void init() override;
    void compute() override;

    ValueObject* frequency;

    Phase* phase;

private:
    double lastVolume = 0;

};

struct Sine : public Oscillator
{
    Sine(ValueObject* volume, ValueObject* pan, MultiList* effects, ValueObject* frequency);

    ValueObject* clone() const override;

    double getValue() const override;
};

struct Square : public Oscillator
{
    Square(ValueObject* volume, ValueObject* pan, MultiList* effects, ValueObject* frequency);

    ValueObject* clone() const override;

    double getValue() const override;
};

struct Saw : public Oscillator
{
    Saw(ValueObject* volume, ValueObject* pan, MultiList* effects, ValueObject* frequency);

    ValueObject* clone() const override;

    double getValue() const override;
};

struct Triangle : public Oscillator
{
    Triangle(ValueObject* volume, ValueObject* pan, MultiList* effects, ValueObject* frequency);

    ValueObject* clone() const override;

    double getValue() const override;
};

struct CustomOscillator : public Oscillator
{
    CustomOscillator(ValueObject* volume, ValueObject* pan, MultiList* effects, ValueObject* frequency, Lambda* waveform);
    ~CustomOscillator();

    ValueObject* clone() const override;

    double getValue() const override;

protected:
    void init() override;

private:
    Lambda* waveform;

};

struct Noise : public AudioSource
{
    Noise(ValueObject* volume, ValueObject* pan, MultiList* effects);

    ValueObject* clone() const override;

protected:
    void init() override;
    void compute() override;

private:
    std::uniform_real_distribution<double> udist = std::uniform_real_distribution<double>(-1, 1);

};

struct Sample : public AudioSource
{
    Sample(ValueObject* volume, ValueObject* pan, MultiList* effects, ResourceLocator* resource, ValueObject* start, ValueObject* length);
    ~Sample();

    ValueObject* clone() const override;

protected:
    void init() override;
    void compute() override;

private:
    ResourceLocator* resource;

    ValueObject* start;
    ValueObject* length;

    size_t offset;

};

struct ShapeCoordinator : public ValueObject
{
    double getValue() const override;

    inline void setValue(const double value);

private:
    double value = 0;

};

struct Grain : public ValueObject
{
    Grain(ResourceLocator* resource, ValueObject* shape, ShapeCoordinator* coordinator, const size_t length);
    ~Grain();

    void apply(double* buffer);

    inline void setLength(const size_t length);

protected:
    void init() override;

private:
    size_t clampLength(const size_t max) const;
    size_t randomIndex(const size_t max) const;

    double clampPosition(const double position) const;

    ResourceLocator* resource;

    ValueObject* shape;

    ShapeCoordinator* coordinator;

    size_t length;

    size_t currentIndex;
    size_t startIndex;

    bool firstInit = true;

};

struct GrainNode
{
    GrainNode(Grain* grain, GrainNode* prev, GrainNode* next);
    ~GrainNode();

    Grain* grain;

    GrainNode* prev;
    GrainNode* next;

    bool active = true;
};

struct GrainList : public ValueObject
{
    GrainList();
    ~GrainList();

    void append(Grain* grain);

    void apply(double* buffer, const size_t grainLength, const size_t maxGrains);

    inline size_t getActiveLength() const;
    inline size_t getTotalLength() const;

private:
    GrainNode* head = new GrainNode(nullptr, nullptr, nullptr);
    GrainNode* tail = new GrainNode(nullptr, nullptr, nullptr);

    size_t activeLength = 0;
    size_t totalLength = 0;

};

struct Granulate : public AudioSource
{
    Granulate(ValueObject* volume, ValueObject* pan, MultiList* effects, ResourceLocator* resource, ValueObject* grains, ValueObject* length, Lambda* shape);
    ~Granulate();

    ValueObject* clone() const override;

protected:
    void init() override;
    void compute() override;

private:
    ResourceLocator* resource;

    ValueObject* grains;
    ValueObject* length;

    Lambda* shape;

    ShapeCoordinator* coordinator = new ShapeCoordinator();

    GrainList* grainList = new GrainList();

};

struct InputSource : public AudioSource
{
    InputSource(InputManager* manager, ValueObject* volume, ValueObject* pan, MultiList* effects);

    ValueObject* clone() const override;

protected:
    void init() override;
    void compute() override;

private:
    InputManager* manager;

};

struct Group : public AudioSource
{
    Group(ValueObject* volume, ValueObject* pan, MultiList* effects, MultiList* sources);
    ~Group();

    ValueObject* clone() const override;

protected:
    void init() override;
    void compute() override;

private:
    MultiList* sources;

};

}
