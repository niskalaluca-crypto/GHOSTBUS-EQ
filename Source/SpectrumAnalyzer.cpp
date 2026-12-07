#include "SpectrumAnalyzer.h"
#include <cmath>

namespace ghostbus {
SpectrumAnalyzer::SpectrumAnalyzer() {
    for (auto& x : preBins) x.store(-100.0f);
    for (auto& x : postBins) x.store(-100.0f);
}
void SpectrumAnalyzer::prepare(double sr) { sampleRate = juce::jmax(1.0, sr); preFifo.fill(0); postFifo.fill(0); preWrite = postWrite = hopCounter = 0; }
void SpectrumAnalyzer::pushPre(float l, float r) noexcept { if (isEnabled()) push(0.5f * (l + r), preWork, preFifo, preWrite, fft11, preBins); }
void SpectrumAnalyzer::pushPost(float l, float r) noexcept { if (isEnabled()) push(0.5f * (l + r), postWork, postFifo, postWrite, fft11, postBins); }
void SpectrumAnalyzer::push(float s, std::array<float,8192>& work, std::array<float,4096>& fifo, int& write, juce::dsp::FFT&, std::array<std::atomic<float>,bins>& output) noexcept {
    const int size = fftSize.load(std::memory_order_relaxed);
    fifo[(size_t)write] = std::isfinite(s) ? s : 0.0f;
    write = (write + 1) % size;
    if (++hopCounter >= size / 4) {
        hopCounter = 0;
        // Pre and post streams each receive the same number of calls per sample.
        analyse(fifo, write, size == 4096 ? fft12 : fft11, output, work);
    }
}
void SpectrumAnalyzer::analyse(std::array<float,4096>& fifo, int& write, juce::dsp::FFT& fft,
        std::array<std::atomic<float>,bins>& output, std::array<float,8192>& work) noexcept {
    if (frozen.load(std::memory_order_relaxed)) return;
    const int size = fftSize.load(std::memory_order_relaxed);
    std::fill(work.begin(), work.end(), 0.0f);
    for (int i=0; i<size; ++i) {
        const float window = 0.5f - 0.5f * std::cos(2.0f * juce::MathConstants<float>::pi * i / (size - 1));
        work[(size_t)i] = fifo[(size_t)((write + i) % size)] * window;
    }
    fft.performFrequencyOnlyForwardTransform(work.data());
    const int count = juce::jmin(bins, size / 2);
    for (int i=0; i<count; ++i) {
        const float db = juce::Decibels::gainToDecibels(2.0f * work[(size_t)i] / (float)size, -100.0f);
        const float old = output[(size_t)i].load(std::memory_order_relaxed);
        output[(size_t)i].store(juce::jmax(db, old - 0.8f), std::memory_order_relaxed);
    }
}
void SpectrumAnalyzer::read(bool post, std::array<float,bins>& dst) const noexcept {
    const auto& src = post ? postBins : preBins;
    for (int i=0; i<bins; ++i) dst[(size_t)i] = src[(size_t)i].load(std::memory_order_relaxed);
}
}
