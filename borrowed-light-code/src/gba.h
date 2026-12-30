typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef signed char s8; typedef signed short s16; typedef int s32;
#define R16(a) (*(volatile u16*)(a))
#define R32(a) (*(volatile u32*)(a))
#define EW __attribute__((section(".ewram")))
#define FAST __attribute__((section(".iwram"),target("arm"),noinline,long_call))
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#include "font.h"
#include "sine.h"
void*memset(void*d,int c,unsigned n){ u8*p=d; while(n--){*p++=c;asm volatile("");} return d; }
void*memcpy(void*d,const void*s,unsigned n){ u8*p=d;const u8*q=s; while(n--){*p++=*q++;asm volatile("");} return d; }
#include "areas.h"
#include "sprites.h"
#include "rooms.h"
#include "lands.h"
#include "maps.h"
extern const u32 fxgfx[],logogfx[]; extern const u16 objpal[],logopal[];
static void swi5(void){ asm volatile("swi 0x05":::"r0","r1","r2","r3"); }
static void dma(const void*s,u32 d,u32 bytes){ R32(0x40000D4)=(u32)s; R32(0x40000D8)=d; R32(0x40000DC)=0x84000000|bytes/4; }
static s32 sn(u32 a){ return sine[a&1023]; } static s32 cs(u32 a){ return sine[(a+256)&1023]; }
static u32 seed=12345; static int rnd(int n){ seed=seed*1664525+1013904223; return (seed>>16)%n; }
// ---- drawing into 4-bit tiles
typedef struct{u32*b;int w;}Can;
static u32 hudt[210*8] EW,topt[90*8] EW,fullt[600*8] EW;
static const Can HUD={hudt+60*8,30},TOP={topt,30},FULL={fullt,30};
FAST static void rect(const Can*c,int x,int y,int w,int h,int col){ u32 v=col*0x11111111u; for(int j=y;j<y+h;j++){ u32*row=c->b+((j>>3)*c->w)*8+(j&7); int i=x,e=x+w; while(i<e){ if(!(i&7)&&i+8<=e){row[(i>>3)*8]=v;i+=8;} else {u32*t=row+(i>>3)*8;int s=(i&7)*4;*t=(*t&~(15u<<s))|(u32)col<<s;i++;} } } }
FAST static void glyph(const Can*c,int x,int y,const u16*g,int a,int b,int col){ for(int i=a;i<b;i++,x++){ int m=g[i]; for(int j=0;m;j++,m>>=1)if(m&1){ int Y=y+j; u32*t=c->b+((Y>>3)*c->w+(x>>3))*8+(Y&7); int s=(x&7)*4; *t=(*t&~(15u<<s))|(u32)col<<s; } } }
static u8 ga[95],gb[95];
static void fontinit(void){ for(int i=0;i<95;i++){ int a=0,b=5; while(a<4&&!font[i][a])a++; while(b>a+1&&!font[i][b-1])b--; if(i==0){a=0;b=3;} if(i>=16&&i<26){a=0;b=5;} ga[i]=a;gb[i]=b; } }
static int textw(const char*t){ int x=0; for(;*t&&*t!='\n';t++)x+=gb[*t-32]-ga[*t-32]+1; return x; }
static int tshadow=1; FAST static int text(const Can*c,int x,int y,const char*t,int col){ for(;*t;t++){ int k=*t-32; if(k){if(tshadow)glyph(c,x,y+1,font[k],ga[k],gb[k],2);glyph(c,x,y,font[k],ga[k],gb[k],col);} x+=gb[k]-ga[k]+1; } return x; }
static char*num(int v,char*b){ char t[8];int n=0; if(v<0)v=0; do t[n++]='0'+v%10;while(v/=10); while(n)*b++=t[--n]; *b=0; return b; }
static void textr(const Can*c,int x,int y,int v,int col){ char b[8];num(v,b);text(c,x-textw(b),y,b,col); }
// panels: a dark edge, a fine bright line, a deep blue that fades downward, and cut corners
FAST static void window(const Can*c,int x,int y,int w,int h){ rect(c,x+2,y,w-4,h,2); rect(c,x,y+2,w,h-4,2); rect(c,x+1,y+1,w-2,h-2,2); rect(c,x+2,y+1,w-4,1,7); rect(c,x+2,y+h-2,w-4,1,6); rect(c,x+1,y+2,1,h-4,7); rect(c,x+w-2,y+2,1,h-4,6); int n=h-4; for(int j=0;j<n;j++){ int q=j*5/n; rect(c,x+2,y+2+j,w-4,1,q==0?5:q==1?(j&1?4:5):q==2?4:q==3?(j&1?3:4):3); } }
// a slanted bar, like a page marker; the chosen one is gold
FAST static void slab(const Can*c,int x,int y,int w,int h,int top,int bot,int edge){ if(h>18){ rect(c,x+2,y,w-4,h,edge); rect(c,x,y+2,w,h-4,edge); rect(c,x+1,y+1,w-2,h-2,edge); for(int j=1;j<h-1;j++){ int q=j<2||j>h-3?2:1; rect(c,x+q,y+j,w-q*2,1,j<h/2?top:bot); } return; } for(int j=0;j<h;j++){ int L=x+(h-1-j)/3,R=x+w+(h-1-j)/3; rect(c,L,y+j,R-L,1,j==0||j==h-1?edge:j<h/2?top:bot); rect(c,L,y+j,1,1,edge); rect(c,R-1,y+j,1,1,edge); } }
FAST static void uirow(const Can*c,int x,int y,int w,int h,int selected,int disabled){ if(disabled){ slab(c,x,y,w,h,3,2,6); if(selected)rect(c,x+2,y+h-1,w-4,1,8); } else if(selected)slab(c,x,y,w,h,9,14,8); else slab(c,x,y,w,h,5,3,6); }
static void barv(const Can*c,int x,int y,int w,int h,int v,int m,int col){ int k=v<=0?0:v>=m?w:(v*w+m-1)/m; if(k)rect(c,x,y,k,h,col); if(k<w)rect(c,x+k,y,w-k,h,15); }
// ---- sound: music is unpacked a frame at a time while the picture is drawn; effects are played as they are
#define SND(n) extern const s8 n[],n##_end[];
#define MUS(n) extern const u8 m_##n[],m_##n##_end[];
MUS(battle)MUS(title)MUS(win)MUS(lose)MUS(fight)MUS(rim)MUS(home)MUS(tower)MUS(grey)MUS(hollow)MUS(crown)MUS(lamp)MUS(final)MUS(sunrise)
SND(s_tick)SND(s_ok)SND(s_no)SND(s_ready)SND(s_slash)SND(s_heavy)SND(s_spark)SND(s_heal)SND(s_flare)SND(s_dark)SND(s_steam)SND(s_drain)SND(s_boom)SND(s_level)SND(s_guard)SND(s_heart)SND(s_breath)SND(s_sting)SND(s_door)SND(s_step)SND(s_walk)SND(s_v1a)SND(s_v1b)SND(s_v2a)SND(s_v2b)SND(s_v3a)SND(s_v3b)SND(s_v4a)SND(s_v4b)SND(s_v5a)SND(s_v5b)SND(s_v6a)SND(s_v6b)SND(s_v7a)SND(s_v7b)SND(s_glitch)
static const s16 adst[89]={7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};
#define ABUF 448
static s8 abuf[ABUF*2+16] __attribute__((aligned(4))); static s16 adt[89];
static const u8*volatile mus,*musend,*musp; static int muslp,adp,adi,ade; static volatile int sfxt; static int mvol=64,musvol=64,sbits=8,sfxon=1; static volatile u32 irqn; static volatile int aphase; static const u32*volatile hl; static const u32*volatile hf; // the per-line tables, set again every frame even if a frame runs late
FAST static void decode(s8*o){ const u8*p=musp; if(!mus){ u32*q=(u32*)o; for(int i=0;i<ABUF/4;i++)q[i]=0; return; }
  int s=adp,ix=adi,e=ade,v=mvol;
  for(int n=ABUF/2;n;n--){ int b=*p++; for(int h=0;h<2;h++,b>>=4){ int t=adt[ix],d=t>>3; if(b&4)d+=t; if(b&2)d+=t>>1; if(b&1)d+=t>>2; s+=b&8?-d:d; if(s>32767)s=32767; else if(s<-32768)s=-32768; int k=b&7; ix+=k<4?-1:(k-3)*2; if(ix<0)ix=0; else if(ix>88)ix=88; int x=(s*v>>6)+e; int y=x>>8; e=x-(y<<8); if(y>127)y=127; *o++=y; } }
  if(p>=musend){ if(muslp){p=mus;s=ix=0;} else mus=0; } musp=p;adp=s;adi=ix;ade=e; }
