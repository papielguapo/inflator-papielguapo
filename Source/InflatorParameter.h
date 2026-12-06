#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
// Keep host normalized floats intact; the displayed units must not quantize DSP automation.
class InflatorParameter final : public juce::RangedAudioParameter {
public:
 InflatorParameter(const char* id,const char* name,float lo,float hi,float initial,bool toggle=false)
 : RangedAudioParameter(juce::ParameterID(id,1),name),range(lo,hi),initialValue(initial),value(initial),isToggle(toggle){}
 float getValue() const override{return value.load();}
 void setValue(float normalized) override{value.store(juce::jlimit(0.0f,1.0f,normalized));}
 float getDefaultValue() const override{return initialValue;}
 const juce::NormalisableRange<float>& getNormalisableRange() const override{return range;}
 int getNumSteps() const override{return isToggle?2:juce::AudioProcessorParameter::getNumSteps();}
 bool isDiscrete() const override{return isToggle;}
 bool isBoolean() const override{return isToggle;}
 juce::String getText(float n,int) const override{return isToggle?(n>0.5f?"On":"Off"):juce::String(range.convertFrom0to1(n),1);}
 float getValueForText(const juce::String& s) const override{return isToggle?(s.equalsIgnoreCase("On")?1.0f:0.0f):range.convertTo0to1(s.getFloatValue());}
private:
 juce::NormalisableRange<float> range;
 float initialValue;
 std::atomic<float> value;
 bool isToggle;
};
