#pragma once
// 0 Caelum 1 Odile 2 Bram 3 Vesper
struct Pose{F y,z,lean,twist,side,hp,hy, lp,ls,le, rp,rs,re, llp,lls,lk, rlp,rls,rk, wp,wy,wz, coat;};
//            y z  lean twist side headP headY | L arm pitch spread elbow | R arm | L leg pitch spread knee | R leg | weapon pitch yaw roll | coat
static const Pose IDLE={0,0,.10f,-.35f,0,-.02f,.3f, .35f,.35f,.9f, .55f,.38f,1.05f, .32f,.16f,.35f, -.28f,.16f,.30f, -.15f,0,.25f, .06f};
static Pose lerp(const Pose&a,const Pose&b,F t){Pose r;const F*x=(const F*)&a,*y=(const F*)&b;F*z=(F*)&r;for(unsigned i=0;i<sizeof(Pose)/4;i++)z[i]=mixf(x[i],y[i],t);return r;}
// frames: 0-3 idle, 4-9 attack, 10-12 cast, 13 hurt, 14 down, 15-16 victory
static const Pose WIND={-.10f,-.12f,-.12f,.85f,0,.05f,-.7f, 1.2f,.5f,1.0f, 2.5f,.45f,1.1f, .75f,.2f,.85f, -.5f,.25f,.35f, -.9f,0,.2f, -.15f};
static const Pose LEAP={.38f,.10f,.28f,.35f,0,.0f,-.2f, 1.0f,.8f,.7f, 2.9f,.2f,.5f, 1.2f,.2f,1.7f, -.5f,.2f,1.1f, -.4f,0,0, -.55f};
static const Pose HIT ={-.22f,.30f,.62f,-.7f,0,-.45f,.5f, .3f,.7f,.5f, .75f,.1f,.15f, 1.15f,.2f,1.05f, -.85f,.2f,.35f, .95f,0,0, -.35f};
static const Pose CASTA={.02f,-.04f,-.06f,-.1f,0,-.12f,.1f, .7f,.5f,1.6f, .5f,.5f,1.2f, .15f,.18f,.15f, -.15f,.18f,.1f, -.1f,0,.2f, .0f};
static const Pose CASTB={.04f,.0f,-.16f,.2f,0,-.28f,-.1f, 2.2f,.45f,.25f, .4f,.7f,.6f, .25f,.2f,.2f, -.25f,.2f,.15f, .2f,0,.4f, -.3f};
static const Pose HURT={-.08f,-.2f,-.35f,.25f,.1f,.35f,-.2f, -.4f,.8f,.7f, -.2f,.8f,.9f, .5f,.2f,.75f, -.1f,.25f,.55f, -.3f,0,.5f, -.35f};
static const Pose DOWN={-.50f,-.05f,.75f,-.15f,.1f,.55f,.1f, .55f,.2f,.25f, 1.0f,.25f,.9f, 1.45f,.2f,2.0f, -.25f,.12f,1.75f, .75f,0,.6f, .1f};
static const Pose WINA={.0f,0,-.04f,.15f,0,-.2f,-.15f, .1f,.3f,.3f, 1.8f,.35f,.8f, .06f,.14f,.05f, -.06f,.14f,.05f, -.25f,0,.1f, .05f};
static Pose poseOf(int f){
  if(f<4){F s=sinf(f*1.5708f);Pose p=IDLE;p.y=-.012f*(1+s);p.lean+=.02f*s;p.lp+=.05f*s;p.rp+=.05f*s;p.coat+=.05f*cosf(f*1.5708f);p.llp+=.02f*(1+s);p.lk+=.04f*(1+s);p.rk+=.04f*(1+s);return p;}
  if(f>=25){F a=(f-25)*.7854f,q=sinf(a),c=cosf(a);Pose p=IDLE; // 25-32: a run, with both feet off the ground at the longest reach
    p.twist=.20f*q;p.lean=.30f;p.hp=-.20f;p.hy=-.16f*q;p.side=0;p.llp=.24f+.70f*q;p.rlp=.24f-.70f*q;p.lls=p.rls=.07f;
    p.lk=.30f+1.45f*std::max(0.f,c)+.25f*fabsf(q);p.rk=.30f+1.45f*std::max(0.f,-c)+.25f*fabsf(q);
    p.lp=.10f-.85f*q;p.le=1.45f+.2f*q;p.ls=.16f;p.rp=.50f+.26f*q;p.re=1.15f;p.rs=.25f;p.y=-.06f+.10f*fabsf(q);p.coat=.42f+.10f*cosf(a*2);return p;}
  if(f>=17){F a=(f-17)*.7854f,q=sinf(a);Pose p=IDLE;p.twist=.12f*q;p.lean=.10f;p.hy=0;p.llp=.62f*q;p.rlp=-.62f*q;p.lk=.18f+.75f*std::max(0.f,cosf(a));p.rk=.18f+.75f*std::max(0.f,-cosf(a));p.lp=-.5f*q+.1f;p.le=.5f;p.ls=.14f;p.rp=.45f+.16f*q;p.y=-.03f+.025f*fabsf(cosf(a));p.coat=.16f+.07f*cosf(a*2);return p;}
  switch(f){case 4:return lerp(IDLE,WIND,.6f);case 5:return WIND;case 6:return LEAP;case 7:return lerp(LEAP,HIT,.55f);case 8:return HIT;case 9:return lerp(HIT,IDLE,.45f);
  case 10:return CASTA;case 11:return CASTB;case 12:{Pose p=CASTB;p.coat=-.45f;p.y+=.03f;return p;}case 13:return HURT;case 14:return DOWN;case 15:return WINA;default:{Pose p=WINA;p.rp+=.15f;p.coat+=.08f;p.y-=.01f;return p;}}}
