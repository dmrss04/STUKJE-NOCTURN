#pragma once
#include "Widgets.h"
#include "../Params.h"

namespace ms::ui
{
// Virtual patch panel: drag a cable from an output jack (top row) to an input jack (bottom row).
// Each cable is one of 8 modulation slots; its depth is set on the strip underneath.
class PatchBay : public juce::Component, private juce::Timer
{
public:
    explicit PatchBay (APVTS& s);
    ~PatchBay() override;

    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseMove (const juce::MouseEvent&) override;

private:
    void timerCallback() override;
    juce::Point<float> srcJack (int s) const;
    juce::Point<float> dstJack (int d) const;
    int hitSource (juce::Point<float>) const;
    int hitDest (juce::Point<float>) const;
    int hitCable (juce::Point<float>) const;
    juce::Path cablePath (juce::Point<float> a, juce::Point<float> b) const;
    void setSlot (int slot, int src, int dst, float amt);
    void drawJack (juce::Graphics&, juce::Point<float>, bool lit, juce::Colour) const;

    APVTS& apvts;
    struct SlotUI
    {
        juce::Slider amount;
        std::unique_ptr<APVTS::SliderAttachment> attach;
        juce::Rectangle<int> cell;
    };
    std::array<SlotUI, kNumModSlots> slots;
    int src[kNumModSlots] {}, dst[kNumModSlots] {};
    float amt[kNumModSlots] {};

    juce::Rectangle<float> jackArea;
    int dragSource = -1; juce::Point<float> dragPos;
    int hoverCable = -1, hoverDest = -1;
    float phase = 0;
};
} // namespace ms::ui
