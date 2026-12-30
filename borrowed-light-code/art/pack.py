import numpy as np, sys
from PIL import Image
O='/home/claude/game/build/d/'
rng=np.random.default_rng(3)
def kmeans(P,k,it=14):
    P=P.astype(np.float32); s=P[rng.choice(len(P),min(len(P),24000),replace=False)]
    C=[s[0]]; d=((s-C[0])**2).sum(1)
    for _ in range(k-1):
        C.append(s[rng.choice(len(s),p=d/d.sum())] if d.sum()>0 else s[0]); d=np.minimum(d,((s-C[-1])**2).sum(1))
    C=np.array(C)
    for _ in range(it):
        a=near(s,C)
        for j in range(k):
            m=a==j
            if m.any(): C[j]=s[m].mean(0)
    return C
def near(P,C):
    P=P.astype(np.float32); out=np.empty(len(P),np.int32); W=np.sqrt(np.array([.35,.5,.25],np.float32))
    c=(C*W); cc=(c*c).sum(1)
    for i in range(0,len(P),1<<18): 
        p=P[i:i+(1<<18)]*W; out[i:i+(1<<18)]=(cc-2*p@c.T).argmin(1)
    return out
def c15(C): 
    c=np.clip(np.round(C/255*31),0,31).astype(np.uint16); return c[:,0]|c[:,1]<<5|c[:,2]<<10
