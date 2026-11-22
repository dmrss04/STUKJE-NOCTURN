#pragma once
#include "Core.h"
#include <vector>
#include <array>

namespace ms::dsp
{
// Stereo drive with four characters. Runs in the oversampled domain.
class Drive
{
public:
    void prepare (float sr) { fs = sr; reset(); }
    void reset() { toneL = toneR = 0; crushL = crushR = 0; crushCount = 0; }

    void process (float* L, float* R, int n, int mode, float amount, float tone, float mix)
    {
        if (amount <= 0.0001f || mix <= 0.0001f) return;
        const float preGain = std::pow (10.0f, (amount * 34.0f) / 20.0f);
        const float comp = 1.0f / std::sqrt (preGain) * (mode == 1 ? 1.1f : 1.25f);
        const float fc = 900.0f * std::pow (22.0f, tone);
        const float a = 1.0f - std::exp (-2.0f * kPi * fc / fs);
        const int crushHold = 1 + (int) (amount * amount * 24.0f);
        const float bits = 16.0f - amount * 12.0f;
        const float q = std::exp2 (bits);

        for (int i = 0; i < n; ++i)
        {
            float l = L[i], r = R[i];
            float wl = shape (l * preGain, mode, q, true), wr = shape (r * preGain, mode, q, false);
            if (mode == 3)
            {
                if (crushCount++ % crushHold == 0) { crushL = wl; crushR = wr; }
                wl = crushL; wr = crushR;
            }
            toneL += a * (wl - toneL); toneR += a * (wr - toneR);
            L[i] = l + mix * (toneL * comp - l);
            R[i] = r + mix * (toneR * comp - r);
        }
    }

private:
    static float shape (float x, int mode, float q, bool)
    {
        switch (mode)
        {
            case 0: return fastTanh (x + 0.15f * x * x / (1.0f + std::abs (x))); // warm, asymmetric
            case 1: return std::clamp (x, -1.0f, 1.0f) * 0.9f + 0.1f * fastTanh (x * 3.0f);
            case 2: return std::sin (std::clamp (x, -12.0f, 12.0f) * 0.9f);        // wavefolder
            case 3: return std::round (fastTanh (x) * q) / q;                      // bitcrush
            default: return x;
        }
    }
    float fs = 88200, toneL = 0, toneR = 0, crushL = 0, crushR = 0;
    unsigned crushCount = 0;
};

// Tempo-synced ping-pong delay with filtered feedback.
class PingPongDelay
{
public:
    void prepare (float sr)
    {
        fs = sr;
        size = (int) (sr * 4.5f) + 4;
        bufL.assign ((size_t) size, 0.0f); bufR.assign ((size_t) size, 0.0f);
        reset();
    }
    void reset() { std::fill (bufL.begin(), bufL.end(), 0.0f); std::fill (bufR.begin(), bufR.end(), 0.0f); w = 0; lpL = lpR = hpL = hpR = 0; curDelay = -1; }

    void process (float* L, float* R, int n, float delaySeconds, float fb, float tone, float mix)
    {
        if (mix <= 0.0001f) { if (! cleared) { reset(); cleared = true; } return; }
        cleared = false;
        const float target = std::clamp (delaySeconds * fs, 16.0f, (float) size - 4.0f);
        if (curDelay < 0) curDelay = target;
        const float lpA = 1.0f - std::exp (-2.0f * kPi * (1200.0f * std::pow (12.0f, tone)) / fs);
        const float hpA = 1.0f - std::exp (-2.0f * kPi * 140.0f / fs);

        for (int i = 0; i < n; ++i)
        {
            curDelay += 0.0005f * (target - curDelay);
            float rp = (float) w - curDelay;
            if (rp < 0) rp += (float) size;
            const int i0 = (int) rp; const float fr = rp - (float) i0; const int i1 = (i0 + 1) % size;
            const float dl = bufL[(size_t) i0] + fr * (bufL[(size_t) i1] - bufL[(size_t) i0]);
            const float dr = bufR[(size_t) i0] + fr * (bufR[(size_t) i1] - bufR[(size_t) i0]);

            lpL += lpA * (dl - lpL); lpR += lpA * (dr - lpR);
            hpL += hpA * (lpL - hpL); hpR += hpA * (lpR - hpR);
            const float fl = fastTanh ((lpL - hpL) * fb * 1.05f), fr2 = fastTanh ((lpR - hpR) * fb * 1.05f);

            const float in = 0.5f * (L[i] + R[i]);
            bufL[(size_t) w] = in + fr2;   // ping
            bufR[(size_t) w] = fl;         // pong
            w = (w + 1) % size;

            L[i] += mix * dl;
            R[i] += mix * dr;
        }
    }

private:
    std::vector<float> bufL, bufR;
    float fs = 44100, lpL = 0, lpR = 0, hpL = 0, hpR = 0, curDelay = -1;
    int size = 0, w = 0; bool cleared = false;
};

// 8-line feedback delay network reverb with modulated lines and a low-cut, tuned for big dark spaces.
class FdnReverb
{
public:
    void prepare (float sr)
    {
        fs = sr;
        for (int i = 0; i < N; ++i)
        {
            lines[(size_t) i].assign ((size_t) (sr * 0.32f) + 8, 0.0f);
            pos[(size_t) i] = 0;
        }
        for (auto& a : ap) a.buf.assign ((size_t) (sr * 0.03f) + 4, 0.0f);
        pre.assign ((size_t) (sr * 0.05f) + 4, 0.0f);
        reset();
    }
    void reset()
    {
        for (auto& l : lines) std::fill (l.begin(), l.end(), 0.0f);
        for (auto& a : ap) { std::fill (a.buf.begin(), a.buf.end(), 0.0f); a.p = 0; }
        std::fill (pre.begin(), pre.end(), 0.0f); preW = 0;
        damp.fill (0.0f); lfoPhase = 0; hpL = hpR = 0;
    }

