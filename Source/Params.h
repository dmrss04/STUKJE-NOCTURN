#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <array>

// All parameter IDs, ranges and the plain-old-data snapshot the DSP engine reads.
namespace ms
{
constexpr int kNumModSlots = 8;

enum ModSource { SrcNone, SrcLfo1, SrcLfo2, SrcModEG, SrcAmpEG, SrcVelocity, SrcModWheel,
                 SrcAftertouch, SrcKeyTrack, SrcRandom, SrcESG, kNumSources };

enum ModDest { DstNone, DstPitch, DstOsc1Pitch, DstOsc2Pitch, DstPulseWidth, DstOsc1Level,
               DstOsc2Level, DstNoise, DstHPCut, DstHPPeak, DstLPCut, DstLPPeak, DstDrive,
               DstAmp, DstPan, kNumDests };

inline const juce::StringArray& sourceNames()
{
    static const juce::StringArray s { "---", "LFO 1", "LFO 2", "MOD EG", "AMP EG", "VELO",
                                       "WHEEL", "PRESS", "KEY", "RAND", "ESG" };
    return s;
}

inline const juce::StringArray& destNames()
{
    static const juce::StringArray s { "---", "PITCH", "VCO1 PITCH", "VCO2 PITCH", "PW", "VCO1 LVL",
                                       "VCO2 LVL", "NOISE", "HP CUT", "HP PEAK", "LP CUT", "LP PEAK",
                                       "DRIVE", "AMP", "PAN" };
    return s;
}

inline const juce::StringArray& syncDivNames()
{
    static const juce::StringArray s { "4/1", "2/1", "1/1", "1/2", "1/4", "1/8", "1/16", "1/32",
                                       "1/4T", "1/8T", "1/16T", "1/4D", "1/8D", "1/16D" };
    return s;
}

// Length of a sync division in quarter-note beats.
inline double syncDivBeats (int idx)
{
    static const double b[] { 16.0, 8.0, 4.0, 2.0, 1.0, 0.5, 0.25, 0.125,
                              2.0 / 3.0, 1.0 / 3.0, 1.0 / 6.0, 1.5, 0.75, 0.375 };
    return b[juce::jlimit (0, 13, idx)];
}

namespace id
{
#define MS_ID(name, str) inline const juce::String name { str };
MS_ID (o1Wave, "o1_wave")   MS_ID (o1Oct, "o1_oct")     MS_ID (o1PW, "o1_pw")       MS_ID (o1Level, "o1_level")
MS_ID (o2Wave, "o2_wave")   MS_ID (o2Oct, "o2_oct")     MS_ID (o2Semi, "o2_semi")   MS_ID (o2Fine, "o2_fine")
MS_ID (o2Level, "o2_level") MS_ID (o2Sync, "o2_sync")
MS_ID (subLevel, "sub_level") MS_ID (noiseLevel, "noise_level") MS_ID (noiseColor, "noise_color") MS_ID (drift, "drift")
MS_ID (hpCut, "hp_cut")     MS_ID (hpPeak, "hp_peak")   MS_ID (lpCut, "lp_cut")     MS_ID (lpPeak, "lp_peak")
MS_ID (fltDrive, "flt_drive") MS_ID (fltKey, "flt_key") MS_ID (fltEnv, "flt_env")   MS_ID (fltVel, "flt_vel")
MS_ID (eg1Delay, "eg1_delay") MS_ID (eg1A, "eg1_a")     MS_ID (eg1D, "eg1_d")       MS_ID (eg1S, "eg1_s")     MS_ID (eg1R, "eg1_r")
MS_ID (eg2A, "eg2_a")       MS_ID (eg2D, "eg2_d")       MS_ID (eg2S, "eg2_s")       MS_ID (eg2R, "eg2_r")     MS_ID (ampVel, "amp_vel")
MS_ID (lfo1Wave, "lfo1_wave") MS_ID (lfo1Rate, "lfo1_rate") MS_ID (lfo1Sync, "lfo1_sync") MS_ID (lfo1Div, "lfo1_div")
MS_ID (lfo2Wave, "lfo2_wave") MS_ID (lfo2Rate, "lfo2_rate") MS_ID (lfo2Sync, "lfo2_sync") MS_ID (lfo2Div, "lfo2_div")
MS_ID (mgPitch, "mg_pitch") MS_ID (mgCutoff, "mg_cutoff")
MS_ID (voiceMode, "voice_mode") MS_ID (glide, "glide")  MS_ID (unison, "unison")    MS_ID (uniDetune, "uni_detune")
MS_ID (uniSpread, "uni_spread") MS_ID (bendRange, "bend_range")
MS_ID (esgLevel, "esg_level") MS_ID (esgGate, "esg_gate") MS_ID (esgThresh, "esg_thresh") MS_ID (esgSens, "esg_sens")
MS_ID (drvMode, "drv_mode") MS_ID (drvAmt, "drv_amt")   MS_ID (drvTone, "drv_tone") MS_ID (drvMix, "drv_mix")
MS_ID (choMix, "cho_mix")   MS_ID (choRate, "cho_rate") MS_ID (choDepth, "cho_depth")
MS_ID (dlyMix, "dly_mix")   MS_ID (dlyDiv, "dly_div")   MS_ID (dlyFb, "dly_fb")     MS_ID (dlyTone, "dly_tone")
MS_ID (revMix, "rev_mix")   MS_ID (revSize, "rev_size") MS_ID (revDamp, "rev_damp")
MS_ID (masterVol, "master_vol")
MS_ID (glideMode, "glide_mode") MS_ID (arpOn, "arp_on") MS_ID (arpMode, "arp_mode") MS_ID (arpDiv, "arp_div")
MS_ID (arpOct, "arp_oct") MS_ID (arpGate, "arp_gate") MS_ID (arpSwing, "arp_swing") MS_ID (arpLatch, "arp_latch")
#undef MS_ID
inline juce::String modSrc (int i) { return "m" + juce::String (i + 1) + "_src"; }
inline juce::String modDst (int i) { return "m" + juce::String (i + 1) + "_dst"; }
inline juce::String modAmt (int i) { return "m" + juce::String (i + 1) + "_amt"; }
} // namespace id

// Snapshot of every parameter, filled once per block on the audio thread.
struct SynthParams
{
    int o1Wave = 0, o1Oct = 2;  float o1PW = 0.5f, o1Level = 0.8f;
    int o2Wave = 0, o2Oct = 2;  float o2Semi = 0, o2Fine = 0, o2Level = 0; bool o2Sync = false;
    float subLevel = 0, noiseLevel = 0, noiseColor = 0.3f, drift = 0.3f;
    float hpCut = 20, hpPeak = 0, lpCut = 2000, lpPeak = 0.3f, fltDrive = 0.2f, fltKey = 0.5f, fltEnv = 0.3f, fltVel = 0.2f;
    float eg1Delay = 0, eg1A = 0.005f, eg1D = 0.3f, eg1S = 0, eg1R = 0.3f;
    float eg2A = 0.003f, eg2D = 0.3f, eg2S = 0.8f, eg2R = 0.2f, ampVel = 0.3f;
    int lfoWave[2] { 0, 0 }; float lfoRate[2] { 2, 0.5f }; bool lfoSync[2] { false, false }; int lfoDiv[2] { 4, 4 };
    float mgPitch = 0, mgCutoff = 0;
    int modSrc[kNumModSlots] {}; int modDst[kNumModSlots] {}; float modAmt[kNumModSlots] {};
    int voiceMode = 0; float glide = 0; int unison = 1; float uniDetune = 0.2f, uniSpread = 0.7f; int bendRange = 2;
    float esgLevel = 0; bool esgGate = false; float esgThresh = 0.2f, esgSens = 0.5f;
    int drvMode = 0; float drvAmt = 0, drvTone = 0.7f, drvMix = 1;
    float choMix = 0, choRate = 0.4f, choDepth = 0.4f;
    float dlyMix = 0; int dlyDiv = 12; float dlyFb = 0.35f, dlyTone = 0.5f;
    float revMix = 0, revSize = 0.5f, revDamp = 0.5f;
    float masterDb = -6;
    int glideMode = 0;
    bool arpOn = false; int arpMode = 0, arpDiv = 6, arpOct = 1; float arpGate = 0.5f, arpSwing = 0; bool arpLatch = false;
};

inline juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;

