#pragma once
// The Collector: a debt machine the size of a house, with a furnace for a chest.
struct Boss{F y,lean,twist,ap[2],as[2],ae[2],door,jaw,fan,heat,suck,dead,claw;Fr base,body,sh[2],el[2],hd;};
static Boss bossPose(int f){Boss b;memset(&b,0,sizeof b);b.claw=.35f;auto arms=[&](F p,F s,F e,F p2,F s2,F e2){b.ap[0]=p;b.as[0]=s;b.ae[0]=e;b.ap[1]=p2;b.as[1]=s2;b.ae[1]=e2;};
  arms(.35f,.42f,.75f,.35f,.42f,.75f);F s=0;b.heat=.8f;
  if(f<4){s=sinf(f*1.5708f);b.y=-.05f*(1+s);b.lean=.03f+.02f*s;arms(.35f+.05f*s,.42f+.03f*s,.75f,.30f-.05f*s,.42f+.03f*s,.8f);b.fan=f*.26f;}
  else switch(f){
   case 4:b.twist=-.35f;b.lean=-.12f;arms(.3f,.5f,.8f,2.3f,.35f,1.0f);b.y=.05f;break;
   case 5:b.twist=-.5f;b.lean=-.2f;arms(.2f,.6f,.8f,2.9f,.3f,.8f);b.y=.1f;b.claw=.6f;break;
   case 6:b.twist=.35f;b.lean=.3f;arms(-.1f,.6f,.7f,1.5f,.1f,.25f);b.y=-.12f;break;
   case 7:b.twist=.45f;b.lean=.42f;arms(-.3f,.7f,.7f,.85f,.05f,.1f);b.y=-.25f;b.claw=.1f;break;
   case 8:case 9:b.lean=-.14f;arms(.9f,1.15f,.7f,.9f,1.15f,.7f);b.claw=.75f;b.suck=1;b.heat=.3f;b.fan=(f-8)*.5f;b.y=(f-8)*.03f;break;
   case 10:b.lean=-.08f;arms(-.1f,.8f,.9f,-.1f,.8f,.9f);b.door=.5f;b.heat=1;break;
   case 11:case 12:b.lean=-.16f+(f-11)*.03f;arms(-.25f,1.0f,1.0f,-.25f,1.0f,1.0f);b.door=1.f;b.heat=1.3f;b.y=-.04f*(f-11);b.claw=.7f;break;
   case 13:b.lean=-.28f;b.twist=.15f;arms(.8f,.8f,1.3f,.6f,.9f,1.2f);b.y=-.1f;b.heat=1.1f;break;
   case 14:b.lean=.25f;b.twist=.2f;arms(.1f,.35f,.4f,.0f,.4f,.3f);b.y=-.42f;b.heat=.25f;b.door=.7f;b.dead=.5f;break;
   default:b.lean=.5f;b.twist=.25f;arms(.0f,.25f,.2f,-.1f,.3f,.2f);b.y=-.75f;b.heat=0;b.door=.9f;b.dead=1;}
  M3 I=RX(0);b.base={{0,1.15f+b.y,0},I};b.body=b.base.at({0,.25f,0},mm(RY(b.twist),RX(b.lean)));
  for(int s=0;s<2;s++){F g=s?-1:1;b.sh[s]=b.body.at({g*1.18f,1.42f,-.05f},mm(RX(-b.ap[s]),RZ(g*b.as[s])));b.el[s]=b.sh[s].at({0,-.72f,0},mm(RY(-g*.35f),RX(-b.ae[s])));}
  b.hd=b.body.at({0,1.95f,.50f},RX(b.dead*.5f));return b;}
