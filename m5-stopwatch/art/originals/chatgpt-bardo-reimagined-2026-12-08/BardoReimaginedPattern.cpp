#include "patterns/BardoReimaginedPattern.h"
#include "fx/color.h"
#include "patterns/easing.h"
#include <cmath>
#include <algorithm>

namespace {
constexpr float pi = 3.14159265358979323846f;
constexpr float tau = 2.0f*pi;
int px(float x) { return static_cast<int>(x + 0.5f); }
float unit(uint32_t n) {
  n ^= n >> 16; n *= 0x7feb352du; n ^= n >> 15;
  n *= 0x846ca68bu; n ^= n >> 16;
  return float(n & 0xffffffu)/16777216.0f;
}
float clamp01(float v) { return std::max(0.0f,std::min(1.0f,v)); }
uint16_t hsv(float h,float s,float v) { return fx::hsv565(h,s,clamp01(v)); }
}

void BardoReimaginedPattern::begin(int width,int height) {
  (void)width; (void)height;
  beat_.reset(); time_=0; hue_=0; sinceBeat_=10;
  for(int i=0;i<kFibres;++i) {
    float a=tau*(i+0.65f*unit(i+3))/kFibres;
    fibres_[i]={std::cos(a),std::sin(a),unit(i+310)*tau,
                unit(i+670),unit(i+990)};
  }
}

void BardoReimaginedPattern::skull(M5Canvas& c,float x,float y,float s,
                                 float ux,float uy,float lit,float h) const {
  // Local coordinates: v points outward; u is tangential.
  auto X=[&](float u,float v){return px(x+s*(-uy*u+ux*v));};
  auto Y=[&](float u,float v){return px(y+s*( ux*u+uy*v));};
  auto dot=[&](float u,float v,float r,uint16_t col){c.fillCircle(X(u,v),Y(u,v),px(s*r),col);};
  auto tri=[&](float a,float b,float d,float e,float f,float g,uint16_t col){c.fillTriangle(X(a,b),Y(a,b),X(d,e),Y(d,e),X(f,g),Y(f,g),col);};
  const auto shadow=hsv(.77f,.42f,.26f+.22f*lit);
  const auto bone=hsv(.77f,.18f,.64f+.30f*lit);
  const auto ivory=hsv(.09f,.12f,.78f+.22f*lit);
  const auto ink=hsv(.73f,.5f,.045f);
  dot(0,.13f,.47f,shadow); dot(0,.17f,.43f,bone);
  dot(-.29f,-.10f,.18f,bone); dot(.29f,-.10f,.18f,bone);
  tri(-.32f,-.10f,.32f,-.10f,0,-.53f,bone);
  tri(-.22f,-.28f,.22f,-.28f,.16f,-.55f,shadow);
  tri(-.22f,-.28f,-.16f,-.55f,.16f,-.55f,shadow);
  dot(-.18f,.02f,.19f,ink); dot(.18f,.02f,.19f,ink);
  dot(-.18f,.02f,.084f,hsv(h,.75f,.22f+.78f*lit));
  dot(.18f,.02f,.084f,hsv(h,.75f,.22f+.78f*lit));
  tri(0,-.10f,-.09f,-.25f,.09f,-.25f,ink);
  for(int i=-2;i<=2;++i) dot(i*.074f,-.36f,.039f,ivory);
  for(int i=-1;i<=1;++i) dot(i*.085f,-.45f,.035f,bone);
  c.drawLine(X(-.28f,.34f),Y(-.28f,.34f),X(-.12f,.47f),Y(-.12f,.47f),ivory);
}

