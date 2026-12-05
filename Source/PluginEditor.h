#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class RMXVirtualAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit RMXVirtualAudioProcessorEditor (RMXVirtualAudioProcessor&);
    ~RMXVirtualAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    RMXVirtualAudioProcessor& audioProcessor;
    juce::Slider master, noise, echo, spiral, reverb, low, mid, high, rhythm, release, drumLevel;
    juce::Slider beatDivision;
    juce::ToggleButton hold { "HOLD" }, mute { "MUTE" }, overdub { "OVERDUB" }, quantize { "QUANTIZE" };
    juce::Label title, subtitle;
    std::vector<std::unique_ptr<SliderAttachment>> sliderAttachments;
    std::vector<std::unique_ptr<ButtonAttachment>> buttonAttachments;

    void setupKnob (juce::Slider&, const juce::String&);
    void attach (juce::Slider&, const juce::String&);
    void attach (juce::ToggleButton&, const juce::String&);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RMXVirtualAudioProcessorEditor)
};
