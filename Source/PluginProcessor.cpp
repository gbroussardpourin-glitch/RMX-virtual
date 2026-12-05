#include "PluginProcessor.h"
#include "PluginEditor.h"

RMXVirtualAudioProcessor::RMXVirtualAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput ("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

RMXVirtualAudioProcessor::APVTS::ParameterLayout RMXVirtualAudioProcessor::createParameterLayout()
{
    APVTS::ParameterLayout layout;
    auto addFloat = [&layout](const char* id, const char* name, float min, float max, float def, float step = 0.01f)
    {
        layout.add (std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { id, 1 }, name,
            juce::NormalisableRange<float> (min, max, step), def));
    };
    auto addBool = [&layout](const char* id, const char* name, bool def)
    {
        layout.add (std::make_unique<juce::AudioParameterBool>(
            juce::ParameterID { id, 1 }, name, def));
    };

    addFloat ("master", "Master", 0.0f, 1.0f, 0.85f);
    addFloat ("sceneMix", "Scene FX Mix", 0.0f, 1.0f, 0.0f);
    addFloat ("noise", "Noise", 0.0f, 1.0f, 0.0f);
    addFloat ("echo", "Echo", 0.0f, 1.0f, 0.0f);
    addFloat ("spiral", "Spiral", 0.0f, 1.0f, 0.0f);
    addFloat ("reverb", "Reverb", 0.0f, 1.0f, 0.0f);
    addFloat ("low", "Low", 0.0f, 1.0f, 0.5f);
    addFloat ("mid", "Mid", 0.0f, 1.0f, 0.5f);
    addFloat ("high", "High", 0.0f, 1.0f, 0.5f);
    addFloat ("rhythm", "Rhythm FX", 0.0f, 1.0f, 0.0f);
    addFloat ("beatDivision", "Beat Division", 1.0f, 16.0f, 4.0f, 1.0f);
    addFloat ("release", "Release FX", 0.0f, 1.0f, 0.0f);
    addFloat ("drumLevel", "Drum Level", 0.0f, 1.0f, 0.7f);
    addBool ("hold", "Hold", false);
    addBool ("mute", "Mute", false);
    addBool ("overdub", "Overdub", false);
    addBool ("quantize", "Quantize", true);
    return layout;
}

std::atomic<float>* RMXVirtualAudioProcessor::param (const juce::String& id) const
{
    return parameters.getRawParameterValue (id);
}

void RMXVirtualAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    const auto maxDelay = (int) (sampleRate * 3.5);
    delayBuffer.setSize (juce::jmax (2, getTotalNumOutputChannels()), maxDelay);
    delayBuffer.clear();
    delayWritePosition = 0;
    juce::ignoreUnused (samplesPerBlock);
}

void RMXVirtualAudioProcessor::releaseResources()
{
    delayBuffer.setSize (0, 0);
}

void RMXVirtualAudioProcessor::triggerDrum (int noteNumber)
{
    // MIDI note map: C1=36 Kick, D1=38 Snare, Eb1=39 Clap, F#1=42 Closed Hat.
    switch (noteNumber)
    {
        case 36: envelopeKick = 1.0f; phaseKick = 0.0f; break;
        case 38: envelopeSnare = 1.0f; break;
        case 39: envelopeClap = 1.0f; break;
        case 42: envelopeHat = 1.0f; break;
        default: break;
    }
}

void RMXVirtualAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();

    for (const auto metadata : midi)
        if (metadata.getMessage().isNoteOn())
            triggerDrum (metadata.getMessage().getNoteNumber());

    const float master = param ("master")->load();
    const float noiseAmount = param ("noise")->load();
    const float echoAmount = param ("echo")->load();
    const float spiralAmount = param ("spiral")->load();
    const float reverbAmount = param ("reverb")->load();
    const float low = param ("low")->load();
    const float mid = param ("mid")->load();
    const float high = param ("high")->load();
    const float rhythm = param ("rhythm")->load();
    const float release = param ("release")->load();
    const float drumLevel = param ("drumLevel")->load();
    const bool muted = param ("mute")->load() > 0.5f;
    const bool hold = param ("hold")->load() > 0.5f;

    const int delaySize = juce::jmax (1, delayBuffer.getNumSamples());
    const float feedback = juce::jlimit (0.0f, 0.88f, echoAmount * 0.82f);
    const int delaySamples = juce::jlimit (1, delaySize - 1,
        (int) (currentSampleRate * (0.18 + (1.0 - rhythm) * 0.42)));

    for (int i = 0; i < numSamples; ++i)
    {
        float drum = 0.0f;
        const float kickFreq = 48.0f + 105.0f * envelopeKick;
        phaseKick += juce::MathConstants<float>::twoPi * kickFreq / (float) currentSampleRate;
        drum += std::sin (phaseKick) * envelopeKick * envelopeKick * 0.9f;
        envelopeKick *= 0.9992f;
        const float n = (random.nextFloat() * 2.0f - 1.0f);
        drum += n * envelopeSnare * 0.24f;
        envelopeSnare *= 0.994f;
        drum += n * envelopeClap * 0.20f;
        envelopeClap *= 0.988f;
        drum += n * envelopeHat * 0.12f;
        envelopeHat *= 0.965f;

        for (int ch = 0; ch < numChannels; ++ch)
        {
            float x = buffer.getSample (ch, i);
            const int readPosition = (delayWritePosition - delaySamples + delaySize) % delaySize;
            const float delayed = delayBuffer.getSample (juce::jmin (ch, delayBuffer.getNumChannels() - 1), readPosition);
            float wet = x;

            // Simple, stable starter DSP: feedback echo, noise layer, and a rhythmic gate.
            wet += delayed * feedback;
            if (noiseAmount > 0.0001f)
                wet += n * noiseAmount * 0.12f;
            if (rhythm > 0.001f && ! hold)
            {
                const float gate = (std::fmod ((float) i / (float) numSamples, 1.0f) < (1.0f - rhythm * 0.85f)) ? 1.0f : 0.25f;
                wet *= gate;
            }

            // Broad tonal shaping controls; intentionally conservative in this first prototype.
            const float tone = juce::jlimit (0.35f, 1.35f, 0.65f + low * 0.35f + mid * 0.20f + high * 0.15f);
            wet *= tone;
            wet += std::sin (phaseKick * (1.0f + spiralAmount * 5.0f)) * spiralAmount * 0.025f;
            wet += delayed * reverbAmount * 0.18f;
            wet = wet * (1.0f - release * 0.85f) + x * release * 0.15f;
            wet += drum * drumLevel;

            delayBuffer.setSample (juce::jmin (ch, delayBuffer.getNumChannels() - 1), delayWritePosition, x + delayed * feedback);
            buffer.setSample (ch, i, muted ? 0.0f : wet * master);
        }
        delayWritePosition = (delayWritePosition + 1) % delaySize;
    }
}

juce::AudioProcessorEditor* RMXVirtualAudioProcessor::createEditor()
{
    return new RMXVirtualAudioProcessorEditor (*this);
}

void RMXVirtualAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void RMXVirtualAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new RMXVirtualAudioProcessor();
}
