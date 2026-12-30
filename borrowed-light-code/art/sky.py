# Lays out each hero's sky: constellations round a middle star, and the lines between stars.
import math, random
S={'HP':2,'MIGHT':2,'FOCUS':2,'GUARD':2,'SPEED':1,'CRIT':1,'HEAL':3,'LIGHT':2,'FLASH':4,'SPELL':2,'DODGE':1,'WEAK':4,'HOURS':4,'XP':2,'BREAK':3,'THRIFT':3,'DARK':3,'BRIGHT':3,'MINION':10}
M={'HP':6,'MIGHT':5,'FOCUS':5,'GUARD':6,'SPEED':3,'CRIT':4,'HEAL':8,'LIGHT':6,'FLASH':12,'SPELL':6,'DODGE':4,'WEAK':12,'HOURS':12,'XP':5,'BREAK':10,'THRIFT':8,'DARK':8,'BRIGHT':8,'MINION':30}
G={'Vigor':(4,10,'Health and staying power',['HP','GUARD','HP','GUARD']),'Edge':(0,9,'Speed and critical hits',['SPEED','CRIT','MIGHT','CRIT']),'Lore':(1,11,'More Light and stronger spells',['LIGHT','FOCUS','SPELL','THRIFT']),'Fortune':(3,8,'Gold, luck and breaking enemies',['HOURS','DODGE','XP','BREAK']),'Bonds':(2,12,'Healing, Flashover and hitting back',['FLASH','HEAL','FLASH','GUARD'])}
GI={'Vigor':0,'Edge':1,'Lore':2,'Fortune':3,'Bonds':4}
own={0:[('Wickman',8,'Light, healing and shelter',['LIGHT','HEAL','FOCUS','SPELL']),('Breaker',9,'Heavy hits that wear enemies down',['MIGHT','HP','BREAK','GUARD']),('Nightclimber',13,'Speed, dodging and finishing blows',['SPEED','DODGE','CRIT','DARK'])],
1:[('Glass',11,'Attack magic',['SPELL','FOCUS','LIGHT','WEAK']),('Mender',10,'Healing and staying up',['HEAL','HP','LIGHT','HEAL']),('Auditor',8,'Speed, Flashover and weak spots',['SPEED','FLASH','SPELL','DODGE'])],
2:[('Field',10,'Taking hits for everyone',['HP','GUARD','HP','GUARD']),('Harvest',9,'Slow, enormous swings',['MIGHT','BREAK','MIGHT','CRIT']),('Hearth',8,'Looking after the party',['HEAL','FLASH','HP','HEAL'])],
3:[('Knife',9,'Critical hits and quick hands',['CRIT','SPEED','MIGHT','CRIT']),('Night',13,'Not being there when it lands',['DODGE','DARK','SPEED','DARK']),('Stars',11,'Cold magic',['SPELL','LIGHT','FOCUS','SPELL'])],
4:[('Repair',10,'Healing, and a thick shell',['HP','HEAL','GUARD','HEAL']),('Lamp',8,'Attack magic',['FOCUS','LIGHT','SPELL','THRIFT']),('Count',11,'Speed and finding things',['SPEED','XP','HOURS','SPEED'])]}
cls=[('Vanguard',12,'The warrior: a hound, and standing firm',['HP','MIGHT','GUARD','MINION']),('Summoner',11,'The mage: minions that fight for you',['MINION','FOCUS','LIGHT','MINION']),('Longshot',10,'The archer: aim, volleys and a night moth',['CRIT','MIGHT','BREAK','CRIT']),('Shade',13,'The rogue: fire, vanishing and a double',['CRIT','SPEED','DARK','MINION'])]
def order(h):
    if h==0: return [('o',0),('c',1),('g','Lore'),('o',2),('c',3),('g','Edge'),('c',2),('o',1),('c',0),('g','Vigor'),('g','Bonds'),('g','Fortune')]
    return [('o',0),('g','Lore'),('g','Bonds'),('o',1),('g','Vigor'),('o',2),('g','Edge'),('g','Fortune')]
