#include "PresetManager.h"

namespace ms
{
PresetManager::PresetManager (juce::AudioProcessorValueTreeState& s) : apvts (s) { refresh(); }

juce::File PresetManager::userDirectory()
{
    return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
               .getChildFile ("Stukje").getChildFile ("NOCTURN").getChildFile ("Presets");
}

void PresetManager::refresh()
{
    entries.clear();
    const auto& fp = getFactoryPresets();
    for (int i = 0; i < (int) fp.size(); ++i)
        entries.add ({ fp[(size_t) i].name, fp[(size_t) i].category, i, {} });

    auto dir = userDirectory();
    if (dir.isDirectory())
    {
        auto files = dir.findChildFiles (juce::File::findFiles, false, "*.nocturn");
        files.sort();
        for (auto& f : files) entries.add ({ f.getFileNameWithoutExtension(), "USER", -1, f });
    }
}

void PresetManager::load (int idx)
{
    if (! juce::isPositiveAndBelow (idx, entries.size())) return;
    const auto& e = entries.getReference (idx);
    if (e.factoryIndex >= 0)
    {
        applyFactoryPreset (apvts, getFactoryPresets()[(size_t) e.factoryIndex]);
    }
    else
    {
        auto xml = juce::XmlDocument::parse (e.file);
        if (xml == nullptr) return;
        auto tree = juce::ValueTree::fromXml (*xml);
        // reset to defaults first so missing params behave
        for (auto* p : apvts.processor.getParameters())
            if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p)) rp->setValueNotifyingHost (rp->getDefaultValue());
        for (int i = 0; i < tree.getNumChildren(); ++i)
        {
            auto c = tree.getChild (i);
            if (auto* rp = apvts.getParameter (c.getProperty ("id").toString()))
                rp->setValueNotifyingHost (rp->convertTo0to1 ((float) c.getProperty ("value")));
        }
    }
    current = idx;
    currentName = e.name;
    if (onPresetChanged) onPresetChanged();
}

bool PresetManager::saveUser (const juce::String& rawName)
{
    const auto name = juce::File::createLegalFileName (rawName.trim());
    if (name.isEmpty()) return false;
    auto dir = userDirectory();
    dir.createDirectory();
    juce::ValueTree tree ("NOCTURN_PRESET");
    tree.setProperty ("version", 1, nullptr);
    for (auto* p : apvts.processor.getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
        {
            juce::ValueTree c ("P");
            c.setProperty ("id", rp->getParameterID(), nullptr);
            c.setProperty ("value", rp->convertFrom0to1 (rp->getValue()), nullptr);
            tree.appendChild (c, nullptr);
        }
    auto file = dir.getChildFile (name + ".nocturn");
    if (auto xml = tree.createXml(); xml && xml->writeTo (file))
    {
        refresh();
        for (int i = 0; i < entries.size(); ++i)
            if (entries[i].file == file) { current = i; break; }
        currentName = name;
        if (onPresetChanged) onPresetChanged();
        return true;
    }
    return false;
}
} // namespace ms
