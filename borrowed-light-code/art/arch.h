#pragma once
// Buildings and fittings for the rooms. Extra materials follow the ones in things.h.
enum{X_BRICK=40,X_PLASTER,X_TIMBER,X_TILE,X_WIN,X_DARKWIN,X_IRON,X_BRASS,X_DOOR,X_SIGN,X_CLOTHA,X_CLOTHB,X_RUG,X_SHEET,X_STONE,X_RIVET,X_SPHERE,X_LEAF,X_BOOKS,X_POT,X_WATER,X_GLOWBLUE,X_MARBLE,X_BLACK,X_FLOOR,X_VALVE,X_ROPE,X_EMBER,X_CARD,X_PANEL};
struct Ob{int id;V p;F yaw,s,a,b,c,d;int st;Body*body;int pose;};
static F hash2(int a,int b){unsigned h=a*374761393u+b*668265263u;h=(h^(h>>13))*1274126177u;return ((h^(h>>16))&0xFFFF)/65535.f;}
static F noise3(V p){auto f=[](F t){return t*t*(3-2*t);};int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);F u=f(p.x-x),v=f(p.y-y),w=f(p.z-z);auto h=[&](int i,int j,int k){return hash2((x+i)*57+(z+k)*131,(y+j)*17+(x+i));};
 return mixf(mixf(mixf(h(0,0,0),h(1,0,0),u),mixf(h(0,1,0),h(1,1,0),u),v),mixf(mixf(h(0,0,1),h(1,0,1),u),mixf(h(0,1,1),h(1,1,1),u),v),w);}
