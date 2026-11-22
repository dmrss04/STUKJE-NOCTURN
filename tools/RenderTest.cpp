// Offline render of every factory preset: reports peak / RMS / NaN and writes WAVs for listening.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include "SynthEngine.h"
#include "FactoryPresets.h"

namespace
{
struct DummyProcessor : juce::AudioProcessor
{
    DummyProcessor() : AudioProcessor (BusesProperties().withOutput ("Out", juce::AudioChannelSet::stereo())),
                       apvts (*this, nullptr, "STATE", ms::createLayout()) {}
    const juce::String getName() const override { return "dummy"; }
    void prepareToPlay (double, int) override {}
    void releaseResources() override {}
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}
    double getTailLengthSeconds() const override { return 0; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    juce::AudioProcessorEditor* createEditor() override { return nullptr; }
    bool hasEditor() const override { return false; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override {}
    void setStateInformation (const void*, int) override {}
    juce::AudioProcessorValueTreeState apvts;
};
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    const juce::File outDir = argc > 1 ? juce::File (juce::String (argv[1])) : juce::File();
    if (outDir != juce::File()) outDir.createDirectory();

    DummyProcessor proc;
    ms::ParamReader reader (proc.apvts);
    const double sr = 48000.0; const int block = 256;
    int failures = 0;

    std::printf ("%-20s %-6s %8s %8s %s\n", "preset", "cat", "peakdB", "rmsdB", "status");
    for (const auto& preset : ms::getFactoryPresets())
    {
        ms::applyFactoryPreset (proc.apvts, preset);
        ms::SynthParams p; reader.read (p);
        ms::SynthEngine engine; engine.prepare (sr, block);

        const juce::String cat (preset.category);
        const bool chord = p.voiceMode == 2;
        const int root = (cat == "BASS" || cat == "ACID") ? 36 : ((cat == "PAD" || cat == "ARP") ? 48 : 60);
        const int totalBlocks = (int) (sr * 5.0 / block);
        juce::AudioBuffer<float> out (2, totalBlocks * block);
        double peak = 0, sumSq = 0; bool bad = false;

        for (int b = 0; b < totalBlocks; ++b)
        {
            juce::MidiBuffer midi;
            const double t = (double) b * block / sr;
            // 8th-note pattern for the first 2.5 s, then release
            const int step = (int) (t / 0.25), prevStep = (int) (((double) (b - 1) * block / sr) / 0.25);
            if (p.arpOn)
            {
                if (b == 0)
                    for (int k : { 0, 3, 7 }) midi.addEvent (juce::MidiMessage::noteOn (1, root + k, (juce::uint8) 110), 1);
            }
            else if (t < 2.5 && (b == 0 || step != prevStep))
            {
                static const int seq[] { 0, 0, 12, 0, 3, 0, 7, 10, 0, 12 };
                const int note = root + seq[step % 10];
                if (b > 0) midi.addEvent (juce::MidiMessage::allNotesOff (1), 0);
                midi.addEvent (juce::MidiMessage::noteOn (1, note, (juce::uint8) (step % 2 ? 90 : 120)), 1);
                if (chord) { midi.addEvent (juce::MidiMessage::noteOn (1, note + 3, (juce::uint8) 100), 1);
                             midi.addEvent (juce::MidiMessage::noteOn (1, note + 7, (juce::uint8) 100), 1); }
            }
            if (t >= 2.5 && t - (double) block / sr < 2.5) midi.addEvent (juce::MidiMessage::allNotesOff (1), 0);

            juce::AudioBuffer<float> buf (out.getArrayOfWritePointers(), 2, b * block, block);
            engine.process (buf, midi, nullptr, p, 124.0, t * 124.0 / 60.0, true);
            for (int c = 0; c < 2; ++c)
                for (int i = 0; i < block; ++i)
                {
                    const float v = buf.getSample (c, i);
                    if (! std::isfinite (v)) bad = true;
                    peak = std::max (peak, (double) std::abs (v));
                    sumSq += (double) v * v;
                }
        }
        const double rms = std::sqrt (sumSq / (2.0 * totalBlocks * block));
        const double peakDb = juce::Decibels::gainToDecibels (peak, -120.0), rmsDb = juce::Decibels::gainToDecibels (rms, -120.0);
        juce::String status = "ok";
        if (bad) status = "NAN";
        else if (peakDb < -30.0) status = "TOO QUIET";
        else if (rmsDb > -6.0) status = "TOO LOUD";
        if (status != "ok") ++failures;
        std::printf ("%-20s %-6s %8.1f %8.1f %s\n", preset.name, preset.category, peakDb, rmsDb, status.toRawUTF8());

        if (outDir != juce::File())
        {
            juce::WavAudioFormat wav;
            auto f = outDir.getChildFile (juce::String (preset.name).replaceCharacters (" &", "__") + ".wav");
            f.deleteFile();
            if (auto os = std::unique_ptr<juce::OutputStream> (f.createOutputStream().release()))
                if (auto* w = wav.createWriterFor (os.get(), sr, 2, 24, {}, 0))
                {
                    os.release();
                    std::unique_ptr<juce::AudioFormatWriter> writer (w);
                    writer->writeFromAudioSampleBuffer (out, 0, out.getNumSamples());
                }
        }
    }
    std::printf ("\n%d preset(s) flagged\n", failures);
    return failures == 0 ? 0 : 1;
}
