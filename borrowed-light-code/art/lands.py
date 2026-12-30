# The open lands: a wide floor with a winding road, a view all the way round, things standing in it, and the towns at the end of the road.
import numpy as np, sys
from PIL import Image
src=open('/home/claude/game/art/pack.py').read().split("HD=48")[0]; exec(src)
A='/home/claude/game/art/land/'; NAMES=['ASH','GREY','SNOW','GLASS']; CW,CH=256,512
def smooth(a,b,x): x=np.clip((x-a)/(b-a),0,1); return x*x*(3-2*x)
def vnoise(w,h,s,seed): # smooth noise over w x h, one bump every s
    g=np.random.default_rng(seed); r=g.random((h//s+4,w//s+4)).astype(np.float32); return np.asarray(Image.fromarray((r*255).astype(np.uint8)).resize(((w//s+4)*s,(h//s+4)*s),Image.BICUBIC),float)[s:s+h,s:s+w]/255
def tn(s,seed,n=32): # noise that repeats every 32
    g=np.random.default_rng(seed); r=g.random((n//s,n//s)); r=np.pad(r,2,mode='wrap'); return np.asarray(Image.fromarray((r*255).astype(np.uint8)).resize(((n//s+4)*s,)*2,Image.BICUBIC),float)[2*s:2*s+n,2*s:2*s+n]/255-.5
yy,xx=np.mgrid[0:32,0:32]
def col(b,c): return np.clip(b[...,None]*np.array(c,float),0,255)
def mix(a,b,k): k=np.clip(k,0,1)[...,None]; return a*(1-k)+b*k
def relief(h,k): return (np.roll(h,1,0)-np.roll(h,-1,0))*k+(np.roll(h,1,1)-np.roll(h,-1,1))*k*.6
def mats(l):
    n16,n8,n4,n2=tn(16,l*9+1),tn(8,l*9+2),tn(4,l*9+3),tn(2,l*9+4); h=n8*.8+n4*.6+n2*.35; e=relief(h,.55)
    if l==0:
        a=col(.80+e+n16*.12,(74,56,58)); c=np.abs(tn(8,77)+tn(4,78)*.5); b=mix(col(.66+e*1.3,(58,42,46)),np.broadcast_to(np.array((255,120,34.)),(32,32,3)),np.where(c<.035,1,np.where(c<.075,.35,0)))
        r=col(.95+e*.6,(112,88,82)); r[(yy%16<2)]*=.86; w=mix(col(.9+n8*.5,(150,44,16)),np.broadcast_to(np.array((255,176,60.)),(32,32,3)),np.clip((n8+n4*.7)*3.2,0,1)); dec=[(168,120,96),(40,28,32)]
    if l==1:
        a=col(.86+e+n16*.10,(104,98,84)); g=n2*1.1+n4*.5; b=mix(col(.84+g*.5,(146,120,66)),col(1.0+g*.4,(186,152,80)),(g>.12)*.8); r=col(1.0+e*.7,(138,118,98)); r[(xx%32>5)&(xx%32<9)]*=.87; r[(xx%32>21)&(xx%32<25)]*=.87
        w=col(.72+n8*.35,(62,72,92)); k=np.sin((yy+n8*14)*2*np.pi/16)>.93; w[k]=(112,122,140); dec=[(196,184,150),(60,58,52)]
    if l==2:
        a=col(1.0+e*.55+n16*.05,(196,212,240)); b=col(.98+e*.9,(148,176,222)); q=(tn(2,5)>.42); b[q]=(236,246,255); r=col(.92+e*.9,(142,144,160)); r=mix(r,a,smooth(.05,.25,n8)*.55); w=col(.62+n8*.3,(66,98,150)); c=np.abs(tn(8,57)+tn(4,58)*.4); w[c<.022]=(112,150,196); dec=[(108,118,142),(240,248,255)]
    if l==3:
        a=col(.80+n16*.16+e*.3,(44,36,66)); c=np.abs(tn(16,87)+tn(8,88)*.4); a[c<.016]=(150,104,50); a[(c>=.022)&(c<.05)]=a[(c>=.022)&(c<.05)]*.6+np.array((70,46,20)); b=col(.86+e*.7,(76,52,116)); q=tn(2,15)>.40; b[q]=(232,186,96); r=col(.9+e*.5,(128,94,64)); r[(yy%16<1)|((xx+(yy//16)*8)%16<1)]=(214,160,70); w=col(.5+n8*.5,(20,14,34)); k=np.sin((yy+n8*20+xx*.0)*2*np.pi/32)>.96; w[k]=(150,96,40); dec=[(240,190,90),(24,18,40)]
    return [np.clip(m,0,255) for m in(a,b,r,w)],dec
RIM_=[(28,20,24),(44,40,34),(120,140,186),(190,140,60)]
def ntiles(l): # list of 8x8 colour tiles: patterns, then where two grounds meet
    M,dec=mats(l); T=[]; pat={}
    for m in range(4):
        for j in range(4):
            for i in range(4): pat[m,i,j]=len(T); T.append(M[m][j*8:j*8+8,i*8:i*8+8])
    tr={}; g=np.random.default_rng(l+40); v,u=(np.mgrid[0:8,0:8]+.5)/8
    for m in(1,2,3):
        for k in range(1,15):
            c=[k>>q&1 for q in range(4)]
            for q in range(4):
                i,j=q&1,q>>1; f=(c[0]*(1-u)+c[1]*u)*(1-v)+(c[2]*(1-u)+c[3]*u)*v; f=f+(g.random((8,8))-.5)*.34*np.minimum(1,4*np.minimum(np.minimum(u,1-u),np.minimum(v,1-v))+.25); on=f>.5
                t=np.where(on[...,None],M[m][j*8:j*8+8,i*8:i*8+8],M[0][j*8:j*8+8,i*8:i*8+8]).copy(); ed=on&~np.roll(on,1,0); ed[0]=False; sh=~on&np.roll(on,-1,0); sh[-1]=False
                if m==3: t[(f<.62)&(f>.40)]=t[(f<.62)&(f>.40)]*.35+np.array(RIM_[l])*.65
                elif m==2: t[(f>.5)&(f<.60)]*=.80
                else: t[ed]=np.clip(t[ed]*1.18,0,255); t[sh]*=.82
                tr[m,k,q]=len(T); T.append(t)
    de=[]
    for d in range(20):
        i,j=d&3,d>>2&3; t=M[0][j*8:j*8+8,i*8:i*8+8].copy(); x,y=g.integers(1,5,2); c=dec[d&1]
        if d<12: t[y+1:y+3,x:x+3]=np.array(c)*.75; t[y,x:x+2]=c; t[y+3 if y+3<8 else 7,x:x+3]*=.6
        else:
            for q in range(4): t[g.integers(0,8),g.integers(0,8)]=c
        de.append((len(T),i,j)); T.append(t)
    return T,pat,tr,de
# where things are, in blocks of four cells
P={0:dict(S=(32,121),F=(34,8),a=(27,66),c=(8,88),d=(55,42),w=(47,72),l=(14,33),p=(38,104),q=(22,84),r=(40,54),s=(30,40),t=(24,22),u=(44,24),k=(55,17)),
1:dict(S=(32,121),F=(32,124),V=(40,80),v=(29,79),m=(9,93),k=(6,66),l=(51,98),n=(25,109),r=(13,106),i=(53,58),j=(40,38),Y=(45,28),g=(17,8),o=(9,45),q=(57,76),a=(24,57),b=(37,97),c=(7,22),d=(58,14),e=(23,35),f=(43,86),h=(58,46)),
2:dict(S=(30,121),N=(32,8),a=(36,68),r=(23,96),s=(41,40),c=(7,62),d=(57,86),p=(36,108),q=(20,80),t=(46,56),u=(28,30),v=(38,20),w=(12,38),h=(58,46)),
3:dict(S=(32,121),N=(32,9),a=(29,62),v=(36,103),w=(25,82),x=(38,46),y=(31,25),c=(7,72),d=(57,52),p=(42,92),q=(20,70),r=(44,58),t=(24,36),h=(9,41))}
ROADS={0:[('S','p','q','a','r','s','t','F'),('q','c'),('a','w'),('r','d'),('t','l'),('s','u','k')],1:[('S','b','v','a','e','g'),('v','V'),('b','l'),('S','n','r','m'),('V','f','q'),('a','i','j','Y'),('a','k'),('e','o'),('e','c'),('Y','d'),('i','h')],2:[('S','p','r','q','a','t','s','u','v','N'),('p','d'),('q','c'),('u','w'),('t','h')],3:[('S','v','w','q','a','x','t','y','N'),('v','p'),('q','c'),('a','r','d'),('t','h')]}
def spline(pts):
    p=[pts[0]]+list(pts)+[pts[-1]]; o=[]
    for i in range(1,len(p)-2):
        a,b,c,d=[np.array(q,float) for q in p[i-1:i+3]]; n=int(np.hypot(*(c-b))*8)+2
        for t in np.linspace(0,1,n,endpoint=False): o.append(.5*((2*b)+(-a+c)*t+(2*a-5*b+4*c-d)*t*t+(-a+3*b-3*c+d)*t**3))
    o.append(np.array(p[-1],float)); return np.array(o)
def dist(pts,H,W): # distance from every vertex to a line of points
    from scipy.ndimage import distance_transform_edt as edt
    m=np.ones((H,W),bool); q=np.clip(np.round(pts).astype(int),0,[W-1,H-1]); m[q[:,1],q[:,0]]=False; return edt(m)
hdr=['// made by lands.py']; asm=[]
def out(n,a): np.ascontiguousarray(a).tofile(O+n+'.bin'); asm.append(f'inc {n} {n}.bin')
HUDP=[0,0x7FFF,0x0C42,0x2443,0x3064,0x3C86,0x5294,0x6739,0x137F,0x023F,0x03E8,0x7EC6,0x001F,0x7E1C,0x0D98,0x1084]
bay=np.array([[0,8,2,10],[12,4,14,6],[3,11,1,9],[15,7,13,5]])/16.-.47
def pano(l):
    a=np.fromfile(A+f'pano{l}.rgb',np.uint8).reshape(64,1608,3).astype(np.float32); hz=a[-1].mean(0); a[-3:]=hz
    T=a.reshape(8,8,201,8,3).transpose(0,2,1,3,4).reshape(-1,64,3); n=len(T); W=np.sqrt(np.array([.35,.5,.25],np.float32)); g=np.random.default_rng(1)
    f=np.concatenate([T.mean(1),T.std(1)*1.2,T.max(1)*.4,T.min(1)*.4],1); c=f[np.argsort(f[:,1])[np.linspace(n*.04,n*.96,6).astype(int)]]
    for _ in range(20):
        as_=((f[:,None]-c[None])**2).sum(2).argmin(1); c=np.array([f[as_==k].mean(0) if (as_==k).any() else c[k] for k in range(6)])
    pals=None
    for it in range(7):
        pals=[]
        for k in range(6):
            q=T[as_==k].reshape(-1,3); q=q if len(q) else T[:4].reshape(-1,3); pals.append(kmeans(q[g.choice(len(q),min(len(q),9000),replace=False)],14 if k==5 else 15,8))
        pals[5]=np.concatenate([pals[5],hz[None]]).astype(np.float32); E=np.stack([(((T[:,:,None]-pals[k][None,None])*W)**2).sum(3).min(2).sum(1) for k in range(6)],1); as_=E.argmin(1)
    Y,X=np.mgrid[0:8,0:8]; b=np.tile(bay,(2,2)).reshape(-1)*13; ix=np.zeros((n,64),np.uint8); im=np.zeros((n,64,3))
    for k in range(6): m=as_==k; q=T[m]+b[None,:,None]; e=(((q[:,:,None]-pals[k][None,None])*W)**2).sum(3).argmin(2); ix[m]=e+1; im[m]=pals[k][e]
    ix=ix.reshape(8,201,64).transpose(1,0,2).reshape(-1,2); out(f'l_{NAMES[l]}_v',(ix[:,0]|ix[:,1]<<4).astype(np.uint8)); out(f'l_{NAMES[l]}_vb',(as_.reshape(8,201).T.reshape(-1)+1).astype(np.uint8))
    Image.fromarray(im.reshape(8,201,8,8,3).transpose(0,2,1,3,4).reshape(64,1608,3).astype(np.uint8)).save(f'/tmp/pvw/q{l}.png')
    p=np.zeros((96,3)); 
    for k in range(6): p[k*16+1:k*16+1+len(pals[k])]=pals[k]
    p[0]=hz; return p,hz,a
def grade(a,l): # settle a model into its land's light
    c=a[...,:3].astype(float); g=[(1.0,.82,.78),(.95,.93,.97),(.78,.88,1.08),(.86,.74,.86)][l]; c=c*np.array(g); lum=c.mean(-1,keepdims=True); c=lum+(c-lum)*[.95,.88,.85,.9][l]; return np.clip(c,0,255)
def ol(img,al): # a dark line round the edge, inside the picture
    m=al>110; e=m&~(np.roll(m,1,0)&np.roll(m,-1,0)&np.roll(m,1,1)&np.roll(m,-1,1)); return m,e
def shrink(rgba,w,h):
    a=rgba[...,3:4]/255.; pm=np.concatenate([rgba[...,:3]*a,a*255],-1); H,W=rgba.shape[:2]; r=pm.reshape(h,H//h,w,W//w,4).mean((1,3)); al=r[...,3]; return r[...,:3]/np.maximum(al[...,None]/255,1e-3),al
def obj(ix): return tiles(ix[None],4)[0]
def objs(ix,sw,sh): # cut a big picture into hardware sprites
    h,w=ix.shape; return np.concatenate([obj(ix[y:y+sh,x:x+sw]) for y in range(0,h,sh) for x in range(0,w,sw)])
SZ=[(192,384),(192,192),(192,192),(96,192),(192,96)]
allm=[]; spots=[]
for l,nm in enumerate(NAMES):
    pp,hz,raw=pano(l); rnd=np.random.default_rng(l+5); H,W=CH+1,CW+1
    lines=[spline([(P[l][c][0]*4+2,P[l][c][1]*4+2) for c in r]) for r in ROADS[l]]; D0=dist(lines[0],H,W); D=np.minimum.reduce([D0]+[dist(q,H,W)+1.0 for q in lines[1:]])
    n1=vnoise(W,H,24,l+1); n2=vnoise(W,H,9,l+2); n3=vnoise(W,H,5,l+3); vy,vx=np.mgrid[0:H,0:W]; edge=np.minimum(np.minimum(vx,W-1-vx),np.minimum(vy,H-1-vy))
    wide=15+26*n1; wide=np.minimum(wide,edge*1.0-3+0*n1); sp=np.stack([np.hypot(vx-(x*4+2),vy-(y*4+2)) for x,y in P[l].values()]).min(0); room=np.maximum(wide-D,11-sp) # how far inside the open ground
    m=np.zeros((H,W),int); m[(n2*.6+n3*.4>.53)&(D>5.5)&(room>1)&(sp>6)]=1; m[room+n3*5<-3]=3; m[D+n3*1.6<3.1]=2
    # keep one kind of ground between any two others
    for _ in range(3):
        for a_,b_ in((2,1),(2,3),(3,1)):
            k=m==a_; k=k|np.roll(k,1,0)|np.roll(k,-1,0)|np.roll(k,1,1)|np.roll(k,-1,1); k=k|np.roll(k,1,0)|np.roll(k,-1,0)|np.roll(k,1,1)|np.roll(k,-1,1); m[k&(m==b_)]=0
    T,pat,tr,de=ntiles(l); C=kmeans(np.concatenate([t.reshape(-1,3) for t in T]),142,12); ix=near(np.concatenate([t.reshape(-1,3) for t in T]),C).reshape(-1,64)+113; ix=np.concatenate([np.full((1,64),16),ix]).astype(np.uint8); assert len(ix)<=254,len(ix); out(f'l_{nm}_t',ix)
    c4=np.stack([m[:-1,:-1],m[:-1,1:],m[1:,:-1],m[1:,1:]],-1); mp=np.zeros((CH,CW),np.uint8); dr=rnd.random((CH,CW))
    for y in range(CH):
        for x in range(CW):
            c=c4[y,x]; t=c.max(); k=sum(int(c[q]==t)<<q for q in range(4))
            if t==0 or k==15:
                if t==0 and dr[y,x]<.045 and D[y,x]>5: d=[q for q in de if q[1]==(x&3) and q[2]==(y&3)]; mp[y,x]=1+(d[int(dr[y,x]*997)%len(d)][0] if d else pat[0,x&3,y&3])
                else: mp[y,x]=1+pat[t,x&3,y&3]
            else: mp[y,x]=1+tr[t,k,(x&1)|(y&1)<<1]
    out(f'l_{nm}_m',mp)
    rc=room[1::2,1::2][:CH//2,:CW//2]; wk=((rc>1.5)&(m[1::2,1::2][:CH//2,:CW//2]!=3)).astype(np.uint8)
    # things standing about
    it=[]; occ=np.zeros((CH,CW),bool)
    def free(x,y,r): 
        x0,y0=int(x),int(y); return not occ[max(0,y0-r):y0+r+1,max(0,x0-r):x0+r+1].any()
    def putt(x,y,t,solid):
        it.append((x,y,t)); occ[int(y),int(x)]=True
        if solid: wk[int(y)//2,int(x)//2]=0
    # posts along the road
    q=lines[0]; s_=np.concatenate([[0],np.cumsum(np.hypot(*np.diff(q,axis=0).T))]); side=1
    for s in np.arange(14,s_[-1]-8,17 if l!=1 else 13):
        i=np.searchsorted(s_,s); a_=q[min(i+2,len(q)-1)]-q[max(i-2,0)]; a_/=np.hypot(*a_)+1e-6; x,y=q[i]+np.array([-a_[1],a_[0]])*5.2*side; side=side if l==1 else -side
        if 2<x<CW-3 and 2<y<CH-3 and D[int(y),int(x)]>3.6 and sp[int(y),int(x)]>5: putt(x,y,3,0)
    big={0:13,1:15,2:9,3:12}[l]
    for tr_ in range(60000):
        x,y=rnd.random()*(CW-6)+3,rnd.random()*(CH-6)+3; xi,yi=int(x),int(y); r=room[yi,xi]; d=D[yi,xi]
        if d<6 or sp[yi,xi]<9: continue
        if r<-13: continue
        u=rnd.random()
        if r<4: # the edges of the open ground
            if u<.40 and free(x,y,6 if l==2 else 8): putt(x,y,0,1)
            elif u<.62 and free(x,y,7): putt(x,y,1,1)
            elif u<.9 and free(x,y,6): putt(x,y,4,0)
        else:
            if u<.12 and free(x,y,big) and n1[yi,xi]>.45: putt(x,y,0,1)
            elif u<.18 and free(x,y,11): putt(x,y,1,1)
            elif u<.45 and m[yi,xi]==1 and free(x,y,5 if l==1 else 10): putt(x,y,2,l!=1)
            elif u<.8 and free(x,y,6): putt(x,y,4,0)
    bk=[[] for _ in range(8*16)]
    for x,y,t in it: bk[int(y)//32*8+int(x)//32].append((int(x*8)%256,int(y*8)%256,t,0))
    off=np.cumsum([0]+[len(b) for b in bk]).astype(np.uint16); out(f'l_{nm}_i',np.array(sum(bk,[]),np.uint8)); out(f'l_{nm}_o',off); 
    # everything must be reachable
    from collections import deque
    st=(P[l]['S'][0]*2+1,P[l]['S'][1]*2+1); seen=np.zeros(wk.shape,bool); Q=deque([st]); seen[st[1],st[0]]=1
    for c,(x,y) in P[l].items(): wk[y*2-1:y*2+3,x*2-1:x*2+3]=1
    wk[0]=wk[-1]=0; wk[:,0]=wk[:,-1]=0
    while Q:
        x,y=Q.popleft()
        for a_,b_ in((1,0),(-1,0),(0,1),(0,-1)):
            if wk[y+b_,x+a_] and not seen[y+b_,x+a_] and wk[y+b_-1:y+b_+2,x+a_-1:x+a_+2].sum()>=7: seen[y+b_,x+a_]=1; Q.append((x+a_,y+b_))
    # out of the way places that can be walked to: hidden things and the notice boards' errands use them
    sy,sx=np.where(seen&(D0[1::2,1::2][:CH//2,:CW//2]>9)&(sp[1::2,1::2][:CH//2,:CW//2]>10)); ok=[i for i in range(len(sy)) if wk[sy[i]-1:sy[i]+2,sx[i]-1:sx[i]+2].all()]; sy,sx=sy[ok],sx[ok]; pk=[int(rnd.integers(len(sy)))]; dd=np.hypot(sx-sx[pk[0]],sy-sy[pk[0]])
    while len(pk)<44: j=int((dd*(.85+.15*rnd.random(len(dd)))).argmax()); pk.append(j); dd=np.minimum(dd,np.hypot(sx-sx[j],sy-sy[j]))
    od=rnd.permutation(44); spots.append([(int((sx[pk[j]]*2+1)*256/3),int((sy[pk[j]]*2+1)*256/3)) for j in od])
    bad=[c for c,(x,y) in P[l].items() if not seen[y*2+1,x*2+1]]; out(f'l_{nm}_w',wk)
    for c,(x,y) in P[l].items(): hdr.append(f'#define {nm}_{c} {int((x*4+2)*256/3)},{int((y*4+2)*256/3)}')
    # pictures of the things, each at three sizes, in one set of colours
    R=[]; 
    for t in range(5):
        w,h=SZ[t]; a=np.fromfile(A+f's{230+l*5+t}.rgba',np.uint8).reshape(h,w,4).astype(float); a[...,:3]=grade(a,l); R.append(a)
    base=[(64,128),(64,64),(64,64),(32,64),(64,32)]; pics=[]
    for t in range(5):
        for z in range(3): w,h=base[t][0]>>z,base[t][1]>>z; c,al=shrink(R[t],w,h); pics.append((c,al))
    px=np.concatenate([c[al>110] for c,al in pics]); SP=kmeans(px,14,16); dk=px[np.argsort(px.sum(1))[:len(px)//12]].mean(0)*.42; SP=np.concatenate([SP,dk[None]]).astype(np.float32); blob=[]; sheet=Image.new('RGB',(400,140),tuple(int(v) for v in hz)); sx=0
    for k,(c,al) in enumerate(pics):
        m_,e=ol(c,al); q=near(c.reshape(-1,3),SP).reshape(al.shape)+1; q[e&(k%3<2)&(k<6)]=15; q=np.where(m_,q,0).astype(np.uint8); t=k//3; w,h=q.shape[1],q.shape[0]
        blob.append(objs(q,64,64) if (w,h)==(64,128) else obj(q)); r=np.where(q[...,None]>0,np.concatenate([[hz],SP])[q],hz).astype(np.uint8); sheet.paste(Image.fromarray(r),(sx,130-h)); sx+=w
    sheet.resize((1200,420),0).save(f'/tmp/pvw/t{l}.png'); blob=np.concatenate(blob); out(f'l_{nm}_g',blob)
    sp3=np.zeros((3,16),np.uint16)
    for k,f in enumerate((0,.40,.74)): sp3[k,1:]=c15(SP*(1-f)+hz*f)
    out(f'l_{nm}_gp',sp3)
    # colours
    bp=np.zeros(256,np.uint16); bp[:16]=HUDP; bp[16:112]=c15(pp); bp[113:255]=c15(C); bp[112]=c15(hz[None])[0]; out(f'l_{nm}_p',bp)
    # a fight on the road here: the ground from the middle of the land, and part of the view
    cx,cy=lines[0][len(lines[0])//2]; x0,y0=int(np.clip(cx-32,0,CW-64)),int(cy)//4*4-32; out(f'l_{nm}_bm',mp[y0:y0+64,x0//4*4:x0//4*4+64])
    s=raw[16:64,:560].copy(); k=np.linspace(0,1,48)[None,:,None]; s[:,:48]=s[:,:48]*k+s[:,512:560]*(1-k); s=s[:,:512]; valid=np.array([q for q in range(17,112) if q%16]); six=valid[near((s+np.tile(bay,(12,128))[...,None]*9).reshape(-1,3),pp[valid-16].astype(np.float32))].reshape(48,512); out(f'l_{nm}_s',tiles(six[None].astype(np.uint8),8))
    # a look from above
    full=np.zeros((256,3)); full[113:255]=C; full[16]=hz; pv=full[ix[mp].reshape(CH,CW,8,8)].mean((2,3)); pv[(np.repeat(np.repeat(wk,2,0),2,1)==0)]*=.6
    for x,y,t in it: pv[int(y),int(x)]=[(255,60,60),(255,200,60),(90,255,90),(80,200,255),(200,200,200)][t]
    Image.fromarray(pv.astype(np.uint8)).resize((512,1024),0).save(f'/tmp/pvw/m{l}.png'); fl=full[ix[mp[200:240,100:160]]].reshape(40,60,8,8,3).transpose(0,2,1,3,4).reshape(320,480,3); Image.fromarray(fl.astype(np.uint8)).resize((960,640),0).save(f'/tmp/pvw/f{l}.png')
    print(nm,'tiles',len(ix),'things',len(it),'unreachable',bad)
# the towns
LM=[]
for k in range(12):
    a=np.fromfile(A+f's{250+k}.rgba',np.uint8).reshape(192,384,4).astype(float); l=[0,1,1,0,2,2,3,1,0,1,2,3][k]; a[...,:3]=np.clip(a[...,:3]*np.array([(1,.85,.8),(.95,.93,.97),(.88,.94,1.05),(1,.86,.72)][l]),0,255); c0,a0=shrink(a,128,64); c1,a1=shrink(a,64,32); SP=kmeans(c0[a0>110],14,16); SP=np.concatenate([SP,(SP.min(0)*.35)[None]]).astype(np.float32); b=[]
    for c,al,q_ in((c0,a0,1),(c1,a1,0)):
        m_,e=ol(c,al); e[-1]=False; q=near(c.reshape(-1,3),SP).reshape(al.shape)+1
        if q_: q[e]=15
        q=np.where(m_,q,0).astype(np.uint8); b.append(objs(q,64,64) if q_ else obj(q))
    out(f'lm{k}_g',np.concatenate(b)); p=np.zeros(16,np.uint16); p[1:]=c15(SP); out(f'lm{k}_p',p)
hdr.append('typedef struct{const u32*v,*i,*g;const u8*vb;const u16*o,*gp;}Land;')
for n in NAMES: hdr.append(f'extern const u32 l_{n}_t[],l_{n}_t_end[],l_{n}_m[],l_{n}_w[],l_{n}_bm[],l_{n}_s[],l_{n}_v[],l_{n}_i[],l_{n}_g[],l_{n}_g_end[]; extern const u8 l_{n}_vb[]; extern const u16 l_{n}_o[],l_{n}_gp[],l_{n}_p[];')
hdr.append('static const Area landa[4]={'+','.join(f'{{l_{n}_t,l_{n}_t_end,l_{n}_m,l_{n}_w,l_{n}_t,l_{n}_t_end,l_{n}_bm,l_{n}_s,l_{n}_p,{CW},{CH}}}' for n in NAMES)+'};')
hdr.append('static const Land lands[4]={'+','.join(f'{{l_{n}_v,l_{n}_i,l_{n}_g,l_{n}_vb,l_{n}_o,l_{n}_gp}}' for n in NAMES)+'};')
for k in range(12): hdr.append(f'extern const u32 lm{k}_g[]; extern const u16 lm{k}_p[];')
hdr.append('static const u32*const lmg[12]={'+','.join(f'lm{k}_g' for k in range(12))+'}; static const u16*const lmp[12]={'+','.join(f'lm{k}_p' for k in range(12))+'};')
hdr.append('static const u16 spots[4][44][2]={'+','.join('{'+','.join('{%d,%d}'%q for q in r)+'}' for r in spots)+'};')
open('/home/claude/game/src/lands.h','w').write('\n'.join(hdr)+'\n'); open('/home/claude/game/src/lands.s','w').write('\n'.join(asm)+'\n')
