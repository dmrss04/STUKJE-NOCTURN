#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "Theme.h"
#include "../SynthEngine.h"

namespace ms::ui
{
using APVTS = juce::AudioProcessorValueTreeState;

// Rotary knob with its own label; shows the value while hovered or dragged.
class Knob : public juce::Component, private juce::Slider::Listener
{
public:
    Knob (APVTS& s, const juce::String& paramId, const juce::String& labelText, juce::Colour accent = col::red)
        : label (labelText), param (s.getParameter (paramId))
    {
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        slider.setRotaryParameters (juce::degreesToRadians (-135.0f), juce::degreesToRadians (135.0f), true);
        slider.getProperties().set ("accent", (juce::int64) accent.getARGB());
        if (param != nullptr)
        {
            const auto range = param->getNormalisableRange();
            slider.getProperties().set ("bipolar", range.start < 0.0f && std::abs (range.start + range.end) < 0.001f);
        }
        slider.setMouseDragSensitivity (220);
        slider.setVelocityBasedMode (false);
        slider.addListener (this);
        slider.addMouseListener (this, false);
        addAndMakeVisible (slider);
        attachment = std::make_unique<APVTS::SliderAttachment> (s, paramId, slider);
        slider.setPopupMenuEnabled (false);
    }
    ~Knob() override { slider.removeListener (this); }

    void setDim (bool d) { slider.getProperties().set ("dim", d); slider.repaint(); }

    void resized() override
    {
        auto r = getLocalBounds();
        r.removeFromBottom (16);
        slider.setBounds (r);
    }
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().removeFromBottom (16);
        const bool showValue = slider.isMouseOverOrDragging() && param != nullptr;
        g.setFont (showValue ? fMedium (11.0f) : fMedium (10.0f, 0.12f));
        g.setColour (showValue ? col::text : col::textDim);
        juce::String t = label;
        if (showValue)
        {
            t = param->getCurrentValueAsText();
            if (param->getLabel().isNotEmpty()) t << " " << param->getLabel();
        }
        g.drawFittedText (t, r, juce::Justification::centred, 1);
    }
    void mouseEnter (const juce::MouseEvent&) override { repaint(); }
    void mouseExit (const juce::MouseEvent&) override { repaint(); }

    juce::Slider slider;

private:
    void sliderValueChanged (juce::Slider*) override { repaint(); }
    juce::String label;
    juce::RangedAudioParameter* param;
    std::unique_ptr<APVTS::SliderAttachment> attachment;
};

// Segmented selector for choice parameters (lit segment = current).
class Selector : public juce::Component
{
public:
    Selector (APVTS& s, const juce::String& paramId, juce::Colour accent = col::red, juce::StringArray labels = {})
        : colour (accent)
    {
        auto* p = s.getParameter (paramId);
        if (auto* c = dynamic_cast<juce::AudioParameterChoice*> (p)) items = labels.isEmpty() ? c->choices : labels;
        attachment = std::make_unique<juce::ParameterAttachment> (*p, [this] (float v) { index = (int) std::lround (v); repaint(); });
        attachment->sendInitialUpdate();
    }
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat().reduced (0.5f);
        g.setColour (col::bg); g.fillRoundedRectangle (r, 4.0f);
        g.setColour (col::line); g.drawRoundedRectangle (r, 4.0f, 1.0f);
        const float w = r.getWidth() / (float) std::max (1, items.size());
        for (int i = 0; i < items.size(); ++i)
        {
            auto cell = juce::Rectangle<float> (r.getX() + w * (float) i, r.getY(), w, r.getHeight());
            const bool on = i == index;
            if (on)
            {
                g.setColour (colour.withAlpha (0.16f)); g.fillRoundedRectangle (cell.reduced (2.0f), 3.0f);
                g.setColour (colour); g.fillRect (cell.getCentreX() - w * 0.25f, cell.getBottom() - 3.0f, w * 0.5f, 1.5f);
            }
            if (i > 0) { g.setColour (col::line); g.fillRect (cell.getX(), cell.getY() + 5, 1.0f, cell.getHeight() - 10); }
            g.setColour (on ? col::text : (i == hover ? col::textDim.brighter (0.3f) : col::textDim));
            g.setFont (fMedium (std::min (11.0f, r.getHeight() * 0.42f), 0.08f));
            g.drawFittedText (items[i], cell.toNearestInt().reduced (2, 0), juce::Justification::centred, 1);
        }
    }
    void mouseDown (const juce::MouseEvent& e) override
    {
        const int i = cellAt (e.x);
        if (i >= 0) attachment->setValueAsCompleteGesture ((float) i);
    }
    void mouseMove (const juce::MouseEvent& e) override { const int h = cellAt (e.x); if (h != hover) { hover = h; repaint(); } }
    void mouseExit (const juce::MouseEvent&) override { hover = -1; repaint(); }