static F fbm(V p){return noise3(p)*.55f+noise3(p*2.1f+V{5,3,1})*.3f+noise3(p*4.3f+V{1,7,2})*.15f;}
// a: half width, b: height, c: half depth; st: bits 0-1 wall, 2 pitched roof, 3 balcony, 4 pipes, 5 no door, 6 awning, 7 unlit; d: door x
static H gBuild(const Ob&o,V p){H h{9,0};auto A=[&](F d,int m){add(h,d,m);};F w=o.a,ht=o.b,dp=o.c;int st=o.st,sd=o.pose;
 int wall=(st&3)==0?X_BRICK:(st&3)==1?X_PLASTER:(st&3)==2?X_TIMBER:X_STONE;A(box(p-V{0,ht*.5f,0},{w,ht*.5f,dp},.02f),wall);
 int nf=std::max(1,(int)((ht-.4f)/1.9f));for(int k=1;k<=nf;k++)A(box(p-V{0,k*1.9f+.12f,0},{w+.06f,.055f,dp+.06f},.02f),X_TIMBER);
 for(int g=-1;g<=1;g+=2)A(box(p-V{g*(w-.05f),ht*.5f,dp},{.10f,ht*.5f,.05f},.02f),X_TIMBER);
 {int fl=clampf(floorf(p.y/1.9f),0,nf-1);int nx=std::max(1,(int)(w*2/1.45f));F px=w*2/nx;int ix=clampf(floorf((p.x+w)/px),0,nx-1);F cx=-w+(ix+.5f)*px;bool door=!(st&32)&&fl==0&&fabsf(cx-o.d)<px*.5f;
  if(!door){V q=p-V{cx,fl*1.9f+1.12f,dp};A(box(q,{.36f,.47f,.055f},.015f),X_TIMBER);bool lit=!(st&128)&&hash2(ix*7+sd*13,fl*5+sd)>.42f;A(box(q,{.29f,.40f,.07f},.01f),lit?X_WIN:X_DARKWIN);A(box(q,{.018f,.40f,.08f},.005f),X_TIMBER);A(box(q,{.29f,.018f,.08f},.005f),X_TIMBER);A(box(q-V{0,-.52f,.05f},{.42f,.035f,.10f},.015f),X_STONE);if(hash2(ix+sd,fl+3)>.72f)A(box(q-V{0,-.44f,.13f},{.30f,.07f,.07f},.03f),X_LEAF);
   for(int g=-1;g<=1;g+=2)if(hash2(ix+sd*3,fl)>.45f)A(box(q-V{g*.52f,0,.02f},{.13f,.45f,.03f},.01f),X_DOOR);}
  if(!(st&32)){V q=p-V{o.d,.95f,dp};A(box(q,{.50f,.98f,.09f},.03f),X_TIMBER);A(box(q-V{0,-.03f,.03f},{.40f,.90f,.08f},.02f),X_DOOR);A(sph(q-V{.28f,-.02f,.13f},.035f),X_BRASS);A(box(q-V{0,.72f,.05f},{.26f,.12f,.08f},.01f),X_WIN);A(box(q-V{0,-.93f,.25f},{.58f,.06f,.26f},.02f),X_STONE);}}
 if(st&4){F r=dp+.28f;V q=p-V{0,ht,0};F sl=std::max((fabsf(q.z)*.62f+q.y-r*.62f)*.85f,std::max(fabsf(q.x)-w-.18f,-q.y-.02f));A(sl,X_TILE);A(cylx(q-V{0,r*.62f,0},.07f,w+.2f,.02f),X_TIMBER);V c=q-V{w*.5f,.95f,-dp*.35f};A(box(c,{.20f,.62f,.20f},.02f),X_BRICK);A(box(c-V{0,.62f,0},{.25f,.06f,.25f},.02f),X_STONE);}
 else{V q=p-V{0,ht,0};A(std::max(box(q,{w+.08f,.16f,dp+.08f},.02f),-box(q-V{0,.12f,0},{w-.12f,.2f,dp-.12f},.02f)),X_STONE);V t=q-V{-w*.4f,.55f,-dp*.2f};if(sd&1){A(cyl(t,.42f,.42f,.04f),X_IRON);A(tor(t-V{0,.25f,0},.42f,.03f),X_BRASS);A(tor(t-V{0,-.2f,0},.42f,.03f),X_BRASS);}else A(box(t-V{0,-.2f,0},{.45f,.28f,.35f},.03f),X_IRON);A(cyl(q-V{w*.55f,.5f,-dp*.3f},.10f,.55f,.02f),X_IRON);}
 if(st&8&&nf>1){V q=p-V{w*.35f,1.98f,dp+.35f};A(box(q,{.75f,.05f,.38f},.02f),X_TIMBER);V r{q.x,q.y-.5f,q.z-.36f};A(box(r,{.76f,.03f,.03f},.01f),X_IRON);F fx=fmodf(q.x+4.f,.25f)-.125f;A(std::max(box({fx,q.y-.26f,q.z-.36f},{.014f,.25f,.014f},.005f),fabsf(q.x)-.76f),X_IRON);for(int g=-1;g<=1;g+=2)A(cap(q,{g*.6f,-.05f,.25f},{g*.6f,-.45f,-.33f},.03f,.03f),X_IRON);}
 if(st&16){A(cap(p,{-w+.22f,0,dp+.12f},{-w+.22f,ht-.2f,dp+.12f},.075f,.075f),X_BRASS);for(int k=0;k<(int)ht;k++)A(cyl(p-V{-w+.22f,k+.5f,dp+.12f},.10f,.035f,.01f),X_IRON);A(cap(p,{-w+.22f,ht*.45f,dp+.12f},{w-.1f,ht*.45f-.1f,dp+.12f},.045f,.045f),X_IRON);}
 if(st&64){V q=p-V{o.d,2.0f,dp+.42f};q=tmul(RX(.38f),q);F s=fmodf(p.x+8,.36f);A(box(q,{.95f,.025f,.48f},.01f),s<.18f?X_CLOTHA:X_CLOTHB);}
 return h;}
