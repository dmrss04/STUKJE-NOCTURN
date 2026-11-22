#include "PatchBay.h"

namespace ms::ui
{
PatchBay::PatchBay (APVTS& s) : apvts (s)
{
    for (int i = 0; i < kNumModSlots; ++i)
    {
        auto& sl = slots[(size_t) i];
        sl.amount.setSliderStyle (juce::Slider::LinearHorizontal);
        sl.amount.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        sl.amount.getProperties().set ("accent", (juce::int64) cableColour (i).getARGB());
        sl.amount.setDoubleClickReturnValue (true, 0.0);
        sl.amount.setTooltip ("Cable depth (double-click to zero)");
        addAndMakeVisible (sl.amount);
        sl.attach = std::make_unique<APVTS::SliderAttachment> (apvts, id::modAmt (i), sl.amount);
    }
    setRepaintsOnMouseActivity (false);
    timerCallback();
    startTimerHz (30);
}

PatchBay::~PatchBay() { stopTimer(); }

void PatchBay::timerCallback()
{
    bool changed = false;
    for (int i = 0; i < kNumModSlots; ++i)
    {
        const int s = (int) std::lround (apvts.getRawParameterValue (id::modSrc (i))->load());
        const int d = (int) std::lround (apvts.getRawParameterValue (id::modDst (i))->load());
        const float a = apvts.getRawParameterValue (id::modAmt (i))->load();
        if (s != src[i] || d != dst[i] || a != amt[i]) { src[i] = s; dst[i] = d; amt[i] = a; changed = true; }
        slots[(size_t) i].amount.setEnabled (s > 0 && d > 0);
    }
    phase += 0.012f; if (phase > 1.0f) phase -= 1.0f;
    if (! isShowing()) return;
    if (changed) repaint();
    else repaint (jackArea.toNearestInt().expanded (4));
}

void PatchBay::resized()
{
    auto r = getLocalBounds();
    r.removeFromTop (30);
    auto strip = r.removeFromBottom (56).reduced (12, 4);
    jackArea = r.toFloat().reduced (14, 2);
    const int cw = strip.getWidth() / kNumModSlots;
    for (int i = 0; i < kNumModSlots; ++i)
    {
        auto cell = juce::Rectangle<int> (strip.getX() + i * cw, strip.getY(), cw, strip.getHeight()).reduced (3, 0);
        slots[(size_t) i].cell = cell;
        slots[(size_t) i].amount.setBounds (cell.withTrimmedTop (24).withHeight (20).reduced (4, 0));
    }
}

juce::Point<float> PatchBay::srcJack (int s) const
{
    const int n = kNumSources - 1;
    const float x = jackArea.getX() + jackArea.getWidth() * ((float) (s - 1) + 0.5f) / (float) n;
    return { x, jackArea.getY() + 34.0f };
}

juce::Point<float> PatchBay::dstJack (int d) const
{
    const int n = kNumDests - 1;
    const float x = jackArea.getX() + jackArea.getWidth() * ((float) (d - 1) + 0.5f) / (float) n;
    return { x, jackArea.getBottom() - 30.0f };
}

int PatchBay::hitSource (juce::Point<float> p) const
{
    for (int s = 1; s < kNumSources; ++s) if (p.getDistanceFrom (srcJack (s)) < 13.0f) return s;
    return -1;
}

int PatchBay::hitDest (juce::Point<float> p) const
{
    for (int d = 1; d < kNumDests; ++d) if (p.getDistanceFrom (dstJack (d)) < 14.0f) return d;
    return -1;
}

juce::Path PatchBay::cablePath (juce::Point<float> a, juce::Point<float> b) const
{
    // Hangs between the two rails and always enters the input jack from above.
    juce::Path p;
    const float dy = std::max (20.0f, b.y - a.y);
    const float sag = 10.0f + std::abs (b.x - a.x) * 0.12f;
    p.startNewSubPath (a);
    p.cubicTo (a.x + (b.x - a.x) * 0.1f, std::min (a.y + dy * 0.6f + sag, b.y - 6.0f),
               b.x, std::min (b.y - dy * 0.3f + sag * 0.4f, b.y - 10.0f), b.x, b.y);
    return p;
}

int PatchBay::hitCable (juce::Point<float> p) const
{
    for (int i = kNumModSlots - 1; i >= 0; --i)
    {
        if (src[i] <= 0 || dst[i] <= 0) continue;
        auto path = cablePath (srcJack (src[i]), dstJack (dst[i]));
        juce::Point<float> nearest;
        path.getNearestPoint (p, nearest);
        if (nearest.getDistanceFrom (p) < 6.0f) return i;
    }
    return -1;
}

void PatchBay::setSlot (int slot, int s, int d, float a)
{
    auto set = [this] (const juce::String& pid, float v)
    {
        if (auto* p = apvts.getParameter (pid))
        {
            p->beginChangeGesture(); p->setValueNotifyingHost (p->convertTo0to1 (v)); p->endChangeGesture();
        }
    };
    set (id::modSrc (slot), (float) s);
    set (id::modDst (slot), (float) d);
    set (id::modAmt (slot), a);
    timerCallback();
}

void PatchBay::mouseDown (const juce::MouseEvent& e)
{
    const auto p = e.position;
    if (e.mods.isPopupMenu())
    {
        int c = hitCable (p);
        if (c < 0) for (int i = 0; i < kNumModSlots; ++i) if (slots[(size_t) i].cell.contains (e.getPosition())) c = i;
        if (c >= 0) setSlot (c, 0, 0, 0.0f);
        return;
    }
    dragSource = hitSource (p);
    dragPos = p;
}

void PatchBay::mouseDrag (const juce::MouseEvent& e)
{
    if (dragSource < 0) return;
    dragPos = e.position;
    hoverDest = hitDest (dragPos);
    repaint();
}

void PatchBay::mouseUp (const juce::MouseEvent& e)
{
    if (dragSource < 0) return;
    const int d = hitDest (e.position);
    if (d > 0)
    {
        int existing = -1, freeSlot = -1;
        for (int i = 0; i < kNumModSlots; ++i)
        {
            if (src[i] == dragSource && dst[i] == d) existing = i;
            if (freeSlot < 0 && (src[i] == 0 || dst[i] == 0)) freeSlot = i;
        }
        if (existing < 0 && freeSlot >= 0) setSlot (freeSlot, dragSource, d, 0.5f);
    }
    dragSource = -1; hoverDest = -1;
    repaint();
}

void PatchBay::mouseMove (const juce::MouseEvent& e)
{
    const int c = hitCable (e.position);
    const bool overJack = hitSource (e.position) > 0;
    setMouseCursor (overJack ? juce::MouseCursor::DraggingHandCursor : juce::MouseCursor::NormalCursor);
    if (c != hoverCable) { hoverCable = c; repaint(); }
}

void PatchBay::drawJack (juce::Graphics& g, juce::Point<float> c, bool lit, juce::Colour colour) const
{
    if (lit) { g.setColour (colour.withAlpha (0.2f)); g.fillEllipse (c.x - 14, c.y - 14, 28, 28); }
    juce::Path hex; // hex nut
    for (int i = 0; i < 6; ++i)
    {
        const float a = juce::MathConstants<float>::pi / 3.0f * (float) i + 0.26f;
        const juce::Point<float> p (c.x + std::cos (a) * 10.5f, c.y + std::sin (a) * 10.5f);
        if (i == 0) hex.startNewSubPath (p); else hex.lineTo (p);
    }
    hex.closeSubPath();
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff8c8c94), c.x - 6, c.y - 8, juce::Colour (0xff26262c), c.x + 6, c.y + 9, false));
    g.fillPath (hex);
    g.setColour (lit ? colour : juce::Colours::black.withAlpha (0.8f)); g.strokePath (hex, juce::PathStrokeType (1.0f));
    g.setColour (juce::Colour (0xff1b1b20)); g.fillEllipse (c.x - 6.5f, c.y - 6.5f, 13, 13);
    g.setColour (juce::Colours::black); g.fillEllipse (c.x - 4.0f, c.y - 4.0f, 8, 8);
}

