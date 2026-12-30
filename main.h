int autoclass;
static void newgame(void){ sv=(Save){0}; sv.magic=MAGIC; 
#ifdef STARTLV
  sv.level=STARTLV; sv.rank=STARTRANK; sv.gold=60000; sv.emb=2000; sv.shd=200;
#else
  sv.level=2;
#endif
  sv.nparty=1; sv.joined=1; sv.tonic=3; sv.salts=1; sv.gold=100; sv.ver=5; sv.qseed=1+(seed&0xFFF); for(int h=0;h<5;h++)sv.sky[h][0]=1; sv.area=RM_HOME; { static const int p[2]={HOME_start}; sv.x=1390;sv.z=700; (void)p; } spark=0; 
#ifdef JUMP
  sv.cls=1;
#else
  sv.cls=classpick(); beginfull(); lookpage(1); endfull();
#endif
  int w=wpn(0,0); sv.gear[0][0]=w+1; INV(w)=1; sv.gear[0][1]=G_COAT+1; INV(G_COAT)=1; if(sv.cls==1){sv.fil[SP_EMBER]=1;sv.eq[0][0]=SP_EMBER+1;} calc(0); }
static int skipop,cont,panx; static void cap(const char*t){ clearHud(); window(&HUD,3,-2,234,41); wrap(&HUD,12,4,228,t,1,11); hudup=1; for(int k=0;k<1200;k++){ if(k>40&&(k&15)==0)arrow(k); frame(); if(k>20&&(PRESS(1)||(keys&2&&k>30)))break; if(hit&8){skipop=1;break;} } }
static void settingspage(void);
static void title(void){ titlemode=1; vesper=0; field=0; goalon=0; portr=0; light=60; lightS=960; fade=0; loadstill(7); ne=0; for(int i=0;i<16;i++)bankl[i]=256; upl(logogfx,0x6010000,12288); clearHud(); clearTop(); MUSIC(m_title,1); stx=8;sty=20;
  int k=0,st=0,s=0; Save t; for(;;){ k++; if(fade<16&&!(k&1))fade++; stx=8+(sn(k)*6>>12); 
    if(st==0){ if((k&31)==1){ clearHud(); window(&HUD,6,-15,228,53); const char*q="Press Start"; int w=textw(q); uirow(&HUD,120-w/2-16,-8,w+32,16,(k&32)!=0,0); text(&HUD,120-w/2,-4,q,(k&32)?1:7); const char*z="Select: settings"; text(&HUD,120-textw(z)/2,14,z,7); rect(&HUD,30,27,180,1,6); q="Made by Unbound1995"; text(&HUD,120-textw(q)/2,31,q,7); hudup=1; } frame(); if(hit&4){SFX(s_ok);fadeto(0);titlemode=0;beginfull();fade=16;settingspage();endfull();title();return;} if(hit&9||(k>30&&PRESS(1))){SFX(s_ok);st=1;hit=0;} }
    if(st==1){ clearHud(); text(&HUD,120-textw("Choose a book")/2,-12,"Choose a book",7); rect(&HUD,76,-3,88,1,6); for(int i=0;i<3;i++){ int X=3+i*79; window(&HUD,X,0,76,39); if(s==i){rect(&HUD,X+2,1,72,1,8);rect(&HUD,X+2,37,72,1,8);} int ok=recall(i,&t); char b[4]; uirow(&HUD,X+3,3,66,11,s==i,0); num(i+1,b); int x=text(&HUD,X+12,5,"Book ",s==i?1:7); text(&HUD,x,5,b,s==i?1:7); if(ok){ text(&HUD,X+8,17,clsn[t.cls&3],s==i?1:8); x=text(&HUD,X+8,27,"Lv ",7); num(t.level,b); text(&HUD,x,27,b,1); int m=t.secs/60; num(m/60,b); x=text(&HUD,X+40,27,b,7); x=text(&HUD,x,27,"h ",7); num(m%60,b); x=text(&HUD,x,27,b,7); text(&HUD,x,27,"m",7);} else text(&HUD,X+8,20,"New story",1); } hudup=1; st=2; }
    if(st==2){ frame(); if(hit&0x10){s=(s+1)%3;st=1;SFX(s_tick);} if(hit&0x20){s=(s+2)%3;st=1;SFX(s_tick);} if(hit&2){st=0;} 
#ifdef AUTO
      hit|=1;
#endif
      if(hit&1){ SFX(s_ok); slot=s; 
#ifndef AUTO
        if(recall(s,&t)){ int c=ask("This book has a story in it","Go on with it","Start again from the beginning"); if(c==0){sv=t;upgrade();fadeto(0);titlemode=0;cont=1;return;} }
#endif
        fadeto(0); titlemode=0; clearHud(); cont=0; newgame(); return; } } } }
