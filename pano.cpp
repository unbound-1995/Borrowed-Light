// The view all the way round each open land: 1608 x 64, one picture column per step of the camera. usage: pano land out.rgb
#include "sdf.h"
#include <thread>
#include <atomic>
static float hsh(int x,int y,int s){unsigned n=x*374761393u+y*668265263u+s*2246822519u;n=(n^(n>>13))*1274126177u;return((n^(n>>16))&0xFFFFFF)/16777215.f;}
static float vn(float x,float y,int s){int ix=floorf(x),iy=floorf(y);float fx=x-ix,fy=y-iy;fx=fx*fx*fx*(fx*(fx*6-15)+10);fy=fy*fy*fy*(fy*(fy*6-15)+10);return mixf(mixf(hsh(ix,iy,s),hsh(ix+1,iy,s),fx),mixf(hsh(ix,iy+1,s),hsh(ix+1,iy+1,s),fx),fy);}
static float fbm(float x,float y,int o,int s){float a=.5f,r=0,t=0;for(int i=0;i<o;i++){r+=a*vn(x,y,s+i);t+=a;float X=x*1.6f+y*1.2f,Y=-x*1.2f+y*1.6f;x=X+3.1f;y=Y+7.7f;a*=.5f;}return r/t;}
static float ridge(float x,float y,int o,int s){float a=.5f,r=0,t=0,w=1;for(int i=0;i<o;i++){float n=1-fabsf(2*vn(x,y,s+i)-1);n*=n*w;w=clampf(n*1.8f,0,1);r+=a*n;t+=a;float X=x*1.6f+y*1.2f,Y=-x*1.2f+y*1.6f;x=X+3.1f;y=Y+7.7f;a*=.52f;}return r/t;}
static float ss_(float a,float b,float x){x=clampf((x-a)/(b-a),0,1);return x*x*(3-2*x);}
static int L;
static float hgt(float x,float z,int o){float d=hypotf(x,z);float in=ss_(260,620,d);
  if(L==0){float a=fbm(x*.006f,z*.006f,3,5);float h=ss_(.45f,.8f,a)*95*(.75f+.5f*ridge(x*.02f,z*.02f,o,9))+18*fbm(x*.03f,z*.03f,o,3);return h*in-3;}
  if(L==1){float h=120*ss_(.35f,.75f,fbm(x*.0036f,z*.0036f,3,21))+16*fbm(x*.016f,z*.016f,o,22)+300*ss_(900,2000,d)*ridge(x*.0014f,z*.0014f,o,23);return (h-8)*in-2;}
  if(L==2){float h=ridge(x*.0030f,z*.0030f,o+1,41);float n=ss_(.2f,-.6f,z/d);return (h*(120+90*n)*(.35f+.75f*fbm(x*.0012f,z*.0012f,2,40))+22*fbm(x*.012f,z*.012f,o,42))*in-6;}
  float c=ridge(x*.006f,z*.006f,2,61);float j=vn(x*.03f,z*.03f,62);float b=floorf(c*6+j*1.2f)/6;float no=1-.78f*ss_(.72f,.97f,-z/(d+1));return (b*95+26*fabsf(vn(x*.05f,z*.05f,63)*2-1)*c)*in*no-4;}