enum{K_IRON=1,K_DARK,K_BRASS,K_FIRE,K_EYE,K_TANK,K_PAPER,K_RED,K_COIN,K_CORE,K_PISTON};
static V polar(V p,int n){F a=atan2f(p.x,p.z),s=6.2831853f/n;a=a-s*roundf(a/s);F r=hypotf(p.x,p.z);return{r*sinf(a),p.y,r*cosf(a)};}
static H collector(const Boss&b,V P){H h{9,0};
  {V q=b.body.in(P);F bound=len(q-V{0,1.05f,-.1f})-2.0f;if(bound>.35f)add(h,bound,K_IRON);else{
    // barrel body with the furnace mouth cut out
    F bd=smin(ell(q-V{0,1.05f,0},{1.12f,1.18f,.98f}),cyl(q-V{0,.95f,0},.98f,.75f,.25f),.15f);
    V m=q-V{0,.92f,.75f};F hole=cylz(m,.60f,.5f,.05f);add(h,std::max(bd,-hole),K_IRON);
    add(h,torz(m-V{0,0,.17f},.63f,.085f),K_BRASS);
    add(h,std::max(cylz(m-V{0,0,-.30f},.60f,.06f,.02f),bd),b.door>.4f?K_CORE:K_FIRE);
    if(b.door>.4f)add(h,sph(m-V{0,0,-.05f},.30f),K_CORE);
    // two half doors with bars, folding outwards
    for(int s=-1;s<=1;s+=2){V d=m-V{s*.60f,0,.19f};d=tmul(RY(s*b.door*2.0f),d);d.x+=s*.30f;F half=std::max(cylz({d.x+s*.30f,d.y,d.z},.585f,.04f,.015f),(-(d.x+s*.30f)*s+.015f));
      if(b.suck>0){half=std::max(half,.0f);}F bars=fabsf(fmodf(d.y+4.0f,.23f)-.115f)-.055f;F rim=fabsf(hypotf(d.x+s*.30f,d.y)-.54f)-.055f;half=std::max(half,std::min(bars,rim));add(h,half*.9f,K_DARK);}
    // brass hoops, rivets
    for(int i=0;i<2;i++){V r=q-V{0,i?1.72f:.22f,0};add(h,skirt(r,-.075f,i?.955f:.965f,.075f,i?.90f:1.0f,.90f,.045f),K_BRASS);V k=polar({r.x,r.y,r.z/.9f},14);add(h,(sph(k-V{0,0,i?.98f:1.03f},.055f))*.9f,K_IRON);}
    // stolen light in glass on the back
    for(int s=-1;s<=1;s+=2){V t=q-V{s*.42f,1.15f,-1.0f};add(h,cyl(t,.27f,.50f,.12f),K_TANK);add(h,cyl(t-V{0,.52f,0},.30f,.09f,.03f),K_BRASS);add(h,cyl(t-V{0,-.52f,0},.30f,.09f,.03f),K_BRASS);
      V c=q-V{s*.62f,2.25f,-.50f};c=tmul(RZ(-s*.12f),c);add(h,std::max(cyl(c,.17f,.62f,.03f),-cyl(c-V{0,.5f,0},.11f,.3f,.01f)),K_DARK);add(h,tor(c-V{0,.60f,0},.17f,.05f),K_BRASS);add(h,tor(c-V{0,.12f,0},.175f,.035f),K_BRASS);}
    // unpaid notices nailed around the belly
    for(int i=0;i<4;i++){F a=(i-1.5f)*.62f+(i>1?.42f:-.42f);V n=tmul(RY(a),q-V{0,.12f,0});add(h,box(n-V{0,-.02f-.03f*(i&1),1.0f},{.13f,.20f,.012f},.008f),K_PAPER);add(h,sph(n-V{0,.13f,1.02f},.04f),K_RED);} } }
  // head: a till with one eye and a bell
  {V q=b.hd.in(P);F bound=len(q)-.75f;if(bound>.25f)add(h,bound,K_DARK);else{add(h,smin(box(q,{.42f,.27f,.34f},.08f),cylx(q-V{0,.16f,0},.27f,.42f,.05f),.05f),K_IRON);add(h,box(q-V{0,.03f,.33f},{.33f,.115f,.05f},.04f),K_DARK);
    add(h,ell(q-V{0,.03f,.36f},{.10f,.085f,.06f}),K_EYE);add(h,box(q-V{0,-.21f,.35f},{.36f,.06f,.07f},.03f),K_BRASS);
    add(h,ell(q-V{0,.46f,0},{.14f,.13f,.14f}),K_BRASS);add(h,sph(q-V{0,.61f,0},.04f),K_BRASS);
    for(int s=-1;s<=1;s+=2){add(h,cylx(q-V{s*.48f,.05f,0},.17f,.06f,.03f),K_BRASS);add(h,cap(q,{s*.5f,.05f,0},{s*.56f,.42f,0},.035f,.035f),K_DARK);add(h,sph(q-V{s*.56f,.44f,0},.065f),K_RED);}}}
  // legs
  {V q=b.base.in(P);add(h,cyl(q-V{0,.02f,0},.72f,.24f,.08f),K_DARK);F y=b.base.o.y;
   V a{fabsf(P.x),P.y,P.z>-.05f?P.z:-.1f-P.z};V hip{.62f,y-.02f,.42f},kn{1.05f,y*.66f+.10f,.78f},ft{1.02f,.14f,.80f};
   add(h,sph(a-hip,.27f),K_BRASS);add(h,cap(a,hip,kn,.17f,.19f),K_PISTON);add(h,sph(a-kn,.25f),K_IRON);add(h,cap(a,kn,ft,.23f,.30f),K_IRON);add(h,cyl(a-V{ft.x,.11f,ft.z+.04f},.38f,.11f,.05f),K_DARK);add(h,tor(a-V{ft.x,.25f,ft.z},.29f,.05f),K_BRASS);}
  for(int s=0;s<2;s++){V q=b.sh[s].in(P);F bound=len(q-V{0,-.4f,0})-1.1f;if(bound<.3f){
      add(h,std::max(sph(q-V{0,.02f,0},.50f),-(q.y+.22f)),K_IRON);add(h,tor(q-V{0,-.18f,0},.46f,.065f),K_BRASS);{V k=polar(q-V{0,.12f,0},9);add(h,sph(k-V{0,0,.48f},.05f),K_BRASS);}add(h,cap(q,{0,-.1f,0},{0,-.7f,0},.19f,.19f),K_PISTON);}else add(h,bound,K_IRON);
    q=b.el[s].in(P);bound=len(q-V{0,-.6f,0})-1.2f;if(bound<.3f){add(h,sph(q,.27f),K_BRASS);add(h,cyl(q-V{0,-.55f,0},.36f+.10f*clampf(-q.y-.3f,0,.6f),.40f,.08f),K_IRON);add(h,tor(q-V{0,-.30f,0},.385f,.055f),K_BRASS);add(h,cyl(q-V{0,-1.0f,0},.42f,.10f,.04f),K_BRASS);
      for(int i=0;i<3;i++){F a=i*2.094f+.5f;V k=tmul(RY(a),q-V{0,-1.05f,0});F c=b.claw;V p1{0,-.26f,.28f+.34f*c},p2{0,-.62f,.10f+.30f*c};add(h,cap(k,{0,0,.26f},p1,.115f,.10f),K_DARK);add(h,cap(k,p1,p2,.10f,.03f),K_PISTON);}
      if(b.suck>0||b.door>.9f)add(h,sph(q-V{0,-1.12f,0},.22f),b.suck>0?K_TANK:K_FIRE);}else add(h,bound,K_IRON);}
  return h;}
