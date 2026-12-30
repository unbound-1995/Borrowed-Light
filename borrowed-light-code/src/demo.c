// Borrowed Light: first look. A battle scene seen by a camera that turns all the way round.
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef signed short s16; typedef int s32;
#define R16(a) (*(volatile u16*)(a))
#define R32(a) (*(volatile u32*)(a))
#define EW __attribute__((section(".ewram")))
#define FAST __attribute__((section(".iwram"),target("arm"),noinline,long_call))
#include "font.h"
#include "sine.h"
extern const u32 h0[],h1[],h2[],h3[],bossgfx[],floorgfx[],floorgfx_end[],floormap[],skygfx[]; extern const u16 objpal[],bgpal[];
static u8 hud[240*40] EW; static u32 hudt[150*8] EW; static u8 num[64*32] EW; static u32 numt[32*8] EW;
static u32 lines[2][161][4]; static u16 fogl[161]; static u16 recip[161]; static u16 pal[512]; static u16 oam[512];
FAST void irq(void){ u16 f=R16(0x4000202); R16(0x3007FF8)|=f; R16(0x4000202)=f; }
static void vblank(void){ asm volatile("swi 0x05":::"r0","r1","r2","r3"); }
static void dma(const void*s,u32 d,u32 bytes){ R32(0x40000D4)=(u32)s; R32(0x40000D8)=d; R32(0x40000DC)=0x84000000|bytes/4; }
static s32 sn(u32 a){ return sine[a&1023]; } static s32 cs(u32 a){ return sine[(a+256)&1023]; } // 1024 steps, 4096 = 1
static void glyph(u8*c,int w,int x,int y,char ch,int col,int s){ const u8*g=font[ch-32]; for(int i=0;i<5;i++)for(int j=0;j<7;j++)if(g[i]>>j&1)for(int a=0;a<s;a++)for(int b=0;b<s;b++)c[(y+j*s+b)*w+x+i*s+a]=col; }
static int text(u8*c,int w,int x,int y,const char*t,int col){ for(;*t;t++){ if(*t==' '){x+=3;continue;} glyph(c,w,x+1,y+1,*t,2,1); glyph(c,w,x,y,*t,col,1); x+=(*t=='i'||*t=='l'||*t=='.'||*t==':'||*t=='1')?5:6; } return x; }
static void totiles(const u8*c,int w,int h,u32*o){ for(int ty=0;ty<h;ty+=8)for(int tx=0;tx<w;tx+=8)for(int y=0;y<8;y++){ u32 v=0; const u8*p=c+(ty+y)*w+tx; for(int i=7;i>=0;i--)v=v<<4|p[i]; *o++=v; } }
static void bar(int x,int y,int w,int v,int max,int col){ for(int j=0;j<3;j++)for(int i=0;i<w;i++)hud[(y+j)*240+x+i]= i*max<v*w?col:15; }
static char*itoa(int v,char*b){ char t[8];int n=0;do t[n++]='0'+v%10;while(v/=10); while(n)*b++=t[--n]; *b=0; return b; }
static int light=60,bosshp=2400,dark; 
static void drawhud(const char*msg){
  for(int y=0;y<40;y++)for(int x=0;x<240;x++){ int e=(y<1||y>38||x<1||x>238), e2=(y<2||y>37||x<2||x>237); hud[y*240+x]= e?6: e2?2: y<14?5: y<27?4:3; }
  static const char*nm[3]={"Caelum","Odile","Bram"}; static const int hp[3]={412,318,560}; char b[8];
  text(hud,240,8,5,msg,1); text(hud,240,8,16,"D-pad: turn camera   A: strike",7); text(hud,240,8,27,"L R: light   B: boss   Select:",7); text(hud,240,155,27,dark?"Caelum":"Vesper",8);
  for(int i=0;i<0;i++)text(hud,240,0,0,nm[i],1); (void)hp; (void)b;
  text(hud,240,190,5,"Light",8); bar(190,14,40,light,100,8);
  text(hud,240,190,18,"Boss",9); bar(190,33,40,bosshp,2400,9);
  totiles(hud,240,40,hudt);
}
FAST static void shade(int l,int flash,int bflash){ // l 0..100: everything dims towards blue
  int r=70+l*2,g=84+l*19/10,b=128+l*14/10; if(r>256)r=256;if(g>256)g=256;if(b>256)b=256;
  for(int i=0;i<512;i++){ u32 c=i<256?bgpal[i]:objpal[i-256]; if(i>=16&&!(i>=320&&i<336)){ u32 R=(c&31)*r>>8,G=(c>>5&31)*g>>8,B=(c>>10&31)*b>>8; if(flash&&i<256){R+=(31-R)*flash>>4;G+=(31-G)*flash>>5;B+=(31-B)*flash>>6;} if(bflash&&i>=384){R+=(31-R)*bflash>>4;G+=(31-G)*bflash>>4;B+=(31-B)*bflash>>4;} c=R|G<<5|B<<10; } pal[i]=c; } }
