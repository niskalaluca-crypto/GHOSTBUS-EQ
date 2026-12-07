#pragma once
#include <JuceHeader.h>
#include "EQBand.h"
#include "SpectrumAnalyzer.h"
namespace ghostbus {
class PluginProcessor final : public juce::AudioProcessor {
public:
    PluginProcessor(); ~PluginProcessor() override = default;
    void prepareToPlay(double,int) override; void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override; bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; } bool producesMidi() const override { return false; } bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; } int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {} const juce::String getProgramName(int) override { return {}; } void changeProgramName(int,const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override; void setStateInformation(const void*,int) override;
    juce::AudioProcessorValueTreeState apvts;
    SpectrumAnalyzer analyzer;
    int analyzerSize() const noexcept;
    void resetParameters(); void storeAB(); void recallAB();
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
private:
    struct BandDSP { std::array<juce::dsp::IIR::Filter<float>,EQBand::maxSections> left,right; juce::SmoothedValue<float> freq,gain,q; };
    std::array<BandDSP,8> bands;
    juce::SmoothedValue<float> inputGain,outputGain;
    double sampleRate=44100.0; juce::AudioProcessorValueTreeState::ParameterLayout dummy;
    juce::ValueTree abState; bool abStored=false; int updateCounter=0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginProcessor)
};
}
