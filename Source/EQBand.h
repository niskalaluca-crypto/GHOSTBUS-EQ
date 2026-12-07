#pragma once
#include <JuceHeader.h>

namespace ghostbus {
enum class FilterType { bell, lowShelf, highShelf, lowPass, highPass, notch, bandPass };
struct BandSnapshot { bool enabled = false; float frequency = 1000.0f, gain = 0.0f, q = 0.707f; int type = 0, slope = 0; };

// Coefficient helpers are shared by the audio engine and response graph so the
// plotted transfer function uses the same filter definitions as the DSP.
class EQBand {
public:
    static constexpr int maxSections = 4;
    static juce::dsp::IIR::Coefficients<float>::Ptr coefficients(FilterType, double sampleRate,
        float frequency, float gainDb, float q, int slope, int section = 0);
    static float magnitudeDb(FilterType, double sampleRate, float frequency,
        float centreFrequency, float gainDb, float q, int slope);
    static const char* typeName(int type) noexcept;
};
}
