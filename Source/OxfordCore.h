#pragma once
#include <array>
#include <cmath>
#include <algorithm>
#include <cstdint>
#include <cstring>
// Independent transcription of Oxford Native DSP REA evidence 105f0/10810/10bb0/10c70.
// Split coefficients transcribed from 111c0/11240; float gain mapping from13540.
class OxfordCore {
public:
 double sr=48000, smoothing=1./256, epsilon=7e-15;
 double input=0.5,output=1,curve=0.25,effect=0;
 double targetInput=.5,targetOutput=1,targetCurve=.25,targetEffect=0;
 bool enabled=true,split=false,clip=true;
 std::array<double,2> activity{};
 struct Stage{double state=0,a=0,b=0,c=0;double tick(double x){double y=(a*x+state)*2.;state=c*y+b*x;return y;}};
 std::array<std::array<Stage,4>,2> filters{};
 double lowMultiplier=1;
 static double mappedGain(float norm,float low){float logarithm=float(std::log(double(1.f/low)));float exponent=float(double(logarithm)*double(norm));float exponential=float(std::exp(double(exponent)));return std::clamp(float(double(low)*double(exponential)),low,1.f);}

 void prepare(double rate){sr=rate; smoothing=1./((rate<51001?1:rate<102001?2:4)*256.);
 const double pi=3.14159265358979323846;
 lowMultiplier=1.-std::tan(240.*pi/rate)/std::tan(2400.*pi/rate);
 for(auto& channel:filters) for(int i=0;i<4;i++){double f=(i==0||i==2)?2400.:240.;double t=std::tan(f*pi/rate);auto&v=channel[i];v.state=0;if(i<2){v.a=.125/(1.+t);v.b=-v.a;v.c=(1.-t)*.5/(1.+t);}else{double k=.5/(1.+t);v.a=v.b=k*t;v.c=k*(1.-t);}}
 }
 void setNormalized(const std::array<float,7>&p,bool reset=false){
  targetInput=2.*mappedGain(p[0],.125f);
  targetOutput=mappedGain(p[3],.25f);
  targetEffect=double(p[1]); targetCurve=.5-double(p[2])*.5;
  enabled=p[4]>.5f;split=p[5]>.5f;clip=p[6]>.5f;
  if(reset){input=targetInput;output=targetOutput;effect=targetEffect;curve=targetCurve;activity={};}
 }
 double shape(double x) const {
  const double factor=2.-15./16777216.;
  double z=std::clamp(std::abs(x)*(curve+curve)+(1.-curve),-1.,1.);
  return (1.-effect)*x+effect*factor*z*x*(1.-std::abs(z*x));
 }
 std::array<float,2> process(float l,float r){
  std::array<float,2> out; double ins[]={l,r};
  double lim=(!enabled||clip)?.5:fromBits(0x3fefffffca501acbULL);
  for(int ch=0;ch<2;ch++){
   double x=std::clamp((ins[ch]==0?epsilon:ins[ch])*input,-lim,lim);
   double shaped=shape(x);
   if(split){auto&f=filters[ch];double high=f[0].tick(x)*4.;double lowIntermediate=f[1].tick(x)*2.;double low=f[2].tick(lowIntermediate)*2.;double middle=f[3].tick(x*.5)*2.;double shapedLow=shape(low)*lowMultiplier;double shapedMid=shape(middle)+shapedLow;shaped=shape(high)+shapedMid;}
   if(enabled){activity[ch]=std::clamp(((std::abs(shaped)-std::abs(x))*10.-activity[ch])/4096.+activity[ch],-1.,1.)+7e-15;}
   else activity[ch]=0;
   out[ch]=float((output+output)*(enabled?shaped:x));
  }
  input+=((targetInput-input)+epsilon)*smoothing;
  output+=((targetOutput-output)+epsilon)*smoothing;
  curve+=((targetCurve-curve)+epsilon)*smoothing;
  effect+=((targetEffect-effect)+epsilon)*smoothing;
  epsilon=-epsilon;
  return out;
 }
 static double fromBits(uint64_t u){double d;std::memcpy(&d,&u,8);return d;}
};

