#include "PresetManager.h"
namespace ghostbus {
namespace {
struct Band { bool on; float freq,gain,q; int type,slope; };
using Preset=std::array<Band,8>;
const std::array<Preset,10> presets={{
 {{{true,100,0,.7f,0,0},{true,1000,0,.7f,0,0},{false,5000,0,.7f,0,0},{false,10000,0,.7f,0,0},{false,200,0,.7f,0,0},{false,400,0,.7f,0,0},{false,2000,0,.7f,0,0},{false,8000,0,.7f,0,0}}},
 {{{true,90,0,.7f,3,1},{true,250,-2,1.0f,0,0},{true,3200,2,1.0f,0,0},{true,11000,1,.7f,2,0},{false,500,0,.7f,0,0},{false,1000,0,.7f,0,0},{false,6000,0,.7f,0,0},{false,12000,0,.7f,0,0}}},
 {{{true,120,1,.7f,1,0},{true,300,-1,1.0f,0,0},{true,2500,1,.8f,0,0},{true,8000,1,.7f,2,0},{false,500,0,.7f,0,0},{false,1000,0,.7f,0,0},{false,4000,0,.7f,0,0},{false,12000,0,.7f,0,0}}},
 {{{true,100,0,.7f,3,1},{true,1800,1.5f,1.0f,0,0},{true,4000,2.5f,1.2f,0,0},{true,12000,1,.7f,2,0},{false,250,0,.7f,0,0},{false,500,0,.7f,0,0},{false,7000,0,.7f,0,0},{false,15000,0,.7f,0,0}}},
 {{{true,100,0,.7f,3,1},{true,280,-3,1.1f,0,0},{true,500,-2,1.2f,0,0},{false,8000,0,.7f,0,0},{false,150,0,.7f,0,0},{false,1200,0,.7f,0,0},{false,4000,0,.7f,0,0},{false,10000,0,.7f,0,0}}},
 {{{true,35,0,.7f,3,3},{true,70,0,.7f,3,1},{false,150,0,.7f,0,0},{false,500,0,.7f,0,0},{false,1000,0,.7f,0,0},{false,3000,0,.7f,0,0},{false,8000,0,.7f,0,0},{false,15000,0,.7f,0,0}}},
 {{{true,35,0,.7f,3,1},{true,80,1,.8f,0,0},{true,180,-2,1.2f,0,0},{true,250,-1,1.0f,0,0},{false,500,0,.7f,0,0},{false,1000,0,.7f,0,0},{false,5000,0,.7f,0,0},{false,12000,0,.7f,0,0}}},
 {{{true,35,0,.7f,3,1},{true,120,-1,.8f,0,0},{true,350,-2,1.0f,0,0},{true,3500,1.5f,1.0f,0,0},{true,10000,1,.7f,2,0},{false,500,0,.7f,0,0},{false,1500,0,.7f,0,0},{false,6000,0,.7f,0,0}}},
 {{{true,30,0,.7f,3,3},{true,250,-.7f,.8f,0,0},{true,1200,.5f,.8f,0,0},{true,10000,.7f,.7f,2,0},{false,400,0,.7f,0,0},{false,2000,0,.7f,0,0},{false,5000,0,.7f,0,0},{false,15000,0,.7f,0,0}}},
 {{{true,35,0,.7f,3,2},{true,2500,1,.8f,0,0},{true,8000,2,.7f,2,0},{true,14000,1,.7f,2,0},{false,400,0,.7f,0,0},{false,1000,0,.7f,0,0},{false,4000,0,.7f,0,0},{false,12000,0,.7f,0,0}}}
}};
}
juce::StringArray PresetManager::names(){return {"Default Flat","Vocal Clarity","Vocal Warmth","Vocal Presence","Remove Mud","Sub Cleanup","Bass Control","Drum Bus","Mastering Gentle","Air & Shine"};}
void PresetManager::apply(juce::AudioProcessorValueTreeState& s,int index){if(index<0||index>=10)return;for(int b=0;b<8;++b){const auto& v=presets[(size_t)index][(size_t)b];auto id="b"+juce::String(b)+"_";auto set=[&](const juce::String& key,float value){if(auto* p=s.getParameter(id+key))p->setValueNotifyingHost(p->convertTo0to1(value));};set("on",v.on?1:0);set("freq",v.freq);set("gain",v.gain);set("q",v.q);set("type",v.type/6.0f);set("slope",v.slope/3.0f);set("solo",0);}if(auto*p=s.getParameter("input"))p->setValueNotifyingHost(p->convertTo0to1(0));if(auto*p=s.getParameter("output"))p->setValueNotifyingHost(p->convertTo0to1(0));}
}
