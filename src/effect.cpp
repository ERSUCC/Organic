#include "effect.h"

using namespace Engine;

ValueObject* Effect::clone() const
{
    return new Effect();
}

void Effect::apply(ValueObject* source, double* buffer) {}

EffectGroup::EffectGroup(ValueObject* mix, MultiList* effects) :
    mix(mix), effects(effects)
{
    original = (double*)malloc(sizeof(double) * utils->channels);
    applied = (double*)malloc(sizeof(double) * utils->channels);
}

EffectGroup::~EffectGroup()
{
    delete mix;
    delete effects;

    free(original);
    free(applied);
}

ValueObject* EffectGroup::clone() const
{
    return new EffectGroup(mix->clone(), effects->cloneAs<MultiList>());
}

void EffectGroup::apply(ValueObject* source, double* buffer)
{
    memcpy(original, buffer, sizeof(double) * utils->channels);
    memset(buffer, 0, sizeof(double) * utils->channels);

    const double mixValue = mix->getValue();

    const std::vector<ValueObject*>& effectObjects = effects->getLeafAs<List>()->objects;

    for (ValueObject* effect : effectObjects)
    {
        memcpy(applied, original, sizeof(double) * utils->channels);

        static_cast<Effect*>(effect)->apply(source, applied);

        for (size_t i = 0; i < utils->channels; i++)
        {
            buffer[i] += applied[i] / effectObjects.size();
        }
    }

    for (size_t i = 0; i < utils->channels; i++)
    {
        buffer[i] = original[i] * (1 - mixValue) + buffer[i] * mixValue;
    }
}

void EffectGroup::init()
{
    mix->start(startTime);
    effects->start(startTime);
}

void EffectGroup::compute()
{
    effects->update();
}

Delay::Delay(ValueObject* mix, ValueObject* delay, ValueObject* feedback) :
    mix(mix), delay(delay), feedback(feedback) {}

Delay::~Delay()
{
    delete mix;
    delete delay;
    delete feedback;
}

ValueObject* Delay::clone() const
{
    return new Delay(mix->clone(), delay->clone(), feedback->clone());
}

void Delay::apply(ValueObject* source, double* buffer)
{
    std::queue<double>& delayBuffer = delayBuffers[source];

    const size_t delayFrames = utils->channels * utils->sampleRate * delay->getValue() / 1000;

    while (delayBuffer.size() > delayFrames)
    {
        delayBuffer.pop();
    }

    const double mixValue = mix->getValue();
    const double feedbackValue = feedback->getValue();

    for (size_t i = 0; i < utils->channels; i++)
    {
        if (delayFrames > 0 && delayBuffer.size() >= delayFrames)
        {
            const double value = delayBuffer.front() * feedbackValue;

            delayBuffer.pop();
            delayBuffer.push(buffer[i] + value);

            buffer[i] += value * mixValue;
        }

        else
        {
            delayBuffer.push(buffer[i]);
        }
    }
}

void Delay::init()
{
    mix->start(startTime);
    delay->start(startTime);
    feedback->start(startTime);
}

void Delay::compute()
{
    mix->update();
    delay->update();
    feedback->update();
}

Comb::Comb(ValueObject* mix, ValueObject* delay, ValueObject* feedback) :
    mix(mix), delay(delay), feedback(feedback) {}

Comb::~Comb()
{
    delete mix;
    delete delay;
    delete feedback;
}

ValueObject* Comb::clone() const
{
    return new Comb(mix->clone(), delay->clone(), feedback->clone());
}

void Comb::apply(ValueObject* source, double* buffer)
{
    std::queue<double>& delayBuffer = delayBuffers[source];

    const size_t delayFrames = utils->channels * (size_t)(utils->sampleRate * delay->getValue() / 1000);

    while (delayBuffer.size() > delayFrames)
    {
        delayBuffer.pop();
    }

    const double mixValue = mix->getValue();
    const double feedbackValue = feedback->getValue();

    for (size_t i = 0; i < utils->channels; i++)
    {
        if (delayFrames > 0 && delayBuffer.size() >= delayFrames)
        {
            const double value = delayBuffer.front();

            delayBuffer.pop();
            delayBuffer.push(buffer[i] - value * feedbackValue);

            buffer[i] = buffer[i] * (1 - mixValue) - value * feedbackValue * mixValue;
        }

        else
        {
            delayBuffer.push(buffer[i]);
        }
    }
}

void Comb::init()
{
    mix->start(startTime);
    delay->start(startTime);
    feedback->start(startTime);
}

void Comb::compute()
{
    mix->update();
    delay->update();
    feedback->update();
}

AllPass::AllPass(ValueObject* mix, ValueObject* delay, ValueObject* feedback) :
    mix(mix), delay(delay), feedback(feedback) {}