void BardoReimaginedPattern::render(M5Canvas& c,const FrameInfo& frame) {
  beat_.update(frame.dt,frame.audio);
  const float dt=std::max(0.0f,std::min(frame.dt,.1f));
  time_+=dt; sinceBeat_+=dt;
  if(beat_.beat()) sinceBeat_=0;
  const float p=clamp01(beat_.pulse()), e=clamp01(beat_.energy());
  constexpr float shifts[]={0.0f,.055f,.115f,-.055f};
  easing::towardHue(hue_,shifts[(beat_.count()/16)%4],dt,1.2f);
  const float cx=c.width()*.5f,cy=c.height()*.5f,R=std::min(cx,cy);
  const float iris=R*(.60f+.012f*std::sin(time_*.85f)+.018f*p);
  const float pupil=iris*(.305f+.014f*std::sin(time_*.73f)+.035f*p);
  const float lum=.71f+.13f*e+.16f*p;
  c.fillScreen(TFT_BLACK);
  // Thin outer halo. Use outlines, not expensive overlapping full discs.
  for(int i=0;i<5;++i) c.drawCircle(px(cx),px(cy),px(iris+2+i*2),hsv(.76f+hue_,.8f,(.24f-.035f*i)*lum));
  // Dark base with fine radial brushwork: each fibre is a three-segment
  // tapered stroke, with chromatic layering and an irregular collarette.
  c.fillCircle(px(cx),px(cy),px(iris),hsv(.65f+hue_,.88f,.13f));
  const float sway=.025f*std::sin(time_*.48f);
  for(int i=0;i<kFibres;++i) {
    const auto& f=fibres_[i];
    const float w=sway*std::sin(f.phase+time_*.46f);
    const float dx=f.x,dy=f.y;
    const float r0=pupil*(1.0f+.12f*f.length), r1=iris*(.46f+.09f*f.tint);
    const float r2=iris*(.73f+.13f*f.length),r3=iris*(.92f+.065f*f.tint);
    const float a0x=cx+dx*r0,a0y=cy+dy*r0;
    const float a1x=cx+dx*r1-dy*w*r1,a1y=cy+dy*r1+dx*w*r1;
    const float a2x=cx+dx*r2+dy*w*r2,a2y=cy+dy*r2-dx*w*r2;
    const float a3x=cx+dx*r3,a3y=cy+dy*r3;
    const float v=lum*(.56f+.44f*f.tint);
    // warm collarette, rose/violet middle, cyan/blue rim.
    c.drawWideLine(a2x,a2y,a3x,a3y,2.0f+2.0f*f.length,hsv(.54f+.09f*f.tint+hue_,.80f,v*.86f));
    c.drawWideLine(a1x,a1y,a2x,a2y,2.3f+2.3f*f.length,hsv(.77f+.13f*f.tint+hue_,.78f,v));
    c.drawWideLine(a0x,a0y,a1x,a1y,1.6f+1.7f*f.tint,hsv(.035f+.07f*f.tint+hue_,.68f,v));
    if(i%3==0) c.drawLine(px(a1x),px(a1y),px(a3x),px(a3y),hsv(.56f+hue_,.31f,v*.84f));
  }
  // Scalloped rim with scattered points of light, preserving pure black outside.
  for(int i=0;i<80;++i) {
    const auto& f=fibres_[i*2];
    const float rr=iris*(.965f+.018f*f.tint);
    c.fillCircle(px(cx+f.x*rr),px(cy+f.y*rr),1+(i%5==0),hsv(.52f+hue_+.13f*f.tint,.55f,lum*(.35f+.6f*f.length)));
  }
  // Deep black pupil with curved corneal reflections.
  c.fillCircle(px(cx),px(cy),px(pupil),TFT_BLACK);
  c.drawCircle(px(cx),px(cy),px(pupil+1),hsv(.08f+hue_,.65f,.54f+.35f*p));
  c.fillEllipse(px(cx-pupil*.30f),px(cy-pupil*.40f),px(pupil*.25f),px(pupil*.105f),hsv(.58f,.19f,.74f+.22f*p));
  c.fillCircle(px(cx-pupil*.51f),px(cy-pupil*.21f),px(pupil*.065f),hsv(.58f,.15f,.8f));
  // Orbit: rotation is time-only. Beat affects lighting, never angular speed.
  constexpr int n=18;
  const float turn=time_*.052f;
  const float head=std::fmod(time_*.85f,tau); // continuous even in silence
  const float beatGlow=std::exp(-sinceBeat_*3.0f);
  for(int i=0;i<n;++i) {
    const float a=turn+tau*i/n,ux=std::cos(a),uy=std::sin(a);
    const float wave=.5f+.5f*std::cos(tau*i/n-head);
    const float lit=clamp01(.12f+.23f*wave+.65f*beatGlow*wave);
    const float ring=R*.815f;
    skull(c,cx+ring*ux,cy+ring*uy,R*.142f,ux,uy,lit,.56f+hue_);
    // Decorative violet and gold orbit studs between the skulls.
    const float b=a+pi/n;
    c.fillCircle(px(cx+ring*std::cos(b)),px(cy+ring*std::sin(b)),2,hsv(.08f+hue_,.48f,.4f+.5f*lit));
  }
}