FAST void irq(void){ u16 f=R16(0x4000202); R16(0x4000202)=f; R16(0x3007FF8)|=f;
  if(f&1){ irqn++; if(hl){ R16(0x40000BA)=0; R16(0x40000DE)=0; const u32*l=hl; R32(0x4000020)=l[0];R32(0x4000024)=l[1];R32(0x4000028)=l[2];R32(0x400002C)=l[3]; R32(0x40000B0)=(u32)(l+4); R32(0x40000B4)=0x4000020; R16(0x40000B8)=4; R16(0x40000BA)=0xA660; R32(0x4000050)=hf[0]; R32(0x40000D4)=(u32)(hf+1); R32(0x40000D8)=0x4000050; R16(0x40000DC)=1; R16(0x40000DE)=0xA640; } aphase^=1; if(!aphase){ R16(0x40000C6)=0; R16(0x4000082)=0x3300|sbits|0x0800; R32(0x40000BC)=(u32)abuf; R32(0x40000C0)=0x40000A0; R16(0x40000C6)=0xB640; } if(sfxt&&!--sfxt)R16(0x40000D2)=0; }
  if(f&4)decode(abuf+(aphase?0:ABUF)); }
static void sndinit(void){ for(int i=0;i<89;i++)adt[i]=adst[i]; R16(0x4000084)=0x80; R16(0x4000082)=0xBB08; R16(0x4000088)=0x4200; R16(0x4000100)=65536-627; R16(0x4000102)=0x80; }
static void music(const u8*a,const u8*b,int loop){ if(a&&a==mus&&loop)return; R16(0x4000208)=0; mus=a;musp=a;musend=a+(b-a)/224*224;muslp=loop;adp=adi=ade=0;mvol=musvol; R16(0x4000208)=1; }
#define MUSIC(n,l) music(n,n##_end,l)
static void sfx_(const s8*a,const s8*b){ if(!sfxon)return; R16(0x40000D2)=0; R16(0x4000082)=0x3300|sbits|0x8000; R32(0x40000C8)=(u32)a; R32(0x40000CC)=0x40000A4; R16(0x40000D2)=0xB640; sfxt=(b-a)/448; }
#define SFX(n) sfx_(n,n##_end)
