// The 3D stage. A turning camera, a floor in true perspective, and people and things drawn from up to 32 angles.
#define F 256
#define TEX 24
#define CAMH 824
#define DIST 2664
typedef struct{ s32 x,z; s16 y; u8 type,pose,face,on,shadow,tint; s8 slot; s32 key; }Ent;
#define NE 28
static Ent E[NE]; static int ne; // in a fight: 0-2 enemies, 3-5 heroes
static int dgon,dgt,dgp; // dodging: whom the blow is for (9: everyone), frames since the gem began to fall, and when B was pressed
#define CUE 24
static int bigon=-1; static int bigkey; // a boss is one large picture in entity 0
static int camx,camz,camyaw,camyawT,camd=DIST,camdT=DIST,H0=43,sway=1,camspd=4,field;
static int light=50,lightS=50*16,flashw,eflash[3],heroflash,shake,fade=16,titlemode,wave,fogwhite; static u32 T; static u16 keys,hit;
static u32 lines[2][161][4] EW; static u32 foglb[2][161] EW; static u16 fogbase[161]; static u16 recip[161]; static u16 pal[512]; static u16 oam[512]; static int buf;
static u16 opal[256] EW; static const u16*bpal;
static struct{const u32*s;const u8*h;u32 d,n;}up[14]; static int nup,upbytes; static int hofs,vofs;
static int hudup,topup,scene=1,hitstop,knock; static int missed,maxline; static u16 ms[4]; static u32 vbn;
static int inroom,arealight; static const u16*palof(int t); static void remakepals(void);
#define ISROOM(a) (((a)>=8&&(a)<29)||((a)>=32&&(a)<37))
#define ROOMI(a) ((a)<29?(a)-8:(a)-11)
 static int cls_(void); static int T0(int t){ if(t==0){int c=cls_(); return c?S_CAE1+c-1:0;} return t; } static const Spr*sprt(int t){ t=T0(t); return inroom||!spr[t].g?&rspr[t]:&spr[t]; }
static int upl(const void*s,u32 d,u32 n){ if(nup<14&&upbytes+n<=17000){up[nup].s=s;up[nup].h=0;up[nup].d=d;up[nup++].n=n;upbytes+=n;return 1;} return 0; }
// one packed picture: rows of eight tiles, only the filled part of each row is stored
static int uplp(const u32*g,const u8*h,int f,u32 d,int rows){ int n=rows*200; if(nup<14&&upbytes+n<=17000){ h+=f*(rows+4); up[nup].s=g+*(const u32*)h*8; up[nup].h=h+4; up[nup].d=d; up[nup++].n=rows; upbytes+=n; return 1; } return 0; }
static const u32 zero32=0;
FAST static void upload(void){ for(int i=0;i<nup;i++){ const u32*s=up[i].s; u32 d=up[i].d; const u8*h=up[i].h; if(!h){ R32(0x40000D4)=(u32)s;R32(0x40000D8)=d;R32(0x40000DC)=0x84000000|up[i].n/4; continue; }
    for(int r=up[i].n;r;r--,d+=256){ int v=*h++,a=v&15,b=a+(v>>4); if(a){R32(0x40000D4)=(u32)&zero32;R32(0x40000D8)=d;R32(0x40000DC)=0x85000000|a*8;} if(b>a){R32(0x40000D4)=(u32)s;R32(0x40000D8)=d+a*32;R32(0x40000DC)=0x84000000|(b-a)*8;s+=(b-a)*8;} if(b<8){R32(0x40000D4)=(u32)&zero32;R32(0x40000D8)=d+b*32;R32(0x40000DC)=0x85000000|(8-b)*8;} } } nup=upbytes=0; }