static const bool BARE=getenv("BARE")!=nullptr; // in towns nobody carries a weapon
struct Body{int who,cls;Pose p;F t;F wd;Fr hip,chest,head,ua[2],fa[2],hand[2],th[2],sh[2],ft[2],wep;};
static Body makeBody(int who,int f){Body b;b.cls=-1;if(who>=20){b.cls=who-20;who=0;}b.who=who;b.p=poseOf(f);b.t=f<4?f*1.5708f:f*.9f;Pose p=b.p;b.wd=who==2?1.32f:who==1||who==4||who==5||who==7?.88f:who==9||who==10?1.12f:1;F w=b.wd;
  M3 I=RX(0);if(who==2&&f<4){p.lp=1.0f;p.le=1.35f;p.ls=.1f;}
  if(who>=4&&f<4&&who!=9&&who!=10&&who!=4&&who!=14){p.lp=.12f;p.le=.35f;p.rp=.08f;p.re=.3f;p.ls=p.rs=.12f;p.llp*=.3f;p.rlp*=.3f;p.lk*=.3f;p.rk*=.3f;p.lean=who==8?.32f:.0f;p.twist=0;p.hy=0;}
  if(BARE&&(who==0||who==1||who==2||who==4)&&f<4){p.lp=.10f;p.le=.32f;p.rp=.06f;p.re=.28f;p.ls=p.rs=who==2?.20f:.13f;p.llp*=.3f;p.rlp*=.3f;p.lk*=.3f;p.rk*=.3f;p.lean=.02f;p.twist=0;p.hy=0;}
  if(BARE&&f>=25){F q=sinf((f-25)*.7854f);p.rp=.10f+.85f*q;p.re=1.45f-.2f*q;p.rs=p.ls;}else if(BARE&&f>=17){F q=sinf((f-17)*.7854f);p.rp=.5f*q+.1f;p.rs=p.ls;p.re=.5f;}
  if(who==15&&f<4){p.lp=.75f;p.le=1.3f;p.rp=.75f;p.re=1.3f;p.ls=p.rs=.02f;p.lean=.14f;}
  if(who==14){p.lean+=.42f;p.hp-=.35f;p.lp=.5f+.1f*(f&1);p.rp=.75f;p.le=.3f;p.re=.25f;p.ls=.3f;p.rs=.3f;}
  if(who==1&&f<4&&!BARE){p.lp=.75f;p.le=1.35f;p.rp=.35f;p.re=.7f;p.llp*=.4f;p.rlp*=.5f;p.lk*=.4f;p.rk*=.4f;p.lean=.0f;}
  F legL=.44f;V hipo{0,.92f+p.y,p.z};b.hip={hipo,mm(RY(p.twist*.35f),RX(p.lean*.25f))};
  b.chest=b.hip.at({0,.10f,0},mm(RY(p.twist*.65f),mm(RX(p.lean*.75f),RZ(p.side))));
  b.head=b.chest.at({0,.50f,.01f},mm(RY(p.hy),RX(p.hp)));
  for(int s=0;s<2;s++){F g=s?-1:1; // 0 = left (+x)
    F pt=s?p.rp:p.lp,sp=s?p.rs:p.ls,el=s?p.re:p.le;
    b.ua[s]=b.chest.at({g*.215f*w,.37f,0},mm(RX(-pt),RZ(g*sp)));b.fa[s]=b.ua[s].at({0,-.27f,0},mm(RY(-g*.45f),RX(-el)));b.hand[s]=b.fa[s].at({0,-.27f,0},I);
    F lp=s?p.rlp:p.llp,ls=s?p.rls:p.lls,k=s?p.rk:p.lk;
    b.th[s]=b.hip.at({g*.095f*w,-.04f,0},mm(RX(-lp),RZ(g*ls)));b.sh[s]=b.th[s].at({0,-legL,0},RX(k));
    V ank=b.sh[s].out({0,-.40f,0});b.ft[s]={ank,mm(RY(g*.25f+p.twist*.2f),RX(f==14&&s?1.2f:0))};}
  // the weapon keeps its own angle in the world so that it reads clearly
  b.wep={b.hand[1].out({0,-.05f,0}),mm(RY(p.twist*.3f+p.wy),mm(RX(p.wp),RZ(p.wz)))};
  // set the lower foot on the ground
  F lo=std::min(b.ft[0].o.y,b.ft[1].o.y)-.085f;F lift=f==6?.30f:f==7?.10f:0;F dy=lift-lo;if(f>=25)dy=std::max(dy,.80f+.10f*fabsf(sinf((f-25)*.7854f))-b.hip.o.y);Fr*all=(Fr*)&b.hip;for(int i=0;i<14;i++)all[i].o.y+=dy;return b;}
