# Packs every character and object: 15 colours each (bosses: 8 strips of 15), and writes the sprite table.
import numpy as np, os
src=open('/home/claude/game/art/pack.py').read().split("HD=48")[0]; exec(src)
D='/home/claude/game/art/n/'
def raw(w,f,s,old=False): return np.fromfile((f'/home/claude/game/art/r/9_{f}.raw' if old else D+f'{w}_{f}.raw'),np.uint8).reshape(-1,s,s,4)
def outl(a):
    m=a[...,3]>118; o=np.zeros_like(m); o[:,1:]|=m[:,:-1];o[:,:-1]|=m[:,1:];o[:,:,1:]|=m[:,:,:-1];o[:,:,:-1]|=m[:,:,1:]; return m,o&~m
P5=[0,2]; A=[0,1,2,3,4,5,6,7,8,9,10]
# name, model, frames in file, pose map (battle poses 0-16, walk 17-24), pixels a metre
idw={0:0,1:0,2:2,3:2,4:4,5:4,6:6,7:6}
L=[('CAELUM',0,list(range(25)),None,24.6),('ODILE',1,[0,1,2,3,10,11,12,13,14,15,16],{4:10,5:10,6:11,7:11,8:12,9:0},24.6),('BRAM',2,A+[13,14,15,16],{11:10,12:10},24.6),('SABLE',4,A+[13,14,15,16],{11:10,12:10},24.6),('TICK',110,[0,1,2,3,4,6,7],{0:0,1:0,2:1,3:1,4:2,5:2,6:3,7:3,8:3,9:0,10:4,11:4,12:4,13:6,14:7,15:4,16:0},24.6),('VESPER',3,A+[12,13],{11:10,14:13,15:0,16:0},24.6),
('MIRA',5,P5,{1:0,3:2},24.6),('WORKER',6,P5,{1:0,3:2},24.6),('WOMAN',7,P5,{1:0,3:2},24.6),('ELDER',8,P5,{1:0,3:2},24.6),('THRACE',11,P5,{1:0,3:2},24.6),('UNLIT',12,P5,{1:0,3:2},24.6),('NOBLE',13,P5,{1:0,3:2},24.6)]
HP={1:0,3:2,4:5,6:5,7:8,9:0,10:5,11:5,12:5,15:0,16:0}
for n,w in(('SOLDIER',9),('KRAY',10),('GLOAMED',14)): L.append((n,w,[0,2,5,8,13,14],HP,24.6))
CP={1:0,2:1,3:1,4:2,5:2,6:2,7:3,8:3,9:0,10:2,11:2,12:2,13:6,14:7,15:0,16:0}
for n,w in(('SOOT',111),('HOUND',112),('SENTRY',113),('STRAWMAN',114),('PRUNER',115)): L.append((n,w,[0,1,2,3,6,7],CP,24.6))
pp={202:19,212:19,203:11,207:22,214:48,223:48,213:33,217:33,219:38,205:38,210:33,218:46,211:46,216:30}
for n,w in zip('LAMP DEADLAMP HOUSE TOWERBLOCK STALL CRATES PIPES GATE DEADTREE LAMPTREE ROCK CRYSTAL RAILCAR WICK CHEST COLUMN HEDGE STATUE WHEAT TABLE FURNACE MIRROR CART BOOK'.split(),range(200,224)): L.append((n,w,[0,1] if w in(213,214,221) else [0],{},pp.get(w,24.6)))
hdr=['enum{'+','.join('S_'+l[0] for l in L)+',S_COUNT};','typedef struct{const u32*g;const u16*p;u8 na;u16 k;s8 f[25];}Spr;']; tab=[]; asm=[]; pals=[]; tot=0
for n,w,fr,mp,ppm in L:
    a=np.concatenate([raw(w,f,64) for f in fr]); na=len(a)//len(fr); m,o=outl(a); f=a[m][:,:3].astype(np.float32); g=f.mean(1,keepdims=True); f=np.clip(g+(f-g)*1.18,0,255)
    if n=='VESPER': f=np.clip(f*np.array([1.5,1.35,1.6])+np.array([10,6,22]),0,255)
    elif n in('GLOAMED','SOOT','HOUND'): f=np.clip(f*1.35+np.array([8,4,16]),0,255)
    else: f=np.clip((f-128)*1.08+132,0,255)
    C=kmeans(f,14,16); C=C[np.argsort(C.sum(1))]; ix=np.zeros(m.shape,np.int32); ix[m]=near(f,C)+2; ix[o]=1; tiles(ix,4).tofile(O+f'x_{n}.bin'); tot+=os.path.getsize(O+f'x_{n}.bin')
    oc=(13|7<<5|24<<10) if n=='VESPER' else (9|3<<5|13<<10) if n in('GLOAMED','SOOT','HOUND') else 0x0842
    pals.append(np.concatenate([[0,oc],c15(C)])); mp=mp or {}; full=[]
    for p in range(25):
        q=mp.get(p,p); full.append(fr.index(q) if q in fr else 0)
    asm.append(f'inc x_{n} x_{n}.bin'); hdr.append(f'extern const u32 x_{n}[];'); tab.append(f'{{x_{n},spal+{len(pals)-1}*16,{na},{round(24.6/ppm*256)},{{{",".join(map(str,full))}}}}}')
