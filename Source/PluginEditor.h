#pragma once
#include <JuceHeader.h>
namespace ghostbus {
class PluginProcessor;
class PluginEditor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit PluginEditor(PluginProcessor&); ~PluginEditor() override;
    void paint(juce::Graphics&) override; void resized() override;
private:
    void timerCallback() override; void selectBand(int); void refreshControls();
    PluginProcessor& processor; std::unique_ptr<class EQGraph> graph;
    juce::Label title, bandTitle; juce::ComboBox preset, type, slope;
    juce::Slider frequency,gain,q,input,output; juce::ToggleButton enabled,solo,bypass,analyzer,freeze,post;
    juce::TextButton reset,ab; juce::Label freqLabel,gainLabel,qLabel,inputLabel,outputLabel;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAttachments;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAttachments;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAttachments;
    int selected=0; bool abState=false;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
}