enum{SKIN=1,HAIR,COAT,COATIN,PANTS,BOOT,GLOVE,BRASS,LENS,POLE,GLOW,SHIRT,GOLD,PAPER,COIL,IRON,BEARD,APRON,WOOD,EYE,SMOKE,HEAD,CLOTH};
static H person(const Body&b,V P){H h{9,0};int who=b.who;bool cae=who==0||who==3;F w=b.wd;bool robe=who==11||who==13||who==8||who==15,fem=who==1||who==4||who==5||who==7;
  // torso
  {V q=b.chest.in(P);F tw=1-.16f*clampf((.30f-q.y)/.35f,0,1);F d=box(q-V{0,.20f,0},{.175f*w*tw+.01f,.225f,.115f*(who==2?1.45f:1)},.09f);
   if(fem)d=smin(d,ell(q-V{0,.27f,.06f},{.13f,.09f,.09f}),.05f);if(who==2)d=smin(d,ell(q-V{0,.10f,.07f},{.21f,.18f,.15f}),.08f);
   add(h,d,COAT);if(cae){add(h,skirt(q-V{0,.41f,-.005f},0,.115f,.10f,.135f,.95f,.016f),COATIN);} // collar
   if(who==1)add(h,skirt(q-V{0,.41f,0},0,.085f,.11f,.115f,.95f,.013f),GOLD);
   add(h,cap(q,{0,.38f,0},{0,.52f,.01f},.062f*w,.06f*w),SKIN);
   if(cae){add(h,box(q-V{0,.12f,-.155f},{.075f,.11f,.05f},.03f),BOOT);add(h,cylx(q-V{0,.27f,-.16f},.035f,.10f,.01f),BRASS);} }
  // hips and coat tail
  {V q=b.hip.in(P);add(h,box(q-V{0,.02f,0},{.15f*w,.11f,.105f*(who==2?1.4f:1)},.06f),PANTS);
   F sw=b.p.coat;V c=q;c.z+=sw*(clampf(.06f-q.y,0,1))*.9f;F y0=who==1?-.62f:who==2?-.30f:robe?-.80f:who==5||who==7?-.52f:who==4||who==6||who==12?-.22f:-.50f;F r0=who==1?.27f:who==2?.235f:robe?.33f:who==5||who==7?.30f:who==4||who==6||who==12?.21f:.285f;
   F wav=1+.05f*sinf(atan2f(c.x,c.z)*7+b.t*.6f)*clampf((.05f-c.y)*2.5f,0,1);V cc{c.x/wav,c.y,c.z/wav};
   F d=skirt(cc,y0,r0*(who==2?1.1f:1),.13f,.158f*w,.82f,.013f);F open=who==1?.35f:.55f;
   if(c.z>0&&!robe&&who!=5&&who!=7&&who!=14)d=std::max(d,(open*(.10f-c.y)+.012f-fabsf(c.x))*.8f);if(cae&&c.z<0)d=std::max(d,(.22f*(-.12f-c.y)-fabsf(c.x))*.8f);
   add(h,d*.85f,COAT+0);
   add(h,skirt(q-V{0,.085f,0},0,.172f*w,.05f,.170f*w,.80f*(who==2?1.15f:1),.013f),cae?BRASS:who==1||who>=10&&who<=13?GOLD:BOOT);}
  for(int s=0;s<2;s++){
    V q=b.th[s].in(P);F tk=who==2?1.25f:1;add(h,cap(q,{0,0,0},{0,-.44f,0},.088f*tk,.066f*tk),PANTS);
    q=b.sh[s].in(P);add(h,cap(q,{0,-.02f,0},{0,-.13f,0},.066f*tk,.07f*tk),PANTS);add(h,cap(q,{0,-.12f,0},{0,-.38f,0},.082f*tk,.062f*tk),BOOT);add(h,skirt(q-V{0,-.15f,0},0,.09f*tk,.045f,.095f*tk,1,.012f),who==1?GOLD:who==3?GLOVE:GLOVE);
    q=b.ft[s].in(P);add(h,smin(ell(q-V{0,-.035f,.05f},{.062f*tk,.055f,.125f*tk}),sph(q-V{0,0,0},.06f*tk),.04f),BOOT);
    q=b.ua[s].in(P);F ar=who==2?1.45f:who==1?.85f:1;add(h,smin(cap(q,{0,0,0},{0,-.26f,0},.072f*ar,.056f*ar),sph(q,.085f*ar),.04f),COAT);
    if(who==1)add(h,ell(q-V{0,.015f,0},{.105f,.06f,.105f}),GOLD);if(who==9||who==10)add(h,ell(q-V{.0f,.02f,0},{.135f,.10f,.13f}),who==10?GOLD:IRON);
    if(cae&&s==0)add(h,ell(q-V{.01f,.01f,0},{.115f,.085f,.115f}),IRON);
    q=b.fa[s].in(P);int fm=who==2||who==5||who==4||who==12?SKIN:COAT;add(h,cap(q,{0,0,0},{0,-.20f,0},.056f*ar,(who==1?.068f:.05f)*ar),fm);
    if(cae){add(h,skirt(q-V{0,-.20f,0},0,.062f,.09f,.072f,1,.014f),GLOVE);} if(who==9||who==10)add(h,ell(q-V{0,-.08f,0},{.075f,.13f,.08f}),IRON);if(who==2)add(h,cap(q,{0,-.12f,0},{0,-.21f,0},.082f,.075f),GLOVE);
    q=b.hand[s].in(P);add(h,smin(ell(q-V{0,-.035f,0},{.045f*ar,.062f*ar,.05f*ar}),cap(q,{0,-.03f,.03f},{0,-.07f,.055f},.02f*ar,.017f*ar),.02f),who==1||who==5||who==7||who==8||who==11||who==13?SKIN:who==14?SMOKE:GLOVE);}
  // head, slightly large so it reads on a small screen
  {V q=b.head.in(P);q=q*(1/1.12f);H g{9,0};
   F f=smin(ell(q-V{0,.14f,0},{.103f,.125f,.115f}),ell(q-V{0,.065f,.035f},{.066f*(who==2?1.2f:1),.062f,.070f}),.05f);f=smin(f,ell(q-V{0,.10f,.122f},{.013f,.025f,.018f}),.02f);add(g,f,SKIN);
   for(int s=-1;s<=1;s+=2)add(g,ell(q-V{s*.104f,.115f,-.005f},{.015f,.03f,.022f}),SKIN);
   if(cae){ // swept, untidy hair with a long nape
    F a=std::max(ell(q-V{0,.175f,-.018f},{.122f,.110f,.125f}),-(ell(q-V{0,.085f,.10f},{.092f,.10f,.10f})));
    static const F T[][6]={{.06f,.24f,.07f,.115f,.20f,.135f},{-.05f,.25f,.08f,-.115f,.215f,.125f},{.0f,.27f,.06f,.03f,.255f,.16f},{.08f,.23f,-.03f,.165f,.225f,-.06f},{-.08f,.23f,-.03f,-.165f,.20f,-.05f},{.03f,.26f,-.07f,.06f,.27f,-.19f},{-.04f,.25f,-.07f,-.08f,.225f,-.19f},{0,.15f,-.10f,.02f,.03f,-.165f},{.06f,.13f,-.08f,.09f,.03f,-.12f},{-.06f,.13f,-.08f,-.085f,.035f,-.125f}};
    for(auto&t:T)a=smin(a,cap(q,{t[0],t[1],t[2]},{t[3],t[4],t[5]},.042f,.007f),.022f);add(g,a,HAIR);
    // goggles pushed up on the brow
    V r=mul(RX(.35f),q-V{0,.19f,0});add(g,skirt({r.x,r.y,r.z},-.014f,.122f,.014f,.122f,1.02f,.006f),BOOT);
    for(int s=-1;s<=1;s+=2){V e=r-V{s*.048f,.006f,.118f};add(g,cylz(e,.041f,.022f,.008f),BRASS);add(g,cylz(e-V{0,0,.012f},.030f,.016f,.008f),LENS);}}
   if(who==1){F a=std::max(ell(q-V{0,.165f,-.012f},{.128f,.125f,.13f}),-(ell(q-V{.02f,.075f,.10f},{.088f,.115f,.09f})));
    a=smin(a,box(q-V{0,.06f,-.055f},{.118f,.085f,.055f},.045f),.04f);a=smin(a,cap(q,{.095f,.17f,.05f},{.105f,-.02f,.055f},.036f,.016f),.03f);a=smin(a,cap(q,{-.095f,.17f,.05f},{-.10f,.05f,.045f},.032f,.012f),.03f);
    a=smin(a,cap(q,{-.03f,.26f,.06f},{.09f,.20f,.105f},.038f,.018f),.03f);add(g,a,HAIR);
    for(int s=-1;s<=1;s+=2)add(g,torz(q-V{s*.042f,.118f,.122f},.029f,.0065f),GOLD);add(g,cap(q,{-.012f,.12f,.128f},{.012f,.12f,.128f},.005f,.005f),GOLD);
    add(g,sph(q-V{.112f,.055f,.01f},.018f),LENS);}
   if(who==2){F a=std::max(ell(q-V{0,.155f,-.02f},{.116f,.118f,.122f}),q.z*.8f-.05f+(.20f-q.y)*.35f);add(g,a,HAIR);
    F bd=smin(ell(q-V{0,.045f,.055f},{.085f,.085f,.075f}),cap(q,{0,.02f,.07f},{0,-.10f,.095f},.062f,.018f),.05f);bd=std::max(bd,-(ell(q-V{0,.082f,.135f},{.028f,.009f,.03f})));bd=std::max(bd,q.y-.098f);add(g,bd,BEARD);
    for(int s=-1;s<=1;s+=2){add(g,cap(q,{s*.018f,.156f,.112f},{s*.07f,.162f,.09f},.015f,.009f),BEARD);}
    add(g,skirt(q,.185f,.120f,.205f,.120f,1.02f,.008f),GLOVE);}
   if(who==4){F a=std::max(ell(q-V{0,.170f,-.015f},{.121f,.112f,.125f}),-(ell(q-V{0,.085f,.10f},{.090f,.105f,.10f})));a=smin(a,cap(q,{0,.24f,-.09f},{0,.30f,-.17f},.045f,.03f),.03f);a=smin(a,cap(q,{0,.30f,-.17f},{.03f,-.05f,-.24f},.04f,.012f),.03f);add(g,a,HAIR);add(g,box(q-V{0,.045f,.055f},{.095f,.055f,.09f},.045f),GLOVE);}
   if(who==5||who==7){F a=std::max(ell(q-V{0,.168f,-.015f},{.123f,.115f,.127f}),-(ell(q-V{0,.082f,.10f},{.090f,.108f,.10f})));a=smin(a,cap(q,{0,.16f,-.08f},{0,who==5?-.20f:.0f,-.12f},.095f,.05f),.04f);if(who==7)a=smin(a,sph(q-V{0,.27f,-.10f},.06f),.02f);add(g,a,HAIR);if(who==5)add(g,cap(q,{-.09f,.22f,.06f},{-.13f,.25f,.03f},.022f,.016f),LENS);}
   if(who==6){add(g,std::max(ell(q-V{0,.165f,-.01f},{.118f,.108f,.12f}),.13f-q.y-(q.z>0?.03f:.0f)),GLOVE);add(g,box(q-V{0,.165f,.13f},{.085f,.010f,.055f},.008f),GLOVE);add(g,box(q-V{0,.035f,.06f},{.075f,.035f,.06f},.03f),BEARD);}
   if(who==15){F a=std::max(ell(q-V{0,.165f,-.015f},{.121f,.113f,.125f}),-(ell(q-V{0,.082f,.10f},{.088f,.105f,.10f})));add(g,a,HAIR);}
   if(who==8||who==11){F a=std::max(ell(q-V{0,.155f,-.03f},{.115f,.105f,.115f}),q.z*.9f-.035f);add(g,a,HAIR);F bd=cap(q,{0,.02f,.085f},{0,who==11?-.20f:-.06f,.10f},.05f,.012f);bd=std::max(bd,q.y-.055f);add(g,bd,HAIR);if(who==11){add(g,skirt(q,.20f,.122f,.235f,.130f,1,.008f),GOLD);for(int k=0;k<7;k++){F a2=(k-3)*.5f;add(g,cap(q,{sinf(a2)*.13f,.22f,cosf(a2)*.13f},{sinf(a2)*.17f,.33f,cosf(a2)*.17f},.014f,.004f),GOLD);}}}
   if(who==9||who==10){F a=smin(ell(q-V{0,.15f,-.01f},{.135f,.142f,.14f}),box(q-V{0,.06f,-.02f},{.12f,.06f,.12f},.04f),.03f);if(who==10)a=std::max(a,-(box(q-V{0,.085f,.14f},{.075f,.075f,.09f},.03f)));add(g,a,IRON);if(who==9)add(g,box(q-V{0,.125f,.125f},{.085f,.022f,.03f},.012f),GLOW);add(g,box(q-V{0,.27f,-.02f},{.012f,.05f,.12f},.01f),who==10?GOLD:BRASS);}
   if(who==12){add(g,skirt(q,-.03f,.135f,.17f,.128f,1.02f,.012f)+(q.z>.05f&&fabsf(q.x)<.08f?.05f:0),GLOVE);F a=std::max(ell(q-V{0,.165f,-.015f},{.12f,.11f,.122f}),q.z*.7f-.05f+(.18f-q.y)*.3f);add(g,a,HAIR);}
   if(who==13){F a=std::max(ell(q-V{0,.168f,-.015f},{.121f,.113f,.125f}),-(ell(q-V{0,.082f,.10f},{.090f,.108f,.10f})));add(g,a,HAIR);add(g,box(q-V{0,.118f,.115f},{.10f,.034f,.022f},.018f),PAPER);add(g,skirt(q,.19f,.125f,.205f,.125f,1,.007f),GOLD);}
   if(who==14){for(int k=0;k<7;k++){F a2=k*.9f+b.t*.3f;add(g,cap(q,{cosf(a2)*.07f,.22f,sinf(a2)*.07f},{cosf(a2)*.15f,.33f+.03f*sinf(b.t+k),sinf(a2)*.15f-.05f},.045f,.004f),SMOKE);}}
   if(g.d*1.12f<h.d){h.d=g.d*1.12f;h.m=g.m==SKIN?HEAD:g.m;}}
  // what they carry
  if(BARE&&cae){if(b.cls==3){V q=b.chest.in(P);add(h,skirt(q-V{0,.37f,0},0,.15f,.09f,.13f,.95f,.028f),CLOTH);add(h,cap(q,{.06f,.40f,-.12f},{.12f,.05f,-.30f-.2f*fabsf(b.p.coat)},.045f,.02f),CLOTH);}}
  else if(cae&&b.cls==0){V q=b.wep.in(P);add(h,cap(q,{0,-.70f,0},{0,.90f,0},.022f,.022f),POLE);add(h,cyl(q-V{0,-.70f,0},.036f,.05f,.01f),BRASS);add(h,cyl(q,.031f,.15f,.01f),GLOVE);V r=q-V{0,.98f,0};add(h,box(r,{.105f,.115f,.215f},.025f),IRON);for(int g=-1;g<=1;g+=2){add(h,box(r-V{0,0,g*.185f},{.122f,.132f,.035f},.014f),BRASS);}add(h,box(r,{.118f,.07f,.10f},.02f),GLOW);add(h,cyl(r-V{0,.13f,0},.05f,.03f,.01f),BRASS);}
  else if(cae&&b.cls==1){V q=b.wep.in(P);add(h,cap(q,{0,-.80f,0},{0,.88f,0},.020f,.017f),WOOD);add(h,cyl(q-V{0,-.80f,0},.03f,.05f,.01f),BRASS);add(h,cyl(q-V{0,.88f,0},.036f,.05f,.012f),BRASS);V r=q-V{0,1.08f,0};F d=torz({r.z,r.y,r.x},.155f,.020f);add(h,d,BRASS);add(h,sph(r,.085f),GLOW);for(int k=0;k<4;k++){F a=k*1.571f+.785f;add(h,cap(r,{0,sinf(a)*.155f,cosf(a)*.155f},{0,sinf(a)*.24f,cosf(a)*.24f},.020f,.004f),BRASS);}}
  else if(cae&&b.cls==2){V q=b.wep.in(P);F best=9;V pv{0,-.74f,-.10f};for(int k=1;k<=8;k++){F t=-1+k*.25f;V c{0,t*.74f,.20f*(1-t*t)-.10f+(fabsf(t)>.95f?.07f:0)};best=std::min(best,cap(q,pv,c,.026f,.026f));pv=c;}add(h,best,WOOD);add(h,cap(q,{0,-.08f,.10f},{0,.08f,.10f},.036f,.036f),GLOVE);for(int g=-1;g<=1;g+=2)add(h,cyl(q-V{0,g*.40f,.045f},.034f,.04f,.01f),BRASS);add(h,cap(q,{0,-.72f,-.05f},{0,.72f,-.05f},.010f,.010f),LENS);add(h,cap(q,{0,0,-.10f},{0,0,.42f},.011f,.011f),GLOW);add(h,cap(q,{0,0,.40f},{0,0,.50f},.030f,.003f),GLOW);V c=b.chest.in(P)-V{.05f,.22f,-.20f};c=tmul(RZ(.5f),c);add(h,cyl(c,.06f,.20f,.02f),BOOT);for(int k=0;k<3;k++)add(h,cap(c,{(k-1)*.03f,.18f,0},{(k-1)*.045f,.32f,0},.012f,.018f),GLOW);}
  else if(cae&&b.cls==3){for(int s=0;s<2;s++){V q=b.hand[s].in(P);q=tmul(RX(s?1.15f:.85f),q);add(h,cap(q,{0,-.05f,-.06f},{0,-.05f,.08f},.022f,.022f),BOOT);add(h,box(q-V{0,-.05f,.10f},{.05f,.022f,.014f},.006f),BRASS);V r=q-V{0,-.05f+.10f*q.z*q.z,.36f};add(h,box(r,{.010f,.040f*clampf(1.35f-(q.z)*1.4f,.2f,1),.26f},.006f),IRON);add(h,box(r-V{0,-.036f,0},{.013f,.010f,.24f},.004f),GLOW);}V q=b.chest.in(P);add(h,skirt(q-V{0,.37f,0},0,.15f,.09f,.13f,.95f,.028f),CLOTH);add(h,cap(q,{.06f,.40f,-.12f},{.12f,.05f,-.30f-.2f*fabsf(b.p.coat)},.045f,.02f),CLOTH);}
  else if(cae){V q=b.wep.in(P);add(h,cap(q,{0,-.75f,0},{0,1.02f,0},.019f,.019f),POLE);add(h,cyl(q-V{0,-.76f,0},.032f,.05f,.01f),BRASS);add(h,cyl(q-V{0,0,0},.027f,.13f,.01f),GLOVE);add(h,cyl(q-V{0,.93f,0},.034f,.06f,.012f),BRASS);
    {V r=q-V{0,1.09f,.13f};F d=torz({r.z,r.y,r.x},.135f,.024f);d=std::max(d,std::min(r.z*.8f-r.y*.6f-.075f,1.f)-(r.y>.05f?1.f:0.f));add(h,d,IRON);add(h,cap(q,{0,1.06f,.26f},{0,.99f,.275f},.026f,.006f),IRON);}
    {V r=b.wep.out({0,1.0f,.07f});V c=P-V{r.x,r.y-.10f,r.z}; if(1){V k=b.wep.out({0,1.02f,.15f});c=P-(k+V{0,-.17f,0});add(h,cap(P,k,k+V{0,-.10f,0},.007f,.007f),IRON);}
     add(h,cyl(c-V{0,.075f,0},.052f,.012f,.008f),BRASS);add(h,cyl(c-V{0,-.075f,0},.052f,.012f,.008f),BRASS);add(h,ell(c,{.046f,.068f,.046f}),GLOW);}}
  if(who==3){V q=P;for(int i=0;i<6;i++){F a=i*1.047f+b.t*.4f;V c=b.hip.o+V{cosf(a)*.27f,-.38f-.03f*i,sinf(a)*.24f};add(h,cap(q,c,c+V{cosf(a+.9f)*.14f,.16f,sinf(a+.9f)*.14f},.055f,.004f),SMOKE);}
    V s=b.chest.o;for(int i=0;i<4;i++){V c=s+V{(i-1.5f)*.11f,.36f,-.10f};add(h,cap(q,c,c+V{(i-1.5f)*.07f,.14f+.04f*sinf(b.t+i),-.17f},.05f,.003f),SMOKE);}}
  if(who==4){if(!BARE)for(int s=0;s<2;s++){V q=b.hand[s].in(P);q=tmul(RX(s?1.2f:.9f),q);add(h,box(q-V{0,-.05f,.17f},{.008f,.035f,.17f},.006f),IRON);add(h,cyl(q-V{0,-.05f,0},.022f,.05f,.01f),BOOT);}V q=b.chest.in(P);add(h,skirt(q-V{0,.37f,0},0,.15f,.09f,.13f,.95f,.025f),CLOTH);}
  if(who==9||who==10){V q=b.wep.in(P);add(h,cap(q,{0,-.55f,0},{0,1.0f,0},.018f,.018f),POLE);if(who==9){add(h,ell(q-V{0,1.13f,0},{.035f,.17f,.05f}),IRON);add(h,sph(q-V{0,.95f,0},.05f),GLOW);}else{add(h,box(q-V{0,.95f,.10f},{.012f,.24f,.13f},.01f),IRON);add(h,box(q-V{0,.95f,-.10f},{.012f,.14f,.07f},.01f),GOLD);}}
  if(who==14){V q=P;for(int i=0;i<9;i++){F a=i*.698f+b.t*.4f;V c=b.hip.o+V{cosf(a)*.20f,-.30f-.05f*(i%4),sinf(a)*.20f};add(h,cap(q,c,c+V{cosf(a+.9f)*.16f,.15f,sinf(a+.9f)*.16f},.06f,.004f),SMOKE);}for(int s=0;s<2;s++)for(int k=-1;k<2;k++){V p0=b.hand[s].out({k*.03f,-.05f,.01f}),p1=b.hand[s].out({k*.055f,-.24f,.05f});add(h,cap(P,p0,p1,.022f,.004f),SMOKE);}}
  if(who==15){V hq=b.head.in(P)*(1/1.12f);F hd=std::max(ell(hq-V{0,.14f,-.02f},{.158f,.178f,.165f}),-(ell(hq-V{0,.10f,.12f},{.105f,.135f,.13f})));add(h,hd*1.05f,COATIN);V q=b.chest.in(P);add(h,skirt(q-V{0,.30f,0},-.12f,.24f,.14f,.13f,.9f,.02f),COATIN);V c=b.hip.o+V{0,.30f,.26f};add(h,ell(P-c,{.05f,.03f,.05f}),BRASS);add(h,smin(ell(P-c-V{0,.07f,0},{.045f,.065f,.045f}),cap(P,c+V{0,.08f,0},c+V{.01f*sinf(b.t),.20f,0},.03f,.004f),.03f),GLOW);}
  if(who==8){V q=P-V{-.30f,0,.25f};add(h,cap(q,{0,0,0},{0,.95f,0},.018f,.022f),WOOD);}
  if(who==1&&!BARE){V q=b.hand[0].in(P)-V{0,-.10f,.07f};M3 r=RX(1.0f);q=tmul(r,q);V k{fabsf(q.x),q.y,q.z};k=tmul(RZ(.22f),k);add(h,box(k-V{.10f,0,0},{.10f,.022f,.125f},.006f),PAPER);add(h,box(k-V{.105f,-.028f,0},{.112f,.008f,.137f},.005f),GOLD);
    for(int i=0;i<3;i++){F a=i*2.094f+b.t*.33f;V c=b.chest.o+V{cosf(a)*.42f,.30f+.10f*sinf(b.t*.5f+i*2),sinf(a)*.42f};V u=P-c;add(h,cap(u,{0,-.05f,0},{0,.05f,0},.012f,.012f),COIL);for(int j=-1;j<=1;j++)add(h,tor(u-V{0,j*.034f,0},.034f,.0095f),COIL);}}
  if(who==2&&!BARE){V q=b.fa[0].in(P)-V{.02f,-.13f,.0f};M3 r=mm(RX(-1.35f),RY(0));q=P-b.fa[0].out({0,-.16f,0});M3 f=mm(RY(.55f+b.p.twist*.3f),RX(-.08f));q=tmul(f,q)-V{.04f,-.14f,.13f};
    V c=q;c.z+=(q.x*q.x)*.45f;F d=box(c,{.27f,.42f,.028f},.02f);d=std::max(d,fabsf(q.x)*.75f+fabsf(q.y)*.55f-.36f);add(h,d*.8f,IRON);F rm=std::max(fabsf(fabsf(q.x)*.75f+fabsf(q.y)*.55f-.335f)-.028f,box(c,{.275f,.425f,.042f},.012f));add(h,rm*.75f,BRASS);
    add(h,box(c,{.27f*.85f,.032f,.042f},.01f),BRASS);add(h,ell(c-V{0,0,.02f},{.085f,.085f,.05f}),GLOW);
    q=b.wep.in(P);add(h,cap(q,{0,-.30f,0},{0,.62f,0},.024f,.024f),WOOD);add(h,box(q-V{0,.62f,.0f},{.085f,.085f,.19f},.022f),IRON);for(int s=-1;s<=1;s+=2)add(h,box(q-V{0,.62f,s*.15f},{.097f,.097f,.025f},.012f),BRASS);}
  return h;}
