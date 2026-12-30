// Lights and draws the rooms. usage: rooms name ss outdir     (still pictures: rooms still:N ss outdir)
#include "sdf.h"
#include "people.h"
#include "collector.h"
#include "things.h"
#include "arch.h"
#include <thread>
#include <atomic>
#include <string>
#include <functional>
static const F PPM=24.6f,PIT=.62f;
struct Lt{V p;V c;F r;};
struct Room{std::string n;F W,D,top;int fm;std::vector<Ob> o;std::vector<Lt> l;V amb,key;V kd;std::function<F(F,F)> shape;V voidc;int seed;std::vector<std::pair<std::string,V>> mk;};
static Room R;
static std::vector<std::vector<int>> cells;static F cs0=1.f;static int cw,ch;
static F obR(const Ob&o){switch(o.id){case 300:return hypotf(hypotf(o.a+.4f,o.c+1.f),o.b*.5f+1.2f);case 301:return hypotf(o.a+.2f,o.b*.5f+.3f)+o.c;case 303:case 304:case 315:case 316:case 321:return o.a+.9f;case 307:return hypotf(o.a,1.1f);case 310:return hypotf(o.a,o.c)+.1f;case 314:return 3.2f;case 317:return o.a+.4f;case 318:return o.a+1.f;case 319:return hypotf(o.a+.8f,o.b*.6f)+o.c;case 322:return o.a*.6f+o.b+.3f;case 323:return 3.2f;case 324:return hypotf(o.a,o.c)+.5f;case 326:return 1.9f;case 327:return hypotf(hypotf(o.a,o.c),o.b*.5f)+.1f;case 328:return hypotf(o.a+.2f,o.b*.5f+.2f);case 329:return o.a+.6f;case 302:return 2.6f+o.b;case 312:return o.a+.5f;}return o.id>=300?1.6f:o.id>=100?(o.id==100?3.6f:thingR(o.id)):1.6f;}
static F obM(const Ob&o){switch(o.id){case 300:return o.b*.5f+.5f;case 301:case 319:case 327:case 328:return o.b*.5f;case 307:return .95f;case 314:return 1.9f;case 318:return .8f;case 322:return o.a*.5f;case 323:return 2.4f;case 326:return 1.6f;case 302:return o.b*.5f;case 303:case 304:return -.3f;case 317:case 316:case 313:case 309:return 0;case 310:return 0;}return o.id>=300?.6f:o.id>=100?(o.id==100?2.2f:thingM(o.id)):1.0f;}
static Boss BK;
static H evalO(const Ob&o,V p){V q=p-o.p;q=tmul(RY(o.yaw),q)*(1/o.s);H h;if(o.id>=300)h=gArch(o,q);else if(o.id==100)h=collector(BK,q);else if(o.id>=100)h=gT(o.id,o.pose,q);else h=person(*o.body,q);h.d*=o.s;return h;}
struct Hit{F d;int m,o;};
static Hit map(V p){Hit h{9,0,-1};F fl=p.y;if(R.shape){F s=R.shape(p.x,p.z);fl=std::max(std::max(p.y,s),-p.y-.35f);if(s>0&&p.y<=0)fl=std::max(fl,s);}h.d=fl;h.m=X_FLOOR;
 for(size_t i=0;i<R.o.size();i++){const Ob&o=R.o[i];F r=obR(o)*o.s;V c{o.p.x,o.p.y+obM(o)*o.s,o.p.z};V q=p-c;F d2=dot(q,q),lim=h.d+r;if(lim<=0||d2>lim*lim)continue;F bd=sqrtf(d2)-r;if(bd>.6f){if(bd<h.d){h.d=bd;h.m=X_BLACK;h.o=-2;}continue;}H g=evalO(o,p);if(g.d<h.d){h.d=g.d;h.m=g.m;h.o=i;}}
 return h;}
