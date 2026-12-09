#include "patterns/gpt/BardoGalleryPattern.h"
#include "fx/color.h"
#include "patterns/easing.h"
#include <cmath>
#include <algorithm>
namespace {
constexpr float tau=6.28318530718f;
int px(float x){return static_cast<int>(std::lround(x));}
float noise(unsigned n){n ^= n>>16; n*=0x7feb352du; n^=n>>15; n*=0x846ca68bu; n^=n>>16; return (n&65535u)/65535.f;}
uint16_t light(float h,float s,float v){return fx::hsv565(h,s,std::clamp(v,0.f,1.f));}
void skull(M5Canvas& c,float x,float y,float s,float a,float glow){
 const float ca=std::cos(a),sa=std::sin(a);
 auto X=[&](float u,float v){return px(x+s*(u*sa+v*ca));};
 auto Y=[&](float u,float v){return px(y+s*(-u*ca+v*sa));};
 auto disk=[&](float u,float v,float r,uint16_t col){c.fillCircle(X(u,v),Y(u,v),std::max(1,px(r*s)),col);};
 const auto shade=light(.72f,.25f,.28f+.12f*glow), bone=light(.10f,.18f,.68f+.22f*glow), pearl=light(.12f,.10f,.91f);
 disk(0,.15f,.49f,shade);disk(0,.23f,.44f,bone);disk(-.12f,.36f,.24f,pearl);
 c.fillTriangle(X(-.35f,.02f),Y(-.35f,.02f),X(.35f,.02f),Y(.35f,.02f),X(0,-.57f),Y(0,-.57f),bone);
 disk(0,-.38f,.23f,shade);disk(0,-.35f,.19f,bone);
 for(int side : {-1,1}){
  disk(side*.21f,.04f,.17f,TFT_BLACK);
  disk(side*.21f,.04f,.09f,light(.77f,.83f,.25f+.65f*glow));
  disk(side*.21f,.04f,.035f,light(.53f,.22f,.55f+.45f*glow));
  disk(side*.33f,-.14f,.075f,shade);
 }
 c.fillTriangle(X(-.075f,-.20f),Y(-.075f,-.20f),X(.075f,-.20f),Y(.075f,-.20f),X(0,-.07f),Y(0,-.07f),TFT_BLACK);
 for(int k=-2;k<=2;k++) c.drawLine(X(k*.068f,-.33f),Y(k*.068f,-.33f),X(k*.068f,-.48f),Y(k*.068f,-.48f),shade);
}
}
namespace gpt {
void BardoGalleryPattern::begin(int width,int height){
 (void)width;(void)height;beat_.reset();turn_=drift_=hue_=0;age_=10;
 for(unsigned i=0;i<fibres_.size();++i){
  float a=tau*(i+.6f*noise(i+11))/fibres_.size();
  fibres_[i]={std::cos(a),std::sin(a),.30f+.12f*noise(i+23),.82f+.16f*noise(i+37),.12f*(noise(i+51)-.5f),noise(i+67),noise(i+81)};
 }
}
void BardoGalleryPattern::render(M5Canvas& c,const FrameInfo& f){
 beat_.update(f.dt,f.audio);
 const float dt=std::clamp(f.dt,0.f,.1f), pulse=beat_.pulse(), energy=beat_.energy();
 turn_=std::fmod(turn_+dt*.065f,tau);drift_=std::fmod(drift_+dt*.43f,tau);
 age_=std::min(10.f,age_+dt);if(beat_.beat())age_=0;
 const float palettes[]={0.f,.045f,.09f,.045f};
 easing::toward(hue_,palettes[(beat_.count()/16)%4],dt,1.2f);
 const float x=c.width()*.5f,y=c.height()*.5f,R=std::min(x,y),r=R*.54f*(1.f+.045f*pulse+.012f*std::sin(drift_));
 c.fillScreen(TFT_BLACK);
 // Fine outer aureole and gold star accents. No full-screen flashing.
 for(int j=0;j<4;j++) c.drawCircle(px(x),px(y),px(R*(.60f+j*.025f)),light(.73f+hue_,.75f,.15f+.08f*pulse));
 for(unsigned i=0;i<36;i++){
  float a=turn_+tau*i/36.f, rr=R*(.65f+.025f*noise(i+201));
  c.fillCircle(px(x+rr*std::cos(a)),px(y+rr*std::sin(a)),i%3==0?2:1,light(.12f,.6f,.3f+.55f*pulse));
 }
 c.fillCircle(px(x),px(y),px(r),light(.67f+hue_,.90f,.20f));
 // Cached random fibre geometry: layered strokes form the original iris texture.
 for(const auto& a:fibres_){
  float bend=a.bend*r, r0=r*a.inner,r1=r*a.outer, rm=(r0+r1)*.55f;
  float h=.52f+.22f*a.hue+hue_;
  float v=.38f+.40f*a.value+.10f*energy+.12f*pulse;
  float mx=x+a.x*rm-a.y*bend,my=y+a.y*rm+a.x*bend;
  c.drawLine(px(x+a.x*r0),px(y+a.y*r0),px(mx),px(my),light(.10f+.07f*a.hue,.72f,v));
  c.drawLine(px(mx),px(my),px(x+a.x*r1),px(y+a.y*r1),light(h,.85f,v));
  c.drawLine(px(mx-a.y),px(my+a.x),px(x+a.x*r1-a.y),px(y+a.y*r1+a.x),light(h,.55f,v*.53f));
 }
 c.drawCircle(px(x),px(y),px(r),light(.55f+hue_,.65f,.65f+.25f*pulse));
 float p=r*(.31f+.045f*pulse);
 c.fillCircle(px(x),px(y),px(p+3),light(.12f,.75f,.48f+.25f*pulse));
 c.fillCircle(px(x),px(y),px(p),TFT_BLACK);
 c.fillEllipse(px(x-p*.33f),px(y-p*.39f),px(p*.24f),px(p*.11f),light(.57f,.16f,.78f+.18f*pulse));
 c.fillCircle(px(x+p*.29f),px(y+p*.3f),2,light(.88f,.5f,.8f));
 // Individual skulls remain readable and move at a constant angular speed.
 for(int i=0;i<16;i++){
  float a=turn_+tau*i/16.f;
  float wave=.5f+.5f*std::cos(a*2.f-drift_*2.f);
  float hit=std::max(0.f,1.f-age_*1.5f)*(.5f+.5f*std::cos(tau*i/16.f-age_*8.f));
  skull(c,x+R*.80f*std::cos(a),y+R*.80f*std::sin(a),R*.205f,a,std::clamp(.25f*wave+.7f*hit,0.f,1.f));
 }
}
}
