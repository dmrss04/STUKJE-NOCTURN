#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "BinaryData.h"

// Visual identity: obsidian black, red for the audio path, cyan for control/modulation.
namespace ms::ui
{
namespace col
{
inline const juce::Colour bg       { 0xff060609 };
inline const juce::Colour panel    { 0xff0d0d12 };
inline const juce::Colour panelHi  { 0xff15151c };
inline const juce::Colour line     { 0xff24242e };
inline const juce::Colour lineHi   { 0xff34343f };
inline const juce::Colour text     { 0xffdcdce4 };
inline const juce::Colour textDim  { 0xff7c7c8a };
inline const juce::Colour textFaint{ 0xff4a4a56 };
inline const juce::Colour red      { 0xffff2a3c };
inline const juce::Colour redDeep  { 0xff8a0f1b };
inline const juce::Colour cyan     { 0xff38e6ff };
inline const juce::Colour cyanDeep { 0xff0b5a66 };
inline const juce::Colour amber    { 0xffffb03a };
}

inline const juce::Colour& cableColour (int slot)
{
    static const juce::Colour c[] { juce::Colour (0xffff2a3c), juce::Colour (0xff38e6ff), juce::Colour (0xffffb03a),
                                    juce::Colour (0xffb26bff), juce::Colour (0xff8cff5a), juce::Colour (0xffff4fd8),
                                    juce::Colour (0xffff7a2a), juce::Colour (0xffd8f4ff) };
    return c[slot & 7];
}

struct Fonts
{
    static Fonts& get() { static Fonts f; return f; }
    juce::Typeface::Ptr light, regular, medium, semibold;
    juce::Font make (juce::Typeface::Ptr t, float h, float tracking = 0.0f) const
    {
        return juce::Font (juce::FontOptions (t).withHeight (h)).withExtraKerningFactor (tracking);
    }
private:
    Fonts()
    {
        light    = juce::Typeface::createSystemTypefaceFor (BinaryData::InterLight_ttf, BinaryData::InterLight_ttfSize);
        regular  = juce::Typeface::createSystemTypefaceFor (BinaryData::InterRegular_ttf, BinaryData::InterRegular_ttfSize);
        medium   = juce::Typeface::createSystemTypefaceFor (BinaryData::InterMedium_ttf, BinaryData::InterMedium_ttfSize);
        semibold = juce::Typeface::createSystemTypefaceFor (BinaryData::InterSemiBold_ttf, BinaryData::InterSemiBold_ttfSize);
    }
};

inline juce::Font fLight (float h, float k = 0.0f)    { return Fonts::get().make (Fonts::get().light, h, k); }
inline juce::Font fRegular (float h, float k = 0.0f)  { return Fonts::get().make (Fonts::get().regular, h, k); }
inline juce::Font fMedium (float h, float k = 0.0f)   { return Fonts::get().make (Fonts::get().medium, h, k); }
inline juce::Font fSemi (float h, float k = 0.0f)     { return Fonts::get().make (Fonts::get().semibold, h, k); }

class NocturnLookAndFeel : public juce::LookAndFeel_V4
{
public:
    NocturnLookAndFeel()
    {
        setColour (juce::PopupMenu::backgroundColourId, col::panelHi);
        setColour (juce::PopupMenu::textColourId, col::text);
        setColour (juce::PopupMenu::highlightedBackgroundColourId, col::red.withAlpha (0.25f));
        setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
        setColour (juce::PopupMenu::headerTextColourId, col::red);
        setColour (juce::ComboBox::backgroundColourId, col::bg);
        setColour (juce::ComboBox::textColourId, col::text);
        setColour (juce::ComboBox::outlineColourId, col::line);
        setColour (juce::ComboBox::arrowColourId, col::cyan);
        setColour (juce::TextEditor::backgroundColourId, col::bg);
        setColour (juce::TextEditor::textColourId, col::text);
        setColour (juce::TextEditor::outlineColourId, col::line);
        setColour (juce::TextEditor::focusedOutlineColourId, col::red);
        setColour (juce::AlertWindow::backgroundColourId, col::panel);
        setColour (juce::AlertWindow::textColourId, col::text);
        setColour (juce::AlertWindow::outlineColourId, col::line);
        setColour (juce::TextButton::buttonColourId, col::panelHi);
        setColour (juce::TextButton::textColourOffId, col::text);
        setColour (juce::TextButton::textColourOnId, juce::Colours::white);
        setColour (juce::TooltipWindow::backgroundColourId, col::panelHi);
        setColour (juce::TooltipWindow::textColourId, col::text);
        setColour (juce::TooltipWindow::outlineColourId, col::line);
    }