def tiles(ix,bpp): # ix n,h,w -> bytes in 8x8 tile order
    n,h,w=ix.shape; t=ix.reshape(n,h//8,8,w//8,8).transpose(0,1,3,2,4).reshape(n,-1,64)
    if bpp==8: return t.astype(np.uint8)
    t=t.reshape(-1,2); return (t[:,0]|t[:,1]<<4).astype(np.uint8).reshape(n,-1)
HD=48
def load(w,fr):
    s=128 if w==9 else 64
    return [np.fromfile(f'/home/claude/game/art/r/{w}_{f}.raw',np.uint8).reshape(-1,s,s,4) for f in fr]
def outline(a):
    m=a[...,3]>118; o=np.zeros_like(m)
    o[:,1:]|=m[:,:-1];o[:,:-1]|=m[:,1:];o[:,:,1:]|=m[:,:,:-1];o[:,:,:-1]|=m[:,:,1:]
    return m,o&~m
heroes={0:list(range(17)),1:[0,1,2,3,10,11,12,13,14,15,16],2:[0,1,2,3,4,5,6,7,8,9,10,13,14,15,16],3:[0,1,2,3,4,5,6,7,8,9,10,12,13]}
pals=[]; tab=[]
if 'ui' not in sys.argv:
  for w,fr in heroes.items():
    a=np.concatenate(load(w,fr)); m,o=outline(a); px=a[m][:,:3]
    # richer colours: a little more contrast and saturation
    f=px.astype(np.float32); g=f.mean(1,keepdims=True); f=np.clip(g+(f-g)*1.18,0,255); f=np.clip((f-128)*1.08+132,0,255) if w!=3 else np.clip(f*np.array([1.5,1.35,1.6])+np.array([10,6,22]),0,255)
    C=kmeans(f,14,24); C=C[np.argsort(C.sum(1))]
    ix=np.zeros(m.shape,np.int32); ix[m]=near(f,C)+2; ix[o]=1
    tiles(ix,4).tofile(O+f'h{w}.bin'); pals.append(np.concatenate([[0],[0x0842 if w!=3 else (13|7<<5|24<<10)],c15(C)]))
  fr=list(range(16)); L=load(9,fr); a=np.concatenate(L); m,o=outline(a); px=a[m][:,:3]; C=kmeans(px,126); C=C[np.argsort(C.sum(1))]
  ix=np.zeros(m.shape,np.int32); ix[m]=near(px,C)+130; ix[o]=129
  q=np.concatenate([tiles(ix[:,y:y+64,x:x+64],8).reshape(len(ix),-1) for y in(0,64) for x in(0,64)],1); q.tofile(O+'boss.bin')
  op=np.zeros(256,np.uint16)
  for i,p in enumerate(pals): op[i*16:i*16+16]=p
  op[129]=0x0842; op[130:256]=c15(C); op.tofile(O+'objpal0.bin')
op=np.fromfile(O+'objpal0.bin',np.uint16)
R=lambda r,g,b:r|g<<5|b<<10
def ramp(cs):
    cs=np.array(cs,float); t=np.linspace(0,len(cs)-1,15); i=np.minimum(t.astype(int),len(cs)-2); c=cs[i]+(cs[i+1]-cs[i])*(t-i)[:,None]; return [0]+[R(*map(int,x)) for x in np.round(c)]
op[64:80]=[0,R(3,3,6),R(31,31,31),R(13,31,15),R(31,27,6),R(31,10,4),R(31,18,4),R(20,20,24),R(12,26,31),0,0,0,0,0,0,0]
op[80:96]=ramp([(9,2,1),(24,7,1),(31,18,3),(31,28,14),(31,31,29)]); op[96:112]=ramp([(1,4,12),(3,13,26),(11,26,31),(24,31,31),(31,31,31)]); op[112:128]=ramp([(4,1,8),(10,3,18),(17,7,28),(24,16,31),(31,30,31)])
op.tofile(O+'objpal.bin')
# ---- effects: brightness pictures, coloured by palette
y,x=np.mgrid[0:256,0:256]/2.0-63.75; x=x/2;y=y/2; r=np.hypot(x,y); th=np.arctan2(y,x); FX=[]
nzt=rng.random((64,64)); smooth=np.asarray(Image.fromarray((nzt*255).astype(np.uint8)).resize((256,256),Image.BICUBIC),float)/255
g=np.random.default_rng(8); P=g.random((40,4))
def fxs(fn):
    for k in range(8): FX.append(np.clip(fn(k/7.),0,1))
def slash(t):
    a0=-2.4+4.4*t; d=(th-a0+np.pi)%(2*np.pi)-np.pi; tail=np.clip(1+d/2.0,0,1)*(d<0); rr=23+3*np.sin(th); w=(1.5+6*tail)*(1-t*.55); v=np.exp(-((r-rr)/w)**2*1.4)*tail**.8*1.5; return v*(1 if t<.8 else .6)
def burst(t):
    v=np.zeros_like(r)
    for i in range(14):
        a=P[i,0]*6.283; L=(10+20*P[i,1])*min(1,t*2.2+.25); u=x*np.cos(a)+y*np.sin(a); w=-x*np.sin(a)+y*np.cos(a); v=np.maximum(v,np.exp(-(w/(.4+1.9*(1-u/(L+1e-3)).clip(0,1)*(1-t)))**2)*(u>L*t*.8)*(u<L)*1.1)
    return np.maximum(v*(1-t)**.5,np.exp(-(r/(11*(1-t)+.5))**2)*1.5*(t<.9))
def bolt(t):
    v=np.zeros_like(r); k=int(t*7)
    for j in range(3):
        gg=np.random.default_rng(k//2*7+j); px=np.interp(y[:,0],np.linspace(-32,32,9),np.cumsum(gg.normal(0,4.2,9))-j*2); px=px-px[-20]+ (j-1)*5; v=np.maximum(v,np.exp(-((x-px[:,None])/(1.5 if j==1 else .7))**2)*(1.6 if j==1 else .8))
    return v*(1.1 if k%2==0 else .6)*(1-t*.5)+np.exp(-((x/14)**2+((y-27)/5)**2))*(1-t)
def heal(t):
    v=np.exp(-((r-6-22*t)/2.2)**2)*(1-t)*.55*(1)
    for i in range(16):
        px=(P[i,0]-.5)*46; py=26-((P[i,1]+t*1.1)%1)*54; s=1.2+1.6*P[i,2]; q=np.exp(-((x-px)/ (s*.45))**2-((y-py)/(s*2))**2)+np.exp(-((x-px)/(s*2))**2-((y-py)/(s*.45))**2); v=np.maximum(v,q*1.3*np.sin(np.pi*min(1,t*1.05))**.5)
    return v
def orb(t):
    if t<.45: s=3+14*t; return np.exp(-(r/s)**2)*1.7+np.exp(-(np.abs(x)*np.abs(y)/ (3+20*t)))*np.exp(-r/14)*.7
    u=(t-.45)/.55; return np.exp(-((r-6-24*u)/(5*(1-u)+1))**2)*1.3*(1-u*.7)+np.exp(-(r/(13*(1-u)+1))**2)*1.6
def fire(t):
    v=np.zeros_like(r)
    for i in range(20):
        u=(P[i,1]+t*1.3)%1; px=(P[i,0]-.5)*34*(1-.4*u); py=27-u*48; s=(8.5*(1-u)+1.2)*(.6+.6*P[i,2]); v=v+np.exp(-((x-px)**2+(y-py)**2)/s**2)*(1-u)*.75
    return v*np.sin(np.pi*np.clip(t*.94+.06,0,1))**.45*(.75+.5*smooth)
def shock(t):
    e=np.hypot(x,y*2.6-20*0); R0=4+27*t; return np.exp(-((e-R0)/(4.2*(1-t)+.7))**2)*1.35*(1-t*.6)+np.exp(-((e-R0*.62)/(2.5))**2)*.4*(1-t)
def shade(t):
    v=np.zeros_like(r)
    for i in range(11):
        a=P[i,0]*6.283+t*2.2; q=(th-a-r*.045+np.pi)%(2*np.pi)-np.pi; L=12+19*np.sin(np.pi*t)*(.5+.5*P[i,1]); v=np.maximum(v,np.exp(-(q*r/(3.6*(1-r/L).clip(.05,1)))**2)*(r<L)*1.0)
    return np.maximum(v,np.exp(-(r/(9*np.sin(np.pi*min(1,t+.12)).clip(.1,1)))**2)*1.2)*(1 if t<.75 else (1-t)*4)
for f in(slash,burst,bolt,heal,orb,fire,shock,shade): fxs(f)
FX=np.array(FX); 
FX=FX.reshape(64,64,4,64,4).mean((2,4)); ed=np.minimum.reduce([np.arange(64)[None,:].repeat(64,0),np.arange(64)[:,None].repeat(64,1),63-np.arange(64)[None,:].repeat(64,0),63-np.arange(64)[:,None].repeat(64,1)]); FX=FX*np.clip(ed/3,0,1)
fi=np.where(FX>.09,np.clip(np.round(FX*15.4),1,15),0).astype(int); ck=(np.add.outer(np.arange(64),np.arange(64))&1).astype(bool); fi[(fi<5)&ck[None]]=0; fi[fi<3]=0; tiles(fi,4).tofile(O+'fx.bin')
Image.fromarray((np.concatenate([np.concatenate(list(fi[k*8:k*8+8]),1) for k in range(8)])*17).astype(np.uint8)).save('/tmp/fx.png')
# ---- title lettering, 192x64
from PIL import ImageDraw,ImageFont,ImageFilter
S=6; im=Image.new('L',(192*S,64*S)); d=ImageDraw.Draw(im); F1=ImageFont.truetype('/usr/share/fonts/opentype/urw-base35/C059-Roman.otf',33*S); 
def word(t,yy,f,sp):
    w=sum(d.textlength(c,font=f) for c in t)+sp*(len(t)-1); X=(192*S-w)/2
    for c in t: d.text((X,yy),c,font=f,fill=255,anchor='ls'); X+=d.textlength(c,font=f)+sp
word('BORROWED',28*S,ImageFont.truetype('/usr/share/fonts/opentype/urw-base35/C059-Roman.otf',25*S),1.6*S); word('LIGHT',59*S,ImageFont.truetype('/usr/share/fonts/opentype/urw-base35/C059-Roman.otf',36*S),6*S)
m=np.asarray(im.resize((192,64),Image.LANCZOS),float)/255; yy,xx=np.mgrid[0:64,0:192]
gl=np.asarray(im.filter(ImageFilter.GaussianBlur(3*S)).resize((192,64),Image.LANCZOS),float)/255
band=np.where(yy<31,(yy-8)/20.,(yy-33)/26.).clip(0,1); top=np.array([255,250,222]);mid=np.array([255,196,84]);bot=np.array([170,78,26])
col=np.where(band[...,None]<.5,top+(mid-top)*band[...,None]*2,mid+(bot-mid)*(band[...,None]-.5)*2)
dark=np.array([26,14,22]); sh=np.zeros_like(m); sh[1:,1:]=m[:-1,:-1]; ol=np.maximum.reduce([np.roll(m,s,(0,1)) for s in((0,1),(0,-1),(1,0),(-1,0),(1,1),(2,1))])
rgb=dark*(1-m[...,None])+col*m[...,None]; al=np.maximum(m,ol)>.32
LC=kmeans(rgb[al],100); li=np.zeros((64,192),int); li[al]=near(rgb[al],LC)+129; tiles(np.stack([li[:,k*64:k*64+64] for k in range(3)]),8).tofile(O+'logo.bin')
lp_=np.zeros(128,np.uint16); lp_[1:101]=c15(LC); lp_.tofile(O+'logopal.bin')
Image.fromarray(np.where(al[...,None],rgb,(40,36,60)).astype(np.uint8)).resize((768,256),0).save('/tmp/logo.png')
# ---- floor: 32x32 plates plus a 128x96 emblem, at most 255 tiles
def nz(h,w,s): 
    r=rng.random((h//s+2,w//s+2)); return np.asarray(Image.fromarray((r*255).astype(np.uint8)).resize((w,h),Image.BICUBIC),float)/255
T=1024 # drawn at 2x
yy,xx=np.mgrid[0:T,0:T]; 
def plate():
    n=128; y,x=np.mgrid[0:n,0:n]; X=x%64;Y=y%64; b=np.minimum(np.minimum(X,63-X),np.minimum(Y,63-Y))
    base=np.full((n,n),62.)+ (((x//64+y//64)%2)*7); base+=(nz(n,n,16)-.5)*16
    base[b<2]=34; edge=(b>=2)&(b<4); base[edge&((X<5)|(Y<5))]+=16; base[edge&((X>58)|(Y>58))]-=9
    for cx in(9,54):
        for cy in(9,54):
            r=np.hypot(X-cx,Y-cy); base[r<3.6]=88; base[(r<3.6)&((X-cx)+(Y-cy)>1)]=58
    tread=((x+y)%16<3)&(((x-y)%32)<11)|((x-y)%16<3)&(((x+y)%32)<11); base[tread&(b>12)&((x//64+y//64)%2==0)]+=9
    rgb=np.stack([base*.86,base*.95,base*1.18],-1); rust=np.clip(nz(n,n,32)-.62,0,1)*1.3; rgb=rgb*(1-rust[...,None])+np.array([112,66,42])*rust[...,None]*(base/75)[...,None]; return rgb
p=plate(); fl=np.tile(p,(8,8,1))
cx=cy=512; r=np.hypot(xx-cx+.5,yy-cy+.5)*1.3; th=np.arctan2(yy-cy,xx-cx); d=np.zeros((T,T,3))
sel=r<126; hot=np.clip(1-np.abs(r-104)/6,0,1); g=48+14*np.cos(th*24)*(r>60)+ (nz(T,T,4)-.5)*14
em=np.stack([g*.8,g*.86,g*1.05],-1); ring=(np.abs(r-120)<6)|(np.abs(r-86)<5)|(np.abs(r-38)<4); em[ring]=np.array([176,126,52])*(0.75+.35*np.sin(th[ring]*1+2))[:,None]
gr=(np.abs(r-103)<9)&(np.abs(((th*12/np.pi)%1)-.5)<.33); em[gr]=np.array([255,120,28])*(.75+.25*np.cos((r[gr]-103)/4))[:,None]
sun=(r<60)&(r>42)&(np.abs(((th*4/np.pi)%1)-.5)<(60-r)/40); em[sun]=[200,146,62]; core=r<30; em[core]=np.array([255,190,80])*(1-.5*r[core]/30)[:,None]
fl[sel]=em[sel]
fl=np.asarray(Image.fromarray(np.clip(fl,0,255).astype(np.uint8)).resize((512,512),Image.LANCZOS))
C=kmeans(fl.reshape(-1,3)[::7],143); fx=(near(fl.reshape(-1,3),C)+113).reshape(1,512,512)
t=tiles(fx,8).reshape(-1,64); u,inv=np.unique(t,axis=0,return_inverse=True); print('floor tiles',len(u)); assert len(u)<=256
u.tofile(O+'floor.bin'); inv.astype(np.uint8).tofile(O+'floormap.bin')
bp=np.zeros(256,np.uint16); bp[113:256]=c15(C)
# ---- skyline that wraps, 512x48
W,H=2048,192; y,x=np.mgrid[0:H,0:W]; k=y/H
sky=np.stack([16+70*k**2,15+30*k**2,36+26*k],-1)
def glow(gx,gy,rad,col,pw=1.6):
    global sky; dx=np.abs(x-gx); dx=np.minimum(dx,W-dx); q=np.exp(-(np.hypot(dx,y-gy)/rad)**pw); sky=sky+q[...,None]*np.array(col)
smoke=np.zeros((H,W))
for s,a in((128,.5),(64,.3),(32,.2)):
    r0=rng.random((H//(s//2)+2,W//s)); r0=np.concatenate([r0,r0[:,:2]],1); smoke+=a*np.asarray(Image.fromarray((r0*255).astype(np.uint8)).resize((W+2*s,r0.shape[0]*(s//2)),Image.BICUBIC),float)[:H,:W]/255
glow(620,62,520,(120,74,26)); glow(620,62,150,(150,110,50)); glow(1600,120,300,(60,16,40))
sky=sky*(.55+.9*smoke[...,None])
def bld(seed,hmin,hmax,wmin,wmax,col,lit,p):
    g=np.random.default_rng(seed); X=0
    while X<W:
        w=int(g.integers(wmin,wmax)); h=int(g.integers(hmin,hmax)); x1=min(W,X+w); top=H-h
        sky[top:,X:x1]=np.array(col)*(1+.25*(np.arange(top,H)-top)/H)[:,None,None]; sky[top:top+2,X:x1]=np.array(col)*1.8
        if g.random()<.35: 
            cx=X+w//2; sky[max(0,top-34):top,cx:cx+9]=np.array(col)*.9
        for wy in range(top+9,H-5,11):
            for wx in range(X+5,x1-7,10):
                if g.random()<p: sky[wy:wy+4,wx:wx+4]=np.array(lit)*g.uniform(.5,1)
        X+=w+int(g.integers(0,10))
bld(5,40,96,34,80,(44,34,54),(230,150,70),.16)
# the Ninth Lamp
tw=np.abs(x-620)<14+10*np.clip((y-90)/100,0,1); sky[(y>88)&tw]=(34,28,44); r=np.hypot(x-620,y-58); sky[r<34]=(255,238,180); sky[(r>=34)&(r<37)]=(255,190,90)
for o in(-1,1): sky[(np.abs(x-620-o*(40+0*y))<4)&(y>30)&(y<100)]=(60,46,54)
sky[(np.abs(y-98)<5)&(np.abs(x-620)<56)]=(60,46,54)
bld(9,16,58,46,120,(20,17,30),(250,170,84),.2)
im=np.asarray(Image.fromarray(np.clip(sky,0,255).astype(np.uint8)).resize((512,48),Image.LANCZOS))
C=kmeans(im.reshape(-1,3),95); sx=(near(im.reshape(-1,3),C)+17).reshape(1,48,512); tiles(sx,8).tofile(O+'sky.bin'); bp[17:112]=c15(C)
bp[0:16]=[0,0x7FFF,0x0C42,0x2443,0x3064,0x3C86,0x5294,0x6739,0x137F,0x023F,0x03E8,0x7EC6,0x001F,0x7E1C,0x0D98,0x1084]
bp.tofile(O+'bgpal.bin')