static H gArch(const Ob&o,V p){H h{9,0};auto A=[&](F d,int m){add(h,d,m);};switch(o.id){
 case 300:return gBuild(o,p);
 case 301:{ // wall: a half length, b height, c half thickness. st 0 brick 1 plaster+panel 2 iron 3 rock 4 marble 5 black glass
   int m=o.st==0?X_BRICK:o.st==1?X_PLASTER:o.st==2?X_RIVET:o.st==3?X_STONE:o.st==4?X_MARBLE:X_BLACK;F d=box(p-V{0,o.b*.5f,0},{o.a,o.b*.5f,o.c},.02f);if(o.st==3)d=(d-.12f+.28f*(fbm(p*1.4f)-.2f))*.65f;A(d,m);if(o.st==1){A(box(p-V{0,.45f,0},{o.a,.45f,o.c+.04f},.02f),X_PANEL);A(box(p-V{0,.93f,0},{o.a,.045f,o.c+.07f},.02f),X_TIMBER);A(box(p-V{0,o.b-.05f,0},{o.a+.02f,.07f,o.c+.06f},.02f),X_TIMBER);}if(o.st==0||o.st==2||o.st==4||o.st==5)A(box(p-V{0,o.b,0},{o.a+.04f,.07f,o.c+.05f},.02f),o.st==4||o.st==5?X_BRASS:X_IRON);break;}
 case 302:{F st=o.st;(void)st;F n=o.b/.2f;for(int k=0;k<(int)n;k++)A(box(p-V{0,.1f+k*.1f,-k*.28f},{o.a,.1f+k*.1f,.15f},.015f),X_STONE);break;} // stairs going up, away
 case 303:{F L=o.a;F sag=.35f*(1-(p.x/L)*(p.x/L));A(cap({p.x,p.y+sag,p.z},{-L,0,0},{L,0,0},.018f,.018f),X_IRON);int n=o.st;F st=2*L/n;F k=clampf(roundf(p.x/st),-(n-1)/2.f,(n-1)/2.f);V q{p.x-k*st,p.y+.35f*(1-(k*st/L)*(k*st/L))+.13f,p.z};A(ell(q,{.065f,.09f,.065f}),X_EMBER);break;} // hanging lamps
 case 304:{F L=o.a;F sag=.4f*(1-(p.x/L)*(p.x/L));A(cap({p.x,p.y+sag,p.z},{-L,0,0},{L,0,0},.012f,.012f),X_ROPE);for(int k=-2;k<=2;k++){F x=k*L*.36f;V q=p-V{x,-.4f*(1-(x/L)*(x/L))-.28f,0};A(box(q,{.17f,.26f,.018f},.01f),k&1?X_CLOTHB:k?X_SHEET:X_CLOTHA);}break;} // washing
 case 305:{A(cyl(p-V{0,.42f,0},.28f+.05f*cosf((p.y-.42f)*3),.42f,.04f),X_DOOR);for(int k=0;k<3;k++)A(tor(p-V{0,.12f+k*.3f,0},.30f+(k==1?.035f:0),.022f),X_IRON);A(cyl(p-V{0,.83f,0},.25f,.012f,.005f),X_TIMBER);break;}
 case 306:{A(box(p-V{0,.25f,0},{.55f,.13f,1.05f},.03f),X_TIMBER);A(box(p-V{0,.44f,0},{.52f,.11f,1.0f},.07f),X_SHEET);A(box(p-V{0,.50f,.32f},{.55f,.10f,.70f},.07f),o.st?X_CLOTHB:X_CLOTHA);A(ell(p-V{0,.60f,-.72f},{.34f,.10f,.20f}),X_SHEET);A(box(p-V{0,.55f,-1.06f},{.58f,.45f,.05f},.03f),X_TIMBER);break;}
 case 307:{F bx=box(p-V{0,.95f,0},{o.a,.95f,.20f},.02f),in=box(p-V{0,.98f,.14f},{o.a-.06f,.86f,.24f},.01f);A(std::max(bx,-in),X_TIMBER);for(int s=0;s<4;s++){A(box(p-V{0,.13f+s*.44f,0},{o.a-.04f,.025f,.18f},.005f),X_TIMBER);F c=floorf(p.x/.14f);F bh=.11f+.07f*hash2((int)c,s+5);V q{p.x-(c+.5f)*.14f,p.y-(.155f+s*.44f)-bh,p.z+.01f};if(fabsf(p.x)<o.a-.12f)A(std::max(box(q,{.056f,bh,.13f},.012f),.0f+fabsf(p.x)-o.a+.12f)*.8f,o.st==1?(hash2((int)c+9,s)>.5f?X_POT:X_BRASS):X_BOOKS);}break;}
 case 308:{A(box(p-V{0,.42f,0},{.50f,.42f,.36f},.05f),X_IRON);A(box(p-V{0,.36f,.36f},{.22f,.16f,.03f},.02f),X_EMBER);A(box(p-V{0,.36f,.385f},{.24f,.02f,.02f},.005f),X_IRON);A(box(p-V{0,.86f,0},{.54f,.03f,.40f},.015f),X_BLACK);A(cyl(p-V{.25f,1.8f,-.15f},.09f,1.0f,.02f),X_IRON);A(cyl(p-V{-.18f,1.0f,.02f},.17f,.12f,.04f),X_BRASS);A(cyl(p-V{-.18f,1.13f,.02f},.18f,.015f,.01f),X_BRASS);break;}
 case 309:{A(box(p,{.62f,.75f,.07f},.02f),X_TIMBER);A(box(p,{.52f,.65f,.09f},.01f),o.st?X_GLOWBLUE:X_WIN);A(box(p,{.022f,.65f,.11f},.005f),X_TIMBER);A(box(p-V{0,.12f,0},{.52f,.022f,.11f},.005f),X_TIMBER);A(box(p-V{0,-.82f,.10f},{.74f,.05f,.17f},.02f),X_TIMBER);for(int g=-1;g<=1;g+=2){V q=p-V{g*.62f,.02f,.13f};q.z+=.025f*sinf(q.x*34);A(box(q,{.15f,.82f,.02f},.01f)*.8f,X_CLOTHB);}break;}
 case 310:A(box(p-V{0,.012f,0},{o.a,.018f,o.c},.01f),X_RUG);break;
 case 311:{A(box(p-V{0,1.05f,0},{.58f,1.08f,.10f},.03f),X_TIMBER);A(box(p-V{0,1.0f,.05f},{.46f,1.0f,.09f},.02f),X_DOOR);A(sph(p-V{.33f,1.0f,.17f},.04f),X_BRASS);for(int k=0;k<2;k++)A(box(p-V{0,.55f+k*.9f,.13f},{.32f,.30f,.025f},.02f),X_TIMBER);break;}
 case 312:{A(box(p-V{0,.42f,0},{o.a,.04f,.20f},.02f),X_TIMBER);for(int g=-1;g<=1;g+=2)A(box(p-V{g*(o.a-.12f),.2f,0},{.04f,.2f,.16f},.01f),X_IRON);if(o.st)A(box(p-V{0,.72f,-.18f},{o.a,.16f,.025f},.015f),X_TIMBER);break;}
 case 313:{A(cap(p,{0,0,-.35f},{0,0,.35f},.025f,.025f),X_IRON);A(box(p-V{0,-.38f,.05f},{o.a,.28f,.03f},.02f),X_TIMBER);A(box(p-V{0,-.38f,.05f},{o.a-.05f,.22f,.045f},.01f),X_SIGN);break;}
 case 314:{ // the meter house counter, where light is paid for
   A(box(p-V{0,1.6f,-.5f},{2.2f,1.6f,.6f},.04f),X_RIVET);A(box(p-V{0,.55f,.35f},{1.9f,.55f,.28f},.03f),X_PANEL);A(box(p-V{0,1.13f,.38f},{2.0f,.045f,.36f},.02f),X_BRASS);V q=p-V{0,1.75f,.11f};A(box(q,{1.75f,.55f,.03f},.02f),X_WIN);F bx=fmodf(q.x+8,.22f)-.11f;A(std::max(box({bx,q.y,q.z-.05f},{.014f,.56f,.014f},.005f),fabsf(q.x)-1.75f),X_BRASS);A(box(p-V{0,2.75f,.15f},{1.9f,.30f,.08f},.03f),X_SIGN);A(cylz(p-V{0,3.55f,.12f},.48f,.09f,.03f),X_BRASS);A(cylz(p-V{0,3.55f,.18f},.40f,.05f,.01f),X_SHEET);A(cap(p,{0,3.55f,.25f},{.05f,3.83f,.25f},.02f,.012f),X_BLACK);A(cap(p,{0,3.55f,.25f},{-.2f,3.45f,.25f},.024f,.014f),X_BLACK);for(int g=-1;g<=1;g+=2)A(cyl(p-V{g*2.1f,1.6f,.2f},.14f,1.6f,.03f),X_BRASS);break;}
 case 315:{F L=o.a;A(cap(p,{-L,.95f,0},{L,.95f,0},.03f,.03f),o.st?X_BRASS:X_IRON);A(cap(p,{-L,.5f,0},{L,.5f,0},.018f,.018f),X_IRON);F n=std::max(1.f,roundf(L*2/1.2f)),st=2*L/n;F k=clampf(roundf((p.x+L)/st),0,n);V q{p.x+L-k*st,p.y,p.z};A(cap(q,{0,0,0},{0,1.0f,0},.03f,.03f),X_IRON);A(sph(q-V{0,1.02f,0},.05f),o.st?X_BRASS:X_IRON);break;}
 case 316:{F L=o.a;A(cap(p,{-L,0,0},{L,0,0},o.b,o.b),o.st?X_BRASS:X_IRON);F k=clampf(roundf(p.x/1.4f),-floorf(L/1.4f),floorf(L/1.4f));A(cylx({p.x-k*1.4f,p.y,p.z},o.b+.035f,.05f,.015f),o.st?X_IRON:X_BRASS);break;}
 case 317:{F R=o.a;A(sph(p,R),X_SPHERE);for(int k=0;k<3;k++){V q=tmul(RY(k*1.05f),p);A(torz(q,R+.12f,.07f),X_BRASS);}A(tor(p,R+.13f,.10f),X_BRASS);A(tor(p-V{0,R*.7f,0},R*.75f,.06f),X_IRON);A(tor(p-V{0,-R*.7f,0},R*.75f,.06f),X_IRON);break;}
 case 318:{F r=o.a;F d=hypotf(p.x,p.z)-r;A(std::max(fabsf(d)-.12f,fabsf(p.y-.25f)-.25f),X_STONE);A(cyl(p-V{0,.30f,0},r,.03f,.01f),X_WATER);A(cyl(p-V{0,.6f,0},.16f,.6f,.03f),X_STONE);A(std::max(ell(p-V{0,1.25f,0},{.55f,.22f,.55f}),p.y-1.25f),X_STONE);A(cyl(p-V{0,1.24f,0},.48f,.02f,.01f),X_WATER);A(sph(p-V{0,1.55f,0},.17f),X_SPHERE);break;} // fountain with a small lamp
 case 319:{V q=p;F in=std::max(hypotf(q.x,std::max(q.y-1.6f,0.f))-o.a,-q.y);F out=box(q-V{0,o.b*.5f,0},{o.a+.6f,o.b*.5f,o.c},.05f);A(std::max(out,-in),o.st==4?X_MARBLE:o.st==2?X_RIVET:X_STONE);F rm=fabsf(hypotf(q.x,std::max(q.y-1.6f,0.f))-o.a-.10f)-.11f;A(std::max(rm,fabsf(q.z)-o.c-.07f),o.st==4?X_BRASS:X_IRON);A(box(q-V{0,o.b*.5f,-o.c-.4f},{o.a+.5f,o.b*.5f,.3f},.02f),X_BLACK);break;} // archway
 case 320:{F w=o.a,ht=2.1f;A(box(p-V{0,ht,0},{w,.05f,w},.02f),X_IRON);A(box(p-V{0,.05f,0},{w,.05f,w},.02f),X_IRON);V q{fabsf(p.x),p.y,fabsf(p.z)};if(q.x<q.z)std::swap(q.x,q.z);F fz=fmodf(q.z+4.f,.24f)-.12f;A(std::max(cyl({q.x-w+.03f,p.y-ht*.5f,fz},.034f,ht*.5f,.005f),q.z-w),X_BRASS);break;} // cage
 case 321:{for(int g=-1;g<=1;g+=2)A(box(p-V{0,.07f,g*.55f},{o.a,.05f,.04f},.01f),X_BRASS);F x=fmodf(p.x+40,.6f)-.3f;A(std::max(box({x,p.y-.02f,p.z},{.11f,.04f,.8f},.01f),fabsf(p.x)-o.a),X_TIMBER);break;}
 case 322:{F d=smin(cap(p,{0,0,0},{.05f,o.b,.03f},o.a,.05f),cap(p,{.45f,0,.2f},{.5f,o.b*.6f,.2f},o.a*.6f,.04f),.2f);d=smin(d,cap(p,{-.4f,0,.25f},{-.45f,o.b*.42f,.25f},o.a*.55f,.04f),.2f);A((d+.05f*sinf(p.y*13+p.x*4))*.75f,X_STONE);break;} // stalagmites
 case 323:{A(box(p-V{0,.3f,.1f},{1.3f,.3f,1.2f},.05f),X_BLACK);A(box(p-V{0,.95f,0},{.62f,.35f,.6f},.06f),X_BRASS);A(box(p-V{0,2.3f,-.55f},{.7f,1.7f,.10f},.05f),X_BLACK);A(box(p-V{0,1.6f,-.42f},{.48f,.85f,.06f},.04f),X_CLOTHA);for(int g=-1;g<=1;g+=2){A(box(p-V{g*.68f,1.4f,0},{.10f,.14f,.55f},.04f),X_BRASS);A(cap(p,{g*.7f,4.0f,-.55f},{g*1.3f,5.0f,-.55f},.08f,.02f),X_BRASS);}A(sph(p-V{0,4.2f,-.5f},.28f),X_SPHERE);break;}
 case 324:{A(box(p-V{0,.2f,0},{o.a,.2f,o.c},.04f),X_MARBLE);F d=box(p-V{0,.45f,0},{o.a-.1f,.16f,o.c-.1f},.08f)+.05f*sinf(p.x*17)*sinf(p.z*19);A(d*.7f,X_LEAF);{F cx=fmodf(p.x+20,.42f)-.21f,cz=fmodf(p.z+20,.42f)-.21f;A(std::max(sph({cx,p.y-.66f,cz},.075f),std::max(fabsf(p.x)-o.a+.15f,fabsf(p.z)-o.c+.15f)),o.st?X_EMBER:X_CLOTHA);}break;}
 case 325:{F R=o.a;A(torz(p-V{0,1.25f,.35f},R,.06f),X_VALVE);for(int k=0;k<3;k++){F a=k*1.047f;V u{cosf(a)*R,sinf(a)*R,0};A(cap(p-V{0,1.25f,.35f},u*-1.f,u,.035f,.035f),X_VALVE);}A(cap(p,{0,1.25f,-.3f},{0,1.25f,.42f},.09f,.09f),X_BRASS);A(box(p-V{0,.65f,-.3f},{.55f,.65f,.35f},.06f),X_RIVET);for(int g=-1;g<=1;g+=2){A(cylz(p-V{g*.33f,1.55f,.02f},.13f,.05f,.02f),X_BRASS);A(cylz(p-V{g*.33f,1.55f,.06f},.10f,.03f,.01f),X_SHEET);}break;} // the line valve
 case 326:{F d=smin(sph(p-V{0,2.3f,0},.95f),smin(sph(p-V{.7f,1.9f,.2f},.65f),sph(p-V{-.65f,2.0f,-.1f},.7f),.3f),.3f)+.07f*sinf(p.x*11)*sinf(p.y*12)*sinf(p.z*10);A(d*.75f,X_LEAF);A(cap(p,{0,0,0},{0,1.6f,0},.17f,.12f),X_TIMBER);if(o.st)for(int k=0;k<12;k++){F a=k*2.4f;A(sph(p-V{cosf(a)*.95f*sinf(.5f+k*.22f),1.45f+.13f*k,sinf(a)*.95f*sinf(.5f+k*.22f)},.10f),X_EMBER);}break;}
 case 327:{A(box(p-V{0,o.b*.5f,0},{o.a,o.b*.5f,o.c},.03f),o.st==1?X_MARBLE:o.st==2?X_RIVET:o.st==3?X_BLACK:X_STONE);A(box(p-V{0,o.b-.04f,0},{o.a+.05f,.05f,o.c+.05f},.02f),o.st==1||o.st==3?X_BRASS:X_IRON);break;} // plinth or ledge
 case 328:{F r=o.a;A(cyl(p-V{0,o.b*.5f,0},r,o.b*.5f,.04f),X_RIVET);for(int k=0;k<(int)(o.b/1.6f)+1;k++)A(tor(p-V{0,.2f+k*1.6f,0},r+.02f,.09f),X_BRASS);V q=polar(p,8);A(std::max(box({q.x,p.y-o.b*.5f,q.z-r},{.09f,o.b*.5f,.09f},.02f),-1.f),X_IRON);break;} // drum or tower body
 case 329:{A(box(p-V{0,.38f,0},{o.a,.04f,.42f},.02f),X_TIMBER);for(int g=-1;g<=1;g+=2)A(box(p-V{g*(o.a-.15f),.18f,0},{.05f,.18f,.35f},.01f),X_TIMBER);int n=o.a/.28f;F k=clampf(roundf(p.x/.5f),-n/2,n/2);V q{p.x-k*.5f,p.y-.45f,fabsf(p.z)-.2f};A(std::max(ell(q,{.13f,.09f,.13f}),q.y-.02f),X_SHEET);A(cyl(p-V{0,.5f,0},.03f,.09f,.01f),X_SHEET);A(ell(p-V{0,.63f,0},{.03f,.06f,.03f}),X_EMBER);break;} // long table with bowls
 }return h;}