    void process (float* L, float* R, int n, float size, float dampAmt, float mix)
    {
        if (mix <= 0.0001f) { if (! cleared) { reset(); cleared = true; } return; }
        cleared = false;
        static const float baseMs[N] { 31.7f, 37.9f, 43.1f, 47.3f, 53.9f, 61.1f, 67.7f, 73.9f };
        static const float apMs[4] { 4.7f, 7.3f, 11.3f, 17.9f };
        const float scale = 0.55f + size * 1.75f;
        const float t60 = 0.6f + size * size * 14.0f;
        float len[N], g[N];
        for (int i = 0; i < N; ++i)
        {
            len[i] = std::min (baseMs[i] * scale * 0.001f * fs, (float) lines[(size_t) i].size() - 4.0f);
            g[i] = std::pow (10.0f, -3.0f * len[i] / (t60 * fs));
        }
        const float dA = 1.0f - std::exp (-2.0f * kPi * (1500.0f + (1.0f - dampAmt) * 12000.0f) / fs);
        const float hpA = 1.0f - std::exp (-2.0f * kPi * 110.0f / fs);
        const int preLen = (int) (0.018f * fs);
        const float lfoInc = 0.37f / fs;

        for (int s = 0; s < n; ++s)
        {
            // predelay + input diffusion
            pre[(size_t) preW] = 0.5f * (L[s] + R[s]);
            int rp = preW - preLen; if (rp < 0) rp += (int) pre.size();
            float x = pre[(size_t) rp];
            preW = (preW + 1) % (int) pre.size();
            for (int k = 0; k < 4; ++k) x = ap[(size_t) k].process (x, (int) (apMs[k] * 0.001f * fs), 0.62f);

            lfoPhase += lfoInc; if (lfoPhase >= 1.0f) lfoPhase -= 1.0f;
            const float mod = std::sin (2.0f * kPi * lfoPhase) * 0.0012f * fs;

            float o[N];
            for (int i = 0; i < N; ++i)
            {
                auto& buf = lines[(size_t) i];
                const int sz = (int) buf.size();
                float d = len[i] + ((i & 1) ? mod : -mod) * (i < 2 ? 1.0f : 0.0f);
                float r = (float) pos[(size_t) i] - d; while (r < 0) r += (float) sz;
                const int i0 = (int) r; const float fr = r - (float) i0;
                const float v = buf[(size_t) i0] + fr * (buf[(size_t) ((i0 + 1) % sz)] - buf[(size_t) i0]);
                damp[(size_t) i] += dA * (v - damp[(size_t) i]);
                o[i] = damp[(size_t) i] * g[i];
            }
            hadamard8 (o);
            for (int i = 0; i < N; ++i)
            {
                auto& buf = lines[(size_t) i];
                buf[(size_t) pos[(size_t) i]] = o[i] + x * ((i & 1) ? -0.35f : 0.35f);
                pos[(size_t) i] = (pos[(size_t) i] + 1) % (int) buf.size();
            }
            float wl = (o[0] + o[2] + o[4] + o[6]) * 0.5f;
            float wr = (o[1] + o[3] + o[5] + o[7]) * 0.5f;
            hpL += hpA * (wl - hpL); hpR += hpA * (wr - hpR);
            wl -= hpL; wr -= hpR;
            L[s] = L[s] * (1.0f - 0.35f * mix) + wl * mix;
            R[s] = R[s] * (1.0f - 0.35f * mix) + wr * mix;
        }
    }

private:
    static constexpr int N = 8;
    struct Allpass
    {
        std::vector<float> buf; int p = 0;
        float process (float x, int d, float g)
        {
            const int sz = (int) buf.size(); d = std::min (d, sz - 1);
            int r = p - d; if (r < 0) r += sz;
            const float v = buf[(size_t) r];
            const float w = x + g * v;
            buf[(size_t) p] = w; p = (p + 1) % sz;
            return v - g * w;
        }
    };
    static void hadamard8 (float* v)
    {
        for (int h = 1; h < 8; h <<= 1)
            for (int i = 0; i < 8; i += h << 1)
                for (int j = i; j < i + h; ++j) { const float a = v[j], b = v[j + h]; v[j] = a + b; v[j + h] = a - b; }
        const float s = 0.35355339f; // 1/sqrt(8)
        for (int i = 0; i < 8; ++i) v[i] *= s;
    }
    std::array<std::vector<float>, N> lines; std::array<int, N> pos {}; std::array<float, N> damp {};
    std::array<Allpass, 4> ap; std::vector<float> pre; int preW = 0;
    float fs = 44100, lfoPhase = 0, hpL = 0, hpR = 0; bool cleared = false;
};
} // namespace ms::dsp
