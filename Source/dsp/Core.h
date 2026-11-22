#pragma once
#include <cmath>
#include <cstdint>
#include <algorithm>

// Small, allocation-free DSP building blocks used by the NOCTURN voice.
namespace ms::dsp
{
constexpr float kPi = 3.14159265358979f;

inline float fastTanh (float x)
{
    // Pade approximant, accurate enough for saturation and cheap.
    x = std::clamp (x, -4.5f, 4.5f);
    const float x2 = x * x;
    return x * (27.0f + x2) / (27.0f + 9.0f * x2);
}

inline float midiToHz (float note) { return 440.0f * std::exp2 ((note - 69.0f) / 12.0f); }

// xorshift PRNG, white noise in [-1, 1]
struct Rng
{
    uint32_t s = 0x9E3779B9u;
    void seed (uint32_t v) { s = v ? v : 0x1234567u; }
    float next()
    {
        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
        return (float) (int32_t) s * (1.0f / 2147483648.0f);
    }
    float uni() { return 0.5f * (next() + 1.0f); }
};

// PolyBLEP residual for band-limited discontinuities.
inline float polyBlep (float t, float dt)
{
    if (t < dt)        { t /= dt; return t + t - t * t - 1.0f; }
    if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
    return 0.0f;
}

// Zero-delay-feedback one-pole (TPT). Shared state for LP / HP outputs.
struct OnePole
{
    float alpha = 0, beta = 0, z1 = 0;
    void reset() { z1 = 0; }
    float lp (float x) { const float v = (x - z1) * alpha; const float y = v + z1; z1 = y + v; return y; }
    float hp (float x) { const float v = (x - z1) * alpha; const float y = v + z1; z1 = y + v; return x - y; }
    float fb() const { return beta * z1; }
};

// Virtual-analog Sallen-Key "35"-type 2-pole filters (lowpass and highpass), with saturation in the
// feedback path so the peak screams and self-oscillates the way the hardware does.
class K35Lowpass
{
public:
    void reset() { a.reset(); b.reset(); h.reset(); }
    void set (float cutoffHz, float k, float sampleRate)
    {
        const float g = std::tan (kPi * std::min (cutoffHz, sampleRate * 0.45f) / sampleRate);
        const float G = g / (1.0f + g);
        a.alpha = b.alpha = h.alpha = G;
        K = k;
        b.beta = (K - K * G) / (1.0f + g);
        h.beta = -1.0f / (1.0f + g);
        alpha0 = 1.0f / (1.0f - K * G + K * G * G);
    }
    float process (float x, float sat)
    {
        const float y1 = a.lp (x);
        const float s35 = h.fb() + b.fb();
        float u = alpha0 * (y1 + s35);
        u = fastTanh (sat * u) / sat;
        const float y = K * b.lp (u);
        h.hp (y);
        return K > 0.0f ? y / K : y;
    }
private:
    OnePole a, b, h;
    float K = 0.01f, alpha0 = 1.0f;
};

class K35Highpass
{
public:
    void reset() { a.reset(); b.reset(); l.reset(); }
    void set (float cutoffHz, float k, float sampleRate)
    {
        const float g = std::tan (kPi * std::min (cutoffHz, sampleRate * 0.45f) / sampleRate);
        const float G = g / (1.0f + g);
        a.alpha = b.alpha = l.alpha = G;
        K = k;
        b.beta = -G / (1.0f + g);
        l.beta = 1.0f / (1.0f + g);
        alpha0 = 1.0f / (1.0f - K * G + K * G * G);
    }
    float process (float x, float sat)
    {
        const float y1 = a.hp (x);
        const float s35 = b.fb() + l.fb();
        const float u = alpha0 * y1 + s35;
        float y = K * u;
        y = fastTanh (sat * y) / sat;
        l.lp (b.hp (y));
        return K > 0.0f ? y / K : y;
    }
private:
    OnePole a, b, l;
    float K = 0.01f, alpha0 = 1.0f;
};

// Analog-style envelope: optional delay, overshooting exponential attack, exponential decay/release.
// Re-triggers from the current level (no click on legato/mono re-attacks).
class Envelope
{
public:
    enum Stage { Idle, Delay, Attack, Decay, Sustain, Release };

    void setSampleRate (float sr) { fs = sr; }
    void setParams (float delayS, float a, float d, float s, float r)
    {
        delaySamples = (int) (delayS * fs);
        aCoef = std::exp (-1.5f / (std::max (a, 0.0005f) * fs));
        dCoef = std::exp (-5.0f / (std::max (d, 0.0005f) * fs));
        rCoef = std::exp (-6.0f / (std::max (r, 0.0005f) * fs));
        sus = s;
    }
    void gateOn()  { stage = delaySamples > 0 ? Delay : Attack; delayCount = delaySamples; }
    void gateOff() { if (stage != Idle) stage = Release; }
    void reset()   { stage = Idle; value = 0; }
    bool isActive() const { return stage != Idle; }
    Stage getStage() const { return stage; }

    float next()
    {
        switch (stage)
        {
            case Idle: break;
            case Delay: if (--delayCount <= 0) stage = Attack; break;
            case Attack:
                value = 1.25f + (value - 1.25f) * aCoef;
                if (value >= 1.0f) { value = 1.0f; stage = Decay; }
                break;
            case Decay:
                value = sus + (value - sus) * dCoef;
                if (std::abs (value - sus) < 1.0e-4f) { value = sus; stage = Sustain; }
                break;
            case Sustain: value = sus; break;
            case Release:
                value *= rCoef;
                if (value < 1.0e-5f) { value = 0; stage = Idle; }
                break;
        }
        return value;
    }
    float current() const { return value; }

private:
    Stage stage = Idle;
    float fs = 44100, value = 0, aCoef = 0, dCoef = 0, rCoef = 0, sus = 0;
    int delaySamples = 0, delayCount = 0;
};

// DC blocker
struct DcBlock
{
    float x1 = 0, y1 = 0, r = 0.9995f;
    float process (float x) { const float y = x - x1 + r * y1; x1 = x; y1 = y; return y; }
    void reset() { x1 = y1 = 0; }
};
} // namespace ms::dsp
