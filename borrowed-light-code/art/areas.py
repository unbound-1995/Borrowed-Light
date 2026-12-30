# Builds every walkable area: a painted floor cut into 8x8 tiles, a walk map, a skyline and named places.
import numpy as np, sys
from PIL import Image, ImageFilter
sys.argv=['x','ui']; src=open('/home/claude/game/art/pack.py').read().split("# ---- floor")[0].split("HD=48")[0]; exec(src)
AREAS={}
AREAS['TOWER']=dict(th='metal',main='.',rows='''
      ::::::
      :.V..:
      :.a+.:
      ::..::
        ::
        ::
   :::::::
   ::
   ::    :::::::
   :::   :.b...:
     :   :.E...:
     :::::..c..:
         :::::::
            ::
            ::
   :::::::::::
   :
   ::
   :....:
   :.d..::::::
   :.D..:    :
   ::::::    ::
              :
        ::::::::
        :
      ::::::
      :..S.:
      :.T..:
      :e...:
      ::::::''')
AREAS['HOME']=dict(th='wood',main='_',rows='''
  ##########
  #________#
  #_b____c_#
  #___++___#
  #_a_++_M_#
  #___++___#
  #____S___#
  #___X____#
  ####__####''')
AREAS['RIM']=dict(th='city',main='.',rows='''
 ##############################
 #......#####......#######....#
 #.g.h..#####..n...#######.k..#
 #......=====......===========#
 #....==#####==....=..........#
 ####=########=#####=...i.....#
 ####=###....#=#####=.........#
 #...=...q...=========........#
 #...=.......=.....###=###.####
 #.s.=.......=..o..###=###.####
 #...=====+++=.....###=###..j.#
 #...#...=+++=...######=##....#
 #####.u.=+P+=========.=##....#
 ###.....=+++=.......====..####
 ###..t..=====..l....=...######
 ###.....=...=.......=.m.######
 #########=###########=########
 #......##=#......####=########
 #..f...=====..H..=====......##
 #......##=#......####=..w...##
 #########=###########.......##
 ########.S.##################''')
AREAS['CHUTES']=dict(th='rust',main='.',rows='''
      ##########
      #...B....#
      #........#
      #...Z....#
      #........#
      ####::####
          :::
   ########::#######
   #......#::#.....#
   #..c...:::..e...#
   #......#::#.....#
   ######:#::#:#####
        #:#  #:
   ######:#  #:####
   #......#  #....#
   #..b...::::.d..#
   #......#  #....#
   #:######  ####:#
   #:#          #:#
   #:####    ####:#
   #....#    #....#
   #.a..::::::..k.#
   #....#::  #....#
   ######::  ######
         ::
       ##::###
       #.....#
       #..S..#
       #######''')
def greymap():
    g=np.random.default_rng(11); W,H=64,56; r=g.random((9,10)); n=np.asarray(Image.fromarray((r*255).astype(np.uint8)).resize((W,H),Image.BICUBIC),float)/255; n2=np.asarray(Image.fromarray((g.random((14,16))*255).astype(np.uint8)).resize((W,H),Image.BICUBIC),float)/255
    y,x=np.mgrid[0:H,0:W]; e=np.minimum(np.minimum(x,W-1-x),np.minimum(y,H-1-y))/9.
    M=np.full((H,W),'~'); land=(e+n*.9)>.72; M[land]='.'; M[land&(n2>.60)]='"'; M[land&(n<.18)&(n2<.42)]='~'
    P=dict(S=(31,51),F=(21,43),V=(29,28),m=(10,31),k=(5,23),l=(47,34),n=(43,46),r=(11,45),i=(54,25),j=(44,15),Y=(51,8),g=(12,7),o=(37,14),q=(55,41),a=(20,18),b=(33,38),c=(6,14),d=(58,14),e=(26,10),f=(40,26))
    def blob(c,rr,ch,only=None):
        d=np.hypot(x-c[0],(y-c[1])*1.1)+n2*1.4-.7
        k=d<rr; M[k]=ch
    for q in P.values(): blob(q,3.4,'.')
    def road(*pts):
        for a,b in zip(pts,pts[1:]):
            for t in np.linspace(0,1,160):
                X=a[0]+(b[0]-a[0])*t+1.2*np.sin(t*6.28)*(1 if (a[0]+b[1])%2 else -1); Y=a[1]+(b[1]-a[1])*t+1.0*np.sin(t*5)
                xi,yi=int(round(X)),int(round(Y))
                for dx in(-1,0,1,2):
                    for dy in(-1,0,1,2):
                        if 1<xi+dx<W-2 and 1<yi+dy<H-2 and M[yi+dy,xi+dx] in '~"': M[yi+dy,xi+dx]='.'
                M[yi:yi+2,xi:xi+2]='='
    road(P['S'],P['b'],P['V']); road(P['b'],P['F']); road(P['V'],P['a'],P['e'],P['g']); road(P['V'],P['f'],P['i']); road(P['e'],P['o'],P['j'],P['Y']); road(P['f'],P['l'],P['q'])
    blob(P['m'],4.6,'"'); blob(P['l'],4.2,'"'); blob(P['V'],3.6,'+'); blob((P['V'][0],P['V'][1]),2.2,','); blob(P['F'],2.4,',')
    for q in P: X,Y=P[q]; M[Y-1:Y+2,X-1:X+2]=np.where(M[Y-1:Y+2,X-1:X+2]=='~','.',M[Y-1:Y+2,X-1:X+2])
    for q in P: M[P[q][1],P[q][0]]=q
    M[0]=M[-1]='~'; M[:,0]=M[:,-1]='~'
    return '\n'+'\n'.join(''.join(r) for r in M)