#define F 326
#define TEX 24
FAST static void floorlines(u32 (*L)[4],s32 c,s32 s,s32 cx,s32 cy,int H){ // c,s in 1/4096; cx,cy in 1/256 texel
  for(int y=0;y<160;y++){ int dy=y+1-H; if(dy<2)dy=2; if(dy>159)dy=159; s32 lam=recip[dy]; // 1/256 texel a pixel
    s32 pa=c*lam>>12,pc=-s*lam>>12; s32 X=cx-((s*lam>>8)*F>>4)-120*pa, Y=cy-((c*lam>>8)*F>>4)-120*pc;
    L[y][0]=(pa&0xFFFF); L[y][1]=(pc&0xFFFF); L[y][2]=X; L[y][3]=Y; } }
int main(void){
  R16(0x4000204)=0x4317; R16(0x4000000)=0x80; R32(0x3007FFC)=(u32)irq; R16(0x4000004)=8; R16(0x4000200)=1; R16(0x4000208)=1;
  // memory: letters at 0, floor picture at 16K, skyline at 32K, maps at the end
  dma(floorgfx,0x6004000,(u32)floorgfx_end-(u32)floorgfx); dma(skygfx,0x6008000,512*48); dma(floormap,0x600E000,4096);
  for(int i=0;i<1024;i++)R16(0x6003800+i*2)=0; for(int i=0;i<8;i++)R32(0x6000000+i*4)=0;
  for(int y=0;y<5;y++)for(int x=0;x<30;x++)R16(0x6003800+((y+15)*32+x)*2)=1+y*30+x;
  for(int i=0;i<16;i++)R32(0x6008000+384*64+i*4)=0;
  for(int y=0;y<32;y++)for(int x=0;x<64;x++)R16(0x600F000+(x>31)*0x800+(y*32+(x&31))*2)= y<6?y*64+x: y>=28?(x&63):384;
  R16(0x4000008)=0|0<<2|7<<8; R16(0x400000A)=2|2<<2|1<<7|30<<8|1<<14; R16(0x400000C)=3|1<<2|1<<7|28<<8|1<<13|2<<14;
  for(int d=1;d<160;d++)recip[d]=(26*TEX*256/10)/d;
  // round shadow
  for(int ty=0;ty<4;ty++)for(int tx=0;tx<8;tx++)for(int y=0;y<8;y++){ u32 v=0; for(int x=7;x>=0;x--){ int X=tx*8+x-32,Y=(ty*8+y-16)*2; v=v<<4|(X*X+Y*Y<30*30?1:0); } R32(0x6010000+(736+ty*8+tx)*32+y*4)=v; }
  R16(0x4000050)=0x10|3<<6|0x3F00|4; R16(0x4000050)=0x3FC4; R16(0x4000052)=7|9<<8;
  int yaw=924<<4,t=0,anim=-1,banim=-1,shake=0,flash=0,bf=0,numt0=0,buf=0,old=0,manual=0,ll=-1; int frm[4]={-1,-1,-1,-1}; const char*msg="The Collector blocks the way!"; int dirty=1; int swing=0;
  static const s16 home[4][2]={{0,-600},{0,560},{-500,760},{500,720}}; // boss, Caelum, Odile, Bram: metres*256, x z
  for(;;){
    vblank();
    // --- during the blank: send what the last frame prepared
    R16(0x40000BA)=0; R32(0x40000B0)=(u32)lines[buf][0]; R32(0x40000B4)=0x4000020; 
    { u32*l=lines[buf][0]; R32(0x4000020)=l[0];R32(0x4000024)=l[1];R32(0x4000028)=l[2];R32(0x400002C)=l[3]; R32(0x40000B0)=(u32)lines[buf][1]; }
    R16(0x40000B8)=4; R16(0x40000BA)=0xA660; 
    dma(oam,0x7000000,1024); dma(pal,0x5000000,1024);
    static struct{const u32*s;u32 d,n;} up[8]; static int nup; for(int i=0;i<nup;i++)dma(up[i].s,up[i].d,up[i].n); nup=0;
    R16(0x40000C6+0)=0; 
    R16(0x4000000)=0x1F41&~0x0800; 
    { extern int hofs,vofs; R16(0x4000014)=hofs; R16(0x4000016)=vofs; }
    // --- next frame
    u16 k=~R16(0x4000130)&0x3FF, hit=k&~old; old=k; t++;
    if(k&0x20){yaw-=7<<2;manual=240;} if(k&0x10){yaw+=7<<2;manual=240;} if(manual)manual--; else yaw+=sn(t*2)>>10;
    if(k&0x100&&light<100&&!(t&1)){light++;dirty=1;} if(k&0x200&&light>0&&!(t&1)){light--;dirty=1;}
    if(hit&4){dark^=1;flash=dark?6:12;dirty=1;msg=dark?"Vesper takes over...":"Caelum is himself again.";frm[1]=-1;}
    if(hit&1&&anim<0&&banim<0){anim=0;msg=dark?"Vesper strikes!":"Caelum strikes!";dirty=1;} if(hit&2&&anim<0&&banim<0){banim=0;msg="The Collector demands payment!";dirty=1;}
    // Caelum's strike: draw back, leap across, land the blow, jump home
    int cf=(t>>3)&3,cx=home[1][0],cz=home[1][1],cy=0; 
    if(anim>=0){ int a=anim++; if(a<8)cf=4;else if(a<16)cf=5;else if(a<34){int u=a-16;cf=u<13?6:7;cz=560-(560+150)*u/18;cy=u*(18-u)*3;}else if(a<54){cf=a<37?7:8;cz=-150; if(a==35){bf=16;shake=14;flash=dark?0:8;int d=dark?487:263;bosshp-=d;if(bosshp<=0)bosshp=2400;dirty=1;numt0=50;for(int i=0;i<2048;i++)num[i]=0;char b[8];itoa(d,b);int x=32-6*3;for(char*q=b;*q;q++,x+=12){for(int ox=-1;ox<2;ox++)for(int oy=-1;oy<2;oy++)glyph(num,64,x+ox+1,8+oy,*q,3,2);glyph(num,64,x+1,8,*q,2,2);}totiles(num,64,32,numt);up[nup].s=numt;up[nup].d=0x6010000+704*32;up[nup++].n=1024;}}
      else if(a<70){int u=a-54;cf=9;cz=-150+(710)*u/16;cy=u*(16-u)*3;} else anim=-1; if(a<54)swing+=(150-swing)>>4; }
    int bfm=(t>>4)&3; int hurt=0; if(banim>=0){ int a=banim++; if(a<22)bfm=4;else if(a<30)bfm=5;else if(a<52){bfm=6;if(a==30){shake=20;flash=5;}hurt=a>30;}else if(a<84)bfm=7;else banim=-1; swing+=(-120-swing)>>4; }
    if(anim<0&&banim<0)swing-=swing>>4;
    if(ll!=light||flash||bf||t<3){shade(light,flash,bf);ll=(flash||bf)?-1:light;} if(flash)flash--; if(bf)bf--;
    if(dirty){drawhud(msg);dirty=0;up[nup].s=hudt;up[nup].d=0x6000020;up[nup++].n=4800;}
    u32 a=(yaw>>4)+swing; s32 c=cs(a),s=sn(a); int H=33+(shake?((shake&2)?shake>>2:-(shake>>2)):0); if(shake)shake--;
    // the camera stands 13.3 m from the middle
    s32 D=3405; s32 camx=s*D>>12,camz=c*D>>12; buf^=1;
    floorlines(lines[buf],c,s,(256*256)+camx*TEX,(256*256)+camz*TEX,H);
    { extern int hofs,vofs; hofs=(-(s32)(a&1023)*2)&511; vofs=(48-H)&255; }
    // people
    struct{int d,x,y,i;}o[4]; int n=0;
    for(int i=0;i<4;i++){ int x=home[i][0],z=home[i][1],y=0; if(i==1){x=cx;z=cz;y=cy;}
      s32 dep=D-((x*s+z*c)>>12), rx=(x*c-z*s)>>12; int sx=120+F*rx/dep, sy=H+(26*256/10)*F/dep; o[n].d=dep;o[n].x=sx;o[n].y=sy;o[n].i=i|(y*24>>8)<<4;n++; }
    for(int i=0;i<4;i++)for(int j=i+1;j<4;j++)if(o[j].d<o[i].d){int*p=(int*)&o[i],*q=(int*)&o[j];for(int z=0;z<4;z++){int v=p[z];p[z]=q[z];q[z]=v;}}
    int e=0;
#define SPR(a0,a1,a2) (oam[e*4]=(a0),oam[e*4+1]=(a1),oam[e*4+2]=(a2),e++)
    if(numt0){ numt0--; for(int i=0;i<4;i++)if((o[i].i&15)==0){int y=o[i].y-86-(50-numt0)/3; SPR((y&255)|0x4000,((o[i].x-32)&511)|0xC000,704|4<<12);} }
    for(int i=0;i<4;i++){ int w=o[i].i&15,lift=o[i].i>>4; if(w==0){ int st=((a*48+512)>>10)%48; int f=(bfm*48+st); if(frm[0]!=f){frm[0]=f;up[nup].s=bossgfx+f*4096;up[nup].d=0x6010000;up[nup++].n=16384;}
        int X=o[i].x-64,Y=o[i].y-119; for(int q=0;q<4;q++)SPR(((Y+(q>>1)*64)&255)|0x2000,((X+(q&1)*64)&511)|0xC000,q*128); }
      else { int st=(((a+512)*48+512)>>10)%48; int f=(w==1?cf:hurt?4:((t+w*9)>>3)&3)*48+st; const u32*g=w==1?(dark?h3:h0):w==2?h1:h2; if(frm[w]!=f){frm[w]=f;up[nup].s=g+f*512;up[nup].d=0x6010000+(512+(w-1)*64)*32;up[nup++].n=2048;}
        int X=o[i].x-32,Y=o[i].y-59-lift; if(Y>-64&&X>-64&&X<240)SPR(Y&255,(X&511)|0xC000,(512+(w-1)*64)|(w==1?(dark?3:0):w-1)<<12); } }
    // shadows, under everyone
    for(int i=0;i<4;i++){ int w=o[i].i&15; if(w==0){ for(int q=0;q<2;q++)SPR(((o[i].y-20)&255)|0x4400,((o[i].x-52+q*40)&511)|0xC000,736|4<<12); } else SPR(((o[i].y-17)&255)|0x4400,((o[i].x-32)&511)|0xC000,736|4<<12); }
    for(;e<128;e++)oam[e*4]=0x200;
  } }
int hofs,vofs;
