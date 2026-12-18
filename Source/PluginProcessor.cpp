#include "PluginProcessor.h"
#include "PluginEditor.h"

EchoVerbAudioProcessor::EchoVerbAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout()) {}

juce::AudioProcessorValueTreeState::ParameterLayout EchoVerbAudioProcessor::createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    auto add = [&p](const String& id, const String& name, float lo, float hi, float def,
                    const String& unit = String(), bool skew = false)
    {
        NormalisableRange<float> range(lo, hi);
        if (skew) range.setSkewForCentre((lo + hi) * 0.25f + hi * 0.25f);
        p.push_back(std::make_unique<AudioParameterFloat>(ParameterID{id, 1}, name, range, def, unit));
    };
    add("reverbMix", "Reverb Mix", 0.0f, 1.0f, 0.28f);
    add("room", "Room Size", 0.0f, 1.0f, 0.65f);
    add("decay", "Decay", 0.1f, 10.0f, 3.2f, " s", true);
    add("damping", "Damping", 0.0f, 1.0f, 0.45f);
    add("delayMix", "Delay Mix", 0.0f, 1.0f, 0.22f);
    add("time", "Delay Time", 1.0f, 1500.0f, 380.0f, " ms", true);
    add("feedback", "Feedback", 0.0f, 0.92f, 0.35f);
    add("pingpong", "Ping Pong", 0.0f, 1.0f, 1.0f);
    add("stereo", "Stereo Width", 0.0f, 1.0f, 0.8f);
    add("output", "Output", -18.0f, 6.0f, 0.0f, " dB");
    return { p.begin(), p.end() };
}

void EchoVerbAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    reverb.reset();
    reverb.setSampleRate(sampleRate);
    delayBuffer.setSize(2, (int)(sampleRate * 2.0) + samplesPerBlock + 1);
    delayBuffer.clear();
    writePosition = 0;
}

void EchoVerbAudioProcessor::releaseResources()
{
    reverb.reset();
    delayBuffer.clear();
}

void EchoVerbAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int inputChannels = getTotalNumInputChannels();
    const int outputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();
    for (int ch = inputChannels; ch < outputChannels; ++ch) buffer.clear(ch, 0, numSamples);
    if (delayBuffer.getNumSamples() == 0) return;

    const float revMix = parameters.getRawParameterValue("reverbMix")->load();
    const float room = parameters.getRawParameterValue("room")->load();
    const float decay = parameters.getRawParameterValue("decay")->load();
    const float damping = parameters.getRawParameterValue("damping")->load();
    const float delMix = parameters.getRawParameterValue("delayMix")->load();
    const float delayMs = parameters.getRawParameterValue("time")->load();
    const float feedback = parameters.getRawParameterValue("feedback")->load();
    const float pingPong = parameters.getRawParameterValue("pingpong")->load();
    const float width = parameters.getRawParameterValue("stereo")->load();
    const float gain = juce::Decibels::decibelsToGain(parameters.getRawParameterValue("output")->load());

    reverbParams.roomSize = juce::jlimit(0.0f, 1.0f, room * (0.25f + 0.75f * (decay / 10.0f)));
    reverbParams.damping = damping;
    reverbParams.wetLevel = revMix;
    reverbParams.dryLevel = 1.0f - revMix * 0.5f;
    reverbParams.width = width;
    reverbParams.freezeMode = 0.0f;
    reverb.setParameters(reverbParams);

    const int delaySamples = juce::jlimit(1, delayBuffer.getNumSamples() - 1,
        (int)(currentSampleRate * delayMs / 1000.0));
    const int ringSize = delayBuffer.getNumSamples();

    for (int n = 0; n < numSamples; ++n)
    {
        const float inL = inputChannels > 0 ? buffer.getSample(0, n) : 0.0f;
        const float inR = inputChannels > 1 ? buffer.getSample(1, n) : inL;
        const int readPos = (writePosition - delaySamples + ringSize) % ringSize;
        const float delayedL = delayBuffer.getSample(0, readPos);
        const float delayedR = delayBuffer.getSample(1, readPos);
        const float fbL = juce::jmap(pingPong, delayedL, delayedR);
        const float fbR = juce::jmap(pingPong, delayedR, delayedL);
        delayBuffer.setSample(0, writePosition, inL + fbL * feedback);
        delayBuffer.setSample(1, writePosition, inR + fbR * feedback);

        float outL = inL + delayedL * delMix;
        float outR = inR + delayedR * delMix;
        if (outputChannels >= 2)
        {
            reverb.processStereo(&outL, &outR, 1);
            buffer.setSample(0, n, outL * gain);
            buffer.setSample(1, n, outR * gain);
        }
        else if (outputChannels == 1)
        {
            reverb.processMono(&outL, 1);
            buffer.setSample(0, n, outL * gain);
        }
        writePosition = (writePosition + 1) % ringSize;
    }
}

juce::AudioProcessorEditor* EchoVerbAudioProcessor::createEditor() { return new EchoVerbAudioProcessorEditor(*this); }

void EchoVerbAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void EchoVerbAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new EchoVerbAudioProcessor(); }