AllPass::~AllPass()
{
    delete mix;
    delete delay;
    delete feedback;
}

ValueObject* AllPass::clone() const
{
    return new AllPass(mix->clone(), delay->clone(), feedback->clone());
}

void AllPass::apply(ValueObject* source, double* buffer)
{
    std::queue<double>& delayBuffer = delayBuffers[source];

    const size_t delayFrames = utils->channels * (size_t)(utils->sampleRate * delay->getValue() / 1000);

    while (delayBuffer.size() > delayFrames)
    {
        delayBuffer.pop();
    }

    const double mixValue = mix->getValue();
    const double feedbackValue = feedback->getValue();

    for (size_t i = 0; i < utils->channels; i++)
    {
        double value = buffer[i] * feedbackValue;

        if (delayFrames > 0 && delayBuffer.size() >= delayFrames)
        {
            value += delayBuffer.front();

            delayBuffer.pop();
        }

        delayBuffer.push(buffer[i] - value * feedbackValue);

        buffer[i] = buffer[i] * (1 - mixValue) + value * mixValue;
    }
}

void AllPass::init()
{
    mix->start(startTime);
    delay->start(startTime);
    feedback->start(startTime);
}

void AllPass::compute()
{
    mix->update();
    delay->update();
    feedback->update();
}

History::History()
{
    const Utils* utils = Utils::get();

    raw = (double*)calloc(utils->channels * 2, sizeof(double));
    filtered = (double*)calloc(utils->channels * 2, sizeof(double));
}

History::~History()
{
    free(raw);
    free(filtered);
}

LowPass::LowPass(ValueObject* threshold) :
    threshold(threshold) {}

LowPass::~LowPass()
{
    delete threshold;

    for (const std::pair<ValueObject*, History*>& pair : histories)
    {
        delete pair.second;
    }
}

ValueObject* LowPass::clone() const
{
    return new LowPass(threshold->clone());
}

void LowPass::apply(ValueObject* source, double* buffer)
{
    if (!histories.count(source))
    {
        histories[source] = new History();
    }

    double* raw = histories.at(source)->raw;
    double* filtered = histories.at(source)->filtered;

    const double omega = tan(Utils::pi * threshold->getValue() / utils->sampleRate);
    const double omega2 = omega * omega;
    const double c = 1 + utils->sqrt2 * omega + omega2;
    const double a = omega2 / c;
    const double b1 = 2 * (omega2 - 1) / c;
    const double b2 = (1 - utils->sqrt2 * omega + omega2) / c;

    for (size_t i = 0; i < utils->channels; i++)
    {
        const double value = buffer[i];

        buffer[i] = a * (buffer[i] +  raw[i] * 2 + raw[i + utils->channels]) - b1 * filtered[i] - b2 * filtered[i + utils->channels];

        raw[i + utils->channels] = raw[i];
        raw[i] = value;

        filtered[i + utils->channels] = filtered[i];
        filtered[i] = buffer[i];
    }
}

void LowPass::init()
{
    threshold->start(startTime);
}

void LowPass::compute()
{
    threshold->update();
}

RingBuffer::RingBuffer(const size_t length) :
    length(length)
{
    buffer = (double*)calloc(length, sizeof(double));
}

RingBuffer::~RingBuffer()
{
    free(buffer);
}

void RingBuffer::push(const double value)
{
    buffer[front++] = value;

    if (front >= length)
    {
        front = 0;
    }
}

double RingBuffer::value() const
{
    return buffer[front];
}

DelayLine::DelayLine(const size_t length)
{
    buffer = new RingBuffer(length);

    const Utils* utils = Utils::get();

    const double omega = tan(Utils::pi * 5000 / utils->sampleRate);
    const double omega2 = omega * omega;
    const double c = 1 + utils->sqrt2 * omega + omega2;

    c0 = omega2 / c;
    c1 = 2 * (omega2 - 1) / c;
    c2 = (1 - utils->sqrt2 * omega + omega2) / c;
}

DelayLine::~DelayLine()
{
    delete buffer;
}

void DelayLine::push(const double value)
{
    buffer->push(value);
}

double DelayLine::value()
{
    const double input = buffer->value();
    const double output = c0 * (input + raw[0] * 2 + raw[1]) - c1 * filtered[0] - c2 * filtered[1];

    raw[1] = raw[0];
    raw[0] = input;

    filtered[1] = filtered[0];
    filtered[0] = output;

    return output;
}

DelayMatrix::DelayMatrix()
{
    utils = Utils::get();

    lines = (DelayLine**)malloc(sizeof(DelayLine*) * 16 * utils->channels);

    std::uniform_int_distribution<size_t> udist(0, 1000);

    for (size_t i = 0; i < 16; i++)
    {
        const size_t length = 2000U + i * 1000U + udist(utils->rng);

        for (size_t j = 0; j < utils->channels; j++)
        {
            lines[i * utils->channels + j] = new DelayLine(length);
        }

        if (i == 15)
        {
            delayLength = length * 1000 / utils->sampleRate;
        }
    }

    values = (double*)malloc(sizeof(double) * 16);
}