void PatchBay::paint (juce::Graphics& g)
{
    const auto& sn = sourceNames();
    static const juce::StringArray dn { "", "PITCH", "PITCH 1", "PITCH 2", "PW", "LEVEL 1", "LEVEL 2", "NOISE",
                                         "HP CUT", "HP PEAK", "LP CUT", "LP PEAK", "DRIVE", "AMP", "PAN" };
    const auto& dnFull = destNames();

    // header hint
    g.setColour (col::textFaint); g.setFont (fRegular (10.0f));
    g.drawText ("drag OUT -> IN  |  right-click a cable to unplug", getLocalBounds().removeFromTop (30).reduced (14, 0),
                juce::Justification::centredRight);

    // rails
    auto rail = [&] (float y, const juce::String& t, juce::Colour c)
    {
        metal::drawRecess (g, { jackArea.getX() - 6, y - 15, jackArea.getWidth() + 12, 30 }, 15.0f);
        juce::ignoreUnused (t, c);
    };
    rail (srcJack (1).y, "OUT", col::cyan);
    rail (dstJack (1).y, "IN", col::red);

    g.setFont (fMedium (9.5f, 0.1f));
    for (int s = 1; s < kNumSources; ++s)
    {
        bool used = false; for (int i = 0; i < kNumModSlots; ++i) used |= (src[i] == s && dst[i] > 0);
        auto c = srcJack (s);
        g.setColour (used ? col::cyan : col::textDim);
        g.drawText (sn[s], juce::Rectangle<float> (c.x - 30, c.y - 34, 60, 14), juce::Justification::centred);
        drawJack (g, c, used || dragSource == s, col::cyan);
    }
    for (int d = 1; d < kNumDests; ++d)
    {
        bool used = false; for (int i = 0; i < kNumModSlots; ++i) used |= (dst[i] == d && src[i] > 0);
        auto c = dstJack (d);
        g.setColour (used || hoverDest == d ? col::red : col::textDim);
        g.drawText (dn[d], juce::Rectangle<float> (c.x - 26, c.y + 15, 52, 13), juce::Justification::centred);
        drawJack (g, c, used || hoverDest == d, col::red);
    }

    // slot strip
    for (int i = 0; i < kNumModSlots; ++i)
    {
        auto cell = slots[(size_t) i].cell.toFloat();
        const bool live = src[i] > 0 && dst[i] > 0;
        metal::drawRecess (g, cell, 4.0f);
        if (live) { g.setColour (cableColour (i).withAlpha (0.08f)); g.fillRoundedRectangle (cell, 4.0f);
                    g.setColour (cableColour (i).withAlpha (0.45f)); g.drawRoundedRectangle (cell.reduced (0.5f), 4.0f, 1.0f); }
        g.setColour (live ? cableColour (i) : col::textFaint);
        g.fillEllipse (cell.getX() + 7, cell.getY() + 9, 6, 6);
        g.setFont (fMedium (9.0f, 0.04f));
        g.setColour (live ? col::text : col::textFaint);
        const juce::String t = live ? sn[src[i]] + " > " + dnFull[dst[i]] : "SLOT " + juce::String (i + 1);
        g.drawFittedText (t, cell.toNearestInt().withTrimmedLeft (16).withHeight (24).reduced (2, 0), juce::Justification::centredLeft, 1, 0.7f);
    }
}

