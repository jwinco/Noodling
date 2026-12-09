#pragma once
#include <cmath>
#include <algorithm>
#include <cstdint>
namespace gpt {
struct V2 {
 float x=0,y=0;
 V2 operator+(V2 b) const {return {x+b.x,y+b.y};}
 V2 operator-(V2 b) const {return {x-b.x,y-b.y};}
 V2 operator*(float s) const {return {x*s,y*s};}
 float length() const {return std::sqrt(x*x+y*y);}
};
inline V2 limit(V2 v,float max){float l=v.length();return l>max&&l>0?v*(max/l):v;}
inline float ease(float dt,float tau){return 1.f-std::exp(-dt/tau);}
struct Random {
 uint32_t state=123456789u;
 float next(){state^=state<<13;state^=state>>17;state^=state<<5;return (state&0xffffffu)/16777216.f;}
};
struct Wander {
 V2 p{},v{},goal{};float remaining=0;Random rng;
 void reset(uint32_t seed){p={0,0};v={9,-7};goal={0,0};remaining=0;rng.state=seed?seed:1;}
 void step(float dt,float radius,V2 touch,bool touched){
  remaining-=dt;
  if(remaining<=0){float a=rng.next()*6.2831853f,r=radius*(.25f+.65f*rng.next());goal={r*std::cos(a),r*std::sin(a)};remaining=3.f+6.f*rng.next();}
  V2 wanted=limit(((touched?limit(touch,radius):goal)-p)*.42f,17.f);
  float d=p.length();if(d>radius*.8f)wanted=wanted-p*(.7f*(d-radius*.8f)/std::max(d,1.f));
  v=v+limit((wanted-v)*1.5f,24.f)*dt;p=p+v*dt;
  if(p.length()>radius){p=limit(p,radius);float dot=(p.x*v.x+p.y*v.y)/(radius*radius);if(dot>0)v=v-p*dot;}
 }
};
}
