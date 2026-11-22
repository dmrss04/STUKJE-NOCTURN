#include "SynthEngine.h"

namespace ms
{
using namespace dsp;

static inline float peakToK (float peak, float maxK)
{
    peak = std::clamp (peak, 0.0f, 1.0f);
    return 0.02f + (maxK - 0.02f) * std::pow (peak, 1.25f);
}

//==============================================================================
void Voice::prepare (float sampleRate, uint32_t seed)
{
    fs = sampleRate;
    modEnv.setSampleRate (fs);
    ampEnv.setSampleRate (fs);
    rng.seed (seed);
    kill();
}

void Voice::start (int note, float vel, float fromPitch, bool useGlide, const SynthParams& p)
{
    const bool wasIdle = ! isActive();
    currentNote = note;
    targetPitch = (float) note;
    curPitch = useGlide ? fromPitch : (float) note;
    velocity = vel;
    randVal = rng.next();
    held = true; sustained = false;

    if (wasIdle)
    {
        hpL.reset(); hpR.reset(); lpL.reset(); lpR.reset();
        const bool freePhase = p.drift > 0.05f;
        for (int u = 0; u < kMaxUnison; ++u)
        {
            ph1[u] = (freePhase || u > 0) ? rng.uni() : 0.0f;
            ph2[u] = (freePhase || u > 0) ? rng.uni() : 0.0f;
        }
        phSub = ph1[0] * 0.5f;
        osc2Offset = rng.next() * 0.04f; // up to 4 cents of fixed VCO2 mistuning, scaled by drift
        firstBlock = true;
    }
    modEnv.gateOn();
    ampEnv.gateOn();
}

void Voice::render (float* L, float* R, int start, int num, const SynthParams& p, const GlobalMod& g)
{
    constexpr int CR = 16;
    const int end = start + num;
    const int U = std::clamp (p.unison, 1, kMaxUnison);

    static const float uniPattern[4][4] { { 0, 0, 0, 0 }, { -1, 1, 0, 0 }, { -1, 0, 1, 0 }, { -1, -0.33f, 0.33f, 1 } };
    float uniPanL[kMaxUnison], uniPanR[kMaxUnison];
    for (int u = 0; u < U; ++u)
    {
        const float pan = U > 1 ? uniPattern[U - 1][u] * p.uniSpread : 0.0f;
        uniPanL[u] = std::sqrt (0.5f * (1.0f - pan));
        uniPanR[u] = std::sqrt (0.5f * (1.0f + pan));
    }
    const float uniNorm = U == 1 ? 1.41421356f : 1.41421356f / std::sqrt ((float) U) * 1.15f;
    const bool stereo = U > 1;

    modEnv.setParams (p.eg1Delay, p.eg1A, p.eg1D, p.eg1S, p.eg1R);
    ampEnv.setParams (0.0f, p.eg2A, p.eg2D, p.eg2S, p.eg2R);

    const float glideK = p.glide > 0.0005f ? 1.0f - std::exp (-(float) CR / (p.glide * 0.3f * fs)) : 1.0f;
    const float velGain = 1.0f - p.ampVel * (1.0f - velocity);
    const float noiseA = 0.08f;

    for (int pos = start; pos < end; pos += CR)
    {
        const int len = std::min (CR, end - pos);

        // ---- control-rate modulation ------------------------------------------------
        const float lfo1 = g.lfo1[pos], lfo2 = g.lfo2[pos];
        const float src[kNumSources] { 0.0f, lfo1, lfo2, modEnv.current(), ampEnv.current(), velocity, g.wheel,
                                       g.pressure, (curPitch - 60.0f) / 48.0f, randVal, g.esgEnv[pos] };
        float dst[kNumDests] {};
        for (int k = 0; k < kNumModSlots; ++k)
        {
            const int s = p.modSrc[k], d = p.modDst[k];
            if (s > 0 && s < kNumSources && d > 0 && d < kNumDests) dst[d] += p.modAmt[k] * src[s];
        }

        curPitch += (targetPitch - curPitch) * glideK;
        driftWalk = driftWalk * 0.9995f + rng.next() * 0.015f;
        const float driftSemis = p.drift * (driftWalk * 0.07f);

        const float pitchBase = curPitch + g.bend + dst[DstPitch] * 12.0f + p.mgPitch * p.mgPitch * 12.0f * lfo1 + driftSemis;
        const float p1 = pitchBase + (float) (p.o1Oct - 2) * 12.0f + dst[DstOsc1Pitch] * 12.0f;
        const float p2 = pitchBase + (float) (p.o2Oct - 2) * 12.0f + p.o2Semi + p.o2Fine * 0.01f
                         + osc2Offset * p.drift + dst[DstOsc2Pitch] * 12.0f;

        float inc1[kMaxUnison], inc2[kMaxUnison];
        const float detuneSemis = p.uniDetune * p.uniDetune * 0.6f;
        for (int u = 0; u < U; ++u)
        {
            const float d = U > 1 ? uniPattern[U - 1][u] * detuneSemis : 0.0f;
            inc1[u] = std::min (midiToHz (p1 + d) / fs, 0.45f);
            inc2[u] = std::min (midiToHz (p2 + d * 1.07f) / fs, 0.45f);
        }
        const float incSub = inc1[0] * 0.5f;

        const float pw = std::clamp (p.o1PW + dst[DstPulseWidth] * 0.45f, 0.03f, 0.97f);
        const float lvl1 = std::clamp (p.o1Level + dst[DstOsc1Level], 0.0f, 1.0f);
        const float lvl2 = std::clamp (p.o2Level + dst[DstOsc2Level], 0.0f, 1.0f);
        const float lvlN = std::clamp (p.noiseLevel + dst[DstNoise], 0.0f, 1.0f);

        const float common = p.fltKey * (curPitch - 60.0f) / 12.0f + p.fltEnv * modEnv.current() * 7.0f
                             + p.fltVel * (velocity - 0.6f) * 3.0f + p.mgCutoff * p.mgCutoff * 4.0f * lfo1;
        const float maxLog = std::log2 (fs * 0.44f);
        const float lpTarget = std::clamp (std::log2 (p.lpCut) + common + dst[DstLPCut] * 5.0f, 4.0f, maxLog);
        const float hpTarget = std::clamp (std::log2 (p.hpCut) + common + dst[DstHPCut] * 5.0f, 4.0f, maxLog);
        if (firstBlock) { lpLog = lpTarget; hpLog = hpTarget; firstBlock = false; }
        lpLog += (lpTarget - lpLog) * 0.5f;
        hpLog += (hpTarget - hpLog) * 0.5f;

        const float lpK = peakToK (p.lpPeak + dst[DstLPPeak], 2.12f);
        const float hpK = peakToK (p.hpPeak + dst[DstHPPeak], 2.05f);
        const float drv = std::clamp (p.fltDrive + dst[DstDrive], 0.0f, 1.0f);
        const float preGain = 1.0f + drv * drv * 5.0f;
        const float sat = 1.0f + drv * 2.0f;
        const float postGain = 1.0f / std::sqrt (preGain);

        hpL.set (std::exp2 (hpLog), hpK, fs);
        lpL.set (std::exp2 (lpLog), lpK, fs);
        if (stereo) { hpR.set (std::exp2 (hpLog), hpK, fs); lpR.set (std::exp2 (lpLog), lpK, fs); }

        const float ampMod = std::clamp (1.0f + dst[DstAmp], 0.0f, 2.0f);
        const float pan = std::clamp (dst[DstPan], -1.0f, 1.0f);
        const float panL = std::sqrt (0.5f * (1.0f - pan)) * 1.41421356f;
        const float panR = std::sqrt (0.5f * (1.0f + pan)) * 1.41421356f;
        const float esgLvl = p.esgLevel * 2.0f;

        // ---- audio-rate loop ---------------------------------------------------------
        for (int i = pos; i < pos + len; ++i)
        {
            modEnv.next();
            const float amp = ampEnv.next() * velGain * ampMod;

            float sl = 0, sr = 0;
            for (int u = 0; u < U; ++u)
            {
                const float dt1 = inc1[u], dt2 = inc2[u];
                float& a = ph1[u];
                float& b = ph2[u];

                a += dt1;
                bool wrapped = false;
                if (a >= 1.0f) { a -= 1.0f; wrapped = true; }
                b += dt2;
                if (b >= 1.0f) b -= 1.0f;
                if (wrapped && p.o2Sync) b = a * (dt2 / dt1);

                float o1 = 0;
                switch (p.o1Wave)
                {
                    case 0: o1 = 2.0f * a - 1.0f - polyBlep (a, dt1); break;
                    case 1: {
                        o1 = a < pw ? 1.0f : -1.0f;
                        o1 += polyBlep (a, dt1);
                        float t2 = a - pw; if (t2 < 0) t2 += 1.0f;
                        o1 -= polyBlep (t2, dt1);
                        break;
                    }
                    case 2: o1 = 1.0f - 4.0f * std::abs (a - 0.5f); break;
                    default: o1 = rng.next(); break;
                }

                float sq = b < 0.5f ? 1.0f : -1.0f;
                sq += polyBlep (b, dt2);
                { float t2 = b - 0.5f; if (t2 < 0) t2 += 1.0f; sq -= polyBlep (t2, dt2); }

                float o2 = 0;
                switch (p.o2Wave)
                {
                    case 0: o2 = 2.0f * b - 1.0f - polyBlep (b, dt2); break;
                    case 1: o2 = sq; break;
                    case 2: {
                        const float npw = std::clamp (0.12f + (pw - 0.5f) * 0.2f, 0.04f, 0.3f);
                        o2 = b < npw ? 1.0f : -1.0f;
                        o2 += polyBlep (b, dt2);
                        float t2 = b - npw; if (t2 < 0) t2 += 1.0f;
                        o2 -= polyBlep (t2, dt2);
                        o2 = o2 * 1.3f + (npw * 2.0f - 1.0f) * -1.3f; // remove DC, keep it bright
                        break;
                    }
                    case 3: o2 = 1.0f - 4.0f * std::abs (b - 0.5f); break;
                    default: o2 = o1 * sq * 1.2f; break; // ring modulator: VCO1 x VCO2
                }

                const float v = o1 * lvl1 + o2 * lvl2;
                sl += v * uniPanL[u];
                sr += v * uniPanR[u];
            }
            sl *= uniNorm; sr *= uniNorm;

            phSub += incSub; if (phSub >= 1.0f) phSub -= 1.0f;
            const float sub = (1.0f - 4.0f * std::abs (phSub - 0.5f)) * p.subLevel * 1.2f;

            const float white = rng.next();
            noiseLp += noiseA * (white - noiseLp);
            const float noise = (white * (1.0f - p.noiseColor) + noiseLp * 3.5f * p.noiseColor) * lvlN;

            const float common2 = sub + noise;
            sl += common2; sr += common2;
            if (esgLvl > 0.0f) { sl += g.esgL[i] * esgLvl; sr += g.esgR[i] * esgLvl; }

            float yl = lpL.process (hpL.process (sl * preGain, sat), sat) * postGain;
            float yr = stereo ? lpR.process (hpR.process (sr * preGain, sat), sat) * postGain : yl;

            L[i] += yl * amp * panL;
            R[i] += yr * amp * panR;
        }
    }

    if (! ampEnv.isActive()) { held = false; sustained = false; }
}

//==============================================================================
void SynthEngine::prepare (double sampleRate, int maxBlockSize)
{
    baseRate = sampleRate;
    maxBlock = std::max (maxBlockSize, 32);
    oversampler = std::make_unique<juce::dsp::Oversampling<float>> (2, 1, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, false);
    oversampler->initProcessing ((size_t) maxBlock);
    osRate = baseRate * 2.0;

    for (int i = 0; i < kMaxVoices; ++i) voices[i].prepare ((float) osRate, 0x51ED270Bu * (uint32_t) (i + 1));
    for (auto& b : lfoBuf) b.assign ((size_t) maxBlock * 2 + 32, 0.0f);
    esgEnvBuf.assign ((size_t) maxBlock * 2 + 32, 0.0f);
    esgLBuf.assign ((size_t) maxBlock * 2 + 32, 0.0f);
    esgRBuf.assign ((size_t) maxBlock * 2 + 32, 0.0f);

    drive.prepare ((float) osRate);
    juce::dsp::ProcessSpec spec { baseRate, (juce::uint32) maxBlock, 2 };
    chorus.prepare (spec);
    delay.prepare ((float) baseRate);
    reverb.prepare ((float) baseRate);
    reset();
}

void SynthEngine::reset()
{
    for (auto& v : voices) v.kill();
    for (auto& l : lfo) l.reset();
    if (oversampler) oversampler->reset();
    drive.reset(); chorus.reset(); delay.reset(); reverb.reset(); dcL.reset(); dcR.reset();
    numHeld = 0; sustainPedal = false; esgFollower = 0; esgGateOpen = false;
    numArpKeys = numPhysKeys = 0; arpCurrentNote = -1; arpOffCountdown = -1.0; arpPhase = 0;
}

int SynthEngine::getLatencySamples() const
{
    return oversampler ? (int) std::lround (oversampler->getLatencyInSamples()) : 0;
}

void SynthEngine::allNotesOff (bool hard)
{
    numHeld = 0;
    numArpKeys = numPhysKeys = 0; arpCurrentNote = -1; arpOffCountdown = -1.0;
    for (auto& v : voices) { if (hard) v.kill(); else v.release(); v.sustained = false; }
}

void SynthEngine::noteOn (int note, float vel, const SynthParams& p)
{
    bool anyHeld = false;
    for (auto& v : voices) anyHeld |= v.isActive() && (v.held || v.sustained);
    // ALWAYS: every note glides from the last one. LEGATO: only overlapping notes slide (acid style).
    const bool glideOn = p.glide > 0.0005f && hasLastPitch && (p.glideMode == 0 || anyHeld);

    if (p.voiceMode == 2) // poly
    {
        Voice* target = nullptr;
        for (auto& v : voices) if (v.isActive() && v.currentNote == note) { target = &v; break; }
        if (! target) for (auto& v : voices) if (! v.isActive()) { target = &v; break; }
        if (! target)
        {
            uint64_t oldest = UINT64_MAX;
            for (auto& v : voices) if (v.isReleasing() && v.age < oldest) { oldest = v.age; target = &v; }
        }
        if (! target)
        {
            uint64_t oldest = UINT64_MAX;
            for (auto& v : voices) if (v.age < oldest) { oldest = v.age; target = &v; }
        }
        target->start (note, vel, lastPitch, glideOn, p);
        target->age = ++ageCounter;
        lastPitch = (float) note; hasLastPitch = true;
        return;
    }

    // mono / legato: last-note priority with a held-note stack
    for (int i = 0; i < numHeld; ++i)
        if (heldNotes[i] == note) { std::copy (heldNotes + i + 1, heldNotes + numHeld, heldNotes + i); --numHeld; break; }
    if (numHeld < 32) heldNotes[numHeld++] = note;

    Voice& v = voices[0];
    const bool gateHeld = v.isActive() && (v.held || v.sustained);
    if (p.voiceMode == 1 && gateHeld)
        v.legatoTo (note);
    else
        v.start (note, vel, glideOn ? v.getPitch() : (float) note, glideOn, p);
    lastPitch = (float) note; hasLastPitch = true;
}

void SynthEngine::noteOff (int note, const SynthParams& p)
{
    if (p.voiceMode == 2)
    {
        for (auto& v : voices)
            if (v.isActive() && v.held && v.currentNote == note)
            {
                if (sustainPedal) { v.held = false; v.sustained = true; }
                else v.release();
            }
        return;
    }

    for (int i = 0; i < numHeld; ++i)
        if (heldNotes[i] == note) { std::copy (heldNotes + i + 1, heldNotes + numHeld, heldNotes + i); --numHeld; break; }

    Voice& v = voices[0];
    if (! v.isActive() || v.currentNote != note) return;
    if (numHeld > 0) { v.legatoTo (heldNotes[numHeld - 1]); lastPitch = (float) heldNotes[numHeld - 1]; }
    else if (sustainPedal) { v.held = false; v.sustained = true; }
    else v.release();
}

void SynthEngine::arpKeyOn (int note, float vel, const SynthParams& p, bool playing, double phaseInc)
{
    if (p.arpLatch && numPhysKeys == 0) numArpKeys = 0; // a fresh chord replaces the latched one
    bool phys = false; for (int i = 0; i < numPhysKeys; ++i) phys |= physKeys[i] == note;
    if (! phys && numPhysKeys < 32) physKeys[numPhysKeys++] = note;
    bool have = false; for (int i = 0; i < numArpKeys; ++i) have |= arpKeys[i].note == note;
    if (! have && numArpKeys < 32) arpKeys[numArpKeys++] = { note, vel };
    if (numArpKeys == 1 && arpCurrentNote < 0)
    {
        arpStepCount = 0;
        arpPendingStart = true;                 // first note sounds immediately, then follows the grid
        if (! playing) arpPhase = 0.0;
        juce::ignoreUnused (phaseInc);
    }
}

void SynthEngine::arpKeyOff (int note, const SynthParams& p)
{
    for (int i = 0; i < numPhysKeys; ++i)
        if (physKeys[i] == note) { std::copy (physKeys + i + 1, physKeys + numPhysKeys, physKeys + i); --numPhysKeys; break; }
    if (p.arpLatch) return;
    for (int i = 0; i < numArpKeys; ++i)
        if (arpKeys[i].note == note) { std::copy (arpKeys + i + 1, arpKeys + numArpKeys, arpKeys + i); --numArpKeys; break; }
    if (numArpKeys == 0) arpStop (p);
}

void SynthEngine::arpStop (const SynthParams& p)
{
    if (arpCurrentNote >= 0) noteOff (arpCurrentNote, p);
    arpCurrentNote = -1; arpOffCountdown = -1.0; numArpKeys = 0;
}

int SynthEngine::arpNextNote (const SynthParams& p, float& vel)
{
    ArpKey base[32]; const int nk = numArpKeys;
    std::copy (arpKeys, arpKeys + nk, base);
    if (p.arpMode != 4) std::sort (base, base + nk, [] (const ArpKey& a, const ArpKey& b) { return a.note < b.note; });
    ArpKey seq[128]; int L = 0;
    for (int o = 0; o < std::clamp (p.arpOct, 1, 4); ++o)
        for (int k = 0; k < nk && L < 128; ++k) seq[L++] = { std::min (127, base[k].note + 12 * o), base[k].vel };
    if (L == 0) return 60;
    const int k = arpStepCount++;
    int idx = 0;
    switch (p.arpMode)
    {
        case 0: idx = k % L; break;
        case 1: idx = L - 1 - k % L; break;
        case 2: { if (L < 2) { idx = 0; break; } const int period = 2 * L - 2; const int m = k % period; idx = m < L ? m : period - m; break; }
        case 3: idx = (int) (arpRng.uni() * (float) L) % L; break;
        default: idx = k % L; break;
    }
    vel = seq[idx].vel;
    return seq[idx].note;
}

void SynthEngine::handleMidi (const juce::MidiMessage& m, const SynthParams& p)
{
    if (m.isNoteOn()) noteOn (m.getNoteNumber(), m.getFloatVelocity(), p);
    else if (m.isNoteOff()) noteOff (m.getNoteNumber(), p);
    else if (m.isPitchWheel()) bendRaw = (float) (m.getPitchWheelValue() - 8192) / 8192.0f;
    else if (m.isChannelPressure()) pressure = (float) m.getChannelPressureValue() / 127.0f;
    else if (m.isAftertouch()) pressure = (float) m.getAfterTouchValue() / 127.0f;
    else if (m.isController())
    {
        const int cc = m.getControllerNumber();
        if (cc == 1) wheel = (float) m.getControllerValue() / 127.0f;
        else if (cc == 64)
        {
            sustainPedal = m.getControllerValue() >= 64;
            if (! sustainPedal) for (auto& v : voices) if (v.sustained) { v.sustained = false; v.release(); }
        }
        else if (cc == 120) allNotesOff (true);
        else if (cc == 123 || (cc >= 124 && cc <= 127)) allNotesOff (false);
    }
    else if (m.isAllNotesOff()) allNotesOff (false);
    else if (m.isAllSoundOff()) allNotesOff (true);
}

void SynthEngine::renderVoices (int start, int num, const SynthParams& p, const GlobalMod& g, float* L, float* R)
{
    if (num <= 0) return;
    for (auto& v : voices)
        if (v.isActive()) v.render (L, R, start, num, p, g);
}

void SynthEngine::process (juce::AudioBuffer<float>& buffer, const juce::MidiBuffer& midi, const juce::AudioBuffer<float>* sidechain,
                           const SynthParams& p, double bpm, double ppq, bool playing)
{
    const int n = buffer.getNumSamples();
    if (n <= 0 || buffer.getNumChannels() < 2) { buffer.clear(); return; }
    if (n > maxBlock)
    {
        // Host gave a bigger block than announced: process in slices.
        int done = 0;
        juce::MidiBuffer slice;
        while (done < n)
        {
            const int len = std::min (maxBlock, n - done);
            juce::AudioBuffer<float> sub (buffer.getArrayOfWritePointers(), buffer.getNumChannels(), done, len);
            slice.clear();
            for (const auto md : midi)
                if (md.samplePosition >= done && md.samplePosition < done + len)
                    slice.addEvent (md.getMessage(), md.samplePosition - done);
            std::unique_ptr<juce::AudioBuffer<float>> scSub;
            if (sidechain && sidechain->getNumSamples() >= done + len)
                scSub = std::make_unique<juce::AudioBuffer<float>> (const_cast<float* const*> (sidechain->getArrayOfReadPointers()),
                                                                   sidechain->getNumChannels(), done, len);
            process (sub, slice, scSub.get(), p, bpm, ppq + (double) done / baseRate * bpm / 60.0, playing);
            done += len;
        }
        return;
    }

    if (p.voiceMode != lastVoiceMode) { if (lastVoiceMode >= 0) allNotesOff (true); lastVoiceMode = p.voiceMode; }

    buffer.clear();
    const int n2 = n * 2;
    const double safeBpm = bpm > 20.0 ? bpm : 120.0;

    // ---- global LFOs at the oversampled rate ----------------------------------------
    for (int k = 0; k < 2; ++k)
    {
        double hz = p.lfoRate[k];
        if (p.lfoSync[k])
        {
            const double beats = syncDivBeats (p.lfoDiv[k]);
            hz = safeBpm / 60.0 / beats;
            if (playing) lfo[k].setPhase (ppq / beats);
        }
        const double inc = hz / osRate;
        for (int i = 0; i < n2; ++i) lfoBuf[k][(size_t) i] = lfo[k].tick (p.lfoWave[k], inc);
    }

    // ---- ESG: envelope follower + audio feed from the sidechain input --------------
    const bool haveSc = sidechain && sidechain->getNumChannels() > 0 && sidechain->getNumSamples() >= n;
    {
        const float att = 1.0f - std::exp (-1.0f / (0.003f * (float) baseRate));
        const float rel = 1.0f - std::exp (-1.0f / ((0.04f + 0.4f * (1.0f - p.esgSens)) * (float) baseRate));
        const float gain = std::pow (10.0f, (p.esgSens * 36.0f - 6.0f) / 20.0f);
        const float* scL = haveSc ? sidechain->getReadPointer (0) : nullptr;
        const float* scR = haveSc ? sidechain->getReadPointer (std::min (1, sidechain->getNumChannels() - 1)) : nullptr;
        float prevL = 0, prevR = 0;
        for (int i = 0; i < n; ++i)
        {
            const float l = scL ? scL[i] : 0.0f, r = scR ? scR[i] : 0.0f;
            const float rect = std::min (1.0f, 0.5f * (std::abs (l) + std::abs (r)) * gain);
            esgFollower += (rect > esgFollower ? att : rel) * (rect - esgFollower);
            esgEnvBuf[(size_t) (2 * i)] = esgEnvBuf[(size_t) (2 * i + 1)] = esgFollower;
            esgLBuf[(size_t) (2 * i)] = 0.5f * (prevL + l); esgLBuf[(size_t) (2 * i + 1)] = l;
            esgRBuf[(size_t) (2 * i)] = 0.5f * (prevR + r); esgRBuf[(size_t) (2 * i + 1)] = r;
            prevL = l; prevR = r;
        }
    }

    bendSmoothed += 0.3f * (bendRaw - bendSmoothed);
    GlobalMod g;
    g.lfo1 = lfoBuf[0].data(); g.lfo2 = lfoBuf[1].data(); g.esgEnv = esgEnvBuf.data();
    g.esgL = esgLBuf.data(); g.esgR = esgRBuf.data();
    g.wheel = wheel; g.pressure = pressure; g.bend = bendSmoothed * (float) p.bendRange;

    // ---- render voices in the oversampled domain, split at MIDI events -------------
    juce::dsp::AudioBlock<float> block (buffer.getArrayOfWritePointers(), 2, (size_t) n);
    auto osBlock = oversampler->processSamplesUp (block);
    float* L = osBlock.getChannelPointer (0);
    float* R = osBlock.getChannelPointer (1);
    juce::FloatVectorOperations::clear (L, n2);
    juce::FloatVectorOperations::clear (R, n2);

    int cursor = 0;
    const double arpBeats = syncDivBeats (p.arpDiv);
    const double phaseInc = safeBpm / 60.0 / baseRate / (2.0 * arpBeats); // one phase cycle = two steps (swing pair)

    if (p.arpOn != arpWasOn)
    {
        if (p.arpOn) { allNotesOff (false); numArpKeys = numPhysKeys = 0; arpCurrentNote = -1; }
        else arpStop (p);
        arpWasOn = p.arpOn;
    }

    if (! p.arpOn)
    {
        for (const auto md : midi)
        {
            const int at = juce::jlimit (0, n2, md.samplePosition * 2);
            renderVoices (cursor, at - cursor, p, g, L, R);
            cursor = at;
            handleMidi (md.getMessage(), p);
        }
    }
    else
    {
        if (! p.arpLatch && numPhysKeys == 0 && numArpKeys > 0) arpStop (p);
        if (playing) { const double ph = ppq / (2.0 * arpBeats); arpPhase = ph - std::floor (ph); }
        const double s1 = 0.5 + 0.25 * p.arpSwing;
        const bool tie = p.arpGate >= 0.98f;
        auto it = midi.begin();
        auto renderTo = [&] (int i) { renderVoices (cursor, 2 * i - cursor, p, g, L, R); cursor = 2 * i; };

        for (int i = 0; i < n; ++i)
        {
            for (; it != midi.end() && (*it).samplePosition <= i; ++it)
            {
                const auto msg = (*it).getMessage();
                renderTo (i);
                if (msg.isNoteOn()) arpKeyOn (msg.getNoteNumber(), msg.getFloatVelocity(), p, playing, phaseInc);
                else if (msg.isNoteOff()) arpKeyOff (msg.getNoteNumber(), p);
                else if (msg.isController() && msg.getControllerNumber() == 64) {}
                else handleMidi (msg, p);
            }

            if (arpOffCountdown >= 0.0)
            {
                arpOffCountdown -= 1.0;
                if (arpOffCountdown < 0.0 && arpCurrentNote >= 0) { renderTo (i); noteOff (arpCurrentNote, p); arpCurrentNote = -1; }
            }

            const double prev = arpPhase;
            arpPhase += phaseInc;
            bool step = false;
            if (arpPhase >= 1.0) { arpPhase -= std::floor (arpPhase); step = true; }
            else if (prev < s1 && arpPhase >= s1) step = true;
            if (arpPendingStart) { step = true; arpPendingStart = false; }

            if (step && numArpKeys > 0)
            {
                renderTo (i);
                float vel = 0.8f;
                const int note = arpNextNote (p, vel);
                const int prevNote = arpCurrentNote;
                if (prevNote >= 0 && ! tie) noteOff (prevNote, p);
                noteOn (note, vel, p);
                if (prevNote >= 0 && tie && prevNote != note) noteOff (prevNote, p);
                arpCurrentNote = note;
                const double stepLen = (arpPhase < s1 ? s1 : 1.0 - s1) / phaseInc;
                arpOffCountdown = tie ? -1.0 : std::max (1.0, (double) p.arpGate * stepLen);
            }
        }
    }

    // ESG gate trigger (block-rate)
    if (p.esgGate && haveSc)
    {
        const float thr = std::pow (10.0f, (-48.0f + p.esgThresh * 46.0f) / 20.0f) * 4.0f;
        const float env = esgFollower;
        if (! esgGateOpen && env > thr) { esgGateOpen = true; noteOn (hasLastPitch ? (int) lastPitch : 48, 0.9f, p); }
        else if (esgGateOpen && env < thr * 0.6f) { esgGateOpen = false; noteOff (hasLastPitch ? (int) lastPitch : 48, p); }
    }
    else if (esgGateOpen) { esgGateOpen = false; noteOff (hasLastPitch ? (int) lastPitch : 48, p); }

    renderVoices (cursor, n2 - cursor, p, g, L, R);

    int active = 0; for (auto& v : voices) if (v.isActive()) ++active;
    activeVoices.store (active, std::memory_order_relaxed);

    drive.process (L, R, n2, p.drvMode, p.drvAmt, p.drvTone, p.drvMix);
    oversampler->processSamplesDown (block);

    // ---- base-rate effects ------------------------------------------------------------
    float* outL = buffer.getWritePointer (0);
    float* outR = buffer.getWritePointer (1);

    if (p.choMix > 0.001f)
    {
        chorus.setRate (p.choRate);
        chorus.setDepth (0.15f + 0.5f * p.choDepth);
        chorus.setCentreDelay (9.0f);
        chorus.setFeedback (-0.15f);
        chorus.setMix (p.choMix * 0.55f);
        juce::dsp::ProcessContextReplacing<float> ctx (block);
        chorus.process (ctx);
        chorusActive = true;
    }
    else if (chorusActive) { chorus.reset(); chorusActive = false; }

    const float delaySec = (float) (syncDivBeats (p.dlyDiv) * 60.0 / safeBpm);
    delay.process (outL, outR, n, delaySec, p.dlyFb, p.dlyTone, p.dlyMix);
    reverb.process (outL, outR, n, p.revSize, p.revDamp, p.revMix);

    const float targetGain = juce::Decibels::decibelsToGain (p.masterDb, -60.0f);
    const float gStep = (targetGain - masterGain) / (float) n;
    float peak = 0;
    int w = scopeWrite.load (std::memory_order_relaxed);
    for (int i = 0; i < n; ++i)
    {
        masterGain += gStep;
        float l = dcL.process (outL[i]) * masterGain;
        float r = dcR.process (outR[i]) * masterGain;
        // transparent below -2 dBFS, smooth ceiling above
        auto clip = [] (float x)
        {
            const float a = std::abs (x);
            if (a < 0.8f) return x;
            const float over = (a - 0.8f) / 0.2f;
            return std::copysign (0.8f + 0.2f * fastTanh (over), x);
        };
        l = clip (l); r = clip (r);
        outL[i] = l; outR[i] = r;
        peak = std::max (peak, std::max (std::abs (l), std::abs (r)));
        scope[(size_t) w] = 0.5f * (l + r);
        w = (w + 1) & (kScopeSize - 1);
    }
    scopeWrite.store (w, std::memory_order_release);
    outLevel.store (std::max (peak, outLevel.load (std::memory_order_relaxed) * 0.9f), std::memory_order_relaxed);
}
} // namespace ms
