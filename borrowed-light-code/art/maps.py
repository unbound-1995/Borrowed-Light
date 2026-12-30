# Paints the maps in the menu: the world, every place from above, and the Ledger's pages. 8 bits a pixel, a palette each.
import numpy as np, os, sys
from PIL import Image, ImageDraw, ImageFilter
src=open('/home/claude/game/art/pack.py').read().split("HD=48")[0]; exec(src)
A='/home/claude/game/art/'; D=A+'rf/'; asm=[]; hdr=['// made by maps.py','typedef struct{const u8*g;const u16*p;s16 w,h;u16 k;}Pic; // k: how far the picture was shrunk, in 256ths']
RM='HOME STREET SQUARE YARD ORSO STAIR LAMPTOP CHUTE1 CHUTE2 CAMP TAMSIN HOLLOW SOREN TUNNEL GARDEN TERRACE DOWN1 DOWN2 DOWN3 DUEL THRONE TENTH KILN MILL CHAPEL MIRROR'.split()
def put(n,im,cols=238):
    a=np.asarray(im.convert('RGB'),np.float32); H,W,_=a.shape; f=a.reshape(-1,3); C=kmeans(f[::max(1,len(f)//40000)],cols,12); by=np.array([[0,8,2,10],[12,4,14,6],[3,11,1,9],[15,7,13,5]])/16.-.47; yy,xx=np.mgrid[0:H,0:W]
    ix=(near(f+by[yy%4,xx%4].reshape(-1,1)*4,C)+17).astype(np.uint8).reshape(H,W); p=np.zeros(256,np.uint16); p[17:17+len(C)]=c15(C); ix.tofile(O+f'mp_{n}.bin'); p.tofile(O+f'mp_{n}_p.bin'); asm.extend([f'inc mp_{n} mp_{n}.bin',f'inc mp_{n}_p mp_{n}_p.bin']); hdr.append(f'extern const u8 mp_{n}[]; extern const u16 mp_{n}_p[];'); return W,H
def noise(w,h,s,seed):
    g=np.random.default_rng(seed); r=g.random((h//s+4,w//s+4)).astype(np.float32); return np.asarray(Image.fromarray(r).resize(((w//s+4)*s,(h//s+4)*s),Image.BICUBIC))[s:s+h,s:s+w]
def fbm(w,h,s,seed): return sum(noise(w,h,max(2,s>>i),seed+i)*.5**i for i in range(5))/1.94
def smooth(a,b,x): x=np.clip((x-a)/(b-a),0,1); return x*x*(3-2*x)
# ---- the world, painted at four times its size
S=4; W,H=240*S,160*S; yy,xx=np.mgrid[0:H,0:W].astype(np.float32); X=xx/S; Y=yy/S
wx=(fbm(W,H,96,1)-.5)*26; wy=(fbm(W,H,96,7)-.5)*26; det=fbm(W,H,48,20); fine=fbm(W,H,14,31)
def blob(cx,cy,rx,ry): return 1-np.sqrt(((X+wx-cx)/rx)**2+((Y+wy-cy)/ry)**2)
B={ # where each country lies, and its colours: low, high
 'rim':(blob(44,88,40,34),(66,62,84),(112,100,118)),'ash':(blob(112,108,30,21),(70,42,42),(134,72,48)),'grey':(blob(166,104,42,27),(120,98,52),(196,164,84)),
 'hills':(blob(132,82,38,13),(58,70,86),(110,118,128)),'snow':(blob(140,60,38,15),(150,172,208),(244,250,255)),'crown':(blob(127,35,32,18),(96,128,66),(196,196,104)),'glass':(blob(190,42,40,32),(56,38,92),(140,96,170))}
names=list(B); m=np.stack([B[n][0] for n in names]); land=m.max(0)+(det-.5)*.35; mask=smooth(.0,.05,land)
wt=np.exp((m-m.max(0))*9); wt/=wt.sum(0); amp=dict(rim=.5,ash=.8,grey=.45,hills=2.6,snow=3.2,crown=1.0,glass=.35)
ridge=1-np.abs(fbm(W,H,56,50)*2-1); hgt=sum(wt[i]*amp[n]*(ridge**2*1.0+det*.5+fine*.22) for i,n in enumerate(names)); hgt=hgt*smooth(0,.35,land)+smooth(-.05,.12,land)*.35
gx=np.roll(hgt,1,1)-np.roll(hgt,-1,1); gy=np.roll(hgt,1,0)-np.roll(hgt,-1,0); sh=np.clip(1+(gx*.7+gy)*-6,.5,1.55)
k=np.clip(det*.75+fine*.5-.12+hgt*.10,0,1)[...,None]; col=sum(wt[i][...,None]*(np.array(B[n][1])*(1-k)+np.array(B[n][2])*k) for i,n in enumerate(names))
cr=np.abs(fbm(W,H,26,70)*2-1); a=wt[1]*smooth(.10,.02,cr)*mask; col=col*(1-a[...,None])+np.array((255,128,40))*a[...,None] # the ash still burns underneath
fu=wt[2]*(.5+.5*np.sin((X*.9+Y*.35+wx*.5)*3.2)); col*=1-(fu*.16)[...,None] # furrows
gl=wt[6]*smooth(.06,.01,np.abs(fbm(W,H,40,90)*2-1)); col=col*(1-gl[...,None]*.7)+np.array((206,168,255))*gl[...,None]*.7
col*=sh[...,None]
haze=fbm(W,H,80,200)*.7+fbm(W,H,22,210)*.3; sea=np.array((24,20,46))*(1-haze[...,None])+np.array((70,58,104))*haze[...,None]
for i in range(1,4): sea+=(np.exp(-((land+.045*i)/.008)**2)*(46-12*i))[...,None]*np.array((.9,.8,1.2)) # rings of shallows
edge=np.exp(-((land-.02)/.018)**2)[...,None]; out=sea*(1-mask[...,None])+col*mask[...,None]; out=out*(1-edge*.75)+np.array((22,16,34))*edge*.75
im=Image.fromarray(np.clip(out,0,255).astype(np.uint8)).convert('RGBA')
P=dict(HOME=(22,98),STREET=(34,88),ORSO=(33,106),SQUARE=(49,92),YARD=(57,108),STAIR=(50,76),LAMPTOP=(50,60),CHUTE1=(74,114),CHUTE2=(90,115),ASH=(110,109),KILN=(110,95),CAMP=(133,116),GREY=(156,103),TAMSIN=(180,112),MILL=(184,95),TENTH=(158,119),HOLLOW=(138,85),SOREN=(155,86),TUNNEL=(120,84),SNOW=(138,62),CHAPEL=(158,63),GARDEN=(126,42),TERRACE=(126,28),GLASS=(168,34),MIRROR=(182,24),DOWN1=(198,46),DOWN2=(211,56),DOWN3=(217,69),DUEL=(221,83),THRONE=(224,98))
def curve(a,b,bend=0):
    (x0,y0),(x1,y1)=P[a],P[b]; mx,my=(x0+x1)/2-(y1-y0)*bend,(y0+y1)/2+(x1-x0)*bend; return [((1-t)**2*x0+2*t*(1-t)*mx+t*t*x1,(1-t)**2*y0+2*t*(1-t)*my+t*t*y1) for t in np.linspace(0,1,60)]
R=[('HOME','STREET',.1),('STREET','ORSO',0),('STREET','SQUARE',.1),('SQUARE','YARD',.1),('SQUARE','STAIR',0),('STAIR','LAMPTOP',0),('YARD','CHUTE1',.1),('CHUTE1','CHUTE2',-.1),('CHUTE2','ASH',.15),('ASH','KILN',.1),('ASH','CAMP',.12),('CAMP','GREY',-.15),('GREY','TAMSIN',.12),('GREY','MILL',-.1),('GREY','TENTH',0),('GREY','HOLLOW',.1),('HOLLOW','SOREN',0),('HOLLOW','TUNNEL',0),('HOLLOW','SNOW',.08),('SNOW','CHAPEL',.1),('SNOW','GARDEN',.12),('GARDEN','TERRACE',0),('TERRACE','GLASS',-.12),('GLASS','MIRROR',.1),('GLASS','DOWN1',.12),('DOWN1','DOWN2',0),('DOWN2','DOWN3',0),('DOWN3','DUEL',0),('DUEL','THRONE',0)]
d=ImageDraw.Draw(im)
for a_,b_,c in R:
    q=[(x*S,y*S) for x,y in curve(a_,b_,c)]; d.line(q,fill=(30,20,30,150),width=10,joint='curve')
for a_,b_,c in R:
    q=[(x*S,y*S) for x,y in curve(a_,b_,c)]; d.line(q,fill=(214,182,128,255),width=5,joint='curve')
def stamp(pic,x,y,h,al=1): # stands on (x,y), h tall, with a dark line round it and a shadow on the ground
    b=pic.getbbox(); pic=pic.crop(b); w=max(1,round(pic.width*h/pic.height)); p=pic.resize((w*S,round(h*S)),Image.LANCZOS); a=p.split()[3].point(lambda v:255 if v>110 else 0); g=Image.new('L',(p.width+24,p.height+24)); g.paste(a,(12,12)); ol=g.filter(ImageFilter.MaxFilter(7)); x0,y0=int(x*S-p.width/2),int(y*S-p.height)
    sd=Image.new('RGBA',im.size); ImageDraw.Draw(sd).ellipse([x*S-p.width*.55,y*S-6,x*S+p.width*.62,y*S+9],fill=(10,6,20,120)); im.alpha_composite(sd.filter(ImageFilter.GaussianBlur(4))); im.paste(Image.new('RGBA',ol.size,(22,14,30,255)),(x0-12,y0-12),ol); im.paste(p,(x0,y0),a)
def lm(i,w=384,h=192): 
    a=np.fromfile(A+f'land/s{i}.rgba',np.uint8).reshape(h,w,4).copy(); a[...,:3]=np.clip(a[...,:3]*1.18+8,0,255); return Image.fromarray(a,'RGBA')
def md(i,k=1): return Image.fromarray(np.fromfile(A+f'm/{i}_0.raw',np.uint8).reshape(-1,64,64,4)[k].copy(),'RGBA')
def glow(x,y,r,c,a=150):
    g=Image.new('RGBA',im.size); ImageDraw.Draw(g).ellipse([(x-r)*S,(y-r)*S,(x+r)*S,(y+r)*S],fill=c+(a,)); im.alpha_composite(g.filter(ImageFilter.GaussianBlur(r*S*.45)))
def lamp(x,y,h,w,on=True,c=(255,226,150)): # one of the nine
    if on: glow(x,y-h,w*1.9,c,130)
    p=Image.new('RGBA',(int(w*2.4*S),int((h+w)*S))); q=ImageDraw.Draw(p); cx=p.width/2
    for i in range(p.width):
        u=(i-cx)/(w*.62*S)
        if abs(u)<=1: v=np.sqrt(1-u*u)*.7+.3-u*.25; q.line([(i,w*1.6*S),(i,p.height)],fill=(int(92*v),int(86*v),int(112*v),255))
    for r in range(4): yb=w*1.9*S+r*(p.height-w*1.9*S)/4; q.line([(cx-w*.66*S,yb),(cx+w*.66*S,yb)],fill=(206,150,66,255),width=4)
    R_=w*.95*S; cy=R_+3
    for r in range(int(R_),0,-1): t=1-r/R_; e=(255,int(214+36*t),int(120+110*t),255) if on else (int(70+40*t),int(66+40*t),int(90+50*t),255); q.ellipse([cx-r,cy-r,cx+r,cy+r],fill=e)
    for u in(-.45,0,.45): q.arc([cx-R_*abs(u or .02),cy-R_,cx+R_*abs(u or .02),cy+R_],90 if u<0 else 270,270 if u<0 else 90,fill=(150,100,44,255),width=3)
    q.line([(cx-R_,cy),(cx+R_,cy)],fill=(170,116,50,255),width=4); stamp(p,x,y,h+w)
# the Rim: a wall round a heap of roofs
rng=np.random.default_rng(5); cx,cy,rx,ry=42,93,35,25
def wall(t0,t1):
    for t in np.arange(t0,t1,.02):
        x,y=cx+rx*np.cos(t),cy+ry*np.sin(t); v=.72+.28*np.cos(t+2.2); d.rectangle([x*S-5,y*S-20,x*S+5,y*S+3],fill=(int(96*v),int(88*v),int(112*v),255)); d.rectangle([x*S-5,y*S-23,x*S+5,y*S-19],fill=(int(190*v),int(150*v),int(92*v),255))
        if int(t*50)%10==0: d.rectangle([x*S-7,y*S-32,x*S+7,y*S+4],fill=(int(116*v),int(104*v),int(130*v),255)); d.rectangle([x*S-2,y*S-22,x*S+2,y*S-15],fill=(255,206,110,255))
wall(np.pi,2*np.pi); hs=[]
for _ in range(900):
    t,r=rng.random()*6.283,rng.random()**.5*.86; x,y=cx+rx*r*np.cos(t),cy+ry*r*np.sin(t)+1
    if all((x-a)**2+((y-b)*1.35)**2>34 for a,b,_ in hs) and all((x-P[n][0])**2+((y-2-P[n][1])*1.1)**2>26 for n in('HOME','STREET','ORSO','SQUARE','YARD')) and not (abs(x-50)<8 and y<92): hs.append((x,y,rng.integers(2)))

lamp(50,78,24,7.5)
def house(x,y):
    w,h=int((3.6+rng.random()*1.6)*S),int((2.2+rng.random()*1.8)*S); r=int(1.9*S); p=Image.new('RGBA',(w+8,h+r+2)); q=ImageDraw.Draw(p); c=[(150,84,70),(104,104,140),(166,116,72),(122,84,112),(86,112,132)][rng.integers(5)]; wl=[(142,116,104),(118,104,116),(160,136,110)][rng.integers(3)]
    q.rectangle([4,r,w+4,h+r],fill=wl+(255,)); q.rectangle([int(w*.68)+4,r,w+4,h+r],fill=tuple(int(v*.7) for v in wl)+(255,)); q.polygon([(0,r+1),(w*.25+4,0),(w*.75+4,0),(w+8,r+1)],fill=c+(255,)); q.polygon([(w*.62+4,0),(w*.75+4,0),(w+8,r+1),(w*.7+4,r+1)],fill=tuple(int(v*.7) for v in c)+(255,))
    for i in range(6,w-4,7):
        if rng.random()<.75: q.rectangle([i,r+4,i+3,r+8],fill=(255,222,130,255))
    stamp(p,x,y,(h+r)/S)
for x,y,t in sorted(hs,key=lambda q:q[1]): house(x,y)
wall(0,np.pi)
stamp(lm(253),91,111,13); stamp(lm(258),112,92,17); stamp(lm(250),134,112,12); stamp(lm(251),182,107,20); stamp(lm(259),188,90,13); stamp(lm(257),161,116.5,15); stamp(lm(252),138,81,15); stamp(lm(260),161,59,17)
for x,y in((120,38),(134,38),(115,32),(139,31)): house(x,y)
stamp(lm(255),126,24.5,15); glow(126,14,9,(255,220,120),120); stamp(lm(261),184,20,13); lamp(200,42,26,8,c=(220,170,255))
for n,r in(('DOWN2',7),('DOWN3',6.5),('DUEL',6.5),('THRONE',7.5)): # what lies beneath: lights in the haze
    x,y=P[n]; glow(x,y,r,(120,80,190),170)
im=im.resize((240,160),Image.LANCZOS).convert('RGB'); v=np.asarray(im,np.float32); Y1,X1=np.mgrid[0:160,0:240]; q=np.minimum(np.minimum(X1,239-X1)/22,np.minimum(np.maximum(Y1-14,0),np.maximum(134-Y1,0))/16+.35); v=v*np.clip(.30+.7*q,.30,1)[...,None]; im=Image.fromarray(v.astype(np.uint8)).filter(ImageFilter.UnsharpMask(1,60,2)); im.save('/tmp/pvw/world.png'); put('world',im)
hdr.append('static const struct{u8 a,x,y;}wm[]={'+','.join(f'{{{dict(ASH=29,GREY=4,SNOW=30,GLASS=31).get(n,"RM_"+n)},{x},{y}}}' for n,(x,y) in P.items())+'};')
# the roads as rows of points, for the dots that light up behind you
pts=[];off=[0]
for a_,b_,c in R:
    q=curve(a_,b_,c); L=np.cumsum([0]+[np.hypot(q[i+1][0]-q[i][0],q[i+1][1]-q[i][1]) for i in range(59)]); 
    for s in np.arange(6,L[-1]-5,4): i=int(np.searchsorted(L,s)); pts+= [round(q[i][0]),round(q[i][1])]
    off.append(len(pts)//2)
ix={n:i for i,n in enumerate(P)}; hdr.append('static const u8 roadp[]={'+','.join(map(str,pts))+'}; static const struct{u8 a,b;u16 o,e;}road[]={'+','.join(f'{{{ix[a_]},{ix[b_]},{off[i]},{off[i+1]}}}' for i,(a_,b_,c) in enumerate(R))+'};')
# ---- every place, from above
tab={}; sheet=Image.new('RGB',(1200,800)); sx=sy=0
for n in RM:
    w,h,oy,gw,gh,_=np.fromfile(D+n+'.hdr',np.int32); a=np.fromfile(D+n+'.rgb',np.uint8).reshape(h,w,3); k=min(228/w,106/h); nw,nh=int(w*k)&~1,int(h*k); p=Image.fromarray(a).resize((nw,nh),Image.LANCZOS); f=np.asarray(p,np.float32); g=f.mean(2,keepdims=True); f=np.clip((g+(f-g)*1.15)*1.12+6,0,255); p=Image.fromarray(f.astype(np.uint8)).filter(ImageFilter.UnsharpMask(1,70,2)); put('r'+n,p); tab[n]=(nw,nh,round(nw/w*256)); sheet.paste(p,(sx,sy)); sx+=236
    if sx>1000: sx=0; sy+=110
sheet.save('/tmp/pvw/rooms_m.png')
hdr.append('static const Pic roompic[]={'+','.join(f'{{mp_r{n},mp_r{n}_p,{w},{h},{k}}}' for n,(w,h,k) in tab.items())+'};')
for l,n in enumerate(('ASH','GREY','SNOW','GLASS')):
    p=Image.open(f'/tmp/pvw/m{l}.png').convert('RGB').resize((128,256),Image.LANCZOS); f=np.asarray(p,np.float32); g=f.mean(2,keepdims=True); lum=np.asarray(p.convert('L').filter(ImageFilter.GaussianBlur(3)),np.float32); re=np.clip(1+(np.roll(lum,1,0)-np.roll(lum,-1,0)+np.roll(lum,1,1)-np.roll(lum,-1,1))*-.03,.5,1.6)[...,None]; nz=.85+.3*fbm(128,256,32,300+l)[...,None]; f=np.clip((g+(f-g)*1.2)*1.25*re*nz+8,0,255); p=Image.fromarray(f.astype(np.uint8)); p.save(f'/tmp/pvw/lmap{l}.png'); put('l'+n,p)
# ---- the Ledger: an open book on a dark table
W,H=960,640; t=fbm(W,H,64,400); yy,xx=np.mgrid[0:H,0:W]; tb=np.array((44,30,30))*(.6+.6*t)[...,None]*(1-.12*(np.sin(yy*.09+t*9)>.6))[...,None]; b=Image.fromarray(np.clip(tb,0,255).astype(np.uint8)); d=ImageDraw.Draw(b)
d.rounded_rectangle([14,66,W-14,H-14],22,fill=(66,32,30),outline=(150,98,50),width=5)
for i in range(5,-1,-1): d.rounded_rectangle([30-i*2,78+i,W-30+i*2,H-30+i*2],14,fill=(186-i*9,166-i*9,128-i*8))
a=np.asarray(b,np.float32).copy(); n1=fbm(W,H,40,420); pg=(slice(80,H-34),slice(34,W-34)); u=np.abs(xx-W/2)/(W/2); fold=1-.55*np.exp(-(u/.05)**2)+.05*np.sin(np.clip(u,0,1)*3.1); pa=np.array((228,208,166))*(.86+.2*n1)[...,None]*fold[...,None]; dd=np.minimum(np.minimum(xx-34,W-34-xx),np.minimum(yy-80,H-34-yy)); pa*=(.74+.26*smooth(0,60,dd))[...,None]; a[pg]=pa[pg]
for y in range(140,H-50,40): a[y:y+1,60:W//2-34]*=.86; a[y:y+1,W//2+34:W-60]*=.86
b=Image.fromarray(np.clip(a,0,255).astype(np.uint8)).resize((240,160),Image.LANCZOS); b.save('/tmp/pvw/book.png'); put('book',b,120)
hdr.append('static const Pic landpic[]={'+','.join(f'{{mp_l{n},mp_l{n}_p,128,256,128}}' for n in('ASH','GREY','SNOW','GLASS'))+'}; static const Pic worldpic={mp_world,mp_world_p,240,160,256},bookpic={mp_book,mp_book_p,240,160,256};')
open('/home/claude/game/src/maps.h','w').write('\n'.join(hdr)+'\n'); open('/home/claude/game/src/maps.s','w').write('\n'.join(asm)+'\n')
