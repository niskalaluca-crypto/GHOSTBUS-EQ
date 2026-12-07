#include "EQBand.h"
#include <cmath>

namespace ghostbus {
namespace {
float clampedFreq(float f, double sr) { return juce::jlimit(10.0f, (float)(sr * 0.475), f); }
int sectionCount(int slope) { return juce::jlimit(1, 4, slope + 1); }
float butterworthQ(int n, int section) {
    const float angle = juce::MathConstants<float>::pi * (2.0f * section + 1.0f) / (4.0f * n);
    return 0.5f / std::cos(angle);
}
}
const char* EQBand::typeName(int t) noexcept {
    static constexpr const char* names[] = {"Bell", "Low Shelf", "High Shelf", "Low Pass", "High Pass", "Notch", "Band Pass"};
    return names[juce::jlimit(0, 6, t)];
}
juce::dsp::IIR::Coefficients<float>::Ptr EQBand::coefficients(FilterType type, double sr,
        float frequency, float gainDb, float q, int slope, int section) {
    const auto f = clampedFreq(frequency, sr);
    const auto safeQ = juce::jlimit(0.1f, 20.0f, q);
    switch (type) {
        case FilterType::bell: return juce::dsp::IIR::Coefficients<float>::makePeakFilter(sr, f, safeQ, juce::Decibels::decibelsToGain(gainDb));
        case FilterType::lowShelf: return juce::dsp::IIR::Coefficients<float>::makeLowShelf(sr, f, safeQ * (1.0f + 0.35f * slope), juce::Decibels::decibelsToGain(gainDb));
        case FilterType::highShelf: return juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, f, safeQ * (1.0f + 0.35f * slope), juce::Decibels::decibelsToGain(gainDb));
        case FilterType::lowPass: {
            const int n = sectionCount(slope);
            return juce::dsp::IIR::Coefficients<float>::makeLowPass(sr, f, n == 1 ? safeQ : butterworthQ(n, section));
        }
        case FilterType::highPass: {
            const int n = sectionCount(slope);
            return juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, f, n == 1 ? safeQ : butterworthQ(n, section));
        }
        case FilterType::notch: return juce::dsp::IIR::Coefficients<float>::makeNotch(sr, f, safeQ);
        case FilterType::bandPass: return juce::dsp::IIR::Coefficients<float>::makeBandPass(sr, f, safeQ);
    }
    return juce::dsp::IIR::Coefficients<float>::makePeakFilter(sr, f, safeQ, 1.0f);
}
float EQBand::magnitudeDb(FilterType type, double sr, float frequency, float centre, float gain, float q, int slope) {
    if (sr <= 0.0 || frequency <= 0.0f) return 0.0f;
    const auto c = coefficients(type, sr, centre, gain, q, slope);
    const float w = 2.0f * juce::MathConstants<float>::pi * frequency / (float)sr;
    const auto z1 = std::polar(1.0f, -w);
    const auto z2 = z1 * z1;
    const auto b0 = (float)c->getRawCoefficients()[0], b1 = (float)c->getRawCoefficients()[1], b2 = (float)c->getRawCoefficients()[2];
    const auto a0 = (float)c->getRawCoefficients()[3], a1 = (float)c->getRawCoefficients()[4], a2 = (float)c->getRawCoefficients()[5];
    const auto numerator = b0 + b1 * z1 + b2 * z2;
    const auto denominator = a0 + a1 * z1 + a2 * z2;
    const float mag = std::abs(numerator / denominator);
    return juce::Decibels::gainToDecibels(juce::jmax(mag, 1.0e-8f), -160.0f);
}
}
