// Renders the original "Borrowed Light" models. usage: render who frame yawdeg W H ppm cy ss out.rgba [n yaw0 step]
#include "sdf.h"
#include "people.h"
#include "collector.h"
#include "things.h"
#include <thread>
#include <string>
#include <atomic>
struct Scene{int who,f;Body b;Boss k;};
static thread_local const Scene*S;
static H map(V p){return S->who==100?collector(S->k,p):S->who>100?gT(S->who,S->f,p):person(S->b,p);}
static F md(V p){return map(p).d;}
static V nrm(V p){const F e=.004f;F d1=md(p+V{e,-e,-e}),d2=md(p+V{-e,-e,e}),d3=md(p+V{-e,e,-e}),d4=md(p+V{e,e,e});return norm(V{d1-d2-d3+d4,-d1-d2+d3+d4,-d1+d2-d3+d4});}
// which part of a hero a point belongs to, so that each part can be given another color: 1 skin 2 hair 3 coat 4 trim 5 trousers 6 light 7 leather and metal
static V lin(int h){auto g=[](int v){return powf(v/255.f,2.2f);};return{g(h>>16&255),g(h>>8&255),g(h&255)};}
static int groupOf(int who,int m,V c){if(who==110){return m==T_IRON||m==T_DARK?3:m==T_BRASS?4:m==T_GLASS||m==T_GLOW||m==T_FIRE?6:7;}
  int w=who>=20?0:who;switch(m){case SKIN:return 1;case HEAD:{V k=lin(w==0?0xE0AC86:w==1?0xEBC3A4:w==2?0xC98E66:0x9FA6C4);return len(c-k)<.02f?1:7;}case HAIR:case BEARD:return 2;case CLOTH:case GOLD:return 4;case PANTS:return 5;case GLOW:case COIL:return 6;case COATIN:return 3;
    case COAT:{static const int cc[]={0x9C4C40,0x4456A8,0x4E7A48,0x46445C};V b=lin(who>=20?cc[who-20]:who==1?0x1F7F86:who==2?0x5F6B3A:0x2F4668);F q=dot(b,c)/(len(b)*len(c)+1e-6f);return q>.985f?3:(who==2||who==1||who==4)?4:len(c-lin(0x6B5A48))<.02f||len(c-lin(0x5E6E80))<.02f?3:4;}}return 7;}
int main(int c,char**v){const bool MAT=getenv("MAT");const F PITCH=getenv("PIT")?atof(getenv("PIT")):.30f;
  int who=atoi(v[1]),fr=atoi(v[2]);F yaw0=atof(v[3]);int W=atoi(v[4]),Hh=atoi(v[5]);F ppm=atof(v[6]),cy=atof(v[7]);int ss=atoi(v[8]);
  int n=c>10?atoi(v[10]):1;F step=c>11?atof(v[11]):0;
  F R=who==100?3.6f:who>100?thingR(who):1.75f,mid=who==100?2.2f:who>100?thingM(who):.95f;bool big=who>=100&&who<105;
  Scene sc;sc.who=who;sc.f=fr;tt=fr*1.5f;if(who==100)sc.k=bossPose(fr);else if(who<100)sc.b=makeBody(who,fr);
  std::vector<unsigned char>out((size_t)W*Hh*4*n),grp(MAT?(size_t)W*Hh*n:0);
  std::atomic<int>next{0};
  auto job=[&]{S=&sc;for(int row;(row=next++)<Hh*n;){int k=row/Hh,y=row%Hh;F a=(yaw0+k*step)*3.14159265f/180,pit=PITCH;
    V fwd{-sinf(a)*cosf(pit),-sinf(pit),-cosf(a)*cosf(pit)};V rt{cosf(a),0,-sinf(a)};V up=cross(rt,fwd);
    // light fixed to the world, a cool rim that follows the view
    V L=norm(V{-.45f,.8f,.55f});V camL=norm(up*.6f-fwd*.6f-rt*.5f);L=norm(L*.45f+camL*.55f);
    for(int x=0;x<W;x++){V sum{0,0,0};F cov=0;int gc[8]={0};for(int s=0;s<ss*ss;s++){F px=(x+(s%ss+.5f)/ss-W*.5f)/ppm,py=(Hh*.5f-(y+(s/ss+.5f)/ss))/ppm;
      V o=V{0,cy,0}+rt*px+up*py-fwd*8.f;
      // bounding ball
      V oc=o-V{0,mid,0};F b=dot(oc,fwd),q=b*b-dot(oc,oc)+R*R;if(q<0)continue;F t=-b-sqrtf(q),t1=-b+sqrtf(q);H h{0,0};bool hit=false;
      for(int i=0;i<110&&t<t1;i++){h=map(o+fwd*t);if(h.d<.0022f){hit=true;break;}t+=h.d*.85f;}
      if(!hit)continue;V p=o+fwd*t,N=nrm(p);Mat m=who==100?paintBoss(h.m,p,sc.k):who>100?paintT(who,h.m,p):paintPerson(h.m,p,sc.b);
      if(MAT)gc[groupOf(who,h.m,m.c)]++;
      F ao=0,w=1;for(int i=1;i<=4;i++){F e=.045f*i*(big?1.8f:1);ao+=(e-md(p+N*e))*w;w*=.65f;}ao=clampf(1-ao*(big?2.6f:4.5f),.22f,1);
      F sh=1,st=.03f;for(int i=0;i<22&&st<2.5f;i++){F d=md(p+N*.012f+L*st);sh=std::min(sh,9*d/st);if(sh<.02f)break;st+=clampf(d,.03f,.25f);}sh=clampf(sh,0,1);
      F df=std::max(dot(N,L),0.f)*sh;F hemi=.5f+.5f*N.y;V Hf=norm(L-fwd);F sp=powf(std::max(dot(N,Hf),0.f),m.shin)*m.spec*sh;
      F fres=powf(clampf(1+dot(N,fwd),0,1),2.6f);F rim=fres*clampf(dot(N,rt)*.8f+.5f+N.y*.3f,0,1);
      V col=m.c*(V{1.62f,1.48f,1.26f}*df+(V{.50f,.56f,.74f}*hemi+V{.24f,.19f,.18f})*ao)+V{1,.95f,.85f}*sp+V{.35f,.5f,.8f}*(rim*.8f*ao);
      col=mix(col,m.c*1.25f,m.emi);
      sum=sum+V{powf(clampf(col.x,0,1.2f),.4545f),powf(clampf(col.y,0,1.2f),.4545f),powf(clampf(col.z,0,1.2f),.4545f)};cov+=1;}
      unsigned char*d=&out[((size_t)row*W+x)*4];if(cov>0){d[0]=clampf(sum.x/cov,0,1)*255;d[1]=clampf(sum.y/cov,0,1)*255;d[2]=clampf(sum.z/cov,0,1)*255;}d[3]=cov/(ss*ss)*255;if(MAT){int b=0;for(int k=1;k<8;k++)if(gc[k]>gc[b])b=k;grp[(size_t)row*W+x]=b;}}}};
  std::thread A(job),B(job);A.join();B.join();
  FILE*f=fopen(v[9],"wb");fwrite(out.data(),1,out.size(),f);fclose(f);if(MAT){f=fopen((std::string(v[9])+".mat").c_str(),"wb");fwrite(grp.data(),1,grp.size(),f);fclose(f);}}
