#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <array>

class EchoVerbLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider&) override;
};

class EchoVerbAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit EchoVerbAudioProcessorEditor(EchoVerbAudioProcessor&);
    ~EchoVerbAudioProcessorEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    EchoVerbAudioProcessor& processor;
    EchoVerbLookAndFeel lookAndFeel;
    std::array<juce::Slider, 10> knobs;
    std::array<juce::Label, 10> labels;
    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::array<std::unique_ptr<Attachment>, 10> attachments;
    const std::array<const char*, 10> ids { "reverbMix", "room", "decay", "damping",
        "delayMix", "time", "feedback", "pingpong", "stereo", "output" };
    const std::array<const char*, 10> names { "MIX", "ROOM", "DECAY", "DAMPING",
        "MIX", "TIME", "FEEDBACK", "PING PONG", "WIDTH", "OUTPUT" };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EchoVerbAudioProcessorEditor)
};