static void unpack(u32*o,const u32*g,const u8*h,int f){ h+=f*12; const u32*s=g+*(const u32*)h*8; h+=4; for(int r=0;r<8;r++,o+=64){ int v=*h++,a=v&15,b=a+(v>>4); for(int i=0;i<a*8;i++)o[i]=0; for(int i=a*8;i<b*8;i++)o[i]=*s++; for(int i=b*8;i<64;i++)o[i]=0; } }
// ---- colour banks for the people in a scene
static int palkey; static u8 bankof[S_COUNT]; static u16 bankfree;
static struct{u8 k,b;}tbk[6]; static int ntb;
static void palreset(void){ remakepals(); bankfree=0xFF0F; ntb=0; for(int i=0;i<S_COUNT;i++)bankof[i]=255; for(int i=64;i<128;i++)opal[i]=objpal[i]; }
static void needpal(int t){ if(t>=S_COUNT||bankof[t]!=255)return; for(int b=0;b<16;b++)if(bankfree>>b&1){ bankfree&=~(1<<b); bankof[t]=b; palkey=-1; {const u16*q=palof(t); for(int i=0;i<16;i++)opal[b*16+i]=q[i];} return; } bankof[t]=0; }
static u32 bankt[16]; // when each bank was last drawn with; in the open land, a bank nobody is using is handed on
static void fieldpal(int t){ if(bankof[t]!=255&&bankof[t]!=0){bankt[bankof[t]]=T;return;} if(t==0){return;} int b=-1; for(int i=1;i<16;i++)if(bankfree>>i&1){b=i;break;} if(b<0){ u32 best=T; for(int i=1;i<16;i++)if((i<4||i>7)&&bankt[i]<best&&bankt[i]+2<T){best=bankt[i];b=i;} } if(b<0)return; bankfree&=~(1<<b); for(int i=0;i<S_COUNT;i++)if(bankof[i]==b)bankof[i]=255; bankof[t]=b; bankt[b]=T; palkey=-1; const u16*q=palof(t); for(int i=0;i<16;i++)opal[b*16+i]=q[i]; }
// the same person in different clothes: a few extra colour banks, one for each type and tint in the place
static int tintbank(int t,int c){ int k=t*4+c; for(int i=0;i<ntb;i++)if(tbk[i].k==k)return tbk[i].b; if(ntb<6)for(int b=15;b>7;b--)if(bankfree>>b&1){ bankfree&=~(1<<b); tbk[ntb].k=k; tbk[ntb++].b=b; const u16*q=sprt(t)->p; for(int i=0;i<16;i++){ int v=q[i],r=v&31,g=v>>5&31,bl=v>>10&31,m=max(r,max(g,bl)); int cloth=i>1&&(t==S_WOMAN?r*2>g*3+1&&r*2>bl*3+1:m<=18&&r>=bl); if(cloth){ int a=r,x=g,y=bl; if(c==1){r=y;g=x+(a-x)/3;bl=a;} else if(c==2){r=x;g=a*3/4+1;bl=y;} else {int l=(a*2+x*3+y)/6; r=min(31,l+6);g=min(31,l+5);bl=l;} } opal[b*16+i]=r|g<<5|bl<<10; } palkey=-1; return b; } return bankof[t]; }
static int hfi=-1,noshake; static u16 uip[16]; static int softfl; static int hidep; // bank flashed white: heroes 0-2, enemies 8-15
FAST static void shadepal(int l,int from){
  int r,g,b; if(l<50){r=96+l*160/50;g=104+l*152/50;b=156+l*2;}else{r=256+(l-50)*11/10;g=256+(l-50)*9/10;b=256+(l-50)*3/10;} int fd=fade,ef0=eflash[0],big=bigon>=0;
  for(int i=from;i<512;i++){ u32 c=i<16?uip[i]:i<256?bpal[i]:(titlemode&&i>=384)?logopal[i-384]:opal[i-256];
    if(i>=16){ u32 R=c&31,G=c>>5&31,B=c>>10&31; if(!(i>=320&&i<384)&&!(titlemode&&i>=384)){ R=R*r>>8;G=G*g>>8;B=B*b>>8; if(i>=256){R=(R*3+(c&31))>>2;G=(G*3+(c>>5&31))>>2;B=(B*3+(c>>10&31))>>2;}
        int k=0; if(i<256)k=flashw; else if(!field){ int bk=(i-256)>>4; k=bk>=8?(big?ef0:bk<11?eflash[bk-8]:0):bk<4&&(hfi<0||bk==hfi)?heroflash:0; } if(k){R+=((int)(31-R)*k)>>4;G+=((int)(31-G)*k)>>(i<256?5:4);B+=((int)(31-B)*k)>>(i<256?6:4);} }
      if(fd<16){R=R*fd>>4;G=G*fd>>4;B=B*fd>>4;} if((int)R>31)R=31;if((int)G>31)G=31;if((int)B>31)B=31; c=R|G<<5|B<<10; } else if(fd<16&&!field){} pal[i]=c; } if(fogwhite){ int k=fd; pal[0]=(28*k>>4)|(27*k>>4)<<5|(24*k>>4)<<10; } }