void PatchBay::paintOverChildren (juce::Graphics& g)
{
    auto drawCable = [&] (juce::Point<float> a, juce::Point<float> b, juce::Colour c, float depth, bool hot)
    {
        auto p = cablePath (a, b);
        juce::Path shadow (p); shadow.applyTransform (juce::AffineTransform::translation (0, 4));
        g.setColour (juce::Colours::black.withAlpha (0.45f)); g.strokePath (shadow, juce::PathStrokeType (5.0f));
        g.setColour (c.withAlpha (hot ? 0.35f : 0.16f)); g.strokePath (p, juce::PathStrokeType (hot ? 9.0f : 7.0f));
        g.setColour (c.darker (0.25f).withAlpha (0.55f + 0.45f * std::min (1.0f, std::abs (depth) * 2.0f)));
        g.strokePath (p, juce::PathStrokeType (3.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour (juce::Colours::white.withAlpha (0.25f)); g.strokePath (p, juce::PathStrokeType (1.0f));
        // signal pulse travelling along the cable
        const float len = p.getLength();
        if (len > 1.0f && std::abs (depth) > 0.001f)
        {
            auto pt = p.getPointAlongPath (len * phase);
            g.setColour (c.brighter (0.6f)); g.fillEllipse (pt.x - 2.5f, pt.y - 2.5f, 5, 5);
        }
        for (auto e : { a, b }) { g.setColour (c); g.fillEllipse (e.x - 5.5f, e.y - 5.5f, 11, 11);
                                  g.setColour (juce::Colours::black.withAlpha (0.5f)); g.fillEllipse (e.x - 2, e.y - 2, 4, 4); }
    };

    for (int i = 0; i < kNumModSlots; ++i)
        if (src[i] > 0 && dst[i] > 0)
            drawCable (srcJack (src[i]), dstJack (dst[i]), cableColour (i), amt[i], i == hoverCable);

    if (dragSource > 0)
    {
        int freeSlot = 0; for (int i = 0; i < kNumModSlots; ++i) if (src[i] == 0 || dst[i] == 0) { freeSlot = i; break; }
        drawCable (srcJack (dragSource), hoverDest > 0 ? dstJack (hoverDest) : dragPos, cableColour (freeSlot), 0.5f, true);
    }
}
} // namespace ms::ui
