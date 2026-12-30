# Packs people, things and bosses. Only the parts of a picture that hold something are kept.
import numpy as np, os, sys
src=open('/home/claude/game/art/pack.py').read().split("HD=48")[0]; exec(src)
R='/home/claude/game/art/'
def raw(d,w,f,s): return np.fromfile(R+f'{d}/{w}_{f}.raw',np.uint8).reshape(-1,s,s,4)
def outl(a):
    m=a[...,3]>118; o=np.zeros_like(m); o[:,1:]|=m[:,:-1];o[:,:-1]|=m[:,1:];o[:,:,1:]|=m[:,:,:-1];o[:,:,:-1]|=m[:,:,1:]; return m,o&~m
def pack(t,rows,name):
    # t: frames x (rows*8) tiles x 32 bytes ; writes tiles and a table of (offset, start|length<<4 for each row)
    n=len(t); t=t.reshape(n,rows,8,32); tb=[]; out=[]; off=0; seen={}
    for k in range(n):
        h=bytearray(); d=[]
        for r in range(rows):
            u=np.where(t[k,r].any(1))[0]
            if len(u): a,b=u[0],u[-1]+1; h.append(a|(b-a)<<4); d.append(t[k,r,a:b].tobytes())
            else: h.append(0)
        d=b''.join(d)
        if d in seen: o=seen[d]
        else: o=seen[d]=off; out.append(d); off+=len(d)//32
        tb.append(int(o).to_bytes(4,'little')+bytes(h))
    open(O+name+'.bin','wb').write(b''.join(out)); open(O+name+'_h.bin','wb').write(b''.join(tb)); return off*32+len(tb)*(rows+4)
A=[0,1,2,3,4,5,6,7,8,9,10]; W4={17:17,18:17,19:19,20:19,21:21,22:21,23:23,24:23}
def full(fr,mp):
    r=[]
    for p in range(33):
        q=(mp or {}).get(p,p)
        if p>24 and q not in fr: r.append(r[p-8]); continue # no run of their own: they walk
        r.append(fr.index(q) if q in fr else 0)
    return r