static u32 fogw[17]; static void fogset(int far,int near){ for(int f=0;f<17;f++)fogw[f]=f?0x3F44|(16-f)<<16|(u32)f<<24:0x3F00|8<<16|10<<24; for(int d=1;d<161;d++)fogbase[d]=d<=far?16:d<near?16-(d-far)*16/(near-far):0; fogbase[0]=16; }
FAST static void floorlines(u32 (*L)[4],u32*fogl,s32 c,s32 s,s32 cx,s32 cy,int H){ int w=wave,t=T;
  for(int y=0;y<161;y++){ int dy=y+1-H; if(dy<2)dy=2; if(dy>159)dy=159; s32 lam=recip[dy]; s32 pa=c*lam>>12,pc=-s*lam>>12; s32 ox=120*pa,oy=120*pc; if(w){int q=sine[(y*24+t*14)&1023]*w>>10;ox+=q*pa>>4;oy+=q*pc>>4;}
    L[y][0]=pa&0xFFFF; L[y][1]=pc&0xFFFF; L[y][2]=cx-((s*lam>>8)*F>>4)-ox; L[y][3]=cy-((c*lam>>8)*F>>4)-oy; fogl[y]=fogw[fogbase[dy]]; } }
// ---- the walkable map, copied into view as the camera moves (128 x 128 cells wrap round)
static const Area*ar; static int area; static int wx0,wz0;
static inline int cellat(int x,int z){ return (u32)x<(u32)ar->cw&&(u32)z<(u32)ar->ch?((const u8*)ar->m)[z*ar->cw+x]:0; }
FAST static void putcell(int x,int z){ volatile u16*p=(volatile u16*)(0x600C000+((z&127)<<7)+(x&126)); int v=cellat(x,z); *p=x&1?(*p&0xFF)|v<<8:(*p&0xFF00)|v; }
FAST static void maprow(int z){ volatile u16*p=(volatile u16*)(0x600C000+((z&127)<<7)); for(int x=wx0&~1;x<wx0+128;x+=2)p[(x&127)>>1]=cellat(x,z)|cellat(x+1,z)<<8; }
FAST static void mapcol(int x){ x&=~1; for(int z=wz0;z<wz0+128;z++)*(volatile u16*)(0x600C000+((z&127)<<7)+(x&126))=cellat(x,z)|cellat(x+1,z)<<8; }
static void mapmove(int full){ if(inroom)return; int fx=camx-(sn(camyaw)*2000>>12),fz=camz-(cs(camyaw)*2000>>12); int nx=((fx*3>>8)-64)&~1,nz=(fz*3>>8)-64; if(full||nx-wx0>100||wx0-nx>100||nz-wz0>100||wz0-nz>100){wx0=nx;wz0=nz;for(int z=nz;z<nz+128;z++)maprow(z);return;}
  int n=0; while(wx0<nx&&n<4){wx0+=2;mapcol(wx0+126);n++;} while(wx0>nx&&n<4){wx0-=2;mapcol(wx0);n++;} while(wz0<nz&&n<8){wz0++;maprow(wz0+127);n++;} while(wz0>nz&&n<8){wz0--;maprow(wz0);n++;} }
#define CELL(v) ((v)*CS>>CSH)
#define MID(c) ((((c)*2+1)<<(CSH-1))/CS)
static int CS=3,CSH=8,mcw,mch; static const u8*mwk; static int walk(int x,int z){ x=CELL(x);z=CELL(z); return (u32)x<(u32)mcw&&(u32)z<(u32)mch&&mwk[z*mcw+x]; }
// ---- effects, numbers and sparks
typedef struct{ s32 x,z; s16 t,y; u8 shape,pal,sp,big; s8 slot; }Fx; static Fx fx[2];
enum{SLASH,BURST,BOLT,HEALS,ORB,FIRE,SHOCK,SHADE}; enum{PGOLD=5,PBLUE,PDARK};
static void fxat(int s,int shape,int p,int x,int y,int z,int sp,int big){ fx[s]=(Fx){x,z,1,y,shape,p,sp,big,-1}; }
static void fxon(int s,int shape,int p,int e,int y,int sp,int big){ fxat(s,shape,p,E[e].x,y,E[e].z+(e<3?(bigon>=0?200:60):4),sp,big); }
typedef struct{ s16 v,t; u8 e,col; }Pop; static Pop pops[6]; static void pop(int e,int v,int col){ for(int i=0;i<6;i++)if(!pops[i].t){pops[i]=(Pop){v,54,e,col};return;} }
static int cursor=-1; static struct{s16 x,y,vx,vy;}ash[28] EW; static u8 ashpal=PGOLD,noash; static u32 flon; // which flakes are in the air
// ---- weather: clear, a little falling, or a storm. It turns by itself, wherever you are
static int wx,wxn,wxt,wxwait=700,wind,windT;
static void weather(void){ if(--wxwait<=0){ int r=rnd(100); int w=wx==0?(r<72?1:2):wx==1?(r<62?0:2):(r<55?0:1); wx=w; wxwait=w==0?1500+rnd(2400):w==1?1000+rnd(1400):800+rnd(900); wxt=w==0?0:w==1?9:28; windT=w==0?0:w==1?rnd(13)-6:(rnd(2)?1:-1)*(16+rnd(16)); }
  if(!(T&15)){ wxn+=wxn<wxt?1:wxn>wxt?-1:0; wind+=wind<windT?1:wind>windT?-1:0; } }
