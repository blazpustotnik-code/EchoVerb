#include "PluginEditor.h"

namespace {
const juce::Colour bg       { 0xff10131c };
const juce::Colour panel    { 0xff1a2130 };
const juce::Colour teal     { 0xff54d6c5 };
const juce::Colour violet   { 0xffb58aff };
const juce::Colour muted    { 0xff8c9aaf };
}

void EchoVerbLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h,
    float pos, float start, float end, juce::Slider& slider)
{
    const float diameter = juce::jmin((float)w, (float)h) - 16.0f;
    const float cx = x + w * 0.5f;
    const float cy = y + h * 0.5f;
    const float radius = diameter * 0.5f;
    const float angle = start + pos * (end - start);
    const auto accent = slider.getName().startsWith("delay") || slider.getName() == "time"
        || slider.getName() == "feedback" || slider.getName() == "pingpong" ? violet : teal;
    g.setColour(juce::Colour(0xff30394a));
    g.drawEllipse(cx - radius, cy - radius, diameter, diameter, 7.0f);
    juce::Path arc;
    arc.addCentredArc(cx, cy, radius, radius, 0.0f, start, angle, true);
    g.setColour(accent);
    g.strokePath(arc, juce::PathStrokeType(7.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour(juce::Colour(0xff273143));
    g.fillEllipse(cx - radius + 9, cy - radius + 9, diameter - 18, diameter - 18);
    juce::Path pointer;
    pointer.addRoundedRectangle(-2.2f, -radius + 14.0f, 4.4f, radius * 0.42f, 2.0f);
    g.setColour(juce::Colours::white);
    g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(cx, cy));
}

EchoVerbAudioProcessorEditor::EchoVerbAudioProcessorEditor(EchoVerbAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setLookAndFeel(&lookAndFeel);
    setSize(900, 520);
    for (size_t i = 0; i < knobs.size(); ++i)
    {
        auto& s = knobs[i];
        s.setName(ids[i]);
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 84, 22);
        s.setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xffe8edf5));
        s.setColour(juce::Slider::textBoxBackgroundColourId, panel);
        s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        addAndMakeVisible(s);
        labels[i].setText(names[i], juce::dontSendNotification);
        labels[i].setJustificationType(juce::Justification::centred);
        labels[i].setColour(juce::Label::textColourId, muted);
        labels[i].setFont(juce::Font(11.0f, juce::Font::bold));
        addAndMakeVisible(labels[i]);
        attachments[i] = std::make_unique<Attachment>(processor.parameters, ids[i], s);
    }
}

EchoVerbAudioProcessorEditor::~EchoVerbAudioProcessorEditor() { setLookAndFeel(nullptr); }

void EchoVerbAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(bg);
    g.setColour(juce::Colour(0xff222b3b));
    g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(12.0f), 18.0f);
    g.setColour(juce::Colour(0xff151b27));
    g.fillRoundedRectangle(juce::Rectangle<float>(24, 92, 414, 330), 14.0f);
    g.fillRoundedRectangle(juce::Rectangle<float>(462, 92, 414, 330), 14.0f);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(26.0f, juce::Font::bold));
    g.drawText("ECHO", 34, 24, 104, 34, juce::Justification::centredLeft);
    g.setColour(teal);
    g.drawText("VERB", 137, 24, 100, 34, juce::Justification::centredLeft);
    g.setColour(muted);
    g.setFont(juce::Font(10.5f, juce::Font::bold));
    g.drawText("STEREO EFFECT  /  REVERB + DELAY", 36, 59, 300, 18, juce::Justification::centredLeft);
    g.setColour(teal);
    g.drawText("REVERB ENGINE", 44, 108, 180, 22, juce::Justification::centredLeft);
    g.setColour(violet);
    g.drawText("DELAY ENGINE", 482, 108, 180, 22, juce::Justification::centredLeft);
    g.setColour(muted);
    g.drawText("MASTER", 42, 442, 120, 18, juce::Justification::centredLeft);
    g.drawText("ECHOVERB  •  OPEN AUDIO TOOLS", 600, 476, 260, 16, juce::Justification::centredRight);
}

void EchoVerbAudioProcessorEditor::resized()
{
    const int knobW = 92, knobH = 112;
    const int startY = 166;
    const int leftXs[] = { 48, 145, 242, 339 };
    const int rightXs[] = { 486, 583, 680, 777 };
    for (int i = 0; i < 4; ++i)
    {
        labels[(size_t)i].setBounds(leftXs[i], 137, knobW, 20);
        knobs[(size_t)i].setBounds(leftXs[i], startY, knobW, knobH);
        labels[(size_t)i + 4].setBounds(rightXs[i], 137, knobW, 20);
        knobs[(size_t)i + 4].setBounds(rightXs[i], startY, knobW, knobH);
    }
    labels[8].setBounds(48, 442, knobW, 18);
    knobs[8].setBounds(140, 426, 90, 82);
    labels[9].setBounds(260, 442, knobW, 18);
    knobs[9].setBounds(350, 426, 90, 82);
}