HP={1:0,3:2,4:5,6:5,7:8,9:0,10:5,11:5,12:5,15:0,16:0}; CP={1:0,2:1,3:1,4:2,5:2,6:2,7:3,8:3,9:0,10:2,11:2,12:2,13:6,14:7,15:0,16:0}
RUN=list(range(25,33)); C25=list(range(25))+RUN; P5=[0,2]; I5={1:0,3:2}
L=[('CAELUM',20,C25,None,24.6),('ODILE',1,[0,1,2,3,10,11,12,13,14,15,16,17,19,21,23]+RUN,{4:10,5:10,6:11,7:11,8:12,9:0,**W4},24.6),('BRAM',2,A+[13,14,15,16,17,19,21,23]+RUN,{11:10,12:10,**W4},24.6),('SABLE',4,A+[13,14,15,16,17,19,21,23]+RUN,{11:10,12:10,**W4},24.6),('TICK',110,[0,1,2,3,4,6,7],{0:0,1:0,2:1,3:1,4:2,5:2,6:3,7:3,8:3,9:0,10:4,11:4,12:4,13:6,14:7,15:4,16:0},24.6),('VESPER',3,A+[12,13],{11:10,14:13,15:0,16:0},24.6),
('MIRA',5,None,I5,24.6),('WORKER',6,P5,I5,24.6),('WOMAN',7,P5,I5,24.6),('ELDER',8,P5,I5,24.6),('THRACE',11,None,I5,24.6),('UNLIT',12,None,I5,24.6),('NOBLE',13,None,I5,24.6)]
for n,w in(('SOLDIER',9),('KRAY',10),('GLOAMED',14)): L.append((n,w,[0,2,5,8,13,14],HP,24.6))
for n,w in(('SOOT',111),('HOUND',112),('SENTRY',113),('STRAWMAN',114),('PRUNER',115)): L.append((n,w,[0,1,2,3,6,7],CP,24.6))
pp={202:19,212:19,203:11,207:22,214:48,223:48,213:33,219:38,205:38,210:33,218:46,216:30}
for n,w in zip('LAMP DEADLAMP HOUSE CRATES GATE DEADTREE ROCK RAILCAR WICK CHEST WHEAT CART BOOK CRYSTAL BOARD'.split(),(200,202,203,205,207,208,210,212,213,214,218,222,223,211,224)): L.append((n,w,None if w in(211,224) else [0,1] if w in(213,214) else [0],{},pp.get(w,24.6)))
for k in(1,2,3): L.append((f'CAE{k}',20+k,C25,None,24.6))
L.append(('MAUD',15,None,I5,24.6)); L.append(('ANVIL',262,None,{},36))
# the heroes: every point knows which part of them it is, so each part keeps its own colors and can be given others
HERO={20:0,21:5,22:6,23:7,1:1,2:2,4:3,110:4}; SHARE={0:{1:2,2:2,3:3,4:1,5:1,6:1,7:4},4:{3:5,4:3,6:3,7:3}}; slotg=[[0]*16 for _ in range(8)]; HP_={}
def hraw(d,w,f): return np.fromfile(R+f'{d}/{w}_{f}.raw',np.uint8).reshape(-1,64,64,4),np.fromfile(R+f'{d}/{w}_{f}.raw.mat',np.uint8).reshape(-1,64,64)
def heropal(n,w,fr,fb):
    px=[];gr=[]
    for d,F_ in(('h',fr),('b',fb)):
        for f in F_: a,g=hraw(d,w,f); m=a[...,3]>118; px.append(a[m][:,:3]); gr.append(g[m])
    px=grade(n,np.concatenate(px).astype(np.float32)); gr=np.concatenate(gr); gr[gr==0]=7; C=[];G=[]; sh=dict(SHARE[4 if w==110 else 0])
    if w==1: sh.update({3:4,4:2,7:2})
    for g,k in sh.items():
        q=px[gr==g]
        if len(q)<40: q=px[gr==7]
        c=kmeans(q[::max(1,len(q)//30000)],k,14); c=c[np.argsort(c.sum(1))]; C.append(c); G+=[g]*k
    C=np.concatenate(C).astype(np.float32); G=np.array(G); HP_[w]=(C,G); 
    for i,g in enumerate(G): slotg[HERO[w]][i+2]=int(g)
    return C,G
def hero(d,n,w,fr,mp,ppm,pre,row):
    C,G=HP_[w]; al=[hraw(d,w,f) for f in fr]; a=np.concatenate([x for x,_ in al]); mt=np.concatenate([y for _,y in al]); na=len(al[0][0]); m,o=outl(a); mt=np.where(mt==0,7,mt); ix=np.zeros(m.shape,np.int32); f=grade(n,a[...,:3].reshape(-1,3).astype(np.float32)).reshape(a.shape[:3]+(3,))
    for g in np.unique(G):
        q=m&(mt==g); s_=np.where(G==g)[0]
        if q.any(): ix[q]=s_[near(f[q],C[s_])]+2
    q=m&(ix==0); ix[q]=np.where(G==7)[0][0]+2; ix[o]=1; k=pack(tiles(ix,4),8,pre+n); asm.extend([f'inc {pre}{n} {pre}{n}.bin',f'inc {pre}{n}_h {pre}{n}_h.bin']); hdr.append(f'extern const u32 {pre}{n}[]; extern const u8 {pre}{n}_h[];'); return k,f'{{{pre}{n},{pre}{n}_h,spal+{row}*16,{na},{round(24.6/ppm*256)},{{{",".join(map(str,full(fr,mp)))}}}}}'
def heroport(n,w):
    C,G=HP_[w]; a=np.fromfile(R+f'hp/{w}.raw',np.uint8).reshape(1,32,32,4); g_=np.fromfile(R+f'hp/{w}.raw.mat',np.uint8).reshape(1,32,32); m,o=outl(a); g_=np.where(g_==0,7,g_); f=grade(n,a[...,:3].reshape(-1,3).astype(np.float32)).reshape(1,32,32,3); ix=np.zeros(m.shape,np.int32)
    for g in np.unique(G):
        q=m&(g_==g); s_=np.where(G==g)[0]
        if q.any(): ix[q]=s_[near(f[q],C[s_])]+2
    q=m&(ix==0); ix[q]=np.where(G==7)[0][0]+2; ix[o]=1; port[n]=tiles(ix,4).tobytes()
hdr=['enum{'+','.join('S_'+l[0] for l in L)+',S_COUNT};','typedef struct{const u32*g;const u8*h;const u16*p;u8 na;u16 k;s8 f[33];}Spr;']; tab=[];rtab=[]; asm=[]; pals=[]; tot=[0,0,0]
def grade(n,f):
    g=f.mean(1,keepdims=True); f=np.clip(g+(f-g)*1.18,0,255)
    if n=='VESPER': return np.clip(f*np.array([1.5,1.35,1.6])+np.array([10,6,22]),0,255)
    if n in('GLOAMED','SOOT','HOUND'): return np.clip(f*1.35+np.array([8,4,16]),0,255)
    return np.clip((f-128)*1.08+132,0,255)
def one(d,n,w,fr,mp,ppm,pre):
    a=np.concatenate([raw(d,w,f,64) for f in fr]); na=len(a)//len(fr); m,o=outl(a); f=grade(n,a[m][:,:3].astype(np.float32)); C=kmeans(f[::max(1,len(f)//60000)],14,16); C=C[np.argsort(C.sum(1))]; ix=np.zeros(m.shape,np.int32); ix[m]=near(f,C)+2; ix[o]=1
    k=pack(tiles(ix,4).view(np.uint8) if tiles(ix[:1],4).dtype!=np.uint8 else tiles(ix,4),8,pre+n)
    oc=(13|7<<5|24<<10) if n=='VESPER' else (9|3<<5|13<<10) if n in('GLOAMED','SOOT','HOUND') else 0x0842
    pals.append(np.concatenate([[0,oc],c15(C)])); asm.extend([f'inc {pre}{n} {pre}{n}.bin',f'inc {pre}{n}_h {pre}{n}_h.bin']); hdr.append(f'extern const u32 {pre}{n}[]; extern const u8 {pre}{n}_h[];')
    if pre=='x_' and (w in(1,2,3,4,110) or 20<=w<24): portrait(n,w,C)
    return k,f'{{{pre}{n},{pre}{n}_h,spal+{len(pals)-1}*16,{na},{round(24.6/ppm*256)},{{{",".join(map(str,full(fr,mp)))}}}}}'
port={}
def portrait(n,w,C):
    a=raw('p',w,0,32)[:1]; m,o=outl(a); ix=np.zeros(m.shape,np.int32); ix[m]=near(grade(n,a[m][:,:3].astype(np.float32)),C)+2; ix[o]=1; port[n]=tiles(ix,4).tobytes()
RF={'CAELUM':[0,1,2,3,11,13,14,17,18,19,20,21,22,23,24]+RUN}
for n,w,fr,mp,ppm in L:
    if w in HERO:
        fb,mb=(RF['CAELUM'],{4:0,5:0,6:0,7:0,8:0,9:0,10:11,12:11,15:0,16:0}) if w>=20 and w<24 else ([0,1,2],{3:1,**{i:(i&1)+1 for i in range(17,25)}}) if w==110 else ([0,2,17,19,21,23]+RUN,{1:0,3:2,13:0,14:0,**W4})
        C,G=heropal(n,w,fr,fb); row=len(pals); pals.append(np.concatenate([[0,0x0842],c15(C)])); k,t=hero('h',n,w,fr,mp,ppm,'x_',row); tot[0]+=k; tab.append(t); k,t=hero('b',n,w,fb,mb,ppm,'q_',row); tot[1]+=k; rtab.append(t); heroport(n,w); continue
    if fr is None: tab.append('{0}')
    else: k,t=one('m',n,w,fr,mp,ppm,'x_'); tot[0]+=k; tab.append(t)
    if 20<=w<24: k,t=one('q',n,w,RF['CAELUM'],{4:0,5:0,6:0,7:0,8:0,9:0,10:11,12:11,15:0,16:0},ppm,'q_')
    elif w<20: k,t=one('b' if w==15 else 'q',n,w,[0,2,17,19,21,23],{1:0,3:2,13:0,14:0,**W4},ppm,'q_')
    elif 110<=w<=115: k,t=one('q',n,w,[0,1,2],{3:1,**{i:(i&1)+1 for i in range(17,25)}},ppm,'q_')
    elif w==262: k,t=one('q',n,w,[0,1],{2:0,3:1},36,'q_')
    elif w in(211,213,214,223,224): k,t=one('q',n,w,[0,1],{2:0,3:1},{213:33,214:36,223:36,211:40,224:26}[w],'q_')
    else: k,t=0,'{0}'
    tot[1]+=k; rtab.append(t)
np.concatenate(pals).astype(np.uint16).tofile(O+'spal.bin'); asm.append('inc spal spal.bin'); hdr.append('extern const u16 spal[];'); hdr.append('static const Spr spr[]={'+',\n'.join(tab)+'};'); hdr.append('static const Spr rspr[]={'+',\n'.join(rtab)+'};')
open(O+'ports.bin','wb').write(b''.join(port[k] for k in('CAELUM','CAE1','CAE2','CAE3','ODILE','BRAM','SABLE','TICK','VESPER'))); asm.append('inc ports ports.bin'); hdr.append('extern const u32 ports[];'); hdr.append('static const u8 slotg[8][16]={'+','.join('{'+','.join(map(str,r))+'}' for r in slotg)+'};')
B=[('COLLECTOR',100),('THRESHER',101),('NOON',102),('KEEPER',103),('UNBOUND',104)]; hdr.append('enum{'+','.join('B_'+b[0] for b in B)+'};'); hdr.append('typedef struct{const u32*g;const u8*h;const u16*p;}Big;'); bt=[]
for n,w in B:
    a=np.concatenate([raw('m',w,f,128) for f in ((0,2,5,7,8,11,13,15) if w==100 else range(8))])
    m,o=outl(a); ix=np.zeros(m.shape,np.int32); ix[o]=1; pl=[]; f=a[...,:3].astype(np.float32)
    if n=='UNBOUND': f=np.clip(f*1.5+np.array([10,6,22]),0,255)
    for j in range(4):
        for i in range(2):
            s=(slice(None),slice(j*32,j*32+32),slice(i*64,i*64+64)); mm=m[s]; px=f[s][mm] if mm.any() else np.zeros((20,3),np.float32); C=kmeans(px[::max(1,len(px)//50000)],14,14); C=C[np.argsort(C.sum(1))]; q=np.zeros(mm.shape,np.int32); q[mm]=near(px,C)[:mm.sum()]+2; ix[s]=np.where(mm,q,ix[s]); pl.append(np.concatenate([[0,0x0842 if n!='UNBOUND' else (11|5<<5|20<<10)],c15(C)]))
    t=np.concatenate([np.frombuffer(tiles(ix[:,j*32:j*32+32,i*64:i*64+64],4).tobytes(),np.uint8).reshape(len(ix),-1) for j in range(4) for i in range(2)],1); tot[2]+=pack(t,32,f'b_{n}'); np.concatenate(pl).astype(np.uint16).tofile(O+f'b_{n}_p.bin')
    asm+= [f'inc b_{n} b_{n}.bin',f'inc b_{n}_h b_{n}_h.bin',f'inc b_{n}_p b_{n}_p.bin']; hdr.append(f'extern const u32 b_{n}[]; extern const u8 b_{n}_h[]; extern const u16 b_{n}_p[];'); bt.append(f'{{b_{n},b_{n}_h,b_{n}_p}}')
hdr.append('static const Big bigs[]={'+','.join(bt)+'};')
open('/home/claude/game/src/sprites.h','w').write('\n'.join(hdr)+'\n'); open('/home/claude/game/src/sprites.s','w').write('\n'.join(asm)+'\n'); print([round(t/1048576,2) for t in tot],'MB: open land and battles, rooms, bosses')
