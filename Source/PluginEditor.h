#pragma once
#include "PluginProcessor.h"
#include "FLDarkMetalLookAndFeel.h"
class InflateEditor final:public juce::AudioProcessorEditor,private juce::Timer {
public: explicit InflateEditor(InflateProcessor&);~InflateEditor()override;void paint(juce::Graphics&)override;void resized()override;
private: void timerCallback()override;
 InflateProcessor& p;consoleSkin::Look look;juce::Component canvas;
 std::array<juce::Slider,4> sliders;std::array<juce::Label,4> labels;
 juce::ToggleButton enabled{"IN"},split{"BAND\nSPLIT"},clip{"CLIP\n0 dB"};
 using SA=juce::AudioProcessorValueTreeState::SliderAttachment;using BA=juce::AudioProcessorValueTreeState::ButtonAttachment;
 std::array<std::unique_ptr<SA>,4> sa;std::array<std::unique_ptr<BA>,3> ba;
 juce::TooltipWindow tips{this,600};
 bool initializingSize=true;
 std::array<float,2> peakDb{-60,-60},rmsDb{-60,-60},inputDb{-60,-60},activity{};
};
