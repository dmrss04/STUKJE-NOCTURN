#pragma once
#include "PluginProcessor.h"
#include "ui/Theme.h"
#include "ui/Widgets.h"
#include "ui/PatchBay.h"

// Everything is laid out on a fixed 1320 x 900 canvas, then scaled to the window size.
class NocturnContent : public juce::Component, private juce::Timer
{
public:
    explicit NocturnContent (NocturnProcessor&);
    ~NocturnContent() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseMove (const juce::MouseEvent&) override;

    static constexpr int W = 1320, H = 960;

private:
    struct Section { juce::Rectangle<int> r; juce::String idx, title; juce::Colour accent; };
    void timerCallback() override;
    void showPresetMenu();
    void savePreset();
    void updatePresetLabel();
    void showThemeMenu();
    void applyKeyboardColours();
    juce::Rectangle<float> nameplate { 28.0f, 13.0f, 330.0f, 42.0f };

    ms::ui::Knob& knob (const juce::String& pid, const juce::String& label, juce::Colour c = ms::ui::col::red);
    ms::ui::Selector& selector (const juce::String& pid, juce::Colour c = ms::ui::col::red, juce::StringArray labels = {});
    ms::ui::Toggle& toggle (const juce::String& pid, const juce::String& label, juce::Colour c = ms::ui::col::red);
    juce::ComboBox& combo (const juce::String& pid);

    NocturnProcessor& proc;
    juce::Array<Section> sections;
    std::vector<std::unique_ptr<juce::Component>> owned;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAttachments;
    std::map<juce::String, juce::Component*> byId;

    ms::ui::Scope scope;
    ms::ui::FilterDisplay filterDisplay;
    ms::ui::EnvDisplay modEnvDisplay, ampEnvDisplay;
    ms::ui::PatchBay patchBay;
    juce::TextButton prevBtn { "<" }, nextBtn { ">" }, presetBtn, saveBtn { "SAVE" };
    juce::MidiKeyboardComponent keyboard;
    std::unique_ptr<juce::Component> saveOverlay;
    int voices = 0; float level = 0;
};

class NocturnEditor : public juce::AudioProcessorEditor
{
public:
    explicit NocturnEditor (NocturnProcessor&);
    ~NocturnEditor() override;
    void paint (juce::Graphics& g) override { g.fillAll (ms::ui::col::bg); }
    void resized() override;

private:
    ms::ui::NocturnLookAndFeel lnf;
    NocturnContent content;
    juce::TooltipWindow tooltips { this, 600 };
};
