#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include "Params.h"
#include "dsp/Core.h"
#include "dsp/Effects.h"

namespace ms
{
// Per-block global modulation, sampled at the oversampled rate.
struct GlobalMod
{
    const float* lfo1 = nullptr;
    const float* lfo2 = nullptr;
    const float* esgEnv = nullptr;
    const float* esgL = nullptr;
    const float* esgR = nullptr;
    float wheel = 0, pressure = 0, bend = 0;
};

class Lfo
{
public:
    void reset() { phase = 0; held = 0; prev = 0; next = 0; }
    void setPhase (double p) { phase = p - std::floor (p); }
    float tick (int wave, double inc)
    {
        const float t = (float) phase;
        float v = 0;
        switch (wave)
        {
            case 0: v = 4.0f * std::abs (t - 0.5f) - 1.0f; v = -v; break; // triangle
            case 1: v = 2.0f * t - 1.0f; break;                           // saw up
            case 2: v = 1.0f - 2.0f * t; break;                           // ramp down
            case 3: v = t < 0.5f ? 1.0f : -1.0f; break;                   // square
            case 4: v = held; break;                                      // sample & hold
            case 5: { const float s = 0.5f - 0.5f * std::cos (t * dsp::kPi); v = prev + (next - prev) * s; break; }
            default: break;
        }
        phase += inc;
        if (phase >= 1.0) { phase -= std::floor (phase); held = rng.next(); prev = next; next = rng.next(); }
        return v;
    }
private:
    double phase = 0; float held = 0, prev = 0, next = 0; dsp::Rng rng;
};

class Voice
{
public:
    static constexpr int kMaxUnison = 4;

    void prepare (float sampleRate, uint32_t seed);
    void start (int note, float velocity, float fromPitch, bool useGlide, const SynthParams& p);
    void legatoTo (int note) { currentNote = note; targetPitch = (float) note; }
    void release() { held = false; modEnv.gateOff(); ampEnv.gateOff(); }
    void kill() { ampEnv.reset(); modEnv.reset(); held = false; sustained = false; }
    bool isActive() const { return ampEnv.isActive(); }
    bool isReleasing() const { return ampEnv.getStage() == dsp::Envelope::Release; }
    float getPitch() const { return curPitch; }

    void render (float* L, float* R, int start, int num, const SynthParams& p, const GlobalMod& g);

    int currentNote = -1;
    bool held = false, sustained = false;
    uint64_t age = 0;

private:
    float fs = 88200;
    dsp::Envelope modEnv, ampEnv;
    dsp::K35Highpass hpL, hpR;
    dsp::K35Lowpass lpL, lpR;
    dsp::Rng rng;
    float ph1[kMaxUnison] {}, ph2[kMaxUnison] {}, phSub = 0;
    float curPitch = 60, targetPitch = 60, velocity = 1, randVal = 0;
    float driftWalk = 0, osc2Offset = 0, noiseLp = 0;
    float lpLog = 10, hpLog = 4.3f; bool firstBlock = true;
    int ctrlCounter = 0;
};

class SynthEngine
{
public:
    static constexpr int kMaxVoices = 8;

    void prepare (double sampleRate, int maxBlockSize);
    void reset();
    int getLatencySamples() const;

    // buffer: stereo output (cleared and filled). sidechain may be null.
    void process (juce::AudioBuffer<float>& buffer, const juce::MidiBuffer& midi, const juce::AudioBuffer<float>* sidechain,
                  const SynthParams& p, double bpm, double ppq, bool playing);

    // Lock-free mono scope feed for the UI.
    static constexpr int kScopeSize = 4096;
    std::array<float, kScopeSize> scope {};
    std::atomic<int> scopeWrite { 0 };
    std::atomic<int> activeVoices { 0 };
    std::atomic<float> outLevel { 0 };

private:
    void handleMidi (const juce::MidiMessage& m, const SynthParams& p);
    void noteOn (int note, float vel, const SynthParams& p);
    void noteOff (int note, const SynthParams& p);
    void allNotesOff (bool hard);
    void renderVoices (int start, int num, const SynthParams& p, const GlobalMod& g, float* L, float* R);

    // ---- arpeggiator ----
    void arpKeyOn (int note, float vel, const SynthParams& p, bool playing, double phaseInc);
    void arpKeyOff (int note, const SynthParams& p);
    void arpStop (const SynthParams& p);
    int arpNextNote (const SynthParams& p, float& vel);
    struct ArpKey { int note; float vel; };
    ArpKey arpKeys[32] {}; int numArpKeys = 0;   // notes the arp plays (in played order)
    int physKeys[32] {}; int numPhysKeys = 0;     // keys physically held
    double arpPhase = 0; int arpStepCount = 0; int arpCurrentNote = -1; double arpOffCountdown = -1;
    bool arpWasOn = false, arpPendingStart = false; dsp::Rng arpRng;

    double baseRate = 44100, osRate = 88200;
    int maxBlock = 512;
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampler;
    Voice voices[kMaxVoices];
    Lfo lfo[2];
    std::vector<float> lfoBuf[2], esgEnvBuf, esgLBuf, esgRBuf;
    float esgFollower = 0; bool esgGateOpen = false;

    int heldNotes[32] {}; int numHeld = 0;
    bool sustainPedal = false;
    float wheel = 0, pressure = 0, bendRaw = 0, bendSmoothed = 0;
    float lastPitch = 60; bool hasLastPitch = false;
    int lastVoiceMode = -1; uint64_t ageCounter = 0;

    dsp::Drive drive;
    juce::dsp::Chorus<float> chorus; bool chorusActive = false;
    dsp::PingPongDelay delay;
    dsp::FdnReverb reverb;
    dsp::DcBlock dcL, dcR;
    float masterGain = 0.5f;
};
} // namespace ms