static Mat paintX(int m,V p,V w,V n){ // p: in the object, w: in the world
 F f=fbm(w*2.2f);auto R=[&](int c){return rgb(c);};V c;F sp=.08f,sh=12,em=0;switch(m){
 case X_BRICK:{F u=(fabsf(n.x)>.6f?p.z:p.x)*4.2f,v=p.y*8.5f;int r=floorf(v);u+=(r&1)*.5f;int k=floorf(u);F fu=u-k,fv=v-r;bool j=fu<.08f||fv<.16f;F t=hash2(k+40,r);c=mix(R(0x7A4A3C),R(0x9A6248),t);if(t>.86f)c=R(0x5C4642);if(j)c=R(0x4A3E40);c=c*(.72f+.5f*f);break;}
 case X_PLASTER:c=mix(R(0x9A8A72),R(0xC0AC8C),f)*(p.y<.5f?.8f:1.f);if(noise3(w*1.3f)>.74f)c=R(0x7C5A48);break;
 case X_TIMBER:{F g=.5f+.5f*sinf((p.x+p.y*.2f+p.z)*46+noise3(w*3)*6);c=mix(R(0x4C3222),R(0x6E4A30),g*.6f+f*.4f);break;}
 case X_TILE:{F u=p.x*3.2f,v=p.z*4.4f;int r=floorf(v);u+=(r&1)*.5f;F fu=u-floorf(u),fv=v-r;F t=hash2(floorf(u),r);c=mix(R(0x3E4A60),R(0x5A6A84),t)*(.75f+.4f*f);if(fv<.16f||fu<.07f)c=c*.55f;sp=.2f;break;}
 case X_WIN:c=mix(R(0xFFB84C),R(0xFFE2A0),clampf(.5f+p.y*.2f-floorf(p.y*.2f)*.3f,0,1));em=1;break;
 case X_DARKWIN:c=R(0x1C2434);sp=.9f;sh=50;break;
 case X_IRON:c=mix(R(0x3A424E),R(0x5C6674),f);if(noise3(w*5)>.7f)c=mix(c,R(0x7A4430),.55f);sp=.45f;sh=20;break;
 case X_BRASS:c=mix(R(0x9C6C28),R(0xD8A448),f);sp=.9f;sh=26;break;
 case X_DOOR:{F g=floorf(p.x*6.5f);c=mix(R(0x3E5A54),R(0x54766C),hash2(g,3))*(.8f+.35f*f);if(p.x*6.5f-g<.08f)c=c*.6f;break;}
 case X_SIGN:c=mix(R(0xE8D49C),R(0xF6E8BC),f);if(fabsf(p.y-floorf(p.y))<.0f)c=c*.5f;{F l=sinf(p.x*23+sinf(p.x*9)*2);if(fabsf(p.x)<1.6f&&l>.1f&&fabsf(fmodf(p.y+10,.28f)-.14f)<.05f)c=R(0x5A3420);}break;
 case X_CLOTHA:c=R(0xB8483C)*(.8f+.4f*f);break;case X_CLOTHB:c=R(0x3E6C8C)*(.8f+.4f*f);break;case X_SHEET:c=R(0xE6E0CE)*(.85f+.25f*f);break;
 case X_RUG:{F e=fabsf(sinf(p.x*7))*.5f+fabsf(sinf(p.z*7))*.5f;c=e>.72f?R(0xD8B060):R(0x8C2F34);if(sinf(p.x*20)*sinf(p.z*20)>.6f)c=R(0x5A1E28);break;}
 case X_STONE:c=mix(R(0x5C6068),R(0x8A8C90),f);if(noise3(w*6)>.72f)c=c*.8f;break;
 case X_RIVET:{F u=fmodf(p.x+40,1.0f),v=fmodf(p.y+40,1.0f);c=mix(R(0x4A5564),R(0x6A7688),f);if(u<.04f||v<.04f)c=c*.5f;F du=std::min(u,1-u)-.12f,dv=fmodf(v+.05f,.25f)-.125f;if(du*du+dv*dv<.0011f)c=c*1.55f;if(noise3(w*2.4f)>.68f)c=mix(c,R(0x7E4A34),.6f);sp=.4f;sh=18;break;}
 case X_SPHERE:c=R(0xFFF0C0);em=1;break;
 case X_LEAF:c=mix(R(0x2C6A34),R(0x6AAE4C),noise3(w*7));break;
 case X_BOOKS:{int k=floorf(p.x/.14f),s=floorf((p.y-.13f)/.44f);static const int bc[]={0x8C3A34,0x3C5C80,0x4A7048,0xB08840,0x6A4470,0xC8B890};c=R(bc[(int)(hash2(k,s+4)*5.99f)]);break;}
 case X_POT:c=mix(R(0xA86440),R(0xD08C5C),f);sp=.3f;break;
 case X_WATER:c=mix(R(0x2E6E8C),R(0x7CC8DC),noise3({w.x*5,0,w.z*5}));sp=1;sh=40;em=.15f;break;
 case X_GLOWBLUE:c=R(0x6E8CC8);em=.8f;break;
 case X_MARBLE:c=mix(R(0xD8D2C4),R(0xF6F2E8),f);if(fabsf(noise3(w*2.6f)-.5f)<.02f)c=R(0xB8B0A4);sp=.35f;sh=30;break;
 case X_BLACK:c=mix(R(0x1A1822),R(0x2C2A3A),f);sp=.7f;sh=34;break;
 case X_VALVE:c=R(0xC03828);sp=.5f;break;case X_ROPE:c=R(0x8A7858);break;
 case X_EMBER:c=mix(R(0xFF9030),R(0xFFD878),f);em=1;break;
 case X_PANEL:{F g=fmodf(p.x+40,.5f);c=mix(R(0x5A3E2C),R(0x76543A),f);if(g<.035f)c=c*.5f;break;}
 default:c={1,0,1};}return{c,sp,sh,em};}