struct Tower{float yaw,d,h,w;};// yaw in camera units (0 = north, 256 = west)
static const Tower tw[4][4]={{{500,900,330,17},{120,2300,420,20},{-190,2600,400,20},{0,0,0,0}},{{560,2400,560,26},{-250,1900,470,22},{230,2600,430,22},{0,0,0,0}},{{470,2500,300,18},{0,0,0,0},{0,0,0,0},{0,0,0,0}},{{0,1500,214,24},{0,0,0,0},{0,0,0,0},{0,0,0,0}}};
static const V haze[4]={{.30f,.115f,.062f},{.36f,.29f,.32f},{.10f,.17f,.33f},{.36f,.205f,.07f}},top[4]={{.022f,.014f,.035f},{.045f,.05f,.115f},{.012f,.02f,.075f},{.03f,.018f,.045f}};
static const V glow[4]={{1.f,.62f,.25f},{1.f,.80f,.48f},{1.f,.86f,.55f},{1.f,.78f,.35f}};
static V shade(float yaw,float e){ // e = height above the horizon / 256
  float a=yaw*6.2831853f/1024;V d{-sinf(a),0,-cosf(a)};float up=e;
  V hz=haze[L];float k=powf(clampf(1-up/.27f,0,1),L==2?1.7f:1.35f);V c=mix(top[L],hz,k);
  // clouds on a plane high above
  if(up>.004f){float t=1/(up+.035f);float cx=d.x*t,cz=d.z*t;
    if(L==2){ // a clear night: stars, a pale river of them, and a curtain of green light
      float q=a*160,r=up*160;for(int o=0;o<3;o++){float s=o==0?1.f:o==1?1.7f:2.9f;int ix=floorf(q*s),iy=floorf(r*s);float h=hsh(ix,iy,70+o);if(h>.982f-.012f*o){float fx=q*s-ix-.2f-.6f*hsh(ix,iy,80),fy=r*s-iy-.2f-.6f*hsh(ix,iy,81);float b=expf(-(fx*fx+fy*fy)*(o==0?9:7))*(o==0?1.5f:.9f)*(.4f+hsh(ix,iy,82));c=c+V{.85f,.92f,1.f}*(b*ss_(0,.05f,up));}}
      float mw=up-.13f-.09f*sinf(a+.8f);float m=expf(-mw*mw*420)*(.35f+.9f*fbm(a*9,up*30,4,90));c=c+V{.16f,.17f,.30f}*m;
      float y0=.075f+.035f*sinf(a*3+1.3f)+.018f*sinf(a*7);float v=up-y0;float cu=v>0?expf(-v*22)*ss_(0,.012f,v):0;cu*=(.35f+.65f*vn(a*46,0,95))*ss_(-.2f,.5f,cosf(a-.9f));c=c+V{.10f,.55f,.42f}*(cu*.85f)+V{.22f,.10f,.42f}*(cu*ss_(.03f,.13f,v)*.8f);
      float cl=ss_(.55f,.85f,fbm(cx*.55f,cz*.55f,5,33));c=mix(c,hz*.55f,cl*.55f*ss_(0,.03f,up)); }
    else{float w=fbm(cx*.5f+4,cz*.5f,3,30);float n=fbm(cx*.6f+w*1.6f,cz*.6f+w*1.2f,6,31);float n2=fbm(cx*.6f+w*1.6f+.10f,cz*.6f+w*1.2f-.12f,6,31);float cl=ss_(L==1?.44f:.40f,L==1?.70f:.78f,n);float li=clampf((n-n2)*5+.45f,0,1);
      V dark=L==0?V{.075f,.045f,.06f}:L==1?V{.085f,.08f,.145f}:V{.03f,.03f,.055f};V lite=L==0?V{.62f,.27f,.12f}:L==1?V{.60f,.47f,.44f}:V{.60f,.38f,.14f};V cc=mix(dark,lite,li*(.35f+.65f*k));c=mix(c,cc,cl*ss_(0,.05f,up)*.88f);}
    if(L==3){ // the Dusk, pouring out of the Lamp in ribbons
      float sa=yaw-1024*roundf(yaw/1024);for(int i=0;i<7;i++){float s=(i-3)*.9f+.4f;float x0=sa*.0061f;float cy=.215f+.028f*sinf(i*2.1f);float w=fabsf(x0)*.055f*(1+.3f*i)+.004f;float p=cy+fabsf(x0)*s*.035f+.022f*sinf(x0*7+i*1.7f)*fabsf(x0);float q=1-clampf(fabsf(up-p)/w,0,1);c=mix(c,V{.018f,.01f,.028f},q*q*(3-2*q)*.85f*ss_(3.1f,1.2f,fabsf(x0)));}}
  }
  auto tower=[&](const Tower&T,bool halo){float dy=yaw-T.yaw;dy-=1024*roundf(dy/1024);float X=dy*6.2831853f/1024*T.d*-1,Y=up*T.d;float top_=T.h;
    if(halo){float r=hypotf(X,(Y-top_)*1.05f)/T.h;float g=.040f/(r*r+.03f)+.10f/(r+.25f);float g2=g*(L==3?.85f:.55f);c=c+glow[L]*clampf(g2-.05f,0,1.6f)*(L==0&&T.d<1000?1.1f:.62f);if(L==3){float an=atan2f(Y-top_,X);float ry=powf(.5f+.5f*sinf(an*14),6)*expf(-r*2.2f);c=c+glow[L]*ry*.20f;}return;}
    float w=T.w*(1+.9f*powf(clampf(1-Y/top_,0,1),3));float fg=clampf(T.d/(L==3?3800.f:3300.f),0,.80f);bool in=fabsf(X)<w&&Y<top_;V b{.055f,.05f,.075f};
    float hw=T.w*1.75f,hh=T.w*1.5f;float Yh=Y-top_;bool ring=fabsf(X)<hw*1.15f&&(fabsf(Yh)<T.w*.20f||fabsf(Yh-hh*2)<T.w*.2f);bool lamp=hypotf(X/hw,(Yh-hh)/hh)<1;bool cap_=Yh>hh*2&&Yh<hh*3.1f&&fabsf(X)<hw*.9f*(1-(Yh-hh*2)/(hh*1.1f));
    if(in){float sh=.5f-.5f*X/w;V q=b+glow[L]*(.10f+.35f*powf(clampf(Y/top_,0,1),5));q=q*(.65f+.7f*sh);if(fmodf(Y,T.h*.11f)<T.h*.012f)q=q*1.9f;c=mix(q,hz,fg*(1-.45f*clampf(Y/top_,0,1)));}
    if(lamp)c=V{1.25f,1.1f,.75f};if(ring||cap_)c=mix(V{.10f,.075f,.07f},hz,fg*.6f);};
  for(int i=0;i<4;i++)if(tw[L][i].d>0)tower(tw[L][i],true);
  for(int i=0;i<4;i++)if(tw[L][i].d>0)tower(tw[L][i],false);
  // land: march the ray over the hills
  float cam=16,t=240;bool hit=false;float pt=t;for(int i=0;i<420&&t<3400;i++){float h=hgt(d.x*t,d.z*t,4);float y=cam+up*t;if(y<h){float lo=pt,hi=t;for(int j=0;j<10;j++){float m=(lo+hi)/2;if(cam+up*m<hgt(d.x*m,d.z*m,4))hi=m;else lo=m;}t=hi;hit=true;break;}pt=t;t+=std::max(2.0f,(y-h)*.45f+t*.0016f);}
  if(hit){float x=d.x*t,z=d.z*t,E=t*.0035f+.6f;float h=hgt(x,z,6);V N=norm(V{hgt(x-E,z,6)-hgt(x+E,z,6),2*E,hgt(x,z-E,6)-hgt(x,z+E,6)});
    // lit from the brightest Lamp
    float ta=tw[L][0].yaw*6.2831853f/1024;V Ld=norm(V{-sinf(ta),.42f,-cosf(ta)});float df=clampf(dot(N,Ld)*1.15f+.1f,0,1);float amb=.5f+.5f*N.y;V m;
    if(L==0){m=mix(V{.10f,.075f,.085f},V{.17f,.12f,.11f},fbm(x*.05f,z*.05f,4,8));}
    if(L==1){float f=fbm(x*.02f,z*.02f,4,25);m=mix(V{.13f,.14f,.15f},V{.36f,.27f,.12f},ss_(.42f,.58f,f));}
    if(L==2){float s=ss_(.45f,.75f,N.y+.18f*(fbm(x*.03f,z*.03f,4,45)-.5f));m=mix(V{.05f,.065f,.12f},V{.42f,.52f,.76f},s);}
    if(L==3){m=V{.065f,.05f,.085f};}
    V col=m*(glow[L]*(df*(L==2?.95f:1.25f))+mix(hz,top[L],.4f)*(amb*1.1f)+V{.10f,.11f,.15f});
    if(L==3){V R=d*-1+N*(2*dot(N,d));(void)R;float sp=powf(clampf(dot(N,norm(Ld-d)),0,1),18);col=col+glow[L]*(sp*1.3f);}
    if(L==0){float em=ss_(.62f,.74f,fbm(x*.045f,z*.045f,4,77))*ss_(60,8,h);col=col+V{.95f,.28f,.05f}*em*.8f;}
    float f=1-expf(-(t-200)/(L==2?2100.f:L==3?1500.f:L==1?1700.f:1300.f));f=clampf(f+.55f*powf(clampf(1-(up*256)/7.f,0,1),2),0,1);c=mix(col,hz,f);}
  else if(up<.02f)c=mix(c,hz,1-ss_(0,.02f,up));
  return c;}
int main(int n,char**v){L=atoi(v[1]);const int W=1608,Hh=64,S=3;std::vector<unsigned char>o(W*Hh*3);std::atomic<int>nx{0};auto job=[&]{for(int x;(x=nx++)<W;)for(int y=0;y<Hh;y++){V s{0,0,0};for(int i=0;i<S*S;i++){float X=x+(i%S+.5f)/S,Y=y+(i/S+.5f)/S;V c=shade((120-X)*1024/1608.f,(64-3-Y)/256.f);s=s+V{powf(clampf(c.x,0,1),.4545f),powf(clampf(c.y,0,1),.4545f),powf(clampf(c.z,0,1),.4545f)};}s=s*(1.f/(S*S));unsigned char*p=&o[(y*W+x)*3];p[0]=clampf(s.x,0,1)*255;p[1]=clampf(s.y,0,1)*255;p[2]=clampf(s.z,0,1)*255;}};std::vector<std::thread>T;for(int i=0;i<4;i++)T.emplace_back(job);for(auto&t:T)t.join();FILE*f=fopen(v[2],"wb");fwrite(o.data(),1,o.size(),f);fclose(f);}