AREAS['GREY']=dict(th='field',main='.',rows=greymap())
AREAS['HOLLOW']=dict(th='cave',main='.',rows='''
 ##############################
 #####.......####......########
 ####...g.....###..h....#######
 ####.........rrrr......#######
 ####........#r##rr....########
 ###########.#r###rr###########
 #....#####..#r####r######...##
 #.k...###...rrrrrrrr####..j.##
 #......rrrrrr...,,,rr##....###
 ###...##....,,,,,,,,,r##..####
 #####.##...,,,,,,,,,,,r#.#####
 ####..#...,,,,++++,,,,rr.#####
 ###..##...,,o++++++,p,,rrr.###
 ##.a.##...,,,++TT++,,,,..rr###
 ##...##...,,,++++++,,,,..#rr##
 ###..##...,,q,++++,,s,,..##r##
 ####......,,,,,,,,,,,,..###r##
 #######....,,,,,,,,,,..####r##
 ########....,,,,,,,...##..rr##
 ###..####.....rr.....##.c.r###
 ##.b..........rr....###..rr###
 ##...#########rr#######.rr####
 #############rr########rr#####
 #############rr######rrr######
 ##########...rrrrrrrrr########
 ##########..S....#############
 ##############################''')
AREAS['CROWN']=dict(th='marble',main='.',rows='''
 ##############################
 #############....#############
 ############..N...############
 ############......############
 ###""""""###.+++..###""""""###
 #"""""""""###+++###"""""""""##
 #""g"""""""..+++.."""""""h""##
 #"""""""""...+++...""""""""###
 ###""""""....+++....""""""####
 ####""".....=====.....""######
 ####......===~~~===......#####
 ###..k...==~~~~~~~==...i..####
 ###......=~~~~~~~~~=......####
 ###......=~~~~~~~~~=......####
 ###......==~~~~~~~==......####
 ####......===~~~===......#####
 #####"......=====......"######
 ####""""....+++....""""""#####
 ##"""""""...+++..."""""""""###
 #""""m"""""..++..""""""l""""##
 #"""""""""...++...""""""""""##
 ##"""""""###.++.###""""""""###
 #####"######.++.#######"######
 ###########..++..#############
 ##########...++...############
 ##########..aSb...############
 ##############################''')
AREAS['LAMP']=dict(th='glass',main='.',rows='''
      ########
      #......#
      #..S...#
      #......#
      ###::###
         ::::
   ########::
   #.....#:::
   #..a..:::
   #.....#
   #::####
    ::
    :::::::::
           ::
   ######::::
   #.....::
   #..b..::
   #.....#
   ###::##
      ::
      ::::::::
            ::
     #######::
     #......::
     #..c...#
     #......#
     ##::####
       ::
   ####::######
   #..........#
   #...++++...#
   #..+++++++.#
   #..+++d+++.#
   #..+++++++.#
   #...++++...#
   #..........#
   ####.::.####
       ::
       ::
   ####::######
   #....++....#
   #..++++++..#
   #.++++++++.#
   #.+++T++++.#
   #.++++++++.#
   #..++++++..#
   #....++....#
   #....++....#
   ############''')
