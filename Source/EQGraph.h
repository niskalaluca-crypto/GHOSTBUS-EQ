#pragma once
#include <JuceHeader.h>
#include "EQBand.h"
namespace ghostbus {
class PluginProcessor;
class EQGraph : public juce::Component {
public:
    explicit EQGraph(PluginProcessor&);
    void paint(juce::Graphics&) override;
    void mouseDown(const juce::MouseEvent&) override;
    void mouseDrag(const juce::MouseEvent&) override;
    void mouseUp(const juce::MouseEvent&) override;
    void mouseDoubleClick(const juce::MouseEvent&) override;
    void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails&) override;
    int selectedBand() const noexcept { return selected; }
    std::function<void(int)> onSelection;
private:
    float freqToX(float) const; float xToFreq(float) const; float dbToY(float) const; float yToDb(float) const;
    int hitTest(juce::Point<float>) const;
    PluginProcessor& processor; int selected = 0, dragging = -1; bool dragStarted = false;
};
}
