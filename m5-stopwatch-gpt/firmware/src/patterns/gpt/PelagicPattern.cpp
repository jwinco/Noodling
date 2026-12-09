#ifndef TOTEM_VISUALIZERS_ONLY

#include "patterns/gpt/PelagicPattern.h"
#include "fx/color.h"
#include "patterns/gpt/LocalExperiences.h"
#include "patterns/gpt/Artwork.h"
#include <cmath>
#include <algorithm>
namespace {
int px(float x){return static_cast<int>(std::lround(x));}
uint16_t col(float h,float s,float v){return fx::hsv565(h,s,std::clamp(v,0.f,1.f));}
constexpr float pi=3.14159265358979f;
}
namespace gpt {
void PelagicPattern::begin(int w,int h){
 (void)w;(void)h;beat_.reset();t_=hue_=heading_=0;hit_=10;initialized_=false;swim_.reset(0x79bdda1u);
}
void PelagicPattern::render(M5Canvas& c,const FrameInfo& f){
 float dt=std::clamp(f.dt,0.f,.05f);if(!initialized_)swim_.reset(f.timeMs^0x79bdda1u);
 beat_.update(f.dt,f.audio);float pulse=(beat_.pulse() * (f.gentleEffects ? .34f : 1.f));
 t_+=dt;hit_=beat_.beat()?0:std::min(10.f,hit_+dt);
 const float pal[]={0,.035f,.07f,.025f};
 hue_+=(pal[(beat_.count()/16)%4]+eventHueOffset()-hue_)*ease(dt,1.5f);
 const float cx=c.width()*.5f,cy=c.height()*.5f,R=std::min(cx,cy),s=R/233.f;
 swim_.step(dt,85.f,{(f.touch.x-cx)/s,(f.touch.y-cy)/s},f.touch.down);
 heading_+=(std::clamp(swim_.v.x*.019f,-.35f,.35f)-heading_)*ease(dt,.9f);
 float sn=std::sin(heading_),cs=std::cos(heading_);
 auto world=[&](V2 a){return swim_.p+V2{a.x*cs-a.y*sn,a.x*sn+a.y*cs};};
 auto X=[&](V2 a){return px(cx+a.x*s);};auto Y=[&](V2 a){return px(cy+a.y*s);};
 auto line=[&](V2 a,V2 b,uint16_t color){c.drawLine(X(a),Y(a),X(b),Y(b),color);};
 auto ellipse=[&](V2 a,float rx,float ry,uint16_t color){c.fillEllipse(X(a),Y(a),std::max(1,px(rx*s)),std::max(1,px(ry*s)),color);};
 float breath=std::sin(t_*2.05f);
 float w=78.f*(1.f+.07f*breath+.06f*pulse),h=48.f*(1.f-.09f*breath+.04f*pulse);
 c.fillScreen(TFT_BLACK);
 // Sparse independently drifting plankton; no circular backdrop.
 for(int i=0;i<22;i++){
  float a=i*2.399963f+t_*.037f,r=55.f+std::fmod(i*53.f,135.f);
  V2 p={r*std::cos(a)+4*std::sin(t_*.43f+i),r*std::sin(a)+5*std::cos(t_*.37f+i)};
  float tw=.5f+.5f*std::sin(t_*.7f+i*2.1f);
  ellipse(p,1.2f,1.2f,col(.57f+hue_,.65f,.12f+.12f*tw+.10f*beat_.high()*tw));
 }
 // Damped world-space chains retain the previous positions as the bell travels.
 for(int i=0;i<chains;i++){
  float u=(i-(chains-1)*.5f)/((chains-1)*.5f);
  V2 root=world({u*w*.86f,7.f+5.f*(1-u*u)});
  float seg=7.f+2.f*(1-u*u);
  if(!initialized_)for(int j=0;j<nodes;j++)tail_[i][j]=root+V2{0,seg*j};
  tail_[i][0]=root;
  for(int j=1;j<nodes;j++){
   float bend=std::sin(t_*1.21f-j*.48f+i*.74f)*(1.2f+j*.17f);
   V2 desired=tail_[i][j-1]+V2{bend+u*.8f,seg};
   V2 p=tail_[i][j]+(desired-tail_[i][j])*ease(dt,.07f+j*.011f);
   V2 d=p-tail_[i][j-1];float len=d.length();
   if(len>.001f)p=tail_[i][j-1]+d*(seg/len);
   tail_[i][j]=p;
   float fade=1.f-j/float(nodes+1),wave=std::max(0.f,1.f-std::abs(j*.075f-hit_)*4.f);
   float hv=.53f+hue_+.10f*(i%3)/2.f,lum=.18f+.48f*fade+.25f*wave*(f.gentleEffects ? .34f : 1.f);
   V2 a=tail_[i][j-1],b=tail_[i][j];
   line(a+V2{-1,0},b+V2{-1,0},col(hv,.75f,lum*.32f));
   line(a+V2{1,0},b+V2{1,0},col(hv,.75f,lum*.32f));
   line(a,b,col(hv,.65f,lum));
   if(j%4==0)ellipse(b,1.6f,1.6f,col(.82f,.38f,lum*.9f));
  }
 }
 initialized_=true;
 // The original membrane texture contracts and banks independently of
 // the world-space trailing tissue and the moving organs above it.
 V2 bellCenter = world({0, -h * .41f});
 art::draw(c, art::bell, {cx + bellCenter.x*s, cy + bellCenter.y*s},
           {2.2f*w*s, 1.43f*h*s}, heading_, col(.57f+hue_, .72f, .68f),
           .04f + .085f*pulse + .065f*beat_.bass());
 for(int i=0;i<4;i++){
  float a=t_*.42f+i*pi*.5f;V2 p=world({std::cos(a)*24.f,-10.f+std::sin(a)*9.f});
  ellipse(p,3.4f,1.5f,col(.70f+hue_,.39f,.40f+.16f*pulse));
  ellipse(p+V2{-2,-1},1.2f,1.2f,col(.56f+hue_,.22f,.52f+.18f*pulse));
 }
 // A kick travels through the lower rim and down the tentacles.
 for (int j = 0; j < 21; ++j) {
  float u = -1.f + 2.f*j/20.f;
  float wave = std::max(0.f, 1.f-std::abs(std::abs(u)*.28f-hit_)*8.f) * pulse;
  if (wave > .06f) {
   ellipse(world({u*w*.93f, h*(.25f-.22f*u*u)}), 2.4f, 1.2f,
           col(.54f+hue_, .36f, .49f+.44f*wave));
  }
 }
}
}

#endif