static V rgb(int h){auto g=[](int v){return powf(v/255.f,2.2f);};return{g(h>>16&255),g(h>>8&255),g(h&255)};}
struct Boss;
static Mat paintPerson(int m,V P,const Body&b){int who=b.who;bool ve=who==3;V q=b.chest.in(P),hq=b.hip.in(P);
  static const int SK[]={0xE0AC86,0xEBC3A4,0xC98E66,0x3A3550,0x9FA6C4,0xF0C8AC,0xD8A47C,0xE4B494,0xD8B49C,0xD0A080,0xB87C58,0xEED8C4,0xA8AECC,0xF4DCC8,0x15101F,0xC89878};
  static const int HR[]={0x4A2C20,0xD8DCEA,0x6E4028,0x1C1430,0x3C5C74,0x5A3626,0x3A3030,0x7A3E28,0xC8C8C8,0x202028,0x30201C,0xF2F2F6,0xC4D4E8,0xE8D08C,0x0C0814,0xE8E4F0};
  static const int CT[]={0,0,0,0,0x2F4668,0xE4D4A8,0x7C6246,0x8A4652,0x6A6458,0x34507A,0x6C2438,0xF0EADC,0x465C64,0xF6F0E4,0x1A1426,0x8A3A22};
  static const int PN[]={0,0,0,0,0x22303C,0x8A7458,0x40403C,0x3C3440,0x4A443C,0x28344C,0x28222C,0xD8CCB4,0x303C48,0xE4DCC8,0x100C1A,0x3A2420};
  if(who>=4){switch(m){case HAIR:return{rgb(HR[who]),.4f,16,0};case CLOTH:return{rgb(0xC0483C),.08f,10,0};case COAT:{V c=rgb(CT[who]);if(who==5&&hq.y<-.44f)c=rgb(0xC06858);if(who==5&&q.z>0&&fabsf(q.x)<.012f&&q.y>0)c=c*.6f;if((who==11||who==13||who==10)&&(hq.y<-.72f||(q.z>0&&q.y>-.1f&&q.y<.44f&&fabsf(fabsf(q.x)-.06f)<.014f)))c=rgb(0xE8B84C);if(who==9&&q.z>0&&fabsf(q.x)<.09f&&q.y>.05f&&q.y<.36f)c=rgb(0x8A98B0);if(who==6&&q.z>0&&fabsf(fabsf(q.x)-.09f)<.02f&&q.y<.44f)c=c*.5f;if(who==4&&q.z>0&&fabsf(q.x-q.y*.5f+.08f)<.025f&&q.y<.44f&&q.y>-.05f)c=rgb(0x9CB4CC);if(who==12&&hq.y<-.14f)c=rgb(0x68B8B0);return{c,who==9?.4f:.1f,14,0};}
     case COATIN:return{rgb(CT[who])*.6f,.1f,10,0};case PANTS:return{rgb(PN[who]),.08f,10,0};case BOOT:return{rgb(who==14?0x0C0814:who==11||who==13?0xC8A860:0x4A3426),.3f,20,0};case GLOVE:return{rgb(who==9?0x2A2E3A:who==10?0x3A1820:who==4?0x24344A:who==12?0x3C4C54:0x5E4630),.2f,14,0};case SKIN:return{rgb(SK[who]),.12f,12,0};
     case GLOW:return{rgb(0xFFD060),.3f,20,1};case BEARD:return{rgb(HR[who]),.2f,12,0};case IRON:return{rgb(who==9?0x6C7C94:0x8C8490),.9f,24,0};case SMOKE:return{rgb(0x2A2040),0,8,.25f};}}
  static const int KC[]={0x9C4C40,0x4456A8,0x4E7A48,0x46445C},KS[]={0xFFC040,0x58E0F0,0xF0A030,0xE03048};int cl=who==0?b.cls:-1;if(m==CLOTH)return{rgb(0xD02C40),.08f,10,0};
  switch(m){
  case HEAD:{V e=b.head.in(P)*(1/1.12f);Mat k{rgb(SK[who]),.12f,12,0};
    if(e.z>.05f){F ex=fabsf(e.x)-.042f,ey=e.y-.118f;if(ex*ex/(.021f*.021f)+ey*ey/(.021f*.021f)<1){if(ve||who==14)return{rgb(who==14?0xFFB040:0xFFF2C0),0,1,1};if(who==4||who==12)return{rgb(0xB0F4FF),0,1,.9f};k.c=fabsf(ex)<.011f?rgb(who==0?0x1C3A46:who==1?0x3A2A5C:0x2C1C10):rgb(0xF4EFE6);k.emi=.25f;}
      if(!ve&&who!=2&&fabsf(ex)<.026f&&fabsf(e.y-.150f+ex*(e.x>0?.0f:.0f))<.0065f)k.c=rgb(who==0?0x2A1A14:0x8A8490);if(!ve&&who!=2&&fabsf(e.x)<.022f&&fabsf(e.y-.052f)<.005f)k.c=rgb(who==1?0xA0383C:0x8C5040);}return k;}
  case SKIN:return{rgb(who==0?0xE0AC86:who==1?0xEBC3A4:who==2?0xC98E66:0x3A3550),.12f,12,0};
  case HAIR:return{rgb(who==0?0x4A2C20:who==1?0xD8DCEA:who==2?0x6E4028:0x1C1430),.45f,18,0};
  case COAT:{V c=rgb(cl>=0?KC[cl]:who==0?0x8C929C:who==1?0x1F7F86:who==2?0x5F6B3A:0x231C38);
    if(who==0||ve){bool torso=q.y>-.02f&&fabsf(q.x)<.19f;F st=fabsf(fabsf(q.x)-.105f+(q.y-.2f)*(q.z>0?.12f:.32f));
      if(torso&&q.y<.44f&&st<.025f)return{rgb(ve?0x6A4BC8:cl>=0?KS[cl]:0xF07818),.3f,20,0};if(torso&&q.z>0&&fabsf(q.y-.21f)<.022f&&fabsf(q.x)<.11f)return{rgb(ve?0x6A4BC8:cl>=0?KS[cl]:0xF07818),.3f,20,0};
      if(torso&&q.z>0&&fabsf(q.x)<.012f)c=c*.35f;
      if(!ve){if(hq.y<-.18f&&hq.y>-.36f&&hq.x>.05f&&hq.x<.22f&&hq.z<.12f)c=rgb(0x6B5A48);if(hq.y<-.30f&&hq.x<-.12f&&hq.z>-.1f)c=rgb(0x5E6E80);}
      if(hq.y<-.44f)c=c*.6f;}
    if(who==1){if(hq.y<-.55f||(q.y>-.05f&&q.y<.44f&&q.z>0&&fabsf(q.x)<.014f))c=rgb(0xE8B84C);else if(q.y>0&&q.z>0&&fabsf(q.x)<.075f-.10f*(.2f-q.y)*(q.y<.2f?1:0)&&q.y<.44f)c=rgb(0xF2EEE2);}
    if(who==2){if(q.z>.0f&&fabsf(q.x)<.155f&&q.y<.33f&&q.y>-.1f)c=rgb(0x8A4F28);if(hq.z>0&&hq.y<.1f)c=rgb(0x8A4F28);if(q.y>.30f&&q.z>0&&fabsf(fabsf(q.x)-.12f)<.022f)c=rgb(0x8A4F28);}
    return{c,.10f,10,0};}
  case COATIN:return{rgb(who==0?0x5E6470:0x120E20),.08f,10,0};
  case PANTS:return{rgb(who==0?0x2C3850:who==1?0x26304A:who==2?0x4A3A2C:0x100C1C),.08f,10,0};
  case BOOT:return{rgb(who==0?0x5A3A24:who==1?0x3C2430:who==2?0x3E2A1C:0x0E0A18),.35f,22,0};
  case GLOVE:return{rgb(who==0?0x7E5230:who==2?0x6A4424:0x2C2248),.25f,16,0};
  case BRASS:return{rgb(ve?0x5A5078:0xD8A040),.9f,30,0};case GOLD:return{rgb(0xE8B84C),.8f,28,0};
  case LENS:return{rgb(ve?0x9C80FF:0x48D8E0),1.f,50,.45f};
  case POLE:return{rgb(ve?0x3A3458:0x8894A4),.9f,30,0};case IRON:return{rgb(ve?0x4A4268:who==2?0x76808C:0xA4AEBA),.9f,26,0};
  case GLOW:return{rgb(ve?0x2A1850:0xFFD060),.3f,20,ve?.2f:1.f};
  case PAPER:return{rgb(0xF8F0D8),.05f,8,.15f};case COIL:return{rgb(0x7CF4FF),.4f,20,.85f};
  case BEARD:return{rgb(0xA4603A),.25f,14,0};case WOOD:return{rgb(0x7A5230),.2f,14,0};
  case SMOKE:return{rgb(0x2C1E50),.0f,8,.3f};}
  return{{1,0,1},0,1,0};}