static Mat paintBoss(int m,V P,const Boss&b){V q=b.body.in(P);switch(m){
  case K_IRON:{V c=rgb(0x55647A);if(fabsf(q.x)<.70f&&fabsf(q.y-1.72f)<.02f)c=c*.5f;F a=atan2f(q.x,q.z);if(fabsf(fabsf(a)-.95f)<.022f&&q.y>.3f&&q.y<1.65f&&len({q.x,0,q.z})<1.2f)c=c*.4f;
     F st=sinf(P.x*9)*sinf(P.y*7+1)*sinf(P.z*8);if(st>.45f)c=mix(c,rgb(0x7A4A34),.55f);return{c,.75f,18,0};}
  case K_DARK:return{rgb(0x2E3440),.6f,20,0};case K_BRASS:return{rgb(0xD09838),1.f,26,0};case K_PISTON:return{rgb(0x9AA6B4),1.f,30,0};
  case K_FIRE:{V p=q;F n=.5f+.5f*sinf(p.x*11+sinf(p.y*9)*2);V c=mix(rgb(0xE83808),rgb(0xFFC030),n);return{c*(.15f+.85f*std::min(b.heat,1.f)),0,1,b.dead>=1?.0f:.95f};}
  case K_CORE:return b.dead>0?Mat{rgb(0x802810),.2f,8,.5f}:Mat{mix(rgb(0xFFB030),rgb(0xFFFFE8),.65f),0,1,1};
  case K_EYE:return{b.dead>=1?rgb(0x301010):b.suck>0?rgb(0x80F0FF):rgb(0xFF4028),.3f,20,b.dead>=1?0:1.f};
  case K_TANK:return{b.dead>=1?rgb(0x4A5040):rgb(0xFFE888),1.f,40,b.dead>=1?0:.75f};
  case K_PAPER:{V c=rgb(0xE8DCB8);return{c,.05f,8,.05f};}case K_RED:return{rgb(0xD02820),.5f,20,.2f};case K_COIN:return{rgb(0xF0C040),1.f,30,0};}return{{1,0,1},0,1,0};}
