#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
typedef float F;
struct V{F x,y,z;};
static inline V operator+(V a,V b){return{a.x+b.x,a.y+b.y,a.z+b.z};}
static inline V operator-(V a,V b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
static inline V operator*(V a,F s){return{a.x*s,a.y*s,a.z*s};}
static inline V operator*(V a,V b){return{a.x*b.x,a.y*b.y,a.z*b.z};}
static inline F dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static inline F len(V a){return sqrtf(dot(a,a));}
static inline V norm(V a){return a*(1/len(a));}
static inline F clampf(F x,F a,F b){return x<a?a:x>b?b:x;}
static inline F mixf(F a,F b,F t){return a+(b-a)*t;}
static inline V mix(V a,V b,F t){return a+(b-a)*t;}
static inline F smin(F a,F b,F k){F h=clampf(.5f+.5f*(b-a)/k,0,1);return mixf(b,a,h)-k*h*(1-h);}
static inline V absv(V a){return{fabsf(a.x),fabsf(a.y),fabsf(a.z)};}
struct M3{V a,b,c;}; // columns
static inline V mul(const M3&m,V v){return m.a*v.x+m.b*v.y+m.c*v.z;}
static inline V tmul(const M3&m,V v){return{dot(m.a,v),dot(m.b,v),dot(m.c,v)};}
static inline M3 mm(const M3&p,const M3&q){return{mul(p,q.a),mul(p,q.b),mul(p,q.c)};}
static inline M3 RX(F t){F c=cosf(t),s=sinf(t);return{{1,0,0},{0,c,s},{0,-s,c}};}
static inline M3 RY(F t){F c=cosf(t),s=sinf(t);return{{c,0,-s},{0,1,0},{s,0,c}};}
static inline M3 RZ(F t){F c=cosf(t),s=sinf(t);return{{c,s,0},{-s,c,0},{0,0,1}};}
struct Fr{V o;M3 r; V in(V p)const{return tmul(r,p-o);} V out(V p)const{return mul(r,p)+o;} Fr at(V p,M3 q)const{return{out(p),mm(r,q)};}};
// shapes
static inline F sph(V p,F r){return len(p)-r;}
static inline F ell(V p,V r){V q{p.x/r.x,p.y/r.y,p.z/r.z};V g{q.x/r.x,q.y/r.y,q.z/r.z};F k0=len(q),k1=len(g);return k1<1e-6f?-r.x:k0*(k0-1)/k1;}
static inline F box(V p,V b,F r){V q=absv(p)-b+V{r,r,r};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-r;}
static inline F cap(V p,V a,V b,F r1,F r2){V pa=p-a,ba=b-a;F h=clampf(dot(pa,ba)/dot(ba,ba),0,1);return len(pa-ba*h)-mixf(r1,r2,h);}
static inline F cyl(V p,F r,F h,F e){F dx=hypotf(p.x,p.z)-r+e,dy=fabsf(p.y)-h+e;return std::min(std::max(dx,dy),0.f)+hypotf(std::max(dx,0.f),std::max(dy,0.f))-e;}
static inline F cylz(V p,F r,F h,F e){return cyl({p.x,p.z,p.y},r,h,e);}
static inline F cylx(V p,F r,F h,F e){return cyl({p.y,p.x,p.z},r,h,e);}
static inline F tor(V p,F R,F r){return hypotf(hypotf(p.x,p.z)-R,p.y)-r;}
static inline F torz(V p,F R,F r){return tor({p.x,p.z,p.y},R,r);}
// tapered tube around y from y0 (radius a) to y1 (radius b), oval by sz
static inline F skirt(V p,F y0,F a,F y1,F b,F sz,F th){F t=clampf((p.y-y0)/(y1-y0),0,1);F r=mixf(a,b,t);F d=hypotf(p.x,p.z/sz)-r;F v=std::max(y0-p.y,p.y-y1);F s=fabsf(d)-th;return hypotf(std::max(s,0.f),std::max(v,0.f))+std::min(std::max(s,v),0.f);}
struct Mat{V c;F spec,shin,emi;};
struct H{F d;int m;};
static inline void add(H&h,F d,int m){if(d<h.d){h.d=d;h.m=m;}}
