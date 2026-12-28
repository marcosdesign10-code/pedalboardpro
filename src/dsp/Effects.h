#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>
#include <cmath>
#include <memory>
#include <vector>

struct Param { const char* name; float min, max, def; };

// Base de todo pedal. A interface cria os knobs a partir de "params".
class Effect
{
public:
    Effect(const char* n, juce::uint32 c, std::vector<Param> p) : name(n), colour(c), params(std::move(p))
    {
        jassert(params.size() <= values.size());
        for (size_t i = 0; i < params.size(); ++i) values[i] = params[i].def;
    }
    virtual ~Effect() = default;
    virtual void prepare(double sampleRate, int blockSize) = 0;
    virtual void process(float* data, int numSamples, bool bass) = 0; // sem alocar memória
    float get(size_t i) const { return values[i].load(); }

    const char* const name;
    const juce::uint32 colour;
    const std::vector<Param> params;
    std::array<std::atomic<float>, 8> values {};
    std::atomic<bool> enabled { true };
};

class Compressor : public Effect
{
public:
    Compressor() : Effect("COMPRESSOR", 0xff2f80ed,
        {{"Threshold", -48, 0, -20}, {"Ratio", 1, 20, 4}, {"Ataque", 1, 100, 10}, {"Nível", 0, 18, 4}}) {}
    void prepare(double sr, int block) override
    {
        comp.prepare({ sr, (juce::uint32) block, 1 });
        comp.setRelease(120.0f);
    }
    void process(float* d, int n, bool) override
    {
        comp.setThreshold(get(0));
        comp.setRatio(get(1));
        comp.setAttack(get(2));
        const float gain = juce::Decibels::decibelsToGain(get(3));
        for (int i = 0; i < n; ++i) d[i] = comp.processSample(0, d[i]) * gain;
    }
private:
    juce::dsp::Compressor<float> comp;
};

class Overdrive : public Effect
{
public:
    Overdrive() : Effect("OVERDRIVE", 0xff27ae60,
        {{"Drive", 1, 40, 8}, {"Tom", 800, 8000, 3500}, {"Mix", 0, 1, 0.8f}, {"Nível", 0, 1, 0.5f}}) {}
    void prepare(double sr, int) override { rate = sr; tone.reset(); }
    void process(float* d, int n, bool) override
    {
        const float drive = get(0), mix = get(2), level = get(3);
        tone.setCoefficients(juce::IIRCoefficients::makeLowPass(rate, get(1)));
        for (int i = 0; i < n; ++i)
        {
            const float wet = tone.processSingleSampleRaw(std::tanh(d[i] * drive));
            d[i] = (wet * mix + d[i] * (1.0f - mix)) * level * 1.4f; // Mix preserva os graves do baixo
        }
    }
private:
    juce::IIRFilter tone;
    double rate = 48000.0;
};

class AmpCab : public Effect
{
public:
    AmpCab() : Effect("AMP / CAB", 0xffd9822b,
        {{"Ganho", 1, 15, 3}, {"Graves", -12, 12, 0}, {"Médios", -12, 12, 0},
         {"Agudos", -12, 12, 0}, {"Volume", 0, 1, 0.6f}}) {}
    void prepare(double sr, int) override { rate = sr; for (auto& f : filters) f.reset(); }
    void process(float* d, int n, bool bass) override
    {
        using C = juce::IIRCoefficients;
        auto db = [this](size_t i) { return juce::Decibels::decibelsToGain(get(i)); };
        filters[0].setCoefficients(C::makeHighPass(rate, bass ? 35.0 : 85.0));
        filters[1].setCoefficients(C::makeLowShelf(rate, bass ? 90.0 : 150.0, 0.7, db(1)));
        filters[2].setCoefficients(C::makePeakFilter(rate, bass ? 500.0 : 750.0, 0.8, db(2)));
        filters[3].setCoefficients(C::makeHighShelf(rate, bass ? 2500.0 : 3000.0, 0.7, db(3)));
        filters[4].setCoefficients(C::makeLowPass(rate, bass ? 3800.0 : 5200.0)); // caixa
        filters[5].setCoefficients(C::makeLowPass(rate, bass ? 4500.0 : 6000.0));
        const float gain = get(0), volume = get(4);
        for (int i = 0; i < n; ++i)
        {
            float x = std::tanh(d[i] * gain);
            for (auto& f : filters) x = f.processSingleSampleRaw(x);
            d[i] = x * volume;
        }
    }
private:
    std::array<juce::IIRFilter, 6> filters;
    double rate = 48000.0;
};

class EffectChain
{
public:
    EffectChain()
    {
        // Novos efeitos (chorus, delay, reverb...) entram aqui, na ordem do sinal.
        effects.push_back(std::make_unique<Compressor>());
        effects.push_back(std::make_unique<Overdrive>());
        effects.push_back(std::make_unique<AmpCab>());
    }
    void prepare(double sr, int block) { for (auto& e : effects) e->prepare(sr, block); }
    void process(float* d, int n)
    {
        for (auto& e : effects)
            if (e->enabled) e->process(d, n, bass);
    }
    std::vector<std::unique_ptr<Effect>> effects;
    std::atomic<bool> bass { false };
};