    juce::Font getPopupMenuFont() override { return fRegular (14.0f); }
    juce::Font getComboBoxFont (juce::ComboBox&) override { return fMedium (12.0f, 0.06f); }
    juce::Font getTextButtonFont (juce::TextButton&, int) override { return fMedium (12.0f, 0.08f); }
    juce::Font getAlertWindowMessageFont() override { return fRegular (14.0f); }
    juce::Font getAlertWindowTitleFont() override { return fSemi (16.0f, 0.05f); }

    void drawComboBox (juce::Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox& box) override
    {
        auto r = juce::Rectangle<float> (0, 0, (float) w, (float) h).reduced (0.5f);
        g.setColour (col::bg); g.fillRoundedRectangle (r, 4.0f);
        g.setColour (box.isMouseOver() ? col::lineHi : col::line); g.drawRoundedRectangle (r, 4.0f, 1.0f);
        juce::Path arrow;
        const float ax = (float) w - 12.0f, ay = (float) h * 0.5f;
        arrow.addTriangle (ax - 4, ay - 2, ax + 4, ay - 2, ax, ay + 3);
        g.setColour (col::cyan); g.fillPath (arrow);
    }
    void positionComboBoxText (juce::ComboBox& box, juce::Label& label) override
    {
        label.setBounds (4, 0, box.getWidth() - 20, box.getHeight());
        label.setFont (getComboBoxFont (box));
        label.setJustificationType (juce::Justification::centred);
    }

    void drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool over, bool down) override
    {
        auto r = b.getLocalBounds().toFloat().reduced (0.5f, 1.5f);
        g.setColour (juce::Colours::black.withAlpha (0.6f)); g.fillRoundedRectangle (r.translated (0, 1.5f), 4.0f);
        juce::ColourGradient cap (juce::Colour (down ? 0xff1a1a1f : 0xff303037), 0, r.getY(), juce::Colour (0xff141418), 0, r.getBottom(), false);
        g.setGradientFill (cap); g.fillRoundedRectangle (r, 4.0f);
        g.setColour (juce::Colours::white.withAlpha (down ? 0.04f : 0.11f));
        g.drawLine (r.getX() + 4, r.getY() + 0.8f, r.getRight() - 4, r.getY() + 0.8f, 1.0f);
        g.setColour (over ? col::red.withAlpha (0.6f) : juce::Colours::black);
        g.drawRoundedRectangle (r, 4.0f, 1.0f);
    }

    void drawPopupMenuBackground (juce::Graphics& g, int w, int h) override
    {
        g.fillAll (col::panelHi);
        g.setColour (col::line); g.drawRect (0, 0, w, h);
    }