// nothing drifts down under a roof
#define UNDERROOF(a) (ISROOM(a)&&!((a)==RM_STREET||(a)==RM_SQUARE||(a)==RM_YARD||(a)==RM_LAMPTOP||(a)==RM_CAMP||(a)==RM_TAMSIN||(a)==RM_GARDEN||(a)==RM_TERRACE||(a)==RM_TENTH))
static int spn; static s16 mats[32]; static int nmat;
static inline void SPR(int y,int x,u16 a0,u16 a1,u16 a2){ if(spn<128){oam[spn*4]=(y&255)|a0;oam[spn*4+1]=(x&511)|a1;oam[spn*4+2]=a2|0x400;spn++;} }
static void flakes(int bot,int kind){ int fast=wx==2?3:2; for(int i=0;i<28;i++){ if(!(flon>>i&1)){ if(i>=wxn||rnd(24))continue; flon|=1u<<i; ash[i].y=0; ash[i].x=rnd(4096); }
    ash[i].x+=wind*(8+(i&7))/8+(sn(T*5+i*150)>>(kind?9:10)); ash[i].y+=ash[i].vy*fast/2; int x=ash[i].x>>4&255,y=ash[i].y>>4; if(y>bot||y<0){ if(i<wxn&&!noash){ash[i].y=0;ash[i].x=rnd(4096);} else flon&=~(1u<<i); continue; } if(x<240&&spn<118)SPR(y,x,0,0,(828+(i&1))|(i%3?ashpal:4)<<12); } }
