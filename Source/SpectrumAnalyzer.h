#pragma once
#include <JuceHeader.h>

namespace ghostbus {
class SpectrumAnalyzer {
public:
    static constexpr int bins = 512;
    SpectrumAnalyzer();
    void prepare(double sampleRate);
    void setEnabled(bool enabled) noexcept { active.store(enabled, std::memory_order_relaxed); }
    bool isEnabled() const noexcept { return active.load(std::memory_order_relaxed); }
    void setSize(int size) noexcept { fftSize.store(size == 4096 ? 4096 : 2048, std::memory_order_relaxed); }
    void setFreeze(bool freeze) noexcept { frozen.store(freeze, std::memory_order_relaxed); }
    void pushPre(float left, float right) noexcept;
    void pushPost(float left, float right) noexcept;
    void read(bool post, std::array<float, bins>& destination) const noexcept;
    double getSampleRate() const noexcept { return sampleRate; }
private:
    void push(float sample, std::array<float, 8192>& work, std::array<float, 4096>& fifo,
              int& write, juce::dsp::FFT& fft, std::array<std::atomic<float>, bins>& output) noexcept;
    void analyse(std::array<float, 4096>& fifo, int& write, juce::dsp::FFT& fft,
                 std::array<std::atomic<float>, bins>& output, std::array<float, 8192>& work) noexcept;
    double sampleRate = 44100.0;
    juce::dsp::FFT fft11{11}, fft12{12};
    std::array<float, 4096> preFifo{}, postFifo{};
    std::array<float, 8192> preWork{}, postWork{};
    std::array<std::atomic<float>, bins> preBins{}, postBins{};
    int preWrite = 0, postWrite = 0, hopCounter = 0;
    std::atomic<int> fftSize{2048};
    std::atomic<bool> active{false}, frozen{false};
};
}