private:
    int cellAt (int x) const { return items.isEmpty() ? -1 : juce::jlimit (0, items.size() - 1, x * items.size() / std::max (1, getWidth())); }
    juce::StringArray items; juce::Colour colour; int index = 0, hover = -1;
    std::unique_ptr<juce::ParameterAttachment> attachment;
};

// LED toggle for bool parameters.
class Toggle : public juce::Component
{
public:
    Toggle (APVTS& s, const juce::String& paramId, const juce::String& text, juce::Colour accent = col::red)
        : label (text), colour (accent)
    {
        attachment = std::make_unique<juce::ParameterAttachment> (*s.getParameter (paramId), [this] (float v) { on = v > 0.5f; repaint(); });
        attachment->sendInitialUpdate();
    }
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat().reduced (0.5f);
        g.setColour (on ? colour.withAlpha (0.12f) : col::bg); g.fillRoundedRectangle (r, 4.0f);
        g.setColour (on ? colour.withAlpha (0.6f) : col::line); g.drawRoundedRectangle (r, 4.0f, 1.0f);
        auto led = juce::Rectangle<float> (r.getX() + 8, r.getCentreY() - 3.5f, 7, 7);
        if (on) { g.setColour (colour.withAlpha (0.3f)); g.fillEllipse (led.expanded (3)); }
        g.setColour (on ? colour : col::textFaint); g.fillEllipse (led);
        g.setColour (on ? col::text : col::textDim);
        g.setFont (fMedium (10.5f, 0.1f));
        g.drawFittedText (label, getLocalBounds().withTrimmedLeft (20).reduced (2, 0), juce::Justification::centred, 1);
    }
    void mouseDown (const juce::MouseEvent&) override { attachment->setValueAsCompleteGesture (on ? 0.0f : 1.0f); }
private:
    juce::String label; juce::Colour colour; bool on = false;
    std::unique_ptr<juce::ParameterAttachment> attachment;
};

// Output oscilloscope (reads the engine's lock-free ring buffer).
class Scope : public juce::Component, private juce::Timer
{
public:
    explicit Scope (SynthEngine& e) : engine (e) { startTimerHz (30); }
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        g.setColour (col::bg); g.fillRoundedRectangle (r, 4.0f);
        g.setColour (col::line); g.drawRoundedRectangle (r.reduced (0.5f), 4.0f, 1.0f);
        g.setColour (col::line.withAlpha (0.6f)); g.drawHorizontalLine ((int) r.getCentreY(), r.getX() + 4, r.getRight() - 4);