FAST static int proj(int x,int z,int*sx,int*sy,s32 c,s32 s,int H){ x-=camx;z-=camz; s32 dep=camd-((x*s+z*c)>>12),rx=(x*c-z*s)>>12; if(dep<300)dep=300; *sx=120+F*rx/dep; *sy=H+CAMH*F/dep; return dep; }
#define NSLOT 11
static s8 slotof[NSLOT]; 
static void slotreset(void){ for(int i=0;i<NSLOT;i++)slotof[i]=-1; for(int i=0;i<NE;i++){E[i].slot=-1;E[i].key=-1;} bigkey=-1; }
static void minidots(void); static int portr; static void portraits(void);
#include "land.h"
static int talkup; FAST static void draw(void){ int L=field&&landn>=0,ns=L?5:NSLOT; if(L){ int h=talkup?34:58; if(H0<h)H0+=2; else if(H0>h)H0-=2; }
  T++; { int d=((camyawT-camyaw+512)&1023)-512; int st=d/(camspd*4); if(!st&&d)st=d>0?1:-1; if(d>-3&&d<3&&!(T&3))st=0; camyaw=(camyaw+st)&1023; } { int d=camdT-camd; camd+=d/12+(d>0)-(d<0); }
  int tl=light*16; lightS+=(tl-lightS)/12+(tl>lightS)-(tl<lightS);
  { int l=lightS>>4; int k=l|fade<<7|flashw<<12|heroflash<<17|(eflash[0]|eflash[1]|eflash[2])<<22; if(k!=palkey||eflash[0]||eflash[1]||eflash[2]){ int part=palkey>=0&&!((k^palkey)&0x1FFFFF); palkey=k; shadepal(l,part?384:0);} }
  if(flashw)flashw--; for(int i=0;i<3;i++)if(eflash[i])eflash[i]--; if(heroflash&&!--heroflash)hfi=-1;
  int H=H0; if(noshake)shake=0; if(shake){ H+=(shake&2)?(shake>>2)+1:-(shake>>2)-1; shake--; }
  u32 a=(camyaw+(sway?sn(T*2)*14>>12:0))&1023; s32 c=cs(a),s=sn(a); buf^=1;
  { s32 px=field?camx:0,pz=field?camz:0; floorlines(lines[buf],foglb[buf],c,s,(field?0:65536)+(px+(s*camd>>12))*TEX,(field?0:65536)+(pz+(c*camd>>12))*TEX,H); }
  { static int oldh; int nh=(-(s32)a*2)&511; oldh=((nh-oldh+256)&511)-256; for(int i=0;i<28;i++)ash[i].x-=oldh*16; oldh=nh; hofs=nh; } vofs=(48-H-(field?8:0))&255; if(L){ hofs=skyx&511; vofs=(61-H)&255; }
  Drw*o=dro; int n=0;
  for(int i=0;i<ne;i++)if(E[i].on&&E[i].type<S_COUNT){ int sx,sy; int d=proj(E[i].x,E[i].z-(i==0&&!field?knock:0),&sx,&sy,c,s,H); if(field){ if(d<1100||d>(L?8000:9000)||sx<-90||sx>330||(i&&d<DIST-420&&sx>70&&sx<170&&E[i].type!=S_BOOK)){ if(E[i].slot>=0){slotof[E[i].slot]=-1;E[i].slot=-1;} continue;} } int k=n++; o[k].d=d;o[k].x=sx;o[k].y=sy;o[k].i=i; }
  if(L){ int sx,sy; if(lmkw)lmkw--; else if(lmk>=0){ int d=proj(lmc.x,lmc.z,&sx,&sy,c,s,H); if(d>1600&&sx>-260&&sx<500){ o[n++]=(Drw){d,sx,sy,99,0}; } } for(int i=0;i<20;i++)if(sunleft(i)){ int x=spots[landn][i][0]-camx,z=spots[landn][i][1]-camz; if(x>9000||x<-9000||z>9000||z<-9000)continue; int d=proj(x+camx,z+camz,&sx,&sy,c,s,H); if(d>1500&&d<8000&&sx>-8&&sx<248)o[n++]=(Drw){d,sx,sy,98,0}; } n=scenery(o,n,NE+124,c,s,H); } else if(!field&&landb>=0&&bigon<0)n=ringthings(o,n,c,s,H); order(n);
  spn=0; portraits(); nmat=1; if(knock)knock-=(knock>>3)+1;
  if(titlemode)for(int k=0;k<3;k++)SPR(10,24+k*64,0x2000,0xC000,k*128);
  for(int i=0;i<6;i++)if(pops[i].t){ Pop*p=&pops[i]; int u=54-p->t--; int sx=0,sy=0; proj(E[p->e].x,E[p->e].z,&sx,&sy,c,s,H); int by=u<8?u*(16-u)/3:u<16?(16-u)*u/3:0; int y=sy-(p->e==0&&bigon>=0?78:66)-by; if(y<26)y=26; if(p->v<0){SPR(y+4,sx-16,0x4000,0x4000,832|4<<12);continue;} char b[8];num(p->v,b);int L=0;while(b[L])L++; if(u>44&&(u&1))continue; for(int k=0;k<L;k++)SPR(y,sx-L*5-2+k*10,0,0x4000,((p->col?744:704)+(b[k]-'0')*4)|4<<12); }
  if(cursor>=0&&E[cursor].on){ int sx,sy; proj(E[cursor].x,E[cursor].z,&sx,&sy,c,s,H); SPR(sy-(cursor==0&&bigon>=0?92:70)+(sn(T*20)>>11),sx-8,0,0x4000,824|4<<12); }
  if(dgon&&dgt<=CUE)for(int k=3;k<6;k++)if((dgon==9||dgon==k)&&E[k].on){ int sx,sy; proj(E[k].x,E[k].z,&sx,&sy,c,s,H); SPR(sy-38-(CUE-dgt)*3,sx-8,0,0x4000,824|(dgp>=0?PBLUE:4)<<12); }
  for(int i=0;i<2;i++)if(fx[i].t){ if(L){fx[i].t=0;continue;} Fx*q=&fx[i]; int k=(q->t-1)/q->sp; if(k>=8){q->t=0;continue;} q->t++; if(q->slot!=k&&upl(fxgfx+(q->shape*8+k)*512,0x6010000+(896+i*64)*32,2048))q->slot=k; int sx,sy; proj(q->x,q->z,&sx,&sy,c,s,H); sy-=q->y; if(q->slot<0)continue; if(q->big){ if(sx>-64&&sx<304)SPR(sy-64,sx-64,0x0300,0xC000,(896+i*64)|q->pal<<12); } else SPR(sy-32,sx-32,0,0xC000,(896+i*64)|q->pal<<12); }
  mats[0]=128; if(L){ skyturn(0); if((T&15)==1||lmk<0)pickmark(); }
  int shown=0; for(int q=0;q<n;q++){ int i=o[OI(q)].i; if(i==98){ Drw*q_=&o[OI(q)]; int bob=sn(T*12+q_->x)>>11; if(q_->d<4600)SPR(q_->y-22+bob,q_->x-8,0,0x4000,772|4<<12); else SPR(q_->y-11,q_->x-4,0,0,776|4<<12); continue; } if(i>=99){ if(spn<108){ if(i>=200)drawring(&o[OI(q)]); else if(i==99)drawmark(&o[OI(q)]); else drawthing(&o[OI(q)]); } continue; } Ent*e=&E[i]; int lift=e->y*TEX>>8;
    if(i==0&&bigon>=0&&!field){ int st=((((a+e->face*4)&1023)*24+512)>>10)%24; int f=e->pose*24+st; if(bigkey!=f&&uplp(bigs[bigon].g,bigs[bigon].h,f,0x6010000,32))bigkey=f; if(bigkey>=0){ int m=nmat++; mats[m]=315; for(int k=0;k<8;k++)SPR(o[OI(q)].y-98-lift+(k>>1)*26-3,o[OI(q)].x-52+(k&1)*52-6,0x4100,0xC000|m<<9,k*32|(8+k)<<12); } continue; }
    if(shown>=ns){ if(e->slot>=0){slotof[e->slot]=-1;e->slot=-1;} continue; } shown++;
    if(e->slot<0){ for(int k=bigon>=0&&!field?4:0;k<ns;k++)if(slotof[k]<0){slotof[k]=i;e->slot=k;e->key=-1;break;} if(e->slot<0){ for(int z=n-1;z>q;z--){if(o[OI(z)].i>=98)continue; Ent*g=&E[o[OI(z)].i]; if(g->slot>=0){e->slot=g->slot;slotof[e->slot]=i;g->slot=-1;e->key=-1;break;}} if(e->slot<0)continue; } }
    if(field)fieldpal(e->type); const Spr*p=sprt(e->type); int na=p->na; int st=((((a+e->face*4)&1023)*na+512)>>10)%na; int f=p->f[e->pose]*na+st; int key=e->type<<16|f; if(e->key!=key&&uplp(p->g,p->h,f,0x6010000+e->slot*2048,8))e->key=key; if(e->key<0)continue;
    int sc=field?p->k*DIST/o[OI(q)].d:p->k; int at=(e->slot*64)|(field?bankof[e->type]:titlemode?i:i<3?8+i:i==6?3:i-3)<<12; if(e->shadow&&spn<118){} 
    if(sc>242&&sc<272){ SPR(o[OI(q)].y-60-lift,o[OI(q)].x-32,0,0xC000,at); }
    else { if(sc>500)sc=500; if(sc<40)continue; int inv=65536/sc; int m=-1; for(int z=1;z<nmat;z++)if(mats[z]-inv<4&&inv-mats[z]<4){m=z;break;} if(m<0){ if(nmat>=32)continue; m=nmat++; mats[m]=inv; } int cyy=o[OI(q)].y-(28*sc>>8)-(lift*sc>>8); if(sc>256){ if(cyy>-64&&cyy<224)SPR(cyy-64,o[OI(q)].x-64,0x0300,0xC000|m<<9,at); } else SPR(cyy-32,o[OI(q)].x-32,0x0100,0xC000|m<<9,at); } }
  if(field)minidots(); weather(); if(!noash)flakes(150,ashpal==4);
  for(int q=0;q<n;q++){ int i=o[OI(q)].i; if(i>=98||!E[i].shadow)continue; if(i==0&&bigon>=0&&!field){SPR(o[OI(q)].y-18,o[OI(q)].x-58,0x4400,0xC000,784|4<<12);SPR(o[OI(q)].y-18,o[OI(q)].x-6,0x4400,0xC000,784|4<<12);} else if(o[OI(q)].d<5200) SPR(o[OI(q)].y-9,o[OI(q)].x-16,0x4400,0x8000,816|4<<12); }
  for(int i=spn;i<128;i++)oam[i*4]=0x200; for(int m=0;m<nmat;m++){oam[m*16+3]=mats[m];oam[m*16+7]=0;oam[m*16+11]=0;oam[m*16+15]=mats[m];}
}
#include "room.h"
static void frame(void){
  if(scene==1)draw(); else if(scene>2)drawroom(); { static u32 last; int vc=(R16(0x4000006)+68)%228; if(irqn!=last){missed++; ms[scene==3?0:scene==4?1:field?2:3]++;} else if(vc>maxline)maxline=vc; R16(0x3007FF8)&=~1; swi5(); last=irqn; vbn++; }
  hl=0; R16(0x40000DE)=0; R16(0x40000BA)=0;
  if(scene>2)roomvb(); else if(scene){ u32*l=lines[buf][0]; R32(0x4000020)=l[0];R32(0x4000024)=l[1];R32(0x4000028)=l[2];R32(0x400002C)=l[3];
    dma(oam,0x7000000,1024); dma(pal,0x5000000,1024); upload(); if(hudup){dma(hudt,0x6000020,6720);hudup=0;} if(topup){dma(topt,0x6000020+6720,2880);topup=0;}
    R16(0x4000014)=hofs; R16(0x4000016)=vofs; R16(0x4000000)=0x1741;
    R32(0x40000B0)=(u32)lines[buf][1]; R32(0x40000B4)=0x4000020; R16(0x40000B8)=4; R16(0x40000BA)=0xA660;
    R32(0x4000050)=foglb[buf][0]; R32(0x40000D4)=(u32)&foglb[buf][1]; R32(0x40000D8)=0x4000050; R16(0x40000DC)=1; R16(0x40000DE)=0xA640; hf=foglb[buf]; hl=lines[buf][0]; }
  static u16 old; u16 k=~R16(0x4000130)&0x3FF; hit=k&~old; old=k; keys=k; seed+=k; }