    // Rotary knob: machined dark body, glowing value arc (bipolar aware).
    void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider& s) override
    {
        const auto accent = s.getProperties().contains ("accent") ? juce::Colour ((juce::uint32) (juce::int64) s.getProperties()["accent"]) : col::red;
        const bool bipolar = s.getProperties()["bipolar"];
        const bool dim = s.getProperties()["dim"];
        auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h);
        const float size = std::min (bounds.getWidth(), bounds.getHeight());
        auto r = bounds.withSizeKeepingCentre (size, size).reduced (3.0f);
        const auto c = r.getCentre();
        const float radius = r.getWidth() * 0.5f;
        const float trackW = std::max (2.0f, radius * 0.11f);
        const float ang = a0 + pos * (a1 - a0);
        const float startAng = bipolar ? (a0 + a1) * 0.5f : a0;

        // track
        juce::Path track; track.addCentredArc (c.x, c.y, radius - trackW, radius - trackW, 0, a0, a1, true);
        g.setColour (col::line); g.strokePath (track, juce::PathStrokeType (trackW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // value arc + glow
        if (std::abs (ang - startAng) > 0.001f)
        {
            juce::Path arc; arc.addCentredArc (c.x, c.y, radius - trackW, radius - trackW, 0, std::min (startAng, ang), std::max (startAng, ang), true);
            const auto ac = dim ? accent.withAlpha (0.35f) : accent;
            g.setColour (ac.withAlpha (0.18f));
            g.strokePath (arc, juce::PathStrokeType (trackW * 3.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            g.setColour (ac);
            g.strokePath (arc, juce::PathStrokeType (trackW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }

        // body: machined metal cap with knurled skirt
        const float br = radius - trackW * 2.6f;
        g.setColour (juce::Colours::black.withAlpha (0.6f));
        g.fillEllipse (c.x - br - 1.0f, c.y - br + 2.0f, br * 2 + 2.0f, br * 2 + 2.0f);
        juce::ColourGradient skirt (juce::Colour (0xff4a4a52), c.x, c.y - br, juce::Colour (0xff0d0d10), c.x, c.y + br, false);
        g.setGradientFill (skirt); g.fillEllipse (c.x - br, c.y - br, br * 2, br * 2);
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        for (int i = 0; i < 36; ++i)
        {
            const float t = (float) i / 36.0f * juce::MathConstants<float>::twoPi;
            g.drawLine (c.x + std::sin (t) * br * 0.80f, c.y - std::cos (t) * br * 0.80f,
                        c.x + std::sin (t) * br * 0.99f, c.y - std::cos (t) * br * 0.99f, 1.0f);
        }
        const float cr = br * 0.74f;
        juce::ColourGradient cap (juce::Colour (0xff6a6a72), c.x - cr * 0.7f, c.y - cr * 0.8f, juce::Colour (0xff17171b), c.x + cr * 0.6f, c.y + cr * 0.9f, false);
        cap.addColour (0.45, juce::Colour (0xff2e2e35));
        g.setGradientFill (cap); g.fillEllipse (c.x - cr, c.y - cr, cr * 2, cr * 2);
        g.setColour (juce::Colours::white.withAlpha (0.035f));
        for (float k = 0.25f; k < 1.0f; k += 0.16f) g.drawEllipse (c.x - cr * k, c.y - cr * k, cr * 2 * k, cr * 2 * k, 0.8f);
        g.setColour (juce::Colours::white.withAlpha (s.isMouseOverOrDragging() ? 0.35f : 0.18f));
        g.drawEllipse (c.x - cr, c.y - cr, cr * 2, cr * 2, 0.8f);
        // pointer
        const float px = c.x + std::sin (ang) * br * 0.95f, py = c.y - std::cos (ang) * br * 0.95f;
        const float qx = c.x + std::sin (ang) * br * 0.35f, qy = c.y - std::cos (ang) * br * 0.35f;
        g.setColour (juce::Colours::black.withAlpha (0.7f));
        g.drawLine (qx, qy + 1.0f, px, py + 1.0f, std::max (2.0f, br * 0.11f));
        g.setColour (dim ? col::textDim : juce::Colour (0xfff2efe8));
        g.drawLine (qx, qy, px, py, std::max (1.6f, br * 0.09f));
    }

    // Horizontal bipolar bar used by the patch-amount sliders.
    void drawLinearSlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float, float,
                           juce::Slider::SliderStyle, juce::Slider& s) override
    {
        auto accent = s.getProperties().contains ("accent") ? juce::Colour ((juce::uint32) (juce::int64) s.getProperties()["accent"]) : col::cyan;
        auto r = juce::Rectangle<float> ((float) x, (float) y + (float) h * 0.5f - 3.0f, (float) w, 6.0f);
        g.setColour (col::bg); g.fillRoundedRectangle (r, 3.0f);
        g.setColour (col::line); g.drawRoundedRectangle (r, 3.0f, 1.0f);
        const float mid = r.getCentreX();
        const float px = juce::jlimit (r.getX(), r.getRight(), pos);
        auto fill = juce::Rectangle<float> (std::min (mid, px), r.getY() + 1, std::abs (px - mid), r.getHeight() - 2);
        g.setColour (accent.withAlpha (0.9f)); g.fillRoundedRectangle (fill, 2.0f);
        g.setColour (col::textFaint); g.fillRect (mid - 0.5f, r.getY() - 2, 1.0f, r.getHeight() + 4);
        g.setColour (juce::Colours::white); g.fillEllipse (px - 3.5f, r.getCentreY() - 3.5f, 7.0f, 7.0f);
    }
};
} // namespace ms::ui
