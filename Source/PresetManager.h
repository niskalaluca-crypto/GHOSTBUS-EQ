#pragma once
#include <JuceHeader.h>
namespace ghostbus {
class PresetManager {
public:
 static juce::StringArray names();
 static void apply(juce::AudioProcessorValueTreeState&,int index);
};
}
