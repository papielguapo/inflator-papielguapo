#include "PluginEditor.h"
#include "PersonalSignature.h"
using namespace consoleSkin;
namespace {constexpr float designW=420,designH=744;
void screw(juce::Graphics& g,float x,float y){const float r=8;g.setColour(juce::Colours::black.withAlpha(.65f));g.fillEllipse(x-r,y-r+1,r*2,r*2);g.setGradientFill(juce::ColourGradient(juce::Colour(0xff5d6062),x-r,y-r,juce::Colour(0xff121315),x+r,y+r,false));g.fillEllipse(x-r,y-r,r*2,r*2);g.setColour(juce::Colour(0xff08090a));g.drawLine(x-r*.48f,y+r*.48f,x+r*.48f,y-r*.48f,2);}
juce::Colour thermal(float level){
 if(level<.38f)return juce::Colour(0xff328cc0).interpolatedWith(juce::Colour(0xff55c9bc),level/.38f);
 if(level<.70f)return juce::Colour(0xff55c9bc).interpolatedWith(juce::Colour(0xffffd85b),(level-.38f)/.32f);
 if(level<.91f)return juce::Colour(0xffffd85b).interpolatedWith(juce::Colour(0xffff9626),(level-.70f)/.21f);
 return juce::Colour(0xffff9626).interpolatedWith(juce::Colour(0xffee5146),(level-.91f)/.09f);
}
}
InflateEditor::InflateEditor(InflateProcessor& processor):AudioProcessorEditor(processor),p(processor){
 const int initialWidth=juce::jlimit(100,672,p.editorWidth.load());
 setLookAndFeel(&look);addAndMakeVisible(canvas);canvas.setInterceptsMouseClicks(false,true);
 const char* ids[]={"input","effect","curve","output"};const char* names[]={"INPUT","EFFECT","CURVE","OUTPUT"};
 for(size_t i=0;i<4;++i){auto& s=sliders[i];s.setName(names[i]);s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);s.setRotaryParameters(juce::MathConstants<float>::twoPi-2.4f,juce::MathConstants<float>::twoPi+2.4f,true);s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,90,22);s.setDoubleClickReturnValue(true,0);s.setColour(juce::Slider::textBoxTextColourId,orange);s.setColour(juce::Slider::textBoxBackgroundColourId,recess);s.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);s.setVelocityModeParameters(1,1,.05,false,static_cast<juce::ModifierKeys::Flags>(juce::ModifierKeys::shiftModifier|juce::ModifierKeys::ctrlModifier));s.setScrollWheelEnabled(true);s.setTooltip(juce::String(names[i])+". Double click resets; Shift/Ctrl for fine adjustment.");canvas.addAndMakeVisible(s);labels[i].setText(names[i],juce::dontSendNotification);labels[i].setFont(font(13,true));labels[i].setJustificationType(juce::Justification::centred);canvas.addAndMakeVisible(labels[i]);sa[i]=std::make_unique<SA>(p.state,ids[i],s);}
 sliders[0].setTextValueSuffix(" dB");sliders[1].setTextValueSuffix(" %");sliders[3].setTextValueSuffix(" dB");
 const char* keys[]={"enabled","split","clip"};juce::ToggleButton* buttons[]={&enabled,&split,&clip};for(size_t i=0;i<3;++i){buttons[i]->setComponentID("inflateSquare");canvas.addAndMakeVisible(*buttons[i]);ba[i]=std::make_unique<BA>(p.state,keys[i],*buttons[i]);}
 clip.setComponentID("inflateSquareClip");
 enabled.setTooltip("IN activa la curva. OUT conserva las ganancias y la limitacion de entrada.");split.setTooltip("Band Split: filtros reconstruidos a 240 Hz / 2.4 kHz.");clip.setTooltip("Clip 0 dBr: limita la entrada a 0 dBr antes de la curva.");
 setResizable(true,true);setResizeLimits(100,177,672,1190);getConstrainer()->setFixedAspectRatio(designW/designH);setSize(initialWidth,juce::roundToInt(initialWidth*designH/designW));initializingSize=false;timerCallback();startTimerHz(30);
}
InflateEditor::~InflateEditor(){p.flushEditorSize();stopTimer();setLookAndFeel(nullptr);}
void InflateEditor::timerCallback(){for(size_t i=0;i<2;++i){peakDb[i]=juce::Decibels::gainToDecibels(p.peak[i].load(),-60.f);rmsDb[i]=juce::Decibels::gainToDecibels(p.rms[i].load(),-60.f);inputDb[i]=juce::Decibels::gainToDecibels(p.inputPeak[i].load(),-60.f);activity[i]=p.activity[i].load();}repaint();}
void InflateEditor::resized(){
 canvas.setBounds(0,0,420,744);canvas.setTransform(juce::AffineTransform::scale(getWidth()/designW));
 if(!initializingSize&&getWidth()>=100&&getWidth()<=672&&p.editorWidth.load()!=getWidth()){p.rememberEditorWidth(getWidth());p.updateHostDisplay(juce::AudioProcessor::ChangeDetails{}.withNonParameterStateChanged(true));}
 const int xs[]={58,58,242,242},ys[]={112,378,378,112};
 for(size_t i=0;i<4;++i){labels[i].setBounds(xs[i],ys[i]-28,120,21);sliders[i].setBounds(xs[i],ys[i],120,150);}
 clip.setBounds(82,585,76,76);split.setBounds(172,585,76,76);enabled.setBounds(262,585,76,76);
}
void InflateEditor::paint(juce::Graphics& graphics){
 juce::Graphics::ScopedSaveState save(graphics);graphics.addTransform(juce::AffineTransform::scale(getWidth()/designW));auto& g=graphics;
 metalPanel(g,{0,0,designW,designH});
 g.setGradientFill(juce::ColourGradient(juce::Colour(0xff727579),0,0,juce::Colour(0xff202225),420,744,false));g.drawRect(1,1,418,742,2);
 for(float x:{105.f,315.f})for(float y:{22.f,721.f})screw(g,x,y);
 g.setColour(juce::Colours::black.withAlpha(.7f));g.setFont(font(17,true));g.drawText("INFLATOR",132,10,158,18,juce::Justification::centred);
 g.setColour(text);g.drawText("INFLATOR",131,9,158,18,juce::Justification::centred);g.setColour(orange);g.setFont(font(7,true));g.drawText("STEREO / 500",131,28,158,11,juce::Justification::centred);
 g.setColour(text.withAlpha(.65f));g.drawRoundedRectangle({54.f,45.f,311.f,655.f},12,1.1f);
 g.setColour(edge.withAlpha(.6f));g.drawLine(58,555,362,555,.7f);
 const auto drawDbBars=[&](float x,float top,float bottom,const std::array<float,2>& db,bool outer){
  const float width=outer?7.f:10.f,spacing=outer?12.f:21.f,height=bottom-top;const int steps=outer?48:24;
  for(int ch=0;ch<2;++ch){const float bx=x+ch*spacing;g.setColour(recess);g.fillRoundedRectangle(bx-1,top-2,width+2,height+4,2);const float normalized=juce::jlimit(0.f,1.f,(db[static_cast<size_t>(ch)]+60)/66);
   for(int step=0;step<steps;++step){const float level=static_cast<float>(step)/steps;g.setColour(level<normalized?(outer?thermal(level):(level>=.91f?juce::Colour(0xffe56952):orange)):juce::Colour(0xff24292b));g.fillRect(bx,bottom-(step+1)*height/steps,width,height/steps-1);}
   g.setColour(muted);g.setFont(font(8,true));g.drawText(ch==0?"L":"R",juce::roundToInt(bx)-3,juce::roundToInt(top)-20,juce::roundToInt(width)+6,14,juce::Justification::centred);
  }
 };
 // Existing input/output peak meters remain at the outside edges.
 drawDbBars(17,114,618,inputDb,true);drawDbBars(384,114,618,peakDb,true);
 g.setColour(text);g.setFont(font(9,true));g.drawText("IN",7,80,40,16,juce::Justification::centred);g.drawText("OUT",373,80,40,16,juce::Justification::centred);
 for(int db:{6,0,-6,-12,-24,-36,-48,-60}){const float y=618-(db+60)/66.f*504;g.setColour(db==0?orange:muted);g.setFont(font(7));g.drawText(juce::String(db),39,juce::roundToInt(y)-5,19,10,juce::Justification::centred);g.drawText(juce::String(db),361,juce::roundToInt(y)-5,19,10,juce::Justification::centred);}
 const auto readout=[&](float x,const std::array<float,2>& db){g.setColour(muted);g.setFont(font(7,true));for(int ch=0;ch<2;++ch)g.drawText(juce::String(ch==0?"L ":"R ")+juce::String(db[static_cast<size_t>(ch)],1),juce::roundToInt(x),627+ch*13,48,12,juce::Justification::centred);};readout(5,inputDb);readout(368,peakDb);
 // The original output RMS and activity readings occupy the two central rows.
 g.setColour(recess);g.fillRoundedRectangle(182,80,56,211,4);g.fillRoundedRectangle(182,346,56,211,4);g.setColour(edge.withAlpha(.65f));g.drawRoundedRectangle({182.f,80.f,56.f,211.f},4,.7f);g.drawRoundedRectangle({182.f,346.f,56.f,211.f},4,.7f);
 g.setColour(muted);g.setFont(font(8,true));g.drawText("RMS",182,85,56,16,juce::Justification::centred);drawDbBars(189,128,240,rmsDb,false);
 g.setColour(muted);g.setFont(font(7));for(int ch=0;ch<2;++ch)g.drawText(juce::String(ch==0?"L ":"R ")+juce::String(rmsDb[static_cast<size_t>(ch)],1),184,249+ch*13,52,12,juce::Justification::centred);
 g.setColour(muted);g.setFont(font(8,true));g.drawText("ACTIVITY",182,351,56,16,juce::Justification::centred);
 for(int ch=0;ch<2;++ch){const float x=189.f+ch*21;g.setColour(recess);g.fillRoundedRectangle(x-1,392,12,116,2);g.setColour(muted);g.drawText(ch==0?"L":"R",juce::roundToInt(x)-3,374,16,14,juce::Justification::centred);for(int step=0;step<24;++step){g.setColour(static_cast<float>(step)/24<activity[static_cast<size_t>(ch)]?orange.interpolatedWith(juce::Colour(0xffffdf69),static_cast<float>(step)/23.f):juce::Colour(0xff242c30));g.fillRect(x,506-(step+1)*112.f/24,10.f,112.f/24-1);}}
 g.setColour(muted);g.setFont(font(7));for(int ch=0;ch<2;++ch)g.drawText(juce::String(ch==0?"L ":"R ")+juce::String(juce::roundToInt(activity[static_cast<size_t>(ch)]*100))+" %",184,515+ch*13,52,12,juce::Justification::centred);
 sv::drawPersonalSignature(g,{158,710,104,23},text);
}