        // find a rising zero crossing for a stable display
        const int w = engine.scopeWrite.load (std::memory_order_acquire);
        const int N = SynthEngine::kScopeSize, span = 900;
        int start = (w - span - 600 + N) & (N - 1);
        for (int k = 0; k < 600; ++k)
        {
            const int i0 = (start + k) & (N - 1), i1 = (i0 + 1) & (N - 1);
            if (engine.scope[(size_t) i0] <= 0.0f && engine.scope[(size_t) i1] > 0.0f) { start = i1; break; }
        }
        juce::Path p;
        const float h = r.getHeight() * 0.42f;
        for (int x = 0; x < (int) r.getWidth() - 8; ++x)
        {
            const int idx = (start + x * span / (int) (r.getWidth() - 8)) & (N - 1);
            const float y = r.getCentreY() - juce::jlimit (-1.0f, 1.0f, engine.scope[(size_t) idx] * 1.6f) * h;
            if (x == 0) p.startNewSubPath (r.getX() + 4, y); else p.lineTo (r.getX() + 4 + (float) x, y);
        }
        g.setColour (col::red.withAlpha (0.2f)); g.strokePath (p, juce::PathStrokeType (4.0f));
        g.setColour (col::red); g.strokePath (p, juce::PathStrokeType (1.3f));
    }
private:
    void timerCallback() override { if (isShowing()) repaint(); }
    SynthEngine& engine;
};

// Approximate HP + LP response curve, redrawn as parameters move.
class FilterDisplay : public juce::Component, private juce::Timer
{
public:
    explicit FilterDisplay (APVTS& s) : apvts (s) { startTimerHz (30); }
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        juce::ColourGradient bg (col::bg, r.getX(), r.getY(), juce::Colour (0xff0a0a0f), r.getX(), r.getBottom(), false);
        g.setGradientFill (bg); g.fillRoundedRectangle (r, 6.0f);
        g.setColour (col::line); g.drawRoundedRectangle (r.reduced (0.5f), 6.0f, 1.0f);

        auto plot = r.reduced (10, 8);
        auto xOf = [&] (float hz) { return plot.getX() + plot.getWidth() * std::log (hz / 20.0f) / std::log (1000.0f); };
        auto yOf = [&] (float db) { return plot.getY() + plot.getHeight() * (1.0f - (db + 36.0f) / 60.0f); };
        g.setFont (fRegular (9.0f));
        for (float f : { 50.0f, 100.0f, 500.0f, 1000.0f, 5000.0f, 10000.0f })
        {
            g.setColour (col::line.withAlpha (0.55f)); g.drawVerticalLine ((int) xOf (f), plot.getY(), plot.getBottom());
            g.setColour (col::textFaint);
            g.drawText (f >= 1000 ? juce::String ((int) (f / 1000)) + "k" : juce::String ((int) f), (int) xOf (f) + 3, (int) plot.getBottom() - 12, 30, 12, juce::Justification::left);
        }
        g.setColour (col::line.withAlpha (0.55f)); g.drawHorizontalLine ((int) yOf (0), plot.getX(), plot.getRight());

        const float hc = v ("hp_cut"), hq = v ("hp_peak"), lc = v ("lp_cut"), lq = v ("lp_peak");
        const float Qh = 0.5f + 7.0f * hq * hq, Ql = 0.5f + 9.0f * lq * lq;
        juce::Path curve, fill;
        for (int i = 0; i <= (int) plot.getWidth(); i += 2)
        {
            const float hz = 20.0f * std::pow (1000.0f, (float) i / plot.getWidth());
            const float xl = hz / lc, xh = hz / hc;
            const float lp = 1.0f / std::sqrt ((1 - xl * xl) * (1 - xl * xl) + (xl / Ql) * (xl / Ql));
            const float hp = xh * xh / std::sqrt ((1 - xh * xh) * (1 - xh * xh) + (xh / Qh) * (xh / Qh));
            const float db = juce::jlimit (-36.0f, 24.0f, 20.0f * std::log10 (std::max (1.0e-5f, lp * hp)));
            const float x = plot.getX() + (float) i, y = yOf (db);
            if (i == 0) { curve.startNewSubPath (x, y); fill.startNewSubPath (x, plot.getBottom()); }
            else curve.lineTo (x, y);
            fill.lineTo (x, y);
        }
        fill.lineTo (plot.getRight(), plot.getBottom()); fill.closeSubPath();
        g.setGradientFill (juce::ColourGradient (col::red.withAlpha (0.28f), 0, plot.getY(), col::red.withAlpha (0.0f), 0, plot.getBottom(), false));
        g.fillPath (fill);
        g.setColour (col::red.withAlpha (0.22f)); g.strokePath (curve, juce::PathStrokeType (5.0f));
        g.setColour (col::red); g.strokePath (curve, juce::PathStrokeType (1.6f));

