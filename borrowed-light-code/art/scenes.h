#pragma once
static Ob&put(int id,F x,F z,F yaw=0,F a=1,F b=1,F c=1,int st=0,F d=0,F y=0,F s=1,int pose=0){R.o.push_back({id,{x,y,z},yaw,s,a,b,c,d,st,nullptr,pose});return R.o.back();}
static void bld(F x,F z,F w,F h,F d,int st,F door,int seed,F yaw=0){put(300,x,z,yaw,w,h,d,st,door,0,1,seed);}
static void lamp(F x,F y,F z,F r=7,F g=1,int col=0){static const V C[]={{3.4f,2.1f,.95f},{2.6f,2.4f,2.1f},{.5f,2.2f,1.9f},{3.6f,1.2f,.35f},{.9f,1.2f,2.6f},{2.6f,.6f,2.8f}};R.l.push_back({{x,y,z},C[col]*g,r});}
static void post(F x,F z,F yaw=0){put(200,x,z,yaw);F c=cosf(yaw),s=sinf(yaw);lamp(x+.34f*c,2.0f,z-.34f*s+.05f,8.5f,1.25f);}
static void mk(const char*n,F x,F z){R.mk.push_back({n,{x,0,z}});}
static void who(int w,int f,F x,F z,F yaw,F y=0,F s=1){R.o.push_back({w,{x,y,z},yaw,s,0,0,0,0,0,new Body(makeBody(w,f)),f});}
static void base(F W,F D,F top,int fm,V amb,V key,V voidc){R.W=W;R.D=D;R.top=top;R.fm=fm;R.amb=amb;R.key=key;R.kd=norm({-.45f,.8f,.42f});R.voidc=voidc;R.shape=nullptr;}
static void makeRoom(const std::string&n){R.n=n;
 if(n=="STREET"){ // the street where Caelum lives
  base(24,13,7.6f,0,{.34f,.36f,.56f},{.20f,.20f,.34f},{.012f,.012f,.03f});R.shape=[](F x,F z){return .9f-z;};
  for(int k=0;k<7;k++)bld(1.2f+k*3.7f,-3.2f-.6f*(k%3),1.75f,7.5f+1.5f*hash2(k,3),1.2f,((k*5)%3)|32|(k&1?4:0)|(k%3==1?128:0),0,60+k);
  bld(2.6f,2.2f,2.5f,4.3f,1.6f,0|4|16,.9f,3);bld(7.6f,1.9f,2.3f,5.9f,1.5f,1|8,-.8f,5);bld(12.7f,2.2f,2.6f,4.2f,1.6f,2|4|64,.2f,8);bld(17.6f,1.9f,2.2f,6.1f,1.5f,0|8|16,.7f,11);bld(22.2f,2.3f,2.2f,4.2f,1.7f,1|4,-.6f,14);
  bld(1.0f,8.6f,1.0f,2.6f,1.8f,3|32,0,21);
  post(5.1f,4.4f);post(15.2f,4.4f,3.14f);post(20.2f,9.6f,3.14f);put(303,10.2f,4.6f,0,5,1,1,8,0,4.3f);put(304,17,4.3f,.1f,2.6f,1,1,0,0,3.6f);put(304,5.2f,6.0f,-.2f,3.0f,1,1,0,0,4.4f);
  put(305,10.2f,3.9f);put(305,10.75f,4.2f);put(205,19.9f,4.2f,.3f);put(312,8.6f,4.1f,0,.8f,1,1,1);put(222,3.6f,9.3f,.6f);put(313,12.9f,4.2f,0,.55f,1,1,0,0,2.55f);put(206,21.2f,4.3f);
  put(315,12,12.4f,0,11.5f);put(305,18.2f,10.9f);put(205,14.6f,11.3f,-.3f);put(312,7.4f,10.6f,3.14f,.8f,1,1,1);for(F x:{1.4f,6.0f,13.0f,16.4f})lamp(x+1.2f,1.4f,4.6f,4.5f,.8f);
  mk("home",3.5f,4.5f);mk("orso",12.9f,4.7f);mk("w",.7f,11.2f);mk("e",23.4f,7.2f);mk("a",9.2f,7.4f);mk("b",17.4f,7.8f);mk("c",6.5f,8.6f);mk("d",19.6f,5.8f);}
 else if(n=="SQUARE"){ // the square: the meter house, the market, and the lift up to the Ninth Lamp
  base(26,17,8.0f,0,{.36f,.37f,.55f},{.22f,.21f,.34f},{.012f,.012f,.03f});R.shape=[](F x,F z){return .9f-z;};
  for(int k=0;k<6;k++)bld(1.6f+k*3.6f,-3.4f-.7f*(k%2),1.7f,8.f+1.4f*hash2(k,8),1.2f,((k*7+1)%3)|32|(k&1?0:4),0,80+k);
  put(314,13,2.2f);bld(4.2f,2.0f,2.7f,6.0f,1.6f,0|8|16,-.8f,31);bld(8.9f,1.5f,1.7f,4.4f,1.2f,1|4,.3f,33);bld(17.6f,1.6f,2.0f,5.2f,1.3f,2|8,-.6f,37);
  put(328,23.0f,2.6f,0,1.9f,9,1);put(319,23.0f,4.7f,0,1.0f,3.4f,.45f,2);lamp(23,2.2f,5.6f,5,.9f,1);put(316,20.2f,.9f,0,1.6f,.16f,1,1,0,3.2f);
  put(318,13,9.0f,0,1.5f);lamp(13,1.9f,9.4f,8,1.1f,1);put(204,5.4f,8.2f,.25f);put(204,4.2f,12.4f,.1f);lamp(5.4f,1.6f,9.2f,6,1.1f);lamp(4.4f,1.6f,13.3f,6,1.1f);put(205,2.0f,9.4f);put(305,7.4f,7.6f);put(305,7.9f,8.0f);put(205,1.8f,14.0f,.5f);
  post(9.4f,5.0f);post(17.6f,5.0f,3.14f);post(9.0f,13.6f);post(18.6f,13.2f,3.14f);put(312,13,12.3f,3.14f,.9f,1,1,1);put(312,17.2f,9.0f,-1.57f,.8f,1,1,1);put(303,13,5.4f,0,4.6f,1,1,8,0,4.6f);
  bld(24.9f,10.6f,1.1f,3.4f,1.7f,3|32,0,41);put(222,21.4f,10.2f,-.4f);put(315,7.0f,16.4f,0,6.3f);put(315,21.2f,16.4f,0,4.4f);put(205,22.6f,14.6f);put(306+0,0,0);R.o.pop_back();
  lamp(13,2.2f,3.7f,6.5f,1.2f);lamp(4,1.3f,4.6f,4,.7f);lamp(18,1.3f,4.0f,4,.7f);
  mk("w",.6f,10.8f);mk("lift",23.0f,6.0f);mk("meter",13,4.3f);mk("stall",5.6f,9.6f);mk("stall2",4.4f,13.8f);mk("a",10.2f,7.4f);mk("b",16.6f,11.0f);mk("c",19.6f,7.2f);mk("s",14.9f,16.2f);mk("fount",13,11.4f);mk("d",8.8f,10.6f);}
 else if(n=="HOME"){base(10.4f,8.0f,3.4f,1,{.26f,.22f,.26f},{0,0,0},{.004f,.004f,.008f});
  put(301,5.2f,.15f,0,5.1f,3.0f,.12f,1);put(301,.12f,4.0f,1.5708f,3.9f,3.0f,.12f,1);put(301,10.28f,4.0f,1.5708f,3.9f,3.0f,.12f,1);
  put(309,3.0f,.30f,0,1,1,1,1,0,1.65f);R.l.push_back({{3.0f,1.7f,1.0f},{.7f,.9f,1.7f},4.5f});put(308,6.0f,.72f);lamp(6.0f,.7f,1.7f,4.5f,.9f,3);put(307,8.2f,.50f,0,.9f,1,1,1);put(307,.48f,3.0f,1.5708f,.8f);
  put(306,1.6f,1.6f);put(306,9.2f,4.4f,0,1,1,1,1);put(219,4.6f,3.4f,0,1,1,1,0,0,0,1.05f);lamp(4.6f,1.55f,3.4f,8.5f,1.35f);put(310,4.6f,3.5f,0,1.7f,1,1.3f);put(312,4.6f,4.75f,0,.45f);put(312,3.35f,3.4f,1.5708f,.4f);put(205,.95f,5.9f,.2f,1,1,1,0,0,0,.75f);put(305,8.7f,1.5f,0,1,1,1,0,0,0,.8f);
  mk("door",5.2f,7.5f);mk("mira",3.0f,1.7f);mk("table",4.6f,4.55f);mk("bed",2.7f,1.9f);mk("mbed",8.2f,4.9f);mk("start",3.0f,2.6f);mk("stove",6.0f,1.75f);mk("shelf",7.9f,1.3f);}
#include "scenes2.h"
}
static void makeRoom(const std::string&);