DelayMatrix::~DelayMatrix()
{
    for (size_t i = 0; i < 16 * utils->channels; i++)
    {
        delete lines[i];
    }

    free(lines);
    free(values);
}

void DelayMatrix::apply(double* buffer, const double lengthValue, const double mixValue)
{
    const double feedbackValue = exp(-3 * delayLength / lengthValue);

    for (size_t i = 0; i < utils->channels; i++)
    {
        for (size_t j = 0; j < 16; j++)
        {
            values[j] = lines[j * utils->channels + i]->value();
        }

        double sum = 0;

        for (size_t j = 0; j < 16; j++)
        {
            double mult = 0;

            for (size_t k = 0; k < 16; k++)
            {
                mult += values[k] * coeffs[j * 16 + k] * 0.25;
            }

            mult *= feedbackValue;

            lines[j * utils->channels + i]->push(buffer[i] + mult);

            sum += mult;
        }

        buffer[i] = buffer[i] * (1 - mixValue) + sum * mixValue / 16;
    }
}

Reverb::Reverb(ValueObject* mix, ValueObject* length) :
    mix(mix), length(length) {}

Reverb::~Reverb()
{
    delete mix;
    delete length;

    for (const std::pair<ValueObject*, DelayMatrix*>& pair : matrices)
    {
        delete pair.second;
    }
}

ValueObject* Reverb::clone() const
{
    return new Reverb(mix->clone(), length->clone());
}

void Reverb::apply(ValueObject* source, double* buffer)
{
    if (!matrices.count(source))
    {
        matrices[source] = new DelayMatrix();
    }

    matrices.at(source)->apply(buffer, length->getValue(), mix->getValue());
}

void Reverb::init()
{
    mix->start(startTime);
    length->start(startTime);
}

void Reverb::compute()
{
    mix->update();
    length->update();
}

Decimate::Decimate(ValueObject* samples) :
    samples(samples) {}

Decimate::~Decimate()
{
    delete samples;

    for (const std::pair<ValueObject*, double*>& pair : values)
    {
        free(pair.second);
    }
}

ValueObject* Decimate::clone() const
{
    return new Decimate(samples->clone());
}

void Decimate::apply(ValueObject* source, double* buffer)
{
    if (!values.count(source))
    {
        double* stored = (double*)malloc(sizeof(double) * utils->channels);

        values[source] = stored;

        for (size_t i = 0; i < utils->channels; i++)
        {
            stored[i] = buffer[i];
        }
    }

    double* stored = values.at(source);

    if (offset >= samples->getValue())
    {
        for (size_t i = 0; i < utils->channels; i++)
        {
            stored[i] = buffer[i];
        }

        offset = 0;
    }

    for (size_t i = 0; i < utils->channels; i++)
    {
        buffer[i] = stored[i];
    }

    offset++;
}

void Decimate::init()
{
    samples->start(startTime);

    offset = 0;
}

void Decimate::compute()
{
    samples->update();
}

Distort::Distort(ValueObject* amount, ValueObject* type) :
    amount(amount), type(type) {}

Distort::~Distort()
{
    delete amount;
    delete type;
}

ValueObject* Distort::clone() const
{
    return new Distort(amount->clone(), type->clone());
}

void Distort::apply(ValueObject* source, double* buffer)
{
    const double amountValue = amount->getValue();

    switch (type->getLeafAs<ValueChar>()->value)
    {
        case Constants::Distort::HardClip:
            for (unsigned int i = 0; i < utils->channels; i++)
            {
                buffer[i] = fmax(fmin(buffer[i] * amountValue, 1), -1);
            }

            break;

        case Constants::Distort::SoftClip:
            for (unsigned int i = 0; i < utils->channels; i++)
            {
                buffer[i] = 2 / (1 + exp(-buffer[i] * amountValue)) - 1;
            }

            break;

        case Constants::Distort::HardFold:
            for (unsigned int i = 0; i < utils->channels; i++)
            {
                buffer[i] = 2 * asin(sin(Utils::pi * buffer[i] * amountValue)) / Utils::pi;
            }

            break;

        case Constants::Distort::SoftFold:
            for (unsigned int i = 0; i < utils->channels; i++)
            {
                buffer[i] = sin(Utils::twoPi * buffer[i] * amountValue);
            }

            break;
    }
}

void Distort::init()
{
    amount->start(startTime);
    type->start(startTime);
}

void Distort::compute()
{
    amount->update();
    type->update();
}
