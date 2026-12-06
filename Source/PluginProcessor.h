#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include "OxfordCore.h"
#include <juce_data_structures/juce_data_structures.h>
class InflateProcessor final : public juce::AudioProcessor {
public:
 explicit InflateProcessor(const juce::File& uiSettingsFile = {});
 void rememberEditorWidth(int);
 void flushEditorSize(){uiPreferences.saveIfNeeded();}
 const juce::String getName() const override { return "INFLATOR"; }
 void prepareToPlay(double,int) override;
 void releaseResources() override {}
 void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
 bool isBusesLayoutSupported(const BusesLayout&) const override;
 bool hasEditor() const override{return true;}
 juce::AudioProcessorEditor* createEditor() override;
 bool acceptsMidi() const override{return false;} bool producesMidi() const override{return false;}
 double getTailLengthSeconds() const override{return 0;}int getNumPrograms() override{return 1;}int getCurrentProgram() override{return 0;}
 void setCurrentProgram(int) override{} const juce::String getProgramName(int) override{return {};}
 void changeProgramName(int,const juce::String&) override{}
 void getStateInformation(juce::MemoryBlock&) override;void setStateInformation(const void*,int) override;
 std::atomic<int> editorWidth{420};
 juce::AudioProcessorValueTreeState state;
 std::array<std::atomic<float>,2> peak{},rms{},inputPeak{},activity{};
private:
 static juce::AudioProcessorValueTreeState::ParameterLayout layout();
 juce::PropertiesFile uiPreferences;
 std::array<std::atomic<float>*,7> params{};
 OxfordCore engine;
 std::array<float,7> normalizedParameters() const;
 double rate=48000;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(InflateProcessor)
};