static void wait(int n){ while(n--)frame(); }
static void sprtile(int t,int x,int y,int c){ volatile u16*p=(volatile u16*)(0x6010000+t*32+(y&7)*4+((x&7)>>2)*2); int s=(x&3)*4; *p=(*p&~(15<<s))|c<<s; }
static void loaduisprites(void){
  for(int i=0;i<4096;i++)R16(0x6015800+i*2)=0;
  for(int d=0;d<10;d++)for(int col=0;col<2;col++){ const u16*g=font[16+d]; for(int pass=0;pass<2;pass++)for(int i=0;i<5;i++)for(int j=0;j<7;j++)if(g[i]>>j&1)for(int a=0;a<2;a++)for(int b=0;b<2;b++){ int X=2+i*2+a,Y=1+j*2+b; if(!pass){for(int ox=-1;ox<2;ox++)for(int oy=-1;oy<2;oy++){int x=X+ox,y=Y+oy;sprtile((col?744:704)+d*4+(y>>3)*2+(x>>3),x,y,1);}}else sprtile((col?744:704)+d*4+(Y>>3)*2+(X>>3),X,Y,col?3:2);} }
  { const char*m="Miss"; int x0=2; for(;*m;m++){int k=*m-32; for(int i=ga[k];i<gb[k];i++)for(int j=0;j<7;j++)if(font[k][i]>>j&1){int x=x0+i-ga[k]; sprtile(832+(x>>3),x,j,2);} x0+=gb[k]-ga[k]+2;} }
  for(int y=0;y<32;y++)for(int x=0;x<64;x++){int X=2*x-63,Y=4*y-62;if(X*X+Y*Y<62*62)sprtile(784+(y>>3)*8+(x>>3),x,y,1);}
  for(int y=0;y<16;y++)for(int x=0;x<32;x++){int X=2*x-31,Y=5*y-37;if(X*X+Y*Y<27*27)sprtile(816+(y>>3)*4+(x>>3),x,y,1);}
  for(int y=0;y<12;y++)for(int x=0;x<16;x++){int d=x<8?7-x:x-8; int w=y<4?y+3:11-y; if(w>7)w=7; if(d<w)sprtile(824+(y>>3)*2+(x>>3),x,y,d>=w-1||y==0||y==11?1:(x<8&&y<7)?2:4);}
  { static const u8 arrow[8]={0x18,0x3C,0x7E,0x18,0x18,0x18,0x18,0},core[8]={0,0x18,0x3C,0,0x18,0x18,0,0},goal[8]={0,0x18,0x3C,0x7E,0x3C,0x18,0,0},gcore[8]={0,0,0x18,0x3C,0x18,0,0,0}; for(int d=0;d<4;d++)for(int y=0;y<8;y++)for(int x=0;x<8;x++)if(arrow[y]&(1<<x)){ int X=d==0?x:d==1?7-y:d==2?7-x:y,Y=d==0?y:d==1?x:d==2?7-y:7-x; sprtile(840+d,X,Y,1); if(core[y]&(1<<x))sprtile(840+d,X,Y,4); } for(int y=0;y<8;y++)for(int x=0;x<8;x++)if(goal[y]&(1<<x))sprtile(831,x,y,gcore[y]&(1<<x)?5:1); } sprtile(828,3,3,14);sprtile(828,4,3,11);sprtile(828,3,4,9);sprtile(829,3,3,8);
  for(int i=0;i<28;i++){ash[i].x=rnd(4096);ash[i].y=rnd(2200);ash[i].vx=0;ash[i].vy=5+rnd(9);} }