static F md(V p){return map(p).d;}
static V nrm(V p){const F e=.006f;F d1=md(p+V{e,-e,-e}),d2=md(p+V{-e,-e,e}),d3=md(p+V{-e,e,-e}),d4=md(p+V{e,e,e});return norm(V{d1-d2-d3+d4,-d1-d2+d3+d4,-d1+d2-d3+d4});}
static F shad(V p,V d,F L){F s=1,j=fmodf(sinf(dot(p,V{127.1f,311.7f,74.7f}))*43758.5f,1.f);F t=.04f+.05f*fabsf(j);for(int i=0;i<70&&t<L;i++){F h=md(p+d*t);s=std::min(s,10*h/t);if(s<.02f)return 0;t+=clampf(h*.6f,.02f,.30f);}s=clampf(s,0,1);return s*s*(3-2*s);}
static V floorCol(V p,F&sp){F x=p.x,z=p.z,f=fbm({x*2.4f,1,z*2.4f});V c;sp=.05f;auto cob=[&](F s,int a,int b,int j){F v=z*s;int r=floorf(v);F u=x*s*.62f+(r&1)*.5f+.12f*sinf(r*3.1f);int k=floorf(u);F fu=u-k,fv=v-r;F t=hash2(k,r+7);V q=mix(rgb(a),rgb(b),t*.7f+f*.3f);F e=std::min(std::min(fu,1-fu)*1.6f,std::min(fv,1-fv));F g=clampf((e-.03f)/.10f,0,1);return mix(rgb(j),q*(.90f+.35f*std::min(e,.3f)),g);};
 switch(R.fm){
 case 0:c=cob(2.9f,0x66626C,0x8C8890,0x4A4854);{F w=clampf((noise3({x*.6f,2,z*.6f})-.55f)*4,0,1);c=mix(c,c*V{.62f,.70f,.92f},w);sp=.05f+.7f*w;}break; // street
 case 1:{F u=x*2.6f;int k=floorf(u);F v=z*.55f+hash2(k,1)*3;int r=floorf(v);c=mix(rgb(0x6A4630),rgb(0x946646),hash2(k,r)*.7f+.3f*f)*(.9f+.12f*sinf(z*60+hash2(k,r)*9+noise3({x*9,0,z*3})*5));if(u-k<.05f||v-r<.012f)c=c*.4f;break;} // boards
 case 2:{F u=fmodf(x+40,1.f),v=fmodf(z+40,1.f);c=mix(rgb(0x4C5666),rgb(0x6A7486),f);if(noise3({x*1.7f,1,z*1.7f})>.62f)c=mix(c,rgb(0x7E4A34),.6f);if(u<.035f||v<.035f)c=c*.45f;F a=fmodf(x*6+z*6+90,1.f),b=fmodf(x*6-z*6+90,1.f);if(((int)floorf(x*3)+(int)floorf(z*3))&1?a<.22f:b<.22f)c=c*1.25f;sp=.35f;break;} // plates
 case 3:c=mix(rgb(0x5A4A3E),rgb(0x86705A),f);if(noise3({x*9,3,z*9})>.78f)c=c*.72f;if(noise3({x*.8f,5,z*.8f})>.62f)c=mix(c,rgb(0x6E7040),.5f);break; // earth
 case 4:c=mix(rgb(0x3C4854),rgb(0x64727C),f);{F g=noise3({x*.6f,2,z*.6f});if(g>.56f)c=mix(c,rgb(0x2E8C7C),clampf((g-.56f)*5,0,.8f)*(.6f+.6f*noise3({x*8,0,z*8})));}break; // cave
 case 5:{int k=floorf(x*.8f),r=floorf(z*.8f);F u=x*.8f-k,v=z*.8f-r;c=((k+r)&1)?mix(rgb(0xE8E0D0),rgb(0xF8F4EA),f):mix(rgb(0xD0B684),rgb(0xE8D2A0),f);if(u<.02f||v<.02f)c=rgb(0xA88C5C);sp=.5f;break;} // marble
 case 6:{F u=fmodf(x+40,1.2f)/1.2f,v=fmodf(z+40,1.2f)/1.2f;c=mix(rgb(0x1E1C2A),rgb(0x34324A),f);sp=.8f;F e=std::min(std::min(u,1-u),std::min(v,1-v));if(e<.018f)c=rgb(0xC89038);break;} // black glass
 case 7:c=mix(rgb(0x3E7A3C),rgb(0x7CB454),noise3({x*6,1,z*6})*.6f+f*.4f);{F e=fabsf(x-R.W*.5f+.8f*sinf(z*.35f));if(e<1.5f){int k=floorf(x*1.6f),r=floorf(z*1.6f);c=mix(rgb(0xD8C49C),rgb(0xF0E2C0),hash2(k,r));if(fmodf(x*1.6f+80,1)<.05f||fmodf(z*1.6f+80,1)<.05f)c=rgb(0xA08858);}}break; // garden
 default:c={.3f,.3f,.3f};}
 return c;}
struct Sh{V c;F key;bool hit;};
static Sh trace(V o,V d,F tmax,bool still){F t=0;Hit h{0,0,-1};bool hit=false;for(int i=0;i<200&&t<tmax;i++){h=map(o+d*t);if(h.d<.0035f){hit=true;break;}t+=h.d*.9f;}if(!hit)return{{0,0,0},0,false};
 V p=o+d*t,n=nrm(p);Mat m;if(h.m==X_FLOOR&&h.o==-1){F sp;V c=floorCol(p,sp);if(n.y<.6f)c=rgb(0x4A4038)*(.6f+.4f*fbm(p*3.f));m={c,sp,24,0};}else if(h.o<0)m={{0,0,0},0,1,0};else{const Ob&b=R.o[h.o];V q=tmul(RY(b.yaw),p-b.p)*(1/b.s);if(b.id<100)m=paintPerson(h.m,q,*b.body);else if(b.id==100)m=paintBoss(h.m,q,BK);else if(h.m>=40)m=paintX(h.m,q,p,tmul(RY(b.yaw),n));else m=paintT(b.id,h.m,q);}
 F ao=0,w=1;for(int i=1;i<=5;i++){F e=.09f*i;ao+=(e-md(p+n*e))*w;w*=.72f;}ao=clampf(1-ao*1.5f,.12f,1);
 V col=m.c*(R.amb*(.55f+.45f*n.y)*ao);{F k=std::max(dot(n,R.kd),0.f);if(k>0&&R.key.x+R.key.y>0.01f)k*=shad(p+n*.02f,R.kd,14);col=col+m.c*R.key*k;V hv=norm(R.kd-d);col=col+R.key*(powf(std::max(dot(n,hv),0.f),m.shin)*m.spec*k);}
 for(auto&l:R.l){V v=l.p-p;F L=len(v);if(L>l.r)continue;v=v*(1/L);F k=dot(n,v);k=k*.75f+.25f*(k>0);if(k<=0)continue;F a=1-L/l.r;a=a*a*(1/(1+L*L*.10f));if(a*(l.c.x+l.c.y)<.004f)continue;F s=shad(p+n*.03f,v,L-.25f);col=col+m.c*l.c*(k*a*s);V hv=norm(v-d);col=col+l.c*(powf(std::max(dot(n,hv),0.f),m.shin)*m.spec*a*s*.8f);}
 col=mix(col,m.c*1.5f,m.emi);F key=p.y>.06f?p.z:0;(void)still;return{col,key,true};}