static void opening(void){ // told in painted pictures, before the first morning
  static const struct{u8 p;s8 x0,x1;const char*t;}op[]={{0,0,16,"There used to be a sun. It came up every morning, and nobody paid for it."},{0,16,8,"On the last evening it was red. People stopped to look, because somebody said it might not come back."},{1,0,16,"After the war came the Dusk: a black haze that closed over the sky, and never opened again."},{2,16,0,"So nine families built nine Lamps, each as tall as a hill. They sold the light by the hour."},{3,0,16,"The families live at the top, in the Crown, where it is always noon. Everyone else lives underneath, in the Rim."},{4,16,0,"In the Rim, you queue to pay for your light. If you can't pay, it goes out."},{5,16,0,"Somebody has to climb the Lamps at night and keep them burning. They are called wickmen."},{5,0,16,"This is a story about a wickman. He was good at his job."},{6,0,16,"He lives on Third Stair Street, third window from the end, with his sister."},{6,16,8,"Every evening, he puts out two bowls."}};
  skipop=0; int lp=-1; MUSIC(m_sunrise,0); for(unsigned i=0;i<sizeof op/sizeof*op&&!skipop;i++){ if(op[i].p!=lp){ fadeto(0); lp=op[i].p; loadstill(lp); clearHud(); clearTop(); if(lp==1)MUSIC(m_grey,1); if(lp==6)MUSIC(m_home,1); stx=op[i].x0;sty=op[i].x0; int f; for(f=0;f<16;f++){fade=f+1;frame();frame();} } panx=op[i].x1; cap(op[i].t); }
  fadeto(0); scene=0; still=-1; card("Chapter One","Two Bowls"); }
#ifndef CLASS
#define CLASS 0
#endif
// walk in facing into the place
static int facein(void){ if(!ISROOM(nextarea))return camyaw?0:128; const RoomD*r=&rooms[ROOMI(nextarea)]; return nz_*2>r->gh*64?128:0; }
static int laststep=-1,lastarea=-1;
int main(void){
  R16(0x4000204)=0x4317; R16(0x4000000)=0x80; R32(0x3007FFC)=(u32)irq; fontinit(); loadcfg();
#ifdef DIFF
  cf.diff=DIFF;
#endif
  sndinit(); R16(0x4000004)=8|0x20|(30<<8); R16(0x4000200)=1|4; R16(0x4000208)=1;
#ifdef AUTO
  seed=AUTO*7919; amode=AUTO<100?1:2; autom=AUTO; choices=CHOICES; for(int i=0;i<0x1000;i++)*(volatile u8*)(0x0E000000+i)=0;
#endif
  autoclass=CLASS;
#ifdef AUTO
  { extern char __bss_end[]; for(u32*q=(u32*)__bss_end;q<(u32*)0x3007D00;q++)*q=0xDEADBEEF; }
#endif
  for(;;){ ending=0;
#ifdef JUMP
    newgame(); cont=0; if(0){
#else
    title(); light=50; if(!cont){ opening();
#endif
    spark=0; area=sv.area; px=sv.x;pz=sv.z; } else { spark=255; area=sv.area; px=sv.x;pz=sv.z; if(!ISROOM(area)){px*=2;pz*=2;} for(int h=0;h<5;h++)calc(h); } camyaw=camyawT=sv.yaw; pface=0; loadfield(); fadeto(16);
#ifdef JUMP
    { JUMP; }
#endif
    while(!ending){ fieldloop(); if(ending)break; fadeto(0); px=nx_;pz=nz_; camyaw=camyawT=nyaw; pface=facein(); area=nextarea; gone=0; sv.area=area;sv.x=ISROOM(area)?px:px/2;sv.z=ISROOM(area)?pz:pz/2;sv.yaw=nyaw; loadfield(); if(sv.step!=laststep||area!=lastarea){laststep=sv.step;lastarea=area;store();}
#ifdef AUTO
      tree(); shop(); forgepage(); calc(0); loadfield();
#ifdef SIDES
      { static void(*const f[4][2])(void)={{corwin,kilnboss},{nettie,millboss},{ilse,chapelboss},{othercae,mirrorboss}}; static const u8 rm[4]={RM_KILN,RM_MILL,RM_CHAPEL,RM_MIRROR}; static const u8 st_[4]={12,17,20,22}; for(int k=0;k<4;k++)if(sv.step>=st_[k]&&!(sv.side[k]&8)){ int a0=area,x0=px,z0=pz; const RoomD*r=&rooms[ROOMI(rm[k])]; area=rm[k]; px=r->gw*32; pz=r->gh*40; loadfield(); fadeto(16); f[k][0](); f[k][1](); f[k][0](); fadeto(0); area=a0; px=x0; pz=z0; loadfield(); break; } }
#endif
#endif
      fadeto(16); } fadeto(0); titlemode=0; } }