    auto fl = [&p] (const String& pid, const String& name, float lo, float hi, float def, float skewCentre = -1.0f,
                    const String& unit = {})
    {
        NormalisableRange<float> r (lo, hi);
        if (skewCentre > lo && skewCentre < hi) r.setSkewForCentre (skewCentre);
        p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { pid, 1 }, name, r, def,
                                                             AudioParameterFloatAttributes().withLabel (unit)));
    };
    auto stepped = [&p] (const String& pid, const String& name, float lo, float hi, float def, const String& unit = {})
    {
        p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { pid, 1 }, name, NormalisableRange<float> (lo, hi, 1.0f), def,
                                                             AudioParameterFloatAttributes().withLabel (unit)));
    };
    auto ch = [&p] (const String& pid, const String& name, const StringArray& opts, int def)
    { p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { pid, 1 }, name, opts, def)); };
    auto bl = [&p] (const String& pid, const String& name, bool def)
    { p.push_back (std::make_unique<AudioParameterBool> (ParameterID { pid, 1 }, name, def)); };

    const StringArray feet { "32'", "16'", "8'", "4'" };
    const StringArray lfoWaves { "TRI", "SAW", "RAMP", "SQR", "S&H", "DRIFT" };

    ch (id::o1Wave, "VCO1 Wave", { "SAW", "PULSE", "TRI", "NOISE" }, 0);
    ch (id::o1Oct, "VCO1 Octave", feet, 2);
    fl (id::o1PW, "VCO1 Pulse Width", 0.05f, 0.95f, 0.5f);
    fl (id::o1Level, "VCO1 Level", 0, 1, 0.8f);
    ch (id::o2Wave, "VCO2 Wave", { "SAW", "SQR", "NARROW", "TRI", "RING" }, 0);
    ch (id::o2Oct, "VCO2 Octave", feet, 2);
    stepped (id::o2Semi, "VCO2 Semitone", -12, 12, 0, "st");
    fl (id::o2Fine, "VCO2 Fine", -50, 50, 0, -1, "ct");
    fl (id::o2Level, "VCO2 Level", 0, 1, 0);
    bl (id::o2Sync, "VCO2 Sync", false);
    fl (id::subLevel, "Sub Level", 0, 1, 0);
    fl (id::noiseLevel, "Noise Level", 0, 1, 0);
    fl (id::noiseColor, "Noise Color", 0, 1, 0.3f);
    fl (id::drift, "Analog Drift", 0, 1, 0.3f);

    fl (id::hpCut, "HP Cutoff", 20, 10000, 20, 400, "Hz");
    fl (id::hpPeak, "HP Peak", 0, 1, 0);
    fl (id::lpCut, "LP Cutoff", 20, 20000, 2000, 1000, "Hz");
    fl (id::lpPeak, "LP Peak", 0, 1, 0.3f);
    fl (id::fltDrive, "Filter Drive", 0, 1, 0.2f);
    fl (id::fltKey, "Filter Key Track", 0, 1, 0.5f);
    fl (id::fltEnv, "Filter EG Amount", -1, 1, 0.3f);
    fl (id::fltVel, "Filter Velocity", 0, 1, 0.2f);

    fl (id::eg1Delay, "Mod EG Delay", 0, 2, 0, 0.3f, "s");
    fl (id::eg1A, "Mod EG Attack", 0.001f, 10, 0.005f, 0.5f, "s");
    fl (id::eg1D, "Mod EG Decay", 0.001f, 10, 0.3f, 0.6f, "s");
    fl (id::eg1S, "Mod EG Sustain", 0, 1, 0);
    fl (id::eg1R, "Mod EG Release", 0.001f, 10, 0.3f, 0.6f, "s");
    fl (id::eg2A, "Amp EG Attack", 0.001f, 10, 0.003f, 0.5f, "s");
    fl (id::eg2D, "Amp EG Decay", 0.001f, 10, 0.3f, 0.6f, "s");
    fl (id::eg2S, "Amp EG Sustain", 0, 1, 0.8f);
    fl (id::eg2R, "Amp EG Release", 0.001f, 10, 0.2f, 0.6f, "s");
    fl (id::ampVel, "Amp Velocity", 0, 1, 0.3f);

    ch (id::lfo1Wave, "LFO1 Wave", lfoWaves, 0);
    fl (id::lfo1Rate, "LFO1 Rate", 0.02f, 40, 2, 2, "Hz");
    bl (id::lfo1Sync, "LFO1 Sync", false);
    ch (id::lfo1Div, "LFO1 Division", syncDivNames(), 4);
    ch (id::lfo2Wave, "LFO2 Wave", lfoWaves, 0);
    fl (id::lfo2Rate, "LFO2 Rate", 0.02f, 40, 0.5f, 2, "Hz");
    bl (id::lfo2Sync, "LFO2 Sync", false);
    ch (id::lfo2Div, "LFO2 Division", syncDivNames(), 3);
    fl (id::mgPitch, "LFO1 to Pitch", 0, 1, 0);
    fl (id::mgCutoff, "LFO1 to Cutoff", 0, 1, 0);

    for (int i = 0; i < kNumModSlots; ++i)
    {
        ch (id::modSrc (i), "Patch " + String (i + 1) + " Source", sourceNames(), 0);
        ch (id::modDst (i), "Patch " + String (i + 1) + " Dest", destNames(), 0);
        fl (id::modAmt (i), "Patch " + String (i + 1) + " Amount", -1, 1, 0);
    }

    ch (id::voiceMode, "Voice Mode", { "MONO", "LEGATO", "POLY" }, 0);
    fl (id::glide, "Glide", 0, 2, 0, 0.25f, "s");
    ch (id::unison, "Unison", { "1", "2", "3", "4" }, 0);
    fl (id::uniDetune, "Unison Detune", 0, 1, 0.2f);
    fl (id::uniSpread, "Unison Spread", 0, 1, 0.7f);
    stepped (id::bendRange, "Bend Range", 1, 24, 2, "st");

    fl (id::esgLevel, "ESG Input Level", 0, 1, 0);
    bl (id::esgGate, "ESG Gate Trigger", false);
    fl (id::esgThresh, "ESG Threshold", 0, 1, 0.3f);
    fl (id::esgSens, "ESG Sensitivity", 0, 1, 0.5f);

    ch (id::drvMode, "Drive Mode", { "WARM", "HARD", "FOLD", "CRUSH" }, 0);
    fl (id::drvAmt, "Drive Amount", 0, 1, 0);
    fl (id::drvTone, "Drive Tone", 0, 1, 0.7f);
    fl (id::drvMix, "Drive Mix", 0, 1, 1);
    fl (id::choMix, "Chorus Mix", 0, 1, 0);
    fl (id::choRate, "Chorus Rate", 0.05f, 5, 0.4f, 0.8f, "Hz");
    fl (id::choDepth, "Chorus Depth", 0, 1, 0.4f);
    fl (id::dlyMix, "Delay Mix", 0, 1, 0);
    ch (id::dlyDiv, "Delay Time", syncDivNames(), 12);
    fl (id::dlyFb, "Delay Feedback", 0, 0.95f, 0.35f);
    fl (id::dlyTone, "Delay Tone", 0, 1, 0.5f);
    fl (id::revMix, "Reverb Mix", 0, 1, 0);
    fl (id::revSize, "Reverb Size", 0, 1, 0.5f);
    fl (id::revDamp, "Reverb Damp", 0, 1, 0.5f);
    fl (id::masterVol, "Master Volume", -36, 6, -6, -6, "dB");

    ch (id::glideMode, "Glide Mode", { "ALWAYS", "LEGATO" }, 0);
    bl (id::arpOn, "Arp On", false);
    ch (id::arpMode, "Arp Mode", { "UP", "DOWN", "UP/DN", "RAND", "ORDER" }, 0);
    ch (id::arpDiv, "Arp Rate", syncDivNames(), 6);
    ch (id::arpOct, "Arp Octaves", { "1", "2", "3", "4" }, 0);
    fl (id::arpGate, "Arp Gate", 0.05f, 1.0f, 0.5f);
    fl (id::arpSwing, "Arp Swing", 0, 1, 0);
    bl (id::arpLatch, "Arp Latch", false);

    return { p.begin(), p.end() };
}