out=['// made by sky.py','typedef struct{s16 x,y;u8 rg,sz,k;s8 v;const Node*n;}Star; typedef struct{const char*n,*d;u8 col,cls;s16 x,y;u8 gate,cap;}Region;']; names=[]
for h in range(5):
    R=order(h); n=len(R); st=[(0,0,255,2,0,0,'0')]; ln=[]; regs=[]; rnd=random.Random(h+5); info=[]
    step=36 if n>8 else 35
    for ri,(t,x) in enumerate(R):
        a=2*math.pi*ri/n-math.pi/2; dx,dy=math.cos(a),math.sin(a); base=len(st)
        if t=='g': nm,col,de,th=x,G[x][1],G[x][2],G[x][3]; ref=f'gen[{GI[x]}]'; c=255
        elif t=='o': nm,col,de,th=own[h][x]; ref=f'trees[{h}]+{x*6}'; c=255
        else: nm,col,de,th=cls[x]; ref=f'ctree[{x}]'; c=x
        rows=[[(0,'s')],[(-.5,'s'),(.5,'s')],[(0,1)],[(-1,'s'),(0,2),(1,'s')],[(-1,'m'),(1,'s')],[(-1,'s'),(0,3),(1,'m')],[(-1,4),(1,5)],[(-1,'s'),(0,'m'),(1,'s')],[(0,6)],[(0,'m')]]
        q=0; idx=[]; 
        for r,row in enumerate(rows):
            rad=(86 if n>8 else 50)+step*r; lat=30 if r<4 else 34
            I=[]
            for l,w in row:
                jx,jy=(rnd.randint(-4,4),rnd.randint(-4,4)) if w in('s','m') else (rnd.randint(-2,2),rnd.randint(-2,2))
                X=dx*rad-dy*l*lat+jx; Y=dy*rad+dx*l*lat+jy
                if w=='s': k=th[q%4]; q+=1; st.append((round(X),round(Y),ri,0,'P_'+k,S[k],'0'))
                elif w=='m': k=th[(q+1)%4]; q+=1; st.append((round(X),round(Y),ri,1,'P_'+k,M[k],'0'))
                else: st.append((round(X),round(Y),ri,2,0,0,f'{ref}+{w-1}'))
                I.append(len(st)-1)
            idx.append(I)
        L=lambda r1,i1,r2,i2: ln.append((idx[r1][i1],idx[r2][i2]))
        L(0,0,1,0);L(0,0,1,1);L(1,0,2,0);L(1,1,2,0);L(2,0,3,0);L(2,0,3,1);L(2,0,3,2);L(3,0,4,0);L(3,1,5,1);L(3,2,4,1);L(4,0,5,0);L(4,1,5,2);L(5,0,6,0);L(5,1,6,0);L(5,1,6,1);L(5,2,6,1);L(6,0,7,0);L(6,0,7,1);L(6,1,7,1);L(6,1,7,2);L(7,1,8,0);L(7,0,8,0);L(7,2,8,0);L(8,0,9,0)
        info.append((idx,c)); ln.append((0,idx[0][0]))
        cx=round(dx*200);cy=round(dy*200); regs.append((nm,de,col,c,cx,cy,idx[0][0],idx[8][0]))
    for ri in range(n):
        A,B=info[ri],info[(ri+1)%n]
        if A[1]==255 and B[1]==255: ln.append((A[0][0][0],B[0][0][0]))
        ln.append((A[0][4][1],B[0][4][0])); ln.append((A[0][9][0],B[0][9][0]))
    adj=[[] for _ in st]
    for a,b in ln: adj[a].append(b); adj[b].append(a)
    off=[0]; fl=[]
    for a in adj: fl+=a; off.append(len(fl))
    out.append(f'static const Star star{h}[]={{'+','.join('{%d,%d,%d,%d,%s,%s,%s}'%s for s in st)+'};'); out.append(f'static const u8 adj{h}[]={{'+','.join(map(str,fl))+'};'); out.append(f'static const u16 off{h}[]={{'+','.join(map(str,off))+'};')
    out.append(f'static const Region reg{h}[]={{'+','.join('{"%s","%s",%d,%d,%d,%d,%d,%d}'%r for r in regs)+'};'); names.append((len(st),n))
    # how close do stars come to each other?
    d=min((math.hypot(a[0]-b[0],a[1]-b[1]),i,j) for i,a in enumerate(st) for j,b in enumerate(st) if i<j); print(h,len(st),'stars',len(ln),'lines, closest',round(d[0],1))
out.append('static const Star*const stars[5]={star0,star1,star2,star3,star4}; static const u8*const adjs[5]={adj0,adj1,adj2,adj3,adj4}; static const u16*const offs[5]={off0,off1,off2,off3,off4}; static const Region*const regs[5]={reg0,reg1,reg2,reg3,reg4};')
out.append('static const u8 nstar[5]={'+','.join(str(a) for a,_ in names)+'},nreg[5]={'+','.join(str(b) for _,b in names)+'};')
open('/home/claude/game/src/sky.h','w').write('\n'.join(out)+'\n')