static const u8 FOGW[]={0,0,0,0,0,0,1,0}; static const u8 ASHP[]={PGOLD,PGOLD,PGOLD,PGOLD,4,PBLUE,PGOLD,PDARK};
static void hudmap(void){ for(int i=0;i<1024;i++)R16(0x6003800+i*2)=0; for(int i=0;i<8;i++)R32(0x6000000+i*4)=0; for(int y=0;y<7;y++)for(int x=0;x<30;x++)R16(0x6003800+((y+13)*32+x)*2)=1+y*30+x; for(int y=0;y<3;y++)for(int x=0;x<30;x++)R16(0x6003800+(y*32+x)*2)=211+y*30+x; }
static void loadstage(int an,int fld){ inroom=0; noash=UNDERROOF(an); an=ISROOM(an)?rooms[ROOMI(an)].ba:an; int L=lnum(an); if(L>=0)an=AR_GREY; landn=-1; // the picture memory for a walkable area, or for a fight in it
  hl=0;  R16(0x40000BA)=0; R16(0x40000DE)=0; R16(0x4000000)=0; R16(0x5000000)=0; scene=1; nup=upbytes=0; ar=L>=0?&landa[L]:&areas[an]; CS=3; CSH=L>=0?9:8; mcw=ar->cw>>(CSH-8);mch=ar->ch>>(CSH-8);mwk=(const u8*)ar->w; field=fld; bpal=ar->p; palkey=-1; fogwhite=FOGW[an]; ashpal=L==2?4:L==3||L==0?PGOLD:ASHP[an]; wave=0;
  if(fld)dma(ar->t,0x6004000,(u32)ar->te-(u32)ar->t); else dma(ar->bt,0x6004000,(u32)ar->bte-(u32)ar->bt);
  if(!fld)for(int i=0;i<16;i++)R32(0x6004000+255*64+i*4)=0x10101010; else for(int i=0;i<16;i++)R32(0x6004000+i*4)=0x10101010;
  if(fld&&L>=0); else if(fld)dma((const u8*)ar->s+128*64,0x6008000,16384); else dma(ar->s,0x6008000,24576);
  hudmap();
  for(int y=0;y<32;y++)for(int x=0;x<64;x++){ int t; if(fld)t=y>=2&&y<6?256+(y-2)*64+x:y<2||y>=28?256+x:0; else t=y<6?256+y*64+x:y>=28?256+x:255; R16(0x6002800+(x>31)*0x800+(y*32+(x&31))*2)=t; }
  R16(0x4000008)=0|0<<2|7<<8; R16(0x400000A)=3|1<<2|1<<7|5<<8|1<<14; R16(0x4000010)=0;R16(0x4000012)=0;
  if(fld)R16(0x400000C)=2|1<<2|1<<7|24<<8|1<<13|3<<14; else { dma(ar->bm,0x600E000,4096); R16(0x400000C)=2|1<<2|1<<7|28<<8|1<<13|2<<14; }
  for(int d=1;d<161;d++)recip[d]=(CAMH*TEX)/d; if(fld)fogset(L>=0?5:13,L>=0?38:46); else fogset(4,44);
  { static u16 bp2[256] EW; const u8*q=(const u8*)ar->s; int r=0,g=0,b=0; for(int x=0;x<64;x++){ u32 c=ar->p[q[(5*64+x)*64+7*8+3]]; r+=c&31;g+=c>>5&31;b+=c>>10&31; } for(int i=0;i<256;i++)bp2[i]=ar->p[i]; bp2[16]=r/64|(g/64)<<5|(b/64)<<10; bpal=bp2; }
  if(fld&&L>=0)loadland(L); loaduisprites(); palreset(); landb=-1; if(fld&&L>=0){mkinv();landsprites();} else if(!fld&&L>=0)fightland(L); slotreset(); R16(0x4000050)=0x3F00; R16(0x4000052)=8|10<<8; hudup=topup=1; fx[0].t=fx[1].t=0; for(int i=0;i<6;i++)pops[i].t=0; for(int i=0;i<3;i++)eflash[i]=0; flashw=heroflash=shake=knock=0; cursor=-1; }
