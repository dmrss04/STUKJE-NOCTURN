// Renders the plugin editor offscreen to a PNG (used to review the UI).
#include "PluginProcessor.h"
#include "PluginEditor.h"

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    const juce::File out (argc > 1 ? juce::String (argv[1]) : juce::String ("snapshot.png"));
    const int presetIndex = argc > 2 ? juce::String (argv[2]).getIntValue() : 1;
    auto proc = std::make_unique<NocturnProcessor>();
    proc->presets.load (presetIndex);
    {
        std::unique_ptr<juce::AudioProcessorEditor> ed (proc->createEditor());
        ed->setSize (NocturnContent::W, NocturnContent::H);
        if (argc > 3)
        {
            const juce::String t (argv[3]);   // e.g. "light", "red", "light-red"
            ms::ui::applyTheme (t.contains ("light"), t.contains ("red") ? 1 : 0);
            ed->resized(); ed->repaint();
        }
        auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 1.5f);
        out.deleteFile();
        juce::FileOutputStream os (out);
        juce::PNGImageFormat().writeImageToStream (img, os);
    }
    return 0;
}