struct Cam{V e,t;F f;};static Cam SC;static int SK;static F SH=1.2f,SF=40;static V SHZ;
static V skyc(V d){F y=d.y,a=atan2f(d.x,-d.z);F cl=fbm({a*3.f,y*9.f,1.f}),c2=fbm({a*7.f+3,y*22.f,4.f});V c;
 switch(SK){
 case 0:{V sd=norm(V{.05f,.085f,-1});F k=dot(d,sd);c=mix(V{2.2f,.95f,.30f},V{.55f,.22f,.36f},clampf(y*3.2f,0,1));c=mix(c,V{.13f,.12f,.30f},clampf(y*2.2f-.45f,0,1));c=c+V{2.6f,1.6f,.6f}*powf(clampf(k,0,1),60);if(k>.9925f)c=V{7,5.4f,3.2f};c=mix(c,V{2.4f,1.0f,.5f},clampf((cl-.52f)*5,0,.6f)*clampf(1-y*2,0,1));return c;}
 case 1:{V sd=norm(V{.05f,.16f,-1});F k=dot(d,sd);c=mix(V{.30f,.16f,.16f},V{.03f,.025f,.06f},clampf(y*3,0,1));if(k>.9935f)c=V{.75f,.26f,.14f};F s=clampf((cl*.6f+c2*.5f-.36f)*3.4f,0,1);return mix(c,V{.035f,.03f,.055f},s*.93f);}
 case 2:c=mix(V{.10f,.07f,.16f},V{.012f,.012f,.035f},clampf(y*2.4f,0,1));return c*(.6f+.9f*cl);
 case 3:{c=mix(V{.40f,.20f,.14f},V{.03f,.025f,.07f},clampf(y*2.0f,0,1));return c*(.5f+cl);}
 case 4:{V sd=norm(V{.0f,.13f,-1});F k=dot(d,sd);c=mix(V{2.8f,1.7f,.75f},V{.55f,.75f,1.3f},clampf(y*2.4f,0,1));c=c+V{3.f,2.2f,1.1f}*powf(clampf(k,0,1),40);if(k>.988f)c=V{8,7,4.6f};return mix(c,V{3.0f,2.0f,1.4f},clampf((c2-.5f)*4,0,.5f));}
 case 5:{c=mix(V{.05f,.05f,.13f},V{.010f,.010f,.03f},clampf(y*2,0,1));c=c*(.6f+.8f*cl);F sx=floorf(a*60),sy=floorf(y*60);if(hash2((int)sx,(int)sy)>.975f){F fx=a*60-sx-.5f,fy=y*60-sy-.5f;c=c+V{1.2f,1.3f,1.6f}*clampf(1-(fx*fx+fy*fy)*9,0,1);}return c;}}
 return{0,0,0};}
