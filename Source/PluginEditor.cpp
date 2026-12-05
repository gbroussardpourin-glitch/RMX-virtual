#include "PluginEditor.h"

RMXVirtualAudioProcessorEditor::RMXVirtualAudioProcessorEditor (RMXVirtualAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (900, 590);
    title.setText ("RMX VIRTUAL", juce::dontSendNotification);
    title.setFont (juce::Font (juce::FontOptions (29.0f, juce::Font::bold)));
    title.setColour (juce::Label::textColourId, juce::Colour (0xfff0f0eb));
    addAndMakeVisible (title);

    subtitle.setText ("PERFORMANCE EFFECTS  |  AUDIO + MIDI", juce::dontSendNotification);
    subtitle.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    subtitle.setColour (juce::Label::textColourId, juce::Colour (0xffb7b7ad));
    addAndMakeVisible (subtitle);

    setupKnob (master, "MASTER"); setupKnob (noise, "NOISE"); setupKnob (echo, "ECHO");
    setupKnob (spiral, "SPIRAL"); setupKnob (reverb, "REVERB");
    setupKnob (low, "LOW"); setupKnob (mid, "MID"); setupKnob (high, "HIGH");
    setupKnob (rhythm, "RHYTHM"); setupKnob (release, "RELEASE");
    setupKnob (drumLevel, "DRUM LEVEL"); setupKnob (beatDivision, "BEAT DIV");
    beatDivision.setRange (1.0, 16.0, 1.0);
    beatDivision.setTextValueSuffix (" / 16");

    attach (master, "master"); attach (noise, "noise"); attach (echo, "echo");
    attach (spiral, "spiral"); attach (reverb, "reverb");
    attach (low, "low"); attach (mid, "mid"); attach (high, "high");
    attach (rhythm, "rhythm"); attach (release, "release");
    attach (drumLevel, "drumLevel"); attach (beatDivision, "beatDivision");

    for (auto* b : { &hold, &mute, &overdub, &quantize })
    {
        b->setColour (juce::ToggleButton::textColourId, juce::Colour (0xffeeeeea));
        b->setColour (juce::ToggleButton::tickColourId, juce::Colour (0xffff8a26));
        addAndMakeVisible (*b);
    }
    attach (hold, "hold"); attach (mute, "mute"); attach (overdub, "overdub"); attach (quantize, "quantize");
}

void RMXVirtualAudioProcessorEditor::setupKnob (juce::Slider& s, const juce::String& name)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 62, 18);
    s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffff8a26));
    s.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff4a4b4c));
    s.setColour (juce::Slider::thumbColourId, juce::Colour (0xfff3f1e8));
    s.setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffeeeeea));
    s.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff252729));
    s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    s.setName (name);
    addAndMakeVisible (s);
}

void RMXVirtualAudioProcessorEditor::attach (juce::Slider& s, const juce::String& id)
{
    sliderAttachments.push_back (std::make_unique<SliderAttachment> (audioProcessor.parameters, id, s));
}

void RMXVirtualAudioProcessorEditor::attach (juce::ToggleButton& b, const juce::String& id)
{
    buttonAttachments.push_back (std::make_unique<ButtonAttachment> (audioProcessor.parameters, id, b));
}

void RMXVirtualAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff17191b));
    g.setColour (juce::Colour (0xff242729));
    g.fillRoundedRectangle (12.0f, 12.0f, 876.0f, 566.0f, 12.0f);

    auto panel = [&g](juce::Rectangle<float> r, const juce::String& name, juce::Colour accent)
    {
        g.setColour (juce::Colour (0xff303437));
        g.fillRoundedRectangle (r, 8.0f);
        g.setColour (accent);
        g.fillRect (r.getX() + 8.0f, r.getY() + 8.0f, 4.0f, r.getHeight() - 16.0f);
        g.setColour (juce::Colour (0xfff1f0e9));
        g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
        g.drawText (name, r.toNearestInt().withHeight (25).translated (14, 4), juce::Justification::centredLeft);
    };
    panel ({ 28, 92, 520, 210 }, "SCENE FX", juce::Colour (0xffff8a26));
    panel ({ 560, 92, 310, 210 }, "ISOLATE FX", juce::Colour (0xff45b9d1));
    panel ({ 28, 314, 520, 190 }, "RHYTHM / RELEASE", juce::Colour (0xffa4c65b));
    panel ({ 560, 314, 310, 190 }, "SAMPLER / PERFORMANCE", juce::Colour (0xffd65c5c));
    g.setColour (juce::Colour (0xff666b6e));
    g.drawFittedText ("MIDI NOTES: C1 Kick   D1 Snare   Eb1 Clap   F#1 Closed Hat",
                      40, 525, 820, 22, juce::Justification::centred, 1);
}

void RMXVirtualAudioProcessorEditor::resized()
{
    title.setBounds (30, 20, 350, 42);
    subtitle.setBounds (32, 60, 420, 20);

    auto place = [](juce::Slider& s, int x, int y, int w = 88, int h = 100) { s.setBounds (x, y, w, h); };
    place (noise, 45, 130); place (echo, 145, 130); place (spiral, 245, 130); place (reverb, 345, 130);
    place (master, 445, 130, 85, 100);
    place (low, 585, 145, 82, 105); place (mid, 675, 145, 82, 105); place (high, 765, 145, 82, 105);
    place (rhythm, 50, 350); place (beatDivision, 150, 350); place (release, 250, 350);
    place (drumLevel, 350, 350); 
    hold.setBounds (585, 360, 110, 30); mute.setBounds (710, 360, 110, 30);
    overdub.setBounds (585, 405, 110, 30); quantize.setBounds (710, 405, 110, 30);
}