// Caches raw parameter pointers and copies them into a SynthParams snapshot.
class ParamReader
{
public:
    explicit ParamReader (juce::AudioProcessorValueTreeState& s) : apvts (s)
    {
        for (int i = 0; i < kNumModSlots; ++i)
        {
            src[i] = get (id::modSrc (i)); dst[i] = get (id::modDst (i)); amt[i] = get (id::modAmt (i));
        }
    }

    void read (SynthParams& p) const
    {
        auto f = [this] (const juce::String& pid) { return apvts.getRawParameterValue (pid)->load(); };
        auto i = [&f] (const juce::String& pid) { return (int) std::lround (f (pid)); };
        auto b = [&f] (const juce::String& pid) { return f (pid) > 0.5f; };

        p.o1Wave = i (id::o1Wave); p.o1Oct = i (id::o1Oct); p.o1PW = f (id::o1PW); p.o1Level = f (id::o1Level);
        p.o2Wave = i (id::o2Wave); p.o2Oct = i (id::o2Oct); p.o2Semi = f (id::o2Semi); p.o2Fine = f (id::o2Fine);
        p.o2Level = f (id::o2Level); p.o2Sync = b (id::o2Sync);
        p.subLevel = f (id::subLevel); p.noiseLevel = f (id::noiseLevel); p.noiseColor = f (id::noiseColor); p.drift = f (id::drift);
        p.hpCut = f (id::hpCut); p.hpPeak = f (id::hpPeak); p.lpCut = f (id::lpCut); p.lpPeak = f (id::lpPeak);
        p.fltDrive = f (id::fltDrive); p.fltKey = f (id::fltKey); p.fltEnv = f (id::fltEnv); p.fltVel = f (id::fltVel);
        p.eg1Delay = f (id::eg1Delay); p.eg1A = f (id::eg1A); p.eg1D = f (id::eg1D); p.eg1S = f (id::eg1S); p.eg1R = f (id::eg1R);
        p.eg2A = f (id::eg2A); p.eg2D = f (id::eg2D); p.eg2S = f (id::eg2S); p.eg2R = f (id::eg2R); p.ampVel = f (id::ampVel);
        p.lfoWave[0] = i (id::lfo1Wave); p.lfoRate[0] = f (id::lfo1Rate); p.lfoSync[0] = b (id::lfo1Sync); p.lfoDiv[0] = i (id::lfo1Div);
        p.lfoWave[1] = i (id::lfo2Wave); p.lfoRate[1] = f (id::lfo2Rate); p.lfoSync[1] = b (id::lfo2Sync); p.lfoDiv[1] = i (id::lfo2Div);
        p.mgPitch = f (id::mgPitch); p.mgCutoff = f (id::mgCutoff);
        for (int k = 0; k < kNumModSlots; ++k)
        {
            p.modSrc[k] = (int) std::lround (src[k]->load());
            p.modDst[k] = (int) std::lround (dst[k]->load());
            p.modAmt[k] = amt[k]->load();
        }
        p.voiceMode = i (id::voiceMode); p.glide = f (id::glide); p.unison = i (id::unison) + 1;
        p.uniDetune = f (id::uniDetune); p.uniSpread = f (id::uniSpread); p.bendRange = i (id::bendRange);
        p.esgLevel = f (id::esgLevel); p.esgGate = b (id::esgGate); p.esgThresh = f (id::esgThresh); p.esgSens = f (id::esgSens);
        p.drvMode = i (id::drvMode); p.drvAmt = f (id::drvAmt); p.drvTone = f (id::drvTone); p.drvMix = f (id::drvMix);
        p.choMix = f (id::choMix); p.choRate = f (id::choRate); p.choDepth = f (id::choDepth);
        p.dlyMix = f (id::dlyMix); p.dlyDiv = i (id::dlyDiv); p.dlyFb = f (id::dlyFb); p.dlyTone = f (id::dlyTone);
        p.revMix = f (id::revMix); p.revSize = f (id::revSize); p.revDamp = f (id::revDamp);
        p.masterDb = f (id::masterVol);
        p.glideMode = i (id::glideMode);
        p.arpOn = b (id::arpOn); p.arpMode = i (id::arpMode); p.arpDiv = i (id::arpDiv); p.arpOct = i (id::arpOct) + 1;
        p.arpGate = f (id::arpGate); p.arpSwing = f (id::arpSwing); p.arpLatch = b (id::arpLatch);
    }

private:
    std::atomic<float>* get (const juce::String& pid) { return apvts.getRawParameterValue (pid); }
    juce::AudioProcessorValueTreeState& apvts;
    std::atomic<float>* src[kNumModSlots] {}; std::atomic<float>* dst[kNumModSlots] {}; std::atomic<float>* amt[kNumModSlots] {};
};
} // namespace ms
