// SaturationEngine.h
#pragma once

#include <JuceHeader.h>

class SaturationEngine
{
public:
    SaturationEngine() = default;

    void prepare(double sampleRate)
    {
        juce::ignoreUnused(sampleRate);
        reset();
    }

    void reset()
    {
        // Reset internal state if any
    }

    void setSaturation(float newSaturation)
    {
        saturation = juce::jlimit(0.0f, 1.0f, newSaturation);

        // Map 0-1 to a more useful drive range
        const float drive = 1.0f + saturation * 4.0f; // 1x to 5x gain
        driveGain = drive;

        // Calculate makeup gain to prevent volume increase at higher saturation
        makeupGain = 1.0f / std::tanh(driveGain);
    }

    inline float processSample(float inputSample) noexcept
    {
        // Apply drive gain
        const float driven = inputSample * driveGain;

        // Apply tanh saturation
        const float saturated = std::tanh(driven) * makeupGain;

        // Mix dry/wet - full wet for simple one-knob control
        return saturated;
    }

private:
    float saturation{ 0.5f };
    float driveGain{ 1.0f };
    float makeupGain{ 1.0f };
};