        g.setColour (col::textDim); g.setFont (fMedium (9.5f, 0.15f));
        g.drawText ("HP  " + juce::String ((int) hc) + " Hz", plot.removeFromTop (12).toNearestInt(), juce::Justification::left);
        g.drawText ("LP  " + juce::String ((int) lc) + " Hz", (int) plot.getX(), (int) plot.getY(), (int) plot.getWidth(), 12, juce::Justification::right);
    }
private:
    float v (const char* pid) const { return apvts.getRawParameterValue (pid)->load(); }
    void timerCallback() override
    {
        const float s = v ("hp_cut") + v ("hp_peak") * 7 + v ("lp_cut") * 3 + v ("lp_peak") * 11;
        if (s != last) { last = s; repaint(); }
    }
    APVTS& apvts; float last = -1;
};

// Envelope shape preview.
class EnvDisplay : public juce::Component, private juce::Timer
{
public:
    EnvDisplay (APVTS& s, juce::String d, juce::String a, juce::String dd, juce::String su, juce::String re, juce::Colour c)
        : apvts (s), ids { d, a, dd, su, re }, colour (c) { startTimerHz (20); }
    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat();
        g.setColour (col::bg); g.fillRoundedRectangle (r, 5.0f);
        g.setColour (col::line); g.drawRoundedRectangle (r.reduced (0.5f), 5.0f, 1.0f);
        auto pr = r.reduced (8, 7);
        auto t = [] (float s) { return std::log1p (s * 12.0f); };
        const float dl = ids[0].isEmpty() ? 0.0f : t (val (0)), at = t (val (1)), de = t (val (2)), su = val (3), re = t (val (4));
        const float hold = 0.6f;
        const float total = dl + at + de + hold + re + 0.0001f;
        const float sx = pr.getWidth() / total;
        float x = pr.getX();
        auto Y = [&] (float lv) { return pr.getBottom() - lv * pr.getHeight(); };
        juce::Path p; p.startNewSubPath (x, Y (0));
        x += dl * sx; p.lineTo (x, Y (0));
        p.quadraticTo (x + at * sx * 0.3f, Y (0.9f), x + at * sx, Y (1)); x += at * sx;
        p.quadraticTo (x + de * sx * 0.2f, Y (su), x + de * sx, Y (su)); x += de * sx;
        x += hold * sx; p.lineTo (x, Y (su));
        p.quadraticTo (x + re * sx * 0.15f, Y (0), x + re * sx, Y (0));
        juce::Path f (p); f.lineTo (pr.getRight(), Y (0)); f.lineTo (pr.getX(), Y (0)); f.closeSubPath();
        g.setGradientFill (juce::ColourGradient (colour.withAlpha (0.22f), 0, pr.getY(), colour.withAlpha (0.0f), 0, pr.getBottom(), false));
        g.fillPath (f);
        g.setColour (colour.withAlpha (0.25f)); g.strokePath (p, juce::PathStrokeType (4.0f));
        g.setColour (colour); g.strokePath (p, juce::PathStrokeType (1.4f));
    }
private:
    float val (int i) const { return ids[(size_t) i].isEmpty() ? 0.0f : apvts.getRawParameterValue (ids[(size_t) i])->load(); }
    void timerCallback() override
    {
        float s = 0; for (int i = 0; i < 5; ++i) s += val (i) * (float) (i + 1) * 1.37f;
        if (s != last) { last = s; repaint(); }
    }
    APVTS& apvts; std::array<juce::String, 5> ids; juce::Colour colour; float last = -1;
};
} // namespace ms::ui