np.concatenate(pals).astype(np.uint16).tofile(O+'spal.bin'); asm.append('inc spal spal.bin'); hdr.append('extern const u16 spal[];'); hdr.append('static const Spr spr[]={'+',\n'.join(tab)+'};')
B=[('COLLECTOR',None),('THRESHER',101),('NOON',102),('KEEPER',103),('UNBOUND',104)]; hdr.append('enum{'+','.join('B_'+b[0] for b in B)+'};'); hdr.append('typedef struct{const u32*g;const u16*p;}Big;'); bt=[]
for n,w in B:
    if w is None: a=np.concatenate([raw(0,f,128,True)[::2] if f<4 else raw(0,f,128,True) for f in (0,2,5,7,8,11,13,15)])
    else: a=np.concatenate([raw(w,f,128) for f in range(8)])
    m,o=outl(a); ix=np.zeros(m.shape,np.int32); ix[o]=1; pl=[]; f=a[...,:3].astype(np.float32)
    if n=='UNBOUND': f=np.clip(f*1.5+np.array([10,6,22]),0,255)
    for j in range(4):
        for i in range(2):
            s=(slice(None),slice(j*32,j*32+32),slice(i*64,i*64+64)); mm=m[s]; px=f[s][mm] if mm.any() else np.zeros((20,3),np.float32); C=kmeans(px,14,14); C=C[np.argsort(C.sum(1))]; q=np.zeros(mm.shape,np.int32); q[mm]=near(px,C)[:mm.sum()]+2; ix[s]=np.where(mm,q,ix[s]); pl.append(np.concatenate([[0,0x0842 if n!='UNBOUND' else (11|5<<5|20<<10)],c15(C)]))
    np.concatenate([tiles(ix[:,j*32:j*32+32,i*64:i*64+64],4).reshape(len(ix),-1) for j in range(4) for i in range(2)],1).tofile(O+f'b_{n}.bin'); np.concatenate(pl).astype(np.uint16).tofile(O+f'b_{n}_p.bin'); tot+=os.path.getsize(O+f'b_{n}.bin')
    asm+= [f'inc b_{n} b_{n}.bin',f'inc b_{n}_p b_{n}_p.bin']; hdr.append(f'extern const u32 b_{n}[]; extern const u16 b_{n}_p[];'); bt.append(f'{{b_{n},b_{n}_p}}')
hdr.append('static const Big bigs[]={'+','.join(bt)+'};')
open('/home/claude/game/src/sprites.h','w').write('\n'.join(hdr)+'\n'); open('/home/claude/game/src/sprites.s','w').write('\n'.join(asm)+'\n'); print(round(tot/1048576,2),'MB of sprites')
