#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"

// Procedural brushed / worn metal used for the hardware look.
namespace ms::ui::metal
{
inline juce::Image makeBrushed (int w, int h, juce::uint32 seed, float base, float streak, float grain)
{
    juce::Image img (juce::Image::RGB, w, h, false);
    juce::Random rnd ((juce::int64) seed);
    juce::Image::BitmapData bd (img, juce::Image::BitmapData::writeOnly);
    for (int y = 0; y < h; ++y)
    {
        const float rowTone = (rnd.nextFloat() - 0.5f) * streak;
        float run = 0.0f;
        for (int x = 0; x < w; ++x)
        {
            run = run * 0.985f + (rnd.nextFloat() - 0.5f) * 0.55f;      // long horizontal brush strokes
            const float v = base + rowTone + run * streak * 0.6f + (rnd.nextFloat() - 0.5f) * grain;
            const auto c = (juce::uint8) juce::jlimit (0.0f, 255.0f, v);
            bd.setPixelColour (x, y, juce::Colour (c, c, (juce::uint8) juce::jlimit (0, 255, (int) c + 3)));
        }
    }
    // wear: fine scratches and a few dull spots
    juce::Graphics g (img);
    for (int i = 0; i < (w * h) / 9000; ++i)
    {
        const float x = rnd.nextFloat() * (float) w, y = rnd.nextFloat() * (float) h;
        const float len = 8.0f + rnd.nextFloat() * rnd.nextFloat() * 160.0f;
        const float a = (rnd.nextFloat() - 0.5f) * 1.2f + (rnd.nextBool() ? 0.0f : juce::MathConstants<float>::pi * 0.5f);
        g.setColour (juce::Colours::white.withAlpha (0.025f + rnd.nextFloat() * 0.06f));
        g.drawLine (x, y, x + std::cos (a) * len, y + std::sin (a) * len, 0.6f + rnd.nextFloat() * 0.6f);
    }
    for (int i = 0; i < (w * h) / 60000; ++i)
    {
        const float x = rnd.nextFloat() * (float) w, y = rnd.nextFloat() * (float) h, r = 6.0f + rnd.nextFloat() * 40.0f;
        g.setGradientFill (juce::ColourGradient (juce::Colours::black.withAlpha (0.10f), x, y, juce::Colours::transparentBlack, x + r, y, true));
        g.fillEllipse (x - r, y - r, r * 2, r * 2);
    }
    return img;
}

inline const juce::Image& backplate()
{
    static juce::Image img = makeBrushed (1320, 960, 0xB1ACC0, 30.0f, 7.0f, 9.0f);
    return img;
}

inline const juce::Image& plate()
{
    static juce::Image img = makeBrushed (1320, 960, 0x5EE1, 44.0f, 9.0f, 10.0f);
    return img;
}

inline void drawScrew (juce::Graphics& g, juce::Point<float> c, float r, float angle)
{
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillEllipse (c.x - r - 1.0f, c.y - r + 0.5f, (r + 1.0f) * 2.0f, (r + 1.0f) * 2.0f);
    juce::ColourGradient body (juce::Colour (0xff9a9aa2), c.x - r * 0.6f, c.y - r * 0.7f, juce::Colour (0xff2a2a30), c.x + r * 0.7f, c.y + r * 0.8f, false);
    g.setGradientFill (body); g.fillEllipse (c.x - r, c.y - r, r * 2, r * 2);
    g.setColour (juce::Colour (0xff141417));
    const float dx = std::cos (angle) * r * 0.75f, dy = std::sin (angle) * r * 0.75f;
    g.drawLine (c.x - dx, c.y - dy, c.x + dx, c.y + dy, std::max (1.0f, r * 0.32f));
    g.setColour (juce::Colours::white.withAlpha (0.18f));
    g.drawLine (c.x - dx, c.y - dy + 0.8f, c.x + dx, c.y + dy + 0.8f, 0.6f);
}

// A raised, bevelled metal plate with worn edges and corner screws.
inline void drawPlate (juce::Graphics& g, juce::Rectangle<float> r, int seed, bool screws = true)
{
    juce::Random rnd (seed);
    // drop shadow
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillRoundedRectangle (r.translated (0, 3).expanded (1), 7.0f);
    {
        juce::Graphics::ScopedSaveState s (g);
        juce::Path clip; clip.addRoundedRectangle (r, 7.0f);
        g.reduceClipRegion (clip);
        g.drawImage (plate(), r, juce::RectanglePlacement::fillDestination);
        // light falloff from the top
        g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.06f), 0, r.getY(), juce::Colours::black.withAlpha (0.28f), 0, r.getBottom(), false));
        g.fillRect (r);
        if (theme().light) { g.setColour (juce::Colour (0xffd2d2d6).withAlpha (0.70f)); g.fillRect (r); }
        else { g.setColour (juce::Colours::black.withAlpha (0.30f)); g.fillRect (r); }
        // diagonal sheen like light catching brushed aluminium
        g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.07f), r.getX(), r.getY(),
                                                 juce::Colours::transparentWhite, r.getX() + r.getWidth() * 0.45f, r.getY() + r.getHeight() * 0.9f, false));
        g.fillRect (r);
        // worn edges: brighter, uneven rub marks along the border
        for (int i = 0; i < 26; ++i)
        {
            const float t = rnd.nextFloat();
            const int side = rnd.nextInt (4);
            const float len = 10.0f + rnd.nextFloat() * 50.0f;
            g.setColour ((theme().light ? juce::Colours::black : juce::Colours::white).withAlpha (0.03f + rnd.nextFloat() * 0.05f));
            if (side == 0)      g.fillRect (r.getX() + t * r.getWidth(), r.getY(), len, 2.0f + rnd.nextFloat() * 2.0f);
            else if (side == 1) g.fillRect (r.getX() + t * r.getWidth(), r.getBottom() - 3.0f, len, 2.0f + rnd.nextFloat() * 2.0f);
            else if (side == 2) g.fillRect (r.getX(), r.getY() + t * r.getHeight(), 2.5f, len);
            else                g.fillRect (r.getRight() - 2.5f, r.getY() + t * r.getHeight(), 2.5f, len);
        }
    }
    // bevel
    g.setColour (juce::Colours::white.withAlpha (0.13f));
    g.drawLine (r.getX() + 7, r.getY() + 0.8f, r.getRight() - 7, r.getY() + 0.8f, 1.0f);
    g.setColour (juce::Colours::black.withAlpha (0.8f));
    g.drawRoundedRectangle (r.reduced (0.5f), 7.0f, 1.0f);
    if (! screws) return;
    const float s = 4.2f, in = 8.0f;
    for (auto p : { juce::Point<float> (r.getX() + in, r.getY() + in), juce::Point<float> (r.getRight() - in, r.getY() + in),
                    juce::Point<float> (r.getX() + in, r.getBottom() - in), juce::Point<float> (r.getRight() - in, r.getBottom() - in) })
        drawScrew (g, p, s, rnd.nextFloat() * juce::MathConstants<float>::pi);
}

// Recessed screen / window (displays, rails).
inline void drawRecess (juce::Graphics& g, juce::Rectangle<float> r, float radius)
{
    g.setColour (juce::Colour (0xff030304)); g.fillRoundedRectangle (r, radius);
    g.setGradientFill (juce::ColourGradient (juce::Colours::black.withAlpha (0.8f), 0, r.getY(), juce::Colours::transparentBlack, 0, r.getY() + 8, false));
    g.fillRoundedRectangle (r, radius);
    g.setColour (juce::Colours::white.withAlpha (0.10f));
    g.drawLine (r.getX() + radius, r.getBottom() + 0.5f, r.getRight() - radius, r.getBottom() + 0.5f, 1.0f);
    g.setColour (juce::Colours::black); g.drawRoundedRectangle (r, radius, 1.2f);
}
} // namespace ms::ui::metal
