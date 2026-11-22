#include <juce_audio_processors/juce_audio_processors.h>

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    if (argc < 2) { std::printf ("usage: MsHostTest <path to .vst3>\n"); return 2; }
    juce::AudioPluginFormatManager fm; fm.addFormat (new juce::VST3PluginFormat());
    juce::OwnedArray<juce::PluginDescription> types;
    juce::VST3PluginFormat vst3;
    vst3.findAllTypesForFile (types, juce::String (argv[1]));
    if (types.isEmpty()) { std::printf ("FAIL: no plugin found\n"); return 1; }
    auto& d = *types[0];
    std::printf ("found: %s by %s, instrument=%d, inputs=%d outputs=%d\n", d.name.toRawUTF8(), d.manufacturerName.toRawUTF8(),
                 (int) d.isInstrument, d.numInputChannels, d.numOutputChannels);
    juce::String err;
    auto inst = fm.createPluginInstance (d, 48000.0, 512, err);
    if (! inst) { std::printf ("FAIL: %s\n", err.toRawUTF8()); return 1; }
    std::printf ("params=%d programs=%d latency=%d\n", inst->getParameters().size(), inst->getNumPrograms(), inst->getLatencySamples());
    for (int sr : { 44100, 48000, 96000 })
    {
        inst->prepareToPlay (sr, 512);
        juce::AudioBuffer<float> buf (2, 512); juce::MidiBuffer midi;
        double peak = 0; bool bad = false;
        for (int b = 0; b < 200; ++b)
        {
            midi.clear(); buf.clear();
            if (b % 20 == 0) midi.addEvent (juce::MidiMessage::noteOn (1, 36 + (b / 20) % 12, (juce::uint8) 110), 10);
            if (b % 20 == 15) midi.addEvent (juce::MidiMessage::allNotesOff (1), 0);
            inst->processBlock (buf, midi);
            for (int c = 0; c < 2; ++c) for (int i = 0; i < 512; ++i)
            { const float v = buf.getSample (c, i); if (! std::isfinite (v)) bad = true; peak = std::max (peak, (double) std::abs (v)); }
        }
        inst->releaseResources();
        std::printf ("sr %d: peak %.3f %s\n", sr, peak, bad ? "NAN!" : "ok");
        if (bad || peak < 1.0e-3) return 1;
    }
    juce::MemoryBlock state; inst->getStateInformation (state);
    inst->setCurrentProgram (5);
    inst->setStateInformation (state.getData(), (int) state.getSize());
    std::printf ("state %d bytes round-trip ok, program 5 = %s\n", (int) state.getSize(), inst->getProgramName (5).toRawUTF8());
    if (auto* ed = inst->createEditorIfNeeded()) { std::printf ("editor %dx%d ok\n", ed->getWidth(), ed->getHeight()); delete ed; }
    inst.reset();
    std::printf ("PASS\n");
    return 0;
}