static void still(int n){R=Room();BK=bossPose(0);R.n="still";SF=60;SHZ={.02f,.02f,.05f};auto tree=[&](F x,F z,F s,bool d){put(d?208:326,x,z,x*3,1,1,1,0,0,0,s);};
 if(n==0||n==1){base(60,60,8,n?3:7,n?V{.16f,.12f,.18f}:V{.42f,.30f,.34f},n?V{.22f,.10f,.08f}:V{2.4f,1.35f,.65f},{0,0,0});R.kd=norm(V{.1f,.30f,-1});SK=n;R.W=1000;
  who(7,0,-.55f,0,3.14f-.15f);who(5,0,.42f,.1f,3.14f+.25f,0,.66f);for(F x:{-6.f,-8.5f,7.f,10.f,-13.f,14.f})tree(x,-6-fabsf(x)*.8f,n?1.7f:1.5f,n);bld(5.0f,-9,2.2f,2.4f,1.5f,2|(n?0:4),.5f,5);for(int k=0;k<34;k++)put(218,-7.f+(k%12)*1.25f+hash2(k,1)*.7f,-2.2f-(k/12)*1.5f,k,1,1,1,0,0,0,.9f);put(315,-4,-1.4f,0,2.6f);
  SC={{0,1.35f,6.4f},{0,1.55f,-10},1.35f};SHZ=n?V{.12f,.07f,.09f}:V{1.4f,.62f,.30f};SF=n?34:70;}
 else if(n==2){base(60,60,8,6,{.13f,.12f,.20f},{.03f,.03f,.06f},{0,0,0});R.fm=2;SK=2;for(int k=0;k<5;k++){F x=k&1?6.5f+k*2.2f:-5.f-k*2.6f,z=-7.f-k*8.f;put(328,x,z,0,1.3f,9,1);put(317,x,z,0,2.7f,1,1,0,0,11.6f);R.l.push_back({{x,9.f,z+4.5f},{5.f,3.4f,1.6f},24});for(int g=-1;g<=1;g+=2)put(316,x+g*2.6f,z+.5f,0,1.4f,.2f,1,1,0,6);}for(int k=0;k<16;k++)bld(-20.f+k*2.7f,-13.f-7*hash2(k,2),1.3f,3.f+4*hash2(k,5),1.3f,(k%3)|32|(k&1?4:0),0,k+9);who(7,0,-1.2f,1.0f,3.14f);who(8,0,.2f,.8f,3.3f);who(5,0,1.1f,1.1f,3.0f,0,.66f);who(6,0,2.3f,.4f,2.9f);
  SC={{0,1.5f,7.0f},{0,4.6f,-10},1.15f};SHZ={.09f,.06f,.12f};SF=42;}
 else if(n==3){base(60,60,8,0,{.18f,.18f,.32f},{.06f,.05f,.08f},{0,0,0});SK=3;put(327,0,-15,0,40,8,3,1);for(int k=-4;k<=4;k++){put(215,k*3.2f,-12.6f,0,1,1,1,0,0,8,1.9f);if(k)put(326,k*3.2f+1.6f,-14,k,1,1,1,1,0,8,1.3f);}put(317,0,-19,0,4.4f,1,1,0,0,15.5f);R.l.push_back({{0,14,-11},{9,7,4},30});for(int k=0;k<8;k++)bld(-11.f+k*3.1f,-8.f-1.2f*(k%2),1.45f,3.6f+1.6f*hash2(k,4),1.4f,(k%3)|32|(k==2?4:0),0,k+31);
  who(8,17,-2.0f,.6f,1.7f);who(6,19,.0f,.0f,1.5f);who(12,0,2.4f,-.8f,-.5f);put(200,-3.6f,-1.5f);lamp(-3.3f,2,-1.2f,6,.35f);put(222,3.6f,-2,.5f);SC={{0,1.3f,7.4f},{0,5.0f,-10},1.05f};SHZ={.10f,.06f,.08f};SF=46;}
 else if(n==4){base(60,60,8,0,{.24f,.24f,.38f},{.05f,.05f,.10f},{0,0,0});SK=2;put(314,0,-3.4f);lamp(0,2.3f,-1.7f,8,1.7f);bld(-5.4f,-3.8f,2.4f,5.4f,1.6f,0|8,-.8f,31);bld(5.4f,-3.8f,2.4f,6.2f,1.6f,2|8,.6f,37);int w[6]={6,7,8,5,6,7};for(int k=0;k<6;k++)who(w[k],k&1?0:2,.4f+.16f*k+k*.55f,-1.2f+k*.72f,3.14f+.12f*k,0,w[k]==5?.7f:1);post(-3.4f,-1.2f);who(9,0,-1.9f,-1.6f,.5f);put(303,0,-1.6f,0,4.6f,1,1,8,0,4.6f);SC={{-2.6f,1.75f,5.2f},{.9f,1.35f,-3},1.45f};SHZ={.05f,.04f,.09f};SF=30;}
 else if(n==5||n==7){base(60,60,8,2,{.17f,.17f,.30f},{.08f,.08f,.14f},{0,0,0});SK=n==7?3:2;R.shape=[](F x,F z){return std::max(fabsf(x-.5f)-9.f,fabsf(z)-1.5f);};put(315,0,-1.25f,0,9,1,1,1);
  if(n==5){put(328,-4.2f,-4.4f,0,1.6f,5,1,0,0,-3);put(317,-4.2f,-4.4f,0,3.4f,1,1,0,0,5.2f);R.l.push_back({{-3.2f,4.4f,-.6f},{6,4.4f,2.4f},14});who(0,17,1.0f,.2f,-1.2f);put(200,5.4f,-.8f);SC={{2.4f,.75f,5.2f},{-.6f,2.3f,-3},1.25f};}
  else{who(0,0,0,.1f,3.14f);R.l.push_back({{1.4f,2.6f,1.9f},{3.2f,2.6f,1.7f},7});for(int k=0;k<44;k++)bld(-34.f+(k%22)*3.2f+hash2(k,1),-17.f-(k/22)*8.f-4*hash2(k,2),1.4f,0.2f+5*hash2(k,5),1.4f,(k%3)|32|4,0,k+9,0);for(auto&o:R.o)if(o.id==300)o.p.y=-5.5f;for(int k=0;k<4;k++){F x=-15.f+k*10,z=-34.f-6*(k&1);put(328,x,z,0,.8f,9,1,0,0,-8);put(317,x,z,0,1.9f,1,1,0,0,2.6f);}SC={{0,1.9f,5.8f},{0,2.15f,-10},1.35f};}
  SHZ={.05f,.04f,.10f};SF=n==7?60:40;}
 else if(n==6){makeRoom("HOME");R.shape=nullptr;SK=2;for(size_t i=0;i<R.o.size();i++)if(R.o[i].id==306&&R.o[i].p.x>5)R.o[i].p.x=9.4f;who(0,2,5.9f,4.4f,-1.9f);who(5,0,3.0f,1.35f,3.14f,0,.86f);for(auto&l:R.l)l.c=l.c*.8f;SC={{6.9f,1.75f,7.6f},{3.7f,1.0f,2.2f},1.35f};SF=200;}
 else if(n==8){base(60,60,8,7,{.55f,.50f,.55f},{3.0f,2.1f,1.2f},{0,0,0});R.W=1000;R.kd=norm(V{0,.34f,-1});SK=4;who(0,0,-.1f,.2f,3.14f);for(F x:{-5.f,-8.f,6.5f,10.f})tree(x,-6-fabsf(x)*.7f,1.6f,fabsf(x)<7);for(int k=0;k<30;k++)put(218,-7.f+(k%12)*1.25f+hash2(k,1)*.7f,-2.6f-(k/12)*1.5f,k,1,1,1,0,0,0,.8f);SC={{0,1.4f,6.6f},{0,1.85f,-10},1.3f};SHZ={2.0f,1.35f,.8f};SF=60;}
 else{base(60,60,8,6,{.10f,.09f,.18f},{.03f,.02f,.06f},{0,0,0});SK=2;who(0,14,-.7f,.4f,.5f);who(3,0,.55f,-.9f,-.2f,0,1.35f);R.l.push_back({{0,2.6f,2.6f},{1.0f,.9f,1.9f},8});R.l.push_back({{1.8f,1.4f,-2.2f},{1.9f,.5f,2.6f},6});R.l.push_back({{-1.6f,.5f,1.8f},{2.2f,1.3f,.5f},3});SC={{-.3f,.85f,4.3f},{.1f,1.25f,-1},1.35f};SHZ={.02f,.01f,.05f};SF=16;}
}
static void renderStill(int n,int ss,std::string out){still(n);const int W=256,Hh=192;std::vector<unsigned char>o(W*Hh*3);std::atomic<int>nx{0};V f=norm(SC.t-SC.e),r=norm(cross(f,V{0,1,0})),u=cross(r,f);
 auto job=[&]{for(int y;(y=nx++)<Hh;)for(int x=0;x<W;x++){V s{0,0,0};for(int a=0;a<ss*ss;a++){F px=((x+(a%ss+.5f)/ss)/W*2-1)*1.0f,py=(1-(y+(a/ss+.5f)/ss)/Hh*2)*.75f;V d=norm(f*SC.f+r*px+u*py);F t=0;Hit h{0,0,-1};bool hit=false;for(int i=0;i<260&&t<90;i++){h=map(SC.e+d*t);if(h.d<.0012f*(1+t)){hit=true;break;}t+=h.d*.9f;}V q;if(hit){Sh g=trace(SC.e+d*std::max(0.f,t-.05f),d,.3f,true);q=g.hit?g.c:skyc(d);F k=1-expf(-powf(t/SF,2.f)*1.2f);q=mix(q,SHZ,k);}else q=skyc(d);F vg=1-.35f*(px*px+py*py);s=s+V{tone(q.x*vg),tone(q.y*vg),tone(q.z*vg)};}
  unsigned char*q=&o[(y*W+x)*3];F m=ss*ss;q[0]=s.x/m*255;q[1]=s.y/m*255;q[2]=s.z/m*255;}};std::thread A(job),B(job);A.join();B.join();FILE*fo=fopen((out+"/still"+std::to_string(n)+".rgb").c_str(),"wb");fwrite(o.data(),1,o.size(),fo);fclose(fo);printf("still %d\n",n);}
