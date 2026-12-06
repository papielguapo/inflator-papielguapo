#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "InflatorParameter.h"
namespace {juce::PropertiesFile::Options uiOptions(){juce::PropertiesFile::Options options;options.storageFormat=juce::PropertiesFile::storeAsXML;options.millisecondsBeforeSaving=500;return options;}}
juce::AudioProcessorValueTreeState::ParameterLayout InflateProcessor::layout(){
 juce::AudioProcessorValueTreeState::ParameterLayout p;
 p.add(std::make_unique<InflatorParameter>("input","Input",-6,12,1.0f/3.0f));
 p.add(std::make_unique<InflatorParameter>("effect","Effect",0,100,0));
 p.add(std::make_unique<InflatorParameter>("curve","Curve",-50,50,.5f));
 p.add(std::make_unique<InflatorParameter>("output","Output",-12,0,1));
 for(auto pair:{std::pair{"enabled",true},std::pair{"split",false},std::pair{"clip",true}})
  p.add(std::make_unique<InflatorParameter>(pair.first,pair.first,0,1,pair.second?1.f:0.f,true));
 return p;
}
InflateProcessor::InflateProcessor(const juce::File& uiSettingsFile):AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)),state(*this,nullptr,"PapiInflate",layout()),uiPreferences(uiSettingsFile==juce::File{}?juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getChildFile("papielguapo/INFLATOR UI.xml"):uiSettingsFile,uiOptions()){
 editorWidth.store(juce::jlimit(100,672,uiPreferences.getIntValue("editorWidth",420)));
 int n=0;for(auto id:{"input","effect","curve","output","enabled","split","clip"})params[static_cast<size_t>(n++)]=state.getRawParameterValue(id);
}
void InflateProcessor::rememberEditorWidth(int width){if(width<100||width>672)return;editorWidth.store(width);uiPreferences.setValue("editorWidth",width);}
bool InflateProcessor::isBusesLayoutSupported(const BusesLayout& l)const{return l.getMainInputChannelSet()==l.getMainOutputChannelSet()&&(l.getMainOutputChannelSet()==juce::AudioChannelSet::mono()||l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo());}
std::array<float,7> InflateProcessor::normalizedParameters()const{
 std::array<float,7> result{};size_t i=0;
 for(auto id:{"input","effect","curve","output","enabled","split","clip"})result[i++]=state.getParameter(id)->getValue();
 return result;
}
void InflateProcessor::prepareToPlay(double sr,int){
 rate=sr;setLatencySamples(0);engine=OxfordCore{};engine.prepare(sr);engine.setNormalized(normalizedParameters(),true);
 for(auto& a:peak)a.store(0);for(auto& a:rms)a.store(0);for(auto& a:inputPeak)a.store(0);for(auto& a:activity)a.store(0);
}
void InflateProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&){
 juce::ScopedNoDenormals noDenormals;
 for(int c=getTotalNumInputChannels();c<b.getNumChannels();++c)b.clear(c,0,b.getNumSamples());
 engine.setNormalized(normalizedParameters());
 const int channels=juce::jmin(2,getTotalNumInputChannels());
 std::array<double,2> energies{};std::array<float,2> peaks{},inPeaks{};
 for(int n=0;n<b.getNumSamples();++n){
  const float l=b.getSample(0,n),r=channels>1?b.getSample(1,n):0;
  const auto y=engine.process(std::isfinite(l)?l:0,std::isfinite(r)?r:0);
  for(int c=0;c<channels;++c){const auto k=static_cast<size_t>(c);const float v=y[k];
   inPeaks[k]=juce::jmax(inPeaks[k],std::abs(c==0?l:r));b.setSample(c,n,v);
   energies[k]+=double(v)*v;peaks[k]=juce::jmax(peaks[k],std::abs(v));
  }
 }
 const float release=static_cast<float>(std::exp(-b.getNumSamples()/(.18*rate)));
 for(size_t c=0;c<2;++c){inputPeak[c].store(juce::jmax(inPeaks[c],inputPeak[c].load()*release));
  activity[c].store(juce::jlimit(0.f,1.f,static_cast<float>(engine.activity[c])));
  peak[c].store(juce::jmax(peaks[c],peak[c].load()*release));
  rms[c].store(b.getNumSamples()>0?static_cast<float>(std::sqrt(energies[c]/b.getNumSamples())):0);
 }
}
void InflateProcessor::getStateInformation(juce::MemoryBlock& b){auto xml=state.copyState().createXml();xml->setAttribute("version",2);for(auto id:{"input","effect","curve","output","enabled","split","clip"})xml->setAttribute(juce::String("norm_")+id,double(state.getParameter(id)->getValue()));xml->setAttribute("uiWidth",editorWidth.load());copyXmlToBinary(*xml,b);}
void InflateProcessor::setStateInformation(const void*d,int n){auto xml=getXmlFromBinary(d,n);if(xml&&xml->hasTagName(state.state.getType())){editorWidth.store(juce::jlimit(100,672,xml->getIntAttribute("uiWidth",editorWidth.load())));state.replaceState(juce::ValueTree::fromXml(*xml));for(auto id:{"input","effect","curve","output","enabled","split","clip"}){const auto key=juce::String("norm_")+id;if(xml->hasAttribute(key))state.getParameter(id)->setValueNotifyingHost(static_cast<float>(xml->getDoubleAttribute(key)));}}}
juce::AudioProcessorEditor* InflateProcessor::createEditor(){return new InflateEditor(*this);}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new InflateProcessor;}
