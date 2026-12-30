// ---- things that make the long road worth walking: enemies that keep pace, streaks, gilded ones, materials, milestones
static const u8 foelv[]={3,7,9,13,17,22,28,5,26,35,13},bosslv[]={11,18,30,39,36};
static int gild,elite; static const char*elitename;
// how strong an enemy is today. It never falls far behind the party, and after a rekindling it starts over with them
static int foelevel(int nat){ int L=sv.level; if(sv.rank&&L<nat)return max(1,L); if(L>nat+4)return nat+4+(L-nat-4)*9/10; return nat; }
static int growth(int nat,int a,int b){ int r=(foelevel(nat)+6)*256/(nat+6); return r*(a+b*r/256)/100; } // in 256ths
static int ghp(int nat){return growth(nat,65,35);} static int gpw(int nat){return growth(nat,90,10);} static int gxp(int nat){return growth(nat,80,20);}
static int natof(Enc e,int i){ return e.boss>=0?bosslv[e.boss]:foelv[e.f[i]]; }
static const u16 mile[4]={10,40,120,300}; static int milestone(int t){ int n=0; for(int i=0;i<4;i++)n+=sv.kills[t]>=mile[i]; return n; }
