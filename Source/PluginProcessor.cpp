#include "PluginProcessor.h"
#include "PluginEditor.h"

NocturnProcessor::NocturnProcessor()
    : AudioProcessor (BusesProperties()
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                          .withInput ("ESG In", juce::AudioChannelSet::stereo(), false)),
      apvts (*this, nullptr, "NOCTURN", ms::createLayout()),
      presets (apvts),
      reader (apvts)
{
    presets.load (1); // start on a real sound instead of Init
}

bool NocturnProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo()) return false;
    const auto in = layouts.getMainInputChannelSet();
    return in.isDisabled() || in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo();
}

void NocturnProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    engine.prepare (sampleRate, samplesPerBlock);
    sidechainCopy.setSize (2, std::max (samplesPerBlock, 32) * 2);
    setLatencySamples (engine.getLatencySamples());
}

void NocturnProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();

    keyboardState.processNextMidiBuffer (midi, 0, n, true);
    reader.read (params);

    // Copy the ESG input before the engine overwrites the shared buffer.
    const juce::AudioBuffer<float>* sc = nullptr;
    if (getBusCount (true) > 0 && getBus (true, 0)->isEnabled())
    {
        auto in = getBusBuffer (buffer, true, 0);
        if (in.getNumChannels() > 0)
        {
            if (sidechainCopy.getNumSamples() < n) sidechainCopy.setSize (2, n, false, false, true);
            for (int c = 0; c < 2; ++c)
                sidechainCopy.copyFrom (c, 0, in, std::min (c, in.getNumChannels() - 1), 0, n);
            sc = &sidechainCopy;
        }
    }

    double bpm = 120.0, ppq = 0.0; bool playing = false;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            if (auto b = pos->getBpm()) bpm = *b;
            if (auto q = pos->getPpqPosition()) ppq = *q;
            playing = pos->getIsPlaying();
        }

    juce::AudioBuffer<float> out (buffer.getArrayOfWritePointers(), std::min (2, buffer.getNumChannels()), n);
    if (sc != nullptr)
    {
        juce::AudioBuffer<float> scView (sidechainCopy.getArrayOfWritePointers(), 2, n);
        engine.process (out, midi, &scView, params, bpm, ppq, playing);
    }
    else
        engine.process (out, midi, nullptr, params, bpm, ppq, playing);

    for (int c = 2; c < buffer.getNumChannels(); ++c) buffer.clear (c, 0, n);
}

int NocturnProcessor::getNumPrograms() { return std::max (1, (int) ms::getFactoryPresets().size()); }
int NocturnProcessor::getCurrentProgram() { return std::max (0, presets.getCurrentIndex()); }
void NocturnProcessor::setCurrentProgram (int index)
{
    if (juce::isPositiveAndBelow (index, (int) ms::getFactoryPresets().size())) presets.load (index);
}
const juce::String NocturnProcessor::getProgramName (int index)
{
    const auto& fp = ms::getFactoryPresets();
    return juce::isPositiveAndBelow (index, (int) fp.size()) ? juce::String (fp[(size_t) index].name) : juce::String();
}

void NocturnProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("presetName", presets.getCurrentName(), nullptr);
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, destData);
}

void NocturnProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml (*xml);
            presets.setCurrentName (tree.getProperty ("presetName", "Init").toString());
            apvts.replaceState (tree);
        }
}

juce::AudioProcessorEditor* NocturnProcessor::createEditor() { return new NocturnEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new NocturnProcessor(); }
