#include "PluginProcessor.h"
#include <cstdio>
#include <vector>
#include <cstdlib>
#include <algorithm>
int main(int argc,char** argv){
 if(argc!=12)return 64;juce::ScopedJuceInitialiser_GUI gui;
 const auto prefs=juce::File::getSpecialLocation(juce::File::tempDirectory).getChildFile("inflator-render-"+juce::Uuid().toString()+".xml");
 InflateProcessor p(prefs);int k=0;for(auto id:{"input","effect","curve","output","enabled","split","clip"})p.state.getParameter(id)->setValueNotifyingHost(static_cast<float>(std::atof(argv[5+k++])));
 const double sr=std::atof(argv[3]);const int block=std::atoi(argv[4]);if(block<1||block>32768)return 65;
 FILE* in=nullptr;fopen_s(&in,argv[1],"rb");if(!in)return 66;fseek(in,0,SEEK_END);long bytes=ftell(in);rewind(in);if(bytes%8)return 67;
 std::vector<float> data(static_cast<size_t>(bytes)/4);if(fread(data.data(),1,static_cast<size_t>(bytes),in)!=static_cast<size_t>(bytes))return 68;fclose(in);
 FILE* out=nullptr;fopen_s(&out,argv[2],"wb");if(!out)return 69;
 p.prepareToPlay(sr,block);juce::MidiBuffer midi;const int frames=static_cast<int>(data.size()/2);
 for(int base=0;base<frames;base+=block){const int n=std::min(block,frames-base);juce::AudioBuffer<float> b(2,n);
 for(int c=0;c<2;++c)for(int i=0;i<n;++i)b.setSample(c,i,data[static_cast<size_t>((base+i)*2+c)]);
 p.processBlock(b,midi);for(int i=0;i<n;++i){const float pair[]={b.getSample(0,i),b.getSample(1,i)};fwrite(pair,sizeof(float),2,out);}}
 fclose(out);prefs.deleteFile();return 0;
}