yy,xx=np.mgrid[0:32,0:32]
def rgb(b,c): return np.clip(b[...,None]*np.array(c)/100.,0,255)
def N(s,seed=0): 
    g=np.random.default_rng(seed); r=g.random((32//s,32//s)); r=np.pad(r,((1,2),(1,2)),mode='wrap'); return np.asarray(Image.fromarray((r*255).astype(np.uint8)).resize(((32//s+3)*s,)*2,Image.BICUBIC),float)[s:s+32,s:s+32]/255-.5
def bev(p,e=1): 
    X,Y=xx%p,yy%p; b=np.zeros((32,32)); b[(X<e)|(Y<e)]+=14; b[(X>=p-e)|(Y>=p-e)]-=20; return b
def T_plate(c,v=0): b=62+N(8,v)*16+bev(16); 
def tex(name,v):
    n8,n4=N(8,v),N(4,v+50)
    if name=='plate': b=64+n8*14+bev(16)+(((xx//16+yy//16)&1)*5); [b.__setitem__((slice(cy,cy+2),slice(cx,cx+2)),92) for cy in(3,19) for cx in(3,19)]; return rgb(b,(86,96,118))
    if name=='grate': b=np.where((xx%8<2)|(yy%8<2),74+n8*10,16); b[(yy%8==0)]=92; return rgb(b,(100,92,84))
    if name=='rplate': b=60+n8*22+bev(16); c=rgb(b,(120,84,66)); k=np.clip(n8*3,0,1)[...,None]; return c*(1-k)+rgb(b,(140,72,44))*k
    if name=='plank': X=xx%8; b=74+n4*12+((xx//8*37)%16)-6; b[X==0]=30; b[(yy+(xx//8)*11)%32==0]=36; return rgb(b,(140,100,66))
    if name=='rug': b=70+n4*10; b[(xx%16+yy%16)%16<2]=96; return rgb(b,(170,54,52))
    if name=='cob': 
        o=(yy//8&1)*4; X=(xx+o)%8;Y=yy%8; b=66+n8*16+(((xx+o)//8*13+yy//8*29)%7)*3.0-6; b[(X==0)|(Y==0)]=30; b[(X==1)&(Y>0)]+=8; return rgb(b,(94,92,108))
    if name=='slab': b=78+n8*10+bev(16); return rgb(b,(100,98,106))
    if name=='seal': b=80+n8*8+bev(32,1); r=np.hypot(xx-15.5,yy-15.5); b[abs(r-11)<1.3]=116; return rgb(b,(116,100,72))
    if name=='wall': b=30+n8*8; b[yy%8==0]=18; return rgb(b,(90,80,100))
    if name=='dirt': b=62+n8*18+n4*14; return rgb(b,(112,98,84))
    if name=='soil': b=56+n8*10+np.where(yy%8<3,-14,5); return rgb(b,(116,90,70))
    if name=='road': b=76+n8*14+n4*8; b[(xx%16<2)]-=10; return rgb(b,(120,108,92))
    if name=='wheat': b=60+n4*26+((xx*7+yy*3)%5)*4; return rgb(b,(128,112,62))
    if name=='bog': b=22+n8*16+n4*10; return rgb(b,(76,80,96))
    if name=='yard': b=70+n8*12+n4*10; return rgb(b,(104,96,92))
    if name=='rock': b=66+n8*24+n4*14; return rgb(b,(76,88,104))
    if name=='moss': b=66+n8*20+n4*18; c=rgb(b,(66,98,96)); k=np.clip(n8*3.2,0,1)[...,None]; return c*(1-k)+rgb(b+16,(48,150,132))*k
    if name=='ring': b=62+n8*8+bev(16); return rgb(b,(92,112,120))
    if name=='rail': b=56+n8*12+n4*8; b[(yy%16>10)]=60; c=rgb(b,(98,84,72)); 
    if name=='rail': c[:,(xx[0]%32>7)&(xx[0]%32<10)]=(150,156,170); c[:,(xx[0]%32>21)&(xx[0]%32<24)]=(150,156,170); return c
    if name=='rwall': b=28+n8*10; return rgb(b,(70,78,100))
    if name=='marble': b=88+n8*9+(((xx//16+yy//16)&1)*7)+bev(16)*.6; return rgb(b,(222,216,204))
    if name=='gpath': b=88+n8*7+bev(8)*.5; return rgb(b,(236,202,132))
    if name=='lawn': b=72+n4*20+((xx*5+yy*11)%7)*2.5; return rgb(b,(96,158,74))
    if name=='pool': b=88+n8*24; b[(xx+2*yy+(n8*20).astype(int))%16<2]=140; return rgb(b,(96,170,196))
    if name=='hedge': b=46+n4*28; return rgb(b,(60,112,62))
    if name=='glass': b=32+n8*8+bev(16)*.35; return rgb(b,(100,104,150))
    if name=='gline': b=34+n8*8; c=rgb(b,(110,104,150)); k=((xx%16<1)|(yy%16<1)); c[k]=(214,164,70); return c
    if name=='gring': b=38+n8*8; c=rgb(b,(150,120,120)); r=np.hypot(xx%16-7.5,yy%16-7.5); c[abs(r-5.5)<.9]=(240,190,90); return c
TH={'metal':{'.':'plate',':':'grate','+':'seal'},'wood':{'_':'plank','+':'rug','#':'wall'},'city':{'.':'cob','=':'slab','+':'seal','#':'wall'},'rust':{'.':'rplate',':':'grate','#':'wall'},'field':{'.':'dirt','=':'road','"':'wheat','~':'bog','+':'yard',',':'soil'},'cave':{'.':'rock',',':'moss','+':'ring','r':'rail','#':'rwall'},'marble':{'.':'marble','=':'gpath','"':'lawn','~':'pool','+':'gpath','#':'hedge'},'glass':{'.':'glass',':':'gline','+':'gring','#':'wall'}}
SOLID=' #~'
def sky(kind,seed):
    W,H=2048,192; g=np.random.default_rng(seed); y,x=np.mgrid[0:H,0:W]; k=(y/H)[...,None]
    def noise(sx,sy):
        r=g.random((H//sy+3,W//sx)); r=np.concatenate([r,r[:,:3]],1); return np.asarray(Image.fromarray((r*255).astype(np.uint8)).resize((r.shape[1]*sx,r.shape[0]*sy),Image.BICUBIC),float)[:H,:W]/255
    cl=.5*noise(128,48)+.3*noise(64,24)+.2*noise(32,12)
    def grad(a,b): return np.array(a)*(1-k)+np.array(b)*k
    def gl(s,gx,gy,rad,c): dx=np.minimum(abs(x-gx),W-abs(x-gx)); q=np.exp(-(np.hypot(dx,(y-gy)*1.2)/rad)**1.6); return s+q[...,None]*np.array(c)
    def lampt(s,gx,sc):
        t=(abs(x-gx)<9*sc)&(y>100-30*sc); s[t]=(30,26,40); r=np.hypot(x-gx,y-(96-34*sc)); s[r<22*sc]=(255,236,180); return s
    def ridge(s,b,a,col,sx):
        h=b+a*(noise(sx,192)[0]-.5)*2; m=y>H-h[None,:]; s[m]=np.array(col)*(1+.3*(y[m]/H)[:,None]); return s
    if kind=='city2':
        s=grad((10,10,26),(58,30,52))*(.5+cl)[...,None]; s=gl(s,1000,40,400,(120,84,34)); 
        for sd,h0,h1,c,p in((3,50,110,(34,28,48),.14),(4,24,72,(18,15,28),.2)):
            q=np.random.default_rng(sd); X=0
            while X<W:
                w=int(q.integers(36,100)); h=int(q.integers(h0,h1)); s[H-h:,X:X+w]=c
                for wy in range(H-h+8,H-4,12):
                    for wx in range(X+5,min(W,X+w)-6,11):
                        if q.random()<p: s[wy:wy+5,wx:wx+4]=(226,150,74)
                X+=w+int(q.integers(0,12))
        return s
    if kind=='high': s=grad((8,8,22),(46,30,56))*(.4+1.1*cl)[...,None]; s=gl(s,1100,190,700,(90,50,20)); s=lampt(s,300,.5); s=lampt(s,1500,.7); return ridge(s,18,14,(16,13,26),64)
    if kind=='room': s=np.zeros((H,W,3))+np.array((14,10,18)); s[:, :]=s*(1-k*.4); return s
    if kind=='shaft': s=grad((20,10,10),(70,34,18))*(.5+cl)[...,None]; q=np.random.default_rng(2); 
    if kind=='shaft':
        X=0
        while X<W: w=int(q.integers(14,60)); s[:,X:X+w]*=q.uniform(.35,.95); s[:,X:X+2]*=.4; X+=w
        for i in range(14): yy0=int(q.integers(20,170)); s[yy0:yy0+7]*=.55
        return s
    if kind=='plain': s=grad((16,18,30),(84,76,86))*(.45+1.1*cl)[...,None]; s=lampt(gl(s,420,80,260,(110,84,40)),420,.55); s=lampt(gl(s,1500,95,160,(80,60,30)),1500,.32); s=ridge(s,34,16,(44,42,54),128); return ridge(s,16,10,(26,26,36),64)
    if kind=='cave': 
        s=grad((6,8,16),(20,30,44))*(.5+cl)[...,None]; q=np.random.default_rng(6)
        for i in range(70): a=int(q.integers(0,W)); h=int(q.integers(20,110)); w=int(q.integers(8,26)); 
        for i in range(60): a=int(q.integers(30,W-30)); h=int(q.integers(20,120)); w=int(q.integers(8,24)); m=(abs(x-a)<w*(1-y/h))&(y<h); s[m]=np.array((14,18,28))*q.uniform(.7,1.3)
        for i in range(260): a,b=int(q.integers(0,W-4)),int(q.integers(60,186)); s[b:b+3,a:a+3]=np.array((60,220,196))*q.uniform(.3,1)
        return s
    if kind=='noon': s=grad((150,196,230),(255,238,196))*(.88+.24*cl)[...,None]; s=gl(s,1024,30,420,(110,80,20)); r=np.hypot(x-1024,y-34); s[r<30]=(255,255,240); s=ridge(s,60,20,(150,184,140),128); s=ridge(s,34,14,(104,150,96),64); 
    if kind=='noon':
        for a in range(60,W,170): s[70:,a:a+12]=(244,238,224); s[66:72,a-6:a+18]=(255,246,226); s[70:,a+9:a+12]=(206,196,180)
        return s
    if kind=='dawn':
        s=grad((84,120,190),(255,206,140))*(.86+.28*cl)[...,None]; s=gl(s,1024,150,900,(110,50,0)); s=gl(s,1024,150,260,(120,110,60)); r=np.hypot(x-1024,y-146); s[r<46]=(255,250,214); s[(r>=46)&(r<50)]=(255,226,150)
        a_=np.arctan2(y-146,x-1024); ry=(np.abs((a_*9/np.pi)%1-.5)<.12)&(r>62)&(r<150)&(y<146); s[ry]=s[ry]*.7+np.array((255,240,190))*.3
        s=ridge(s,34,14,(112,104,96),128); return ridge(s,16,10,(74,80,60),64)
    if kind=='deep':
        s=np.zeros((H,W,3))+np.array((5,4,12)); 
        for i,r0 in enumerate((24,60,96,132,168)): s[r0:r0+3]=np.array((120,84,36))*(.35+.16*i); s[r0+3:r0+8]=np.array((40,26,16))*(.3+.14*i)
        q=np.random.default_rng(9)
        for i in range(90): a,b=int(q.integers(0,W-3)),int(q.integers(0,186)); s[b:b+4,a:a+3]=np.array((230,190,110))*q.uniform(.2,.9)
        return s
SKY={'TOWER':'high','HOME':'room','RIM':'city2','CHUTES':'shaft','GREY':'plain','HOLLOW':'cave','CROWN':'noon','LAMP':'deep'}
hdr=['// made by areas.py']; names=[]
HUDP=[0,0x7FFF,0x0C42,0x2443,0x3064,0x3C86,0x5294,0x6739,0x137F,0x023F,0x03E8,0x7EC6,0x001F,0x7E1C,0x0D98,0x1084]
for an,A in AREAS.items():
    rows=[r for r in A['rows'].split('\n') if r!='']; w=max(map(len,rows)); w=(w+1)//2*2; rows=[r.ljust(w) for r in rows]; h=len(rows); 
    if h%2: rows.append(' '*w); h+=1
    G=[list(r) for r in rows]; mk={}
    for j in range(h):
        for i in range(w):
            c=G[j][i]
            if c.isalpha() and c!='r' or (c=='r' and an!='HOLLOW'):
                mk[c]=(i,j); near_=[G[j][i+d] for d in(-1,1) if 0<=i+d<w and (not G[j][i+d].isalpha() or (G[j][i+d]=='r' and an=='HOLLOW')) and G[j][i+d] not in SOLID]; G[j][i]=near_[0] if near_ else A['main']
    im=np.zeros((h*32,w*32,3)); vo=np.zeros((h*32,w*32),bool); so=np.zeros((h*32,w*32),bool); th=TH[A['th']]; tx={}
    for j in range(h):
        for i in range(w):
            c=G[j][i]; s=(slice(j*32,j*32+32),slice(i*32,i*32+32))
            if c==' ' or c not in th: vo[s]=True; so[s]=True; continue
            v=(i*3+j*5)%2 if c in '.,"~' else 0
            if (c,v) not in tx: tx[(c,v)]=tex(th[c],v+ord(c))
            im[s]=tx[(c,v)]; so[s]=c in SOLID
    # raised edges: light lip against the drop, soft shade at walls
    e=np.zeros(vo.shape); 
    for d in range(1,4):
        n=np.roll(vo,d,0)|np.roll(vo,-d,0)|np.roll(vo,d,1)|np.roll(vo,-d,1); e=np.where(n&~vo&(e==0),4-d,e)
    im[e>=2]=np.array((150,136,110)) if A['th']!='glass' else np.array((230,180,90)); im[e==1]*=.5
    wl=so&~vo; 
    for d in range(1,6): n=(np.roll(wl,d,0)|np.roll(wl,d,1)|np.roll(wl,-d,1))&~wl&~vo; im[n]*=.93
    q=(np.roll(~so,-1,0)|np.roll(~so,1,0)|np.roll(~so,1,1)|np.roll(~so,-1,1))&wl; im[q]=im[q]*1.7+16
    # battle ground in the same material, with a ring in the middle
    m0=A['main']; bt=np.tile(tex(th[m0],ord(m0)),(16,16,1)); Y,X=np.mgrid[0:512,0:512]; r=np.hypot(X-255.5,Y-255.5); a=np.arctan2(Y-255.5,X-255.5)
    if an!='HOME':
        ac=dict(metal=(210,150,70),city=(150,130,100),rust=(230,110,40),field=(90,72,60),cave=(70,200,176),marble=(236,196,110),glass=(240,190,90))[A['th']]
        for r0,t in((46,2),(30,1.4)): bt[abs(r-r0)<t]=ac
        k=(abs(r-38)<5)&(abs((a*8/np.pi)%1-.5)<.22); bt[k]=ac
    cols=np.concatenate([im[~vo][::23],bt.reshape(-1,3)[::17]]); C=kmeans(cols,142,10)
    fx=np.where(vo,0,near(im.reshape(-1,3),C).reshape(vo.shape)+113); bx=near(bt.reshape(-1,3),C).reshape(512,512)+113
    def vq(ix,lim):
        t=tiles(ix[None],8).reshape(-1,64); u,inv,cnt=np.unique(t,axis=0,return_inverse=True,return_counts=True); inv=inv.reshape(-1)
        if len(u)>lim:
            full=np.zeros((256,3),np.float32); full[113:255]=C; vec=np.concatenate([full[u],((u==0)*300)[...,None]],-1).reshape(len(u),-1).astype(np.float32); keep=np.argsort(-cnt)[:lim//2]; cen=list(keep); d=((vec[:,None]-0)[:,0]*0).sum(1)+1e18
            for c in cen: d=np.minimum(d,((vec-vec[c])**2).sum(1))
            while len(cen)<lim: c=int((d*np.sqrt(cnt)).argmax()); cen.append(c); d=np.minimum(d,((vec-vec[c])**2).sum(1))
            cv=vec[cen]; asg=np.array([((cv-v)**2).sum(1).argmin() for v in vec]); return u[cen],asg[inv]
        return u,inv
    u,inv=vq(fx,253); blank=[k for k in range(len(u)) if not u[k].any()]
    u=np.concatenate([np.zeros((1,64),np.uint8),u]); inv=inv+1
    u.tofile(O+f'a_{an}_t.bin'); cw,ch=w*4,h*4; inv.astype(np.uint8).tofile(O+f'a_{an}_m.bin')
    wk=np.array([[G[j//4][i//4] not in SOLID and G[j//4][i//4] in th for i in range(cw)] for j in range(ch)],np.uint8); wk.tofile(O+f'a_{an}_w.bin')
    ub,ib=vq(bx,254); ub.tofile(O+f'a_{an}_bt.bin'); ib.astype(np.uint8).tofile(O+f'a_{an}_bm.bin')
    sk=np.asarray(Image.fromarray(np.clip(sky(SKY[an],7),0,255).astype(np.uint8)).resize((512,48),Image.LANCZOS)); SC=kmeans(sk.reshape(-1,3),95,10); tiles((near(sk.reshape(-1,3),SC)+17).reshape(1,48,512),8).tofile(O+f'a_{an}_s.bin')
    bp=np.zeros(256,np.uint16); bp[:16]=HUDP; bp[17:112]=c15(SC); bp[113:255]=c15(C); bp.tofile(O+f'a_{an}_p.bin')
    # every named place must be reachable from the start
    st=mk['S']; seen={st}; Q=[st]
    while Q:
        i,j=Q.pop()
        for a_,b_ in((1,0),(-1,0),(0,1),(0,-1)):
            p=(i+a_,j+b_)
            if 0<=p[0]<w and 0<=p[1]<h and p not in seen and G[p[1]][p[0]] not in SOLID and G[p[1]][p[0]] in th: seen.add(p); Q.append(p)
    bad=[k for k,v in mk.items() if v not in seen]; print(an,w,h,'tiles',len(u),len(ub),'places',''.join(mk),'UNREACHABLE '+str(bad) if bad else 'ok')
    for k,(i,j) in mk.items():
      if an!='GREY': hdr.append(f'#define {an}_{k} {int((i*4+2)*256*8/24)},{int((j*4+2)*256*8/24)}')
    names.append((an,cw,ch)); prev=np.zeros((h*32,w*32,3)); full=np.zeros((256,3)); full[113:255]=C; prev=full[u[inv].reshape(ch,cw,8,8).transpose(0,2,1,3).reshape(ch*8,cw*8)]; Image.fromarray(prev.astype(np.uint8)).resize((w*10,h*10),Image.LANCZOS).save(f'/tmp/area_{an}.png'); Image.fromarray(sk).save(f'/tmp/sky_{an}.png')
sk=np.asarray(Image.fromarray(np.clip(sky('dawn',7),0,255).astype(np.uint8)).resize((512,48),Image.LANCZOS)); SC=kmeans(sk.reshape(-1,3),95,10); tiles((near(sk.reshape(-1,3),SC)+17).reshape(1,48,512),8).tofile(O+'dawn.bin'); c15(SC).astype(np.uint16).tofile(O+'dawn_p.bin'); Image.fromarray(sk).save('/tmp/sky_DAWN.png')
hdr.append('extern const u32 dawn[]; extern const u16 dawn_p[];')
hdr.append('enum{'+','.join('AR_'+n for n,_,_ in names)+'};')
hdr.append('typedef struct{const u32*t,*te,*m,*w,*bt,*bte,*bm,*s;const u16*p;int cw,ch;}Area;')
for n,_,_ in names: hdr.append('extern const u32 '+','.join(f'a_{n}_{k}[],a_{n}_{k}_end[]' for k in('t','m','w','bt','bm','s'))+f'; extern const u16 a_{n}_p[];')
hdr.append('static const Area areas[]={'+','.join(f'{{a_{n}_t,a_{n}_t_end,a_{n}_m,a_{n}_w,a_{n}_bt,a_{n}_bt_end,a_{n}_bm,a_{n}_s,a_{n}_p,{cw},{ch}}}' for n,cw,ch in names)+'};')
open('/home/claude/game/src/areas.h','w').write('\n'.join(hdr)+'\n')
open('/home/claude/game/src/areas.s','w').write('\n'.join(f'inc a_{n}_{k} a_{n}_{k}.bin' for n,_,_ in names for k in('t','m','w','bt','bm','s','p'))+'\ninc dawn dawn.bin\ninc dawn_p dawn_p.bin\n')
