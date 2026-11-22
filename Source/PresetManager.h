#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "FactoryPresets.h"

namespace ms
{
// Factory presets (compiled in) + user presets (XML files in Documents/Stukje/NOCTURN/Presets).
class PresetManager
{
public:
    explicit PresetManager (juce::AudioProcessorValueTreeState& s);

    struct Entry { juce::String name, category; int factoryIndex = -1; juce::File file; };
    const juce::Array<Entry>& getEntries() const { return entries; }
    void refresh();

    void load (int entryIndex);
    void next()     { if (entries.size() > 0) load ((current + 1) % entries.size()); }
    void previous() { if (entries.size() > 0) load ((current - 1 + entries.size()) % entries.size()); }
    bool saveUser (const juce::String& name);

    int getCurrentIndex() const { return current; }
    juce::String getCurrentName() const { return currentName; }
    void setCurrentName (const juce::String& n) { currentName = n; }
    static juce::File userDirectory();

    std::function<void()> onPresetChanged;

private:
    juce::AudioProcessorValueTreeState& apvts;
    juce::Array<Entry> entries;
    int current = 0;
    juce::String currentName { "Init" };
};
} // namespace ms