static F tone(F x){x=std::max(x,0.f);x=x*(1+x*.12f)/(1+x*.62f);return powf(clampf(x,0,1),.4545f);}
#include "scenes.h"
int main(int c,char**v){BK=bossPose(0);std::string nm=v[1];int ss=atoi(v[2]);std::string out=v[3];
 if(nm.rfind("still:",0)==0){renderStill(atoi(nm.c_str()+6),ss,out);return 0;}
 makeRoom(nm);F sp=sinf(PIT),cp=cosf(PIT);int W=((int)(R.W*PPM)+7)/8*8,oy=(int)(R.top*cp*PPM),Hh=((int)(oy+R.D*sp*PPM)+7)/8*8;std::vector<unsigned char>rgbv(W*Hh*3),key(W*Hh);std::atomic<int>nx{0};
 auto job=[&]{for(int y;(y=nx++)<Hh;)for(int x=0;x<W;x++){V s{0,0,0};F kk=0;int kn=0;for(int a=0;a<ss*ss;a++){F px=(x+(a%ss+.5f)/ss)/PPM,vz=(y+(a/ss+.5f)/ss-oy)/(PPM*sp);V d{0,-sp,-cp};V o=V{px,0,vz}-d*(R.top/sp+2);Sh h=trace(o,d,R.top/sp+R.D/cp+12,false);V q=h.hit?h.c:R.voidc*(.6f+.8f*fbm({px*.8f,3,vz*.8f}));s=s+V{tone(q.x),tone(q.y),tone(q.z)};if(h.hit){kk+=h.key;kn+=h.key>0;}}
   F n=ss*ss;unsigned char*q=&rgbv[(y*W+x)*3];q[0]=s.x/n*255;q[1]=s.y/n*255;q[2]=s.z/n*255;key[y*W+x]=kn*2>n?(int)clampf(kk/kn*8+1,1,255):0;}};
 std::thread A(job),B(job);A.join();B.join();
 // where feet can go, and how bright it is there: four cells to a metre
 int gw=(int)(R.W*4),gh=(int)(R.D*4);std::vector<unsigned char>wk(gw*gh),lg(gw*gh);for(int j=0;j<gh;j++)for(int i=0;i<gw;i++){F x=(i+.5f)/4,z=(j+.5f)/4;bool ok=x>.3f&&z>.3f&&x<R.W-.3f&&z<R.D-.15f;if(R.shape&&R.shape(x,z)>-.22f)ok=false;for(F y:{.35f,.8f,1.3f}){Hit h=map({x,y,z});if(h.o==-2)continue;if(h.o>=0&&h.d<.2f)ok=false;if(h.m!=X_FLOOR&&h.o>=0&&h.d<.2f)ok=false;}wk[j*gw+i]=ok;
   V p{x,1.f,z};V c=R.amb*.8f+R.key*(.6f*shad(p,R.kd,12));for(auto&l:R.l){V q=l.p-p;F L=len(q);if(L<l.r){F a=1-L/l.r;a=a*a/(1+L*L*.10f);c=c+l.c*(a*(.3f+.7f*shad(p,q*(1/L),L-.3f)));}}lg[j*gw+i]=clampf(tone((c.x+c.y+c.z)*.33f*.5f)*255,0,255);}
 auto wr=[&](const char*e,const void*d,size_t n){FILE*f=fopen((out+"/"+nm+e).c_str(),"wb");fwrite(d,1,n,f);fclose(f);};int hd[6]={W,Hh,oy,gw,gh,(int)R.mk.size()};wr(".hdr",hd,sizeof hd);wr(".rgb",rgbv.data(),rgbv.size());wr(".key",key.data(),key.size());wr(".walk",wk.data(),wk.size());wr(".light",lg.data(),lg.size());FILE*f=fopen((out+"/"+nm+".mk").c_str(),"w");for(auto&m:R.mk)fprintf(f,"%s %f %f\n",m.first.c_str(),m.second.x,m.second.z);fclose(f);printf("%s %dx%d\n",nm.c_str(),W,Hh);}
