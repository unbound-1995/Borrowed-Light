# The orchestral score. Every melody here was written for Borrowed Light.
import numpy as np, sys
import music as M
from music import hz, kick, tom
SR=36314; M.SR=SR; M.OUT=26758; rng=np.random.default_rng(5); C={}
def saw(f,n,ph0):
    ph=(np.cumsum(f)/SR+ph0)%1; dt=f/SR; y=2*ph-1; a=ph<dt; t=ph/dt; y=np.where(a,y-(2*t-t*t-1),y); b=ph>1-dt; t=(ph-1)/dt; return np.where(b,y-(t*t+2*t+1),y)
def filt(x,g): X=np.fft.rfft(x); return np.fft.irfft(X*g(np.fft.rfftfreq(len(x),1/SR)),len(x))
def ad(n,a,r,d):
    e=np.ones(n); A=max(2,int(a*SR)); A=min(A,n); e[:A]*=np.sin(np.linspace(0,np.pi/2,A)); q=int(d*SR); k=np.arange(max(0,n-q)); e[q:]*=np.exp(-k/(r*SR)); return e*np.minimum(1,np.arange(n)[::-1]/(.02*SR))
def cache(fn):
    def g(*a):
        k=(fn.__name__,)+a
        if k not in C: C[k]=fn(*a)
        return C[k]
    return g
@cache
def strings(f,d,br=3200,a=.09,v=5):
    n=int((d+.35)*SR); t=np.arange(n)/SR; y=0
    for i in range(v): y=y+saw(f*(1+rng.normal(0,.0028)+.0035*np.sin(2*np.pi*(5.1+.5*rng.random())*t+rng.random()*6)*np.minimum(t*2.5,1)),n,rng.random())
    return filt(y/v**.7,lambda q:1/(1+(q/br)**2)*(q>f*.5)*(1+.5*np.exp(-((q-1100)/500)**2)))*ad(n,a,.10,d)
@cache
def choir(f,d):
    n=int((d+.6)*SR); t=np.arange(n)/SR; y=0
    for i in range(5): y=y+saw(f*(1+rng.normal(0,.004)+.006*np.sin(2*np.pi*(4.6+.7*rng.random())*t+rng.random()*6)),n,rng.random())
    y=y+rng.normal(size=n)*.10; return filt(y/3,lambda q:np.exp(-((q-640)/230)**2)*1.25+np.exp(-((q-1080)/260)**2)*.8+np.exp(-((q-2650)/420)**2)*.28+.10*(q<500))*ad(n,.28,.22,d)
@cache
def piano(f,d,vel=.7):
    n=int((min(d,4)+.5)*SR); t=np.arange(n)/SR; y=0; dec=.55+ f/520
    for k in range(1,int(min(16,14000//f))+1):
        fk=k*f*np.sqrt(1+.00035*k*k); a=np.exp(-(k-1)*(.62-.28*vel))*(1 if k%7 else .3)
        for de in(-.0004,.0005): y=y+a*np.sin(2*np.pi*fk*(1+de)*t+k)*(.65*np.exp(-t*dec*(1+.35*k))+.35*np.exp(-t*dec*.35*(1+.25*k)))
    y=y+M.lp(rng.normal(size=n),1500)*np.exp(-t*90)*.5*vel; return y*.5*np.minimum(1,t*600)*ad(n,.001,.14,d)
@cache
def harp(f): n=int(1.5*SR); t=np.arange(n)/SR; return sum(np.exp(-.75*(k-1))*np.sin(2*np.pi*k*f*t)*np.exp(-t*(2.4+1.6*k)) for k in range(1,8))*np.minimum(1,t*500)*np.minimum(1,(1.5-t)*8)
@cache
def horn(f,d):
    n=int((d+.25)*SR); t=np.arange(n)/SR; y=saw(f*(1+.0025*np.sin(2*np.pi*4.8*t)),n,.1)+saw(f*1.002*np.ones(n),n,.6); return filt(y*.6,lambda q:1/(1+(q/(700+f*1.4))**3))*ad(n,.05,.08,d)
@cache
def bell(f): n=int(1.8*SR); t=np.arange(n)/SR; return (np.sin(2*np.pi*f*t)*np.exp(-t*2.6)+.35*np.sin(2*np.pi*f*2.76*t)*np.exp(-t*6)+.15*np.sin(2*np.pi*f*5.4*t)*np.exp(-t*12))*np.minimum(1,(1.8-t)*6)
@cache
def timp(f): n=int(1.1*SR); t=np.arange(n)/SR; return (np.sin(2*np.pi*(f*t+.35*(1-np.exp(-t*25))))*np.exp(-t*4.2)+.5*np.sin(2*np.pi*f*1.5*t)*np.exp(-t*6)+M.lp(rng.normal(size=n),500)*np.exp(-t*38)*2)
@cache
def cym(d): n=int(d*SR); t=np.arange(n)/SR; return M.hp(rng.normal(size=n),4200)*np.exp(-t*2.6)*np.minimum(1,(d-t)*4)
@cache
def swell(d): n=int(d*SR); t=np.arange(n)/SR; return M.hp(rng.normal(size=n),3800)*(t/d)**3
@cache
def snr(): n=int(.2*SR); t=np.arange(n)/SR; return M.hp(rng.normal(size=n),1500)*np.exp(-t*20)*.7+np.sin(2*np.pi*200*t)*np.exp(-t*32)*.5
def up(n,s): # move a note by semitones
    i='C C# D D# E F F# G G# A A# B'.split(); nm={'Bb':'A#','Eb':'D#','Ab':'G#','Db':'C#'}.get(n[:-1],n[:-1]); v=i.index(nm)+12*int(n[-1])+s; return i[v%12]+str(v//12)
class Song(M.Mix):
    def mel(s,fn,seq,t,b,g,sh=0,**k):
        for bar in seq:
            for n,l in bar:
                if n!='-': s.add(fn(hz(up(n,sh)),round(l*b*.98,4),*k.values()),t,g)
                t+=l*b
def room(b,wet): # long hall, wraps round so the loop has no seam
    n=len(b); m=int(2.4*SR); t=np.arange(m)/SR; ir=rng.normal(size=m)*np.exp(-t*2.6)*np.minimum(1,t*60); ir=M.lp(ir,4200); ir/=np.sqrt((ir**2).sum()); w=np.fft.irfft(np.fft.rfft(b)*np.fft.rfft(np.concatenate([ir,np.zeros(max(0,n-m))])[:n]),n); return b+w*wet
T1=[[('D5',1.5),('E5',.5),('F5',1),('A5',1)],[('G5',1.5),('F5',.5),('D5',2)],[('C5',1),('F5',1),('A5',1),('C6',1)],[('Bb5',.5),('A5',.5),('G5',1),('E5',2)],[('D5',1.5),('F5',.5),('Bb5',1),('A5',1)],[('F5',2),('G5',1),('A5',1)],[('D6',1.5),('C6',.5),('Bb5',1),('F5',1)],[('A5',2),('G5',1),('C#5',1)]]
T2=[[('F5',3),('D5',1)],[('E5',2),('G5',1),('C6',1)],[('C6',1.5),('Bb5',.5),('A5',1),('E5',1)],[('F5',3),('A5',1)],[('D6',2),('C6',1),('Bb5',1)],[('C6',1.5),('Bb5',.5),('G5',2)],[('A5',1),('C6',1),('F6',2)],[('E6',2),('C#6',1),('A5',1)]]
T3=[[('D5',4)],[('A5',3),('-',1)],[('G5',3),('E5',1)],[('F5',4)],[('Bb5',2),('A5',2)],[('G5',1),('A5',1),('C6',2)],[('D6',3),('Bb5',1)],[('A5',2),('E5',2)]]
def battle():
    b=60/148; bar=4*b; m=Song(48*bar)
    P1=[('D','F','A'),('Bb','D','F'),('F','A','C'),('C','E','G'),('G','Bb','D'),('F','A','D'),('Bb','D','F'),('A','C#','E')]
    P2=[('Bb','D','F'),('C','E','G'),('A','C','E'),('D','F','A'),('G','Bb','D'),('C','E','Bb'),('F','A','C'),('A','C#','G')]
    P3=[('Bb','D','F'),('C','E','Bb'),('A','C','E'),('D','F','A'),('G','Bb','D'),('A','C','E'),('Bb','D','F'),('A','D','E')]
    P4=[('D','F','A'),('Bb','D','F'),('F','A','C'),('C','E','G'),('G','Bb','D'),('G','Bb','E'),('A','C#','E'),('A','C#','G')]
    secs=[(P1,0),(P1,0),(P2,0),(P3,0),(P1,3),(P4,0)]
    for s,(P,sh) in enumerate(secs):
        for i,ch in enumerate(P):
            t=(s*8+i)*bar; R,Th,Fi=ch; q=s==3; N=lambda n,o:hz(up(n+str(o),sh))
            # low end
            if q: m.add(strings(N(R,2),round(bar,3),900,.3),t,.16)
            else:
                for k in range(8): m.add(strings(N(R,2 if k%4!=3 else 3),round(b*.36,3),1500,.012),t+k*b/2,.26 if k%4==0 else .19)
                m.add(horn(N(R,2),round(bar*.95,3)),t,.11)
            # turning strings or harp
            if q:
                for k,(n,o) in enumerate(((R,3),(Fi,3),(R,4),(Th,4),(Fi,4),(Th,4),(R,4),(Fi,3))): m.add(harp(N(n,o)),t+k*b/2,.17)
            else:
                pat=[(R,4),(Fi,4),(R,5),(Fi,4),(Th,5),(R,5),(Fi,4),(R,5)]
                for k in range(16): n,o=pat[k%8]; m.add(strings(N(n,o),round(b*.17,3),4200,.008,3),t+k*b/4,.105 if s in(0,5) else .062)
                if s in(1,2,4):
                    for k in range(8): n,o=[(R,4),(Th,4),(Fi,4),(R,5),(Th,5),(R,5),(Fi,4),(Th,4)][k]; m.add(piano(N(n,o),round(b*.9,3),.6),t+k*b/2,.13)
            # held chords: strings and choir
            for n,o in((R,3),(Fi,3),(Th,4)): m.add(strings(N(n,o),round(bar,3),1900,.16),t,.052 if not q else .07)
            if s in(2,3,4,5):
                for n,o in((R,4),(Th,4),(Fi,4)): m.add(choir(N(n,o),round(bar,3)),t,.085 if s!=4 else .12)
            if s in(0,5): # hard piano octaves and brass answers
                for bt in((0,1.5,3) if i%2==0 else (0,2.5)):
                    for o in(2,3): m.add(piano(N(R,o),round(b*1.2,3),.95),t+bt*b,.26)
                if i%2: 
                    for n,bt in((R,2),(Th,2.5),(Fi,3)): m.add(horn(N(n,4),round(b*.55,3)),t+bt*b,.24)
            # drums
            if not q:
                for bt in((0,1.5,2,3.5) if s in(0,5) else (0,2,2.75)): m.add(timp(hz('D2') if R in 'DAF' else hz('C2')),t+bt*b,.34 if bt==0 else .22)
                for bt in(1,3): m.add(snr(),t+bt*b,.17)
                for bt in(.5,1.5,1.75,2.5,3.25,3.5,3.75): m.add(snr(),t+bt*b,.045)
                m.add(kick(),t,.4); m.add(kick(),t+2.5*b,.28)
            if i==7: m.add(swell(round(bar,3)),t,.10); [m.add(timp(hz('A2')),t+(2+k/4)*b,.12+.03*k) for k in range(8)] if s!=2 else 0
            if i==0 and not q: m.add(cym(2.2),t,.17)
        t=s*8*bar
        if s==1: m.mel(strings,T1,t,b,.26,0,br=4200,a=.05); m.mel(strings,T1,t,b,.13,-12,br=2600,a=.05); m.mel(piano,T1,t,b,.16)
        if s==2: m.mel(horn,T2,t,b,.30,-12); m.mel(strings,T2,t,b,.25,0,br=4000,a=.06); [m.add(bell(hz(up(bb[0][0],12))),t+k*bar,.05) for k,bb in enumerate(T2)]
        if s==3: m.mel(piano,T3,t,b,.46); m.mel(piano,T3,t,b,.14,12); m.mel(strings,T3,t,b,.09,0,br=2400,a=.3)
        if s==4: m.mel(strings,T1,t,b,.27,3,br=4600,a=.04); m.mel(strings,T1,t,b,.15,15,br=5200,a=.05); m.mel(horn,T1,t,b,.24,-9); m.mel(choir,T1,t,b,.16,3)
        if s in(0,5): m.mel(horn,[[('D4',2),('A4',2)],[('F4',3),('E4',1)],[('F4',2),('C5',2)],[('E4',4)],[('G4',2),('Bb4',2)],[('A4',3),('G4',1)],[('F4',2),('Bb4',2)],[('A4',4)]] if s==0 else [[('D5',2),('A4',2)],[('F5',3),('E5',1)],[('C5',2),('A4',2)],[('G4',4)],[('Bb4',2),('D5',2)],[('E5',2),('G5',2)],[('E5',3),('C#5',1)],[('A4',4)]],t,b,.20)
    M.save('battle',room(m.b,.42),drive=2.0)
def title():
    b=60/72; bar=4*b; m=Song(20*bar)
    ch=[('Bb','D','F','A'),('C','E','G','D'),('A','C','E','G'),('D','F','A','E')]*2+[('G','Bb','D','A'),('C','E','G','Bb'),('F','A','C','E'),('Bb','D','F','C'),('G','Bb','D','F'),('A','C','E','G'),('Bb','D','F','A'),('A','D','E','G')]+[('Bb','D','F','A'),('C','E','G','D'),('D','F','A','E'),('D','F','A','E')]
    mel=[[('-',4)],[('-',4)],[('-',4)],[('-',4)], [('D5',3),('F5',1)],[('G5',2.5),('E5',1.5)],[('C5',3),('E5',1)],[('D5',4)], [('Bb5',2),('A5',1),('G5',1)],[('E5',2),('G5',1),('Bb5',1)],[('A5',3),('F5',1)],[('D5',4)],[('G5',1.5),('A5',.5),('Bb5',1),('D6',1)],[('C6',2),('A5',2)],[('F5',2),('G5',1),('A5',1)],[('E5',4)], [('D5',2),('A5',2)],[('G5',2.5),('E5',1.5)],[('-',4)],[('-',4)]]
    for i,(x,y,z,w) in enumerate(ch):
        t=i*bar; H=lambda n,o:hz(n+str(o))
        for k,(n,o) in enumerate(((x,2),(z,3),(x,4),(y,4),(w,4),(z,4),(y,4),(x,4))): m.add(piano(H(n,o),round(bar-k*b/2+.3,3),.35),t+k*b/2+rng.random()*.006,.34 if k==0 else .23)
        if i>=8 and i<18:
            for k,(n,o) in enumerate(((x,4),(y,5),(z,5),(w,5))): m.add(harp(H(n,o)),t+(k+.25)*b,.07)
        if i>=4:
            for n,o in((x,2),(z,3),(y,4),(w,4)): m.add(strings(H(n,o),round(bar,3),1500 if i<8 else 2100,.7),t,.055 if i<8 else .085)
        if 8<=i<18:
            for n,o in((x,4),(y,4),(z,4)): m.add(choir(H(n,o),round(bar,3)),t,.10)
    m.mel(piano,mel,0,b,.62); m.mel(strings,mel[:8]+mel[8:16],0,b,.0) if 0 else None
    m.mel(strings,[[('-',4)]]*8+mel[8:18],0,b,.17,0,br=3000,a=.22); m.mel(strings,[[('-',4)]]*12+mel[12:16],0,b,.08,12,br=4200,a=.25)
    for i in(0,4,8,12,16): m.add(bell(hz('A5')),i*bar,.06)
    m.add(bell(hz('D6')),18*bar,.06); m.add(bell(hz('A5')),18.5*bar,.05)
    M.save('title',room(m.b,.6),drive=1.6)
def win():
    b=.42; m=Song(8.5); P=[('F','A','C',0,2),('Bb','D','F',2,2),('C','E','G',4,2),('F','A','C',6,8)]
    for R,T,Fi,s,l in P:
        for n,o in((R,2),(R,3),(Fi,3),(T,4)): m.add(strings(hz(n+str(o)),round(l*b,3),2600,.03),s*b,.13); 
        for n in(R,T,Fi): m.add(choir(hz(n+'4'),round(l*b,3)),s*b,.10)
        m.add(timp(hz('C2')),s*b,.4)
        for k,(n,o) in enumerate(((R,4),(T,4),(Fi,4),(R,5),(T,5),(Fi,5),(R,6))): m.add(harp(hz(n+str(o))),s*b+k*b/4,.16)
    seq=[[('A4',.5),('C5',.5),('F5',1)],[('G5',.5),('F5',.5),('D5',1)],[('E5',.5),('G5',.5),('C6',1)],[('A5',5)]]
    m.mel(strings,seq,0,b,.26,0,br=4400,a=.03); m.mel(horn,seq,0,b,.3,-12); m.mel(piano,seq,0,b,.25,0); m.add(cym(2.5),6*b,.2); m.add(swell(round(2*b,3)),4*b,.1)
    M.save('win',room(m.b,.35)*np.minimum(1,np.linspace(4,0,m.n)),drive=1.1,wrap=False)
def lose():
    m=Song(9.5); b=.95; m.mel(piano,[[('A5',1.5),('G5',.5),('E5',1),('F5',1)],[('D5',4)]],0,b,.6)
    for n,t,l in(('Bb2',0,2),('F3',0,2),('D4',0,2),('C3',2,1),('G3',2,2),('E4',2,2),('D2',4,4),('A3',4,4),('D4',4,4),('F4',4,4)): m.add(strings(hz(n),round(l*b,3),1500,.4),t*b,.11); m.add(piano(hz(n),round(l*b,3),.35),t*b,.22)
    M.save('lose',room(m.b,.6)*np.minimum(1,np.linspace(3.5,0,m.n)),drive=1.0,wrap=False)

def H(n): return hz(n)
def fight(): # ordinary battles
    b=60/156; bar=4*b; m=Song(24*bar); P=[('A','C','E'),('F','A','C'),('G','B','D'),('E','G','B'),('A','C','E'),('D','F','A'),('E','G#','B'),('E','G#','D')]
    mel=[[('E5',1.5),('D5',.5),('C5',1),('A4',1)],[('C5',2),('F5',1),('E5',1)],[('D5',1.5),('E5',.5),('G5',2)],[('E5',3),('B4',1)],[('A5',1.5),('G5',.5),('E5',1),('C5',1)],[('D5',1),('F5',1),('A5',2)],[('G#5',2),('E5',2)],[('B5',1.5),('A5',.5),('G#5',2)]]
    for s in range(3):
        for i,(R,T,F) in enumerate(P):
            t=(s*8+i)*bar
            for k in range(8): m.add(strings(H(R+('2' if k%3 else '3')),round(b*.34,3),1700,.01),t+k*b/2,.22)
            for k in range(16): m.add(strings(H([R+'4',F+'4',T+'5',F+'4'][k%4]),round(b*.16,3),4000,.008,3),t+k*b/4,.075)
            for n,o in((R,3),(T,4),(F,4)): m.add(strings(H(n+str(o)),round(bar,3),2000,.1),t,.05)
            if s: [m.add(piano(H(n+o),round(b*.8,3),.6),t+k*b,.13) for k,(n,o) in enumerate(((R,'3'),(F,'3'),(T,'4'),(F,'4')))]
            if s==2: [m.add(choir(H(n+'4'),round(bar,3)),t,.08) for n in(R,T,F)]
            for bt in(0,1.5,2,3): m.add(timp(H('A2')),t+bt*b,.26 if bt==0 else .16)
            for bt in(1,3): m.add(snr(),t+bt*b,.16)
            for k in range(8): m.add(snr(),t+k*b/2,.03)
            m.add(kick(),t,.35); m.add(kick(),t+2*b,.3)
            if i==0: m.add(cym(2.2),t,.13)
        if s==0: m.mel(horn,[[('A4',2),('E4',2)],[('F4',3),('A4',1)],[('G4',4)],[('B4',2),('G4',2)],[('A4',2),('C5',2)],[('D5',3),('A4',1)],[('G#4',4)],[('B4',2),('E4',2)]],0,b,.24)
        else: m.mel(strings,mel,s*8*bar,b,.25,0,br=4300,a=.04); m.mel(horn if s==2 else piano,mel,s*8*bar,b,.17,-12 if s==2 else 0)
    M.save('fight',room(m.b,.32),drive=1.9)
def rim(): # a tired waltz
    b=60/92; bar=3*b; m=Song(32*bar); P=[('D','F','A'),('C','E','G'),('Bb','D','F'),('A','C','E'),('G','Bb','D'),('D','F','A'),('E','G','Bb'),('A','C#','E')]*2+[('F','A','C'),('C','E','G'),('D','F','A'),('Bb','D','F'),('G','Bb','D'),('D','F','A'),('E','G','Bb'),('A','C#','E')]*2
    A=[[('A4',2),('D5',1)],[('C5',2),('G4',1)],[('F4',2),('Bb4',1)],[('A4',3)],[('Bb4',1),('A4',1),('G4',1)],[('F4',2),('A4',1)],[('G4',1.5),('F4',.5),('E4',1)],[('A4',3)]]
    B=[[('C5',2),('A4',1)],[('E5',2),('D5',1)],[('D5',1.5),('C5',.5),('A4',1)],[('Bb4',3)],[('D5',2),('Bb4',1)],[('A4',1.5),('F4',.5),('D4',1)],[('E4',1),('G4',1),('Bb4',1)],[('A4',2),('C#5',1)]]
    for i,(R,T,F) in enumerate(P):
        t=i*bar; m.add(piano(H(R+'2'),round(bar,3),.4),t,.30)
        for k in(1,2): [m.add(harp(H(n+'4')),t+k*b,.08) for n in(T,F)]
        for n,o in((R,3),(F,3),(T,4)): m.add(strings(H(n+str(o)),round(bar,3),1300,.4),t,.05)
        if i>=16: m.add(choir(H(T+'4'),round(bar,3)),t,.06)
    m.mel(piano,A+A,0,b,.42); m.mel(strings,A,8*bar,b,.12,0,br=2400,a=.2); m.mel(strings,B+B,16*bar,b,.20,0,br=2800,a=.14); m.mel(piano,B+A,16*bar,b,.26); M.save('rim',room(m.b,.5),drive=1.4)
def home(): # a music box that is not quite right
    b=60/76; bar=3*b; m=Song(16*bar); mel=[[('A5',1),('F5',1),('D5',1)],[('E5',2),('C5',1)],[('D5',1),('F5',1),('A5',1)],[('G5',3)],[('Bb5',1),('G5',1),('D5',1)],[('A5',2),('F5',1)],[('E5',1),('G5',1),('E5',1)],[('D5',3)]]
    m.mel(bell,mel,0,b,.0) if 0 else None
    for r in range(2):
        t=r*8*bar
        for bi,bb in enumerate(mel):
            for n,l in bb: m.add(bell(hz(n)*(1 if r==0 else 1-.006*bi)),t+rng.random()*.012*r,.26); m.add(harp(hz(n)/2),t,.07); t+=l*b
        for i,(R,F) in enumerate((('D','A'),('C','G'),('Bb','F'),('G','D'),('G','D'),('D','A'),('A','E'),('D','A'))):
            m.add(strings(H(R+'3')*(1 if r==0 else .992),round(bar,3),900,.6),(r*8+i)*bar,.06); m.add(strings(H(F+'3'),round(bar,3),900,.6),(r*8+i)*bar,.045)
        if r: m.add(strings(H('C#4'),round(3*bar,3),700,1.5),12*bar,.05)
    M.save('home',room(m.b,.6),drive=1.0)
def tower():
    b=60/84; bar=4*b; m=Song(20*bar); L=['D','D','Bb','C','D','D','G','A','Bb','C','D','F','G','Eb','A','A','D','D','C#','D']
    for i,R in enumerate(L):
        t=i*bar
        for k in range(8): m.add(piano(H(R+'2'),round(b*.6,3),.3+.2*(k==0)),t+k*b/2,.22 if k%4==0 else .11)
        m.add(strings(H(R+'2'),round(bar,3),700,.5),t,.14); m.add(strings(H('A3') if R!='Eb' else H('Bb3'),round(bar,3),1100,.9),t,.06)
        m.add(M.anvil(420,4),t+(3 if i%2 else 1.5)*b,.05); 
        if i%4==3: m.add(swell(round(bar,3)),t,.05)
        if i>=8: m.add(choir(H(R+'4'),round(bar,3)),t,.05)
        m.add(timp(H('D2')),t,.2)
    m.mel(strings,[[('-',4)]]*4+[[('D5',3),('A4',1)],[('G4',4)],[('Bb4',2),('A4',2)],[('E5',4)],[('D5',2),('F5',2)],[('G5',3),('E5',1)],[('A5',4)],[('C6',2),('A5',2)],[('Bb5',3),('G5',1)],[('G5',4)],[('E5',2),('C#5',2)],[('A4',4)]],0,b,.16,0,br=2600,a=.25); M.save('tower',room(m.b,.6),drive=1.3)
def grey(): # wide and empty
    b=60/70; bar=4*b; m=Song(20*bar); P=[('D','A','F'),('D','A','E'),('Bb','F','D'),('C','G','E'),('G','D','Bb'),('D','A','F'),('A','E','C'),('A','E','C')]*2+[('Bb','F','D'),('C','G','E'),('D','A','F'),('D','A','E')]
    n=m.n; t=np.arange(n)/SR; w=M.lp(M.hp(rng.normal(size=n),250),900)*(1+.7*np.sin(2*np.pi*t*3/(n/SR))+.4*np.sin(2*np.pi*t*7/(n/SR))); m.b+=w*.10
    for i,(R,F,T) in enumerate(P):
        x=i*bar
        for q,o,g in((R,2,.11),(F,3,.06),(T,4,.05)): m.add(strings(H(q+str(o)),round(bar,3),1300,1.0),x,g)
        for k,(q,o) in enumerate(((R,3),(F,3),(T,4),(F,4))): m.add(harp(H(q+str(o))),x+k*b,.12)
        if i>=8: m.add(choir(H(F+'4'),round(bar,3)),x,.05)
    ml=[[('A4',3),('D5',1)],[('E5',4)],[('F5',2),('D5',2)],[('G4',4)],[('Bb4',2),('D5',2)],[('A4',4)],[('C5',2),('E5',2)],[('A4',4)]]
    m.mel(horn,ml,0,b,.26); m.mel(strings,ml,8*bar,b,.2,0,br=2600,a=.25); m.mel(piano,ml,8*bar,b,.2,12); m.mel(piano,[[('D5',2),('A5',2)],[('G5',3),('E5',1)],[('F5',4)],[('-',4)]],16*bar,b,.34); M.save('grey',room(m.b,.7),drive=1.4)
def hollow(): # a warm place in the dark
    b=60/80; bar=4*b; m=Song(20*bar); P=[('G','B','D'),('E','G','B'),('C','E','G'),('D','F#','A'),('G','B','D'),('B','D','F#'),('C','E','G'),('D','F#','A')]*2+[('C','E','G'),('D','F#','A'),('E','G','B'),('G','B','D')]
    ml=[[('D5',2),('B4',1),('G4',1)],[('B4',3),('A4',1)],[('G4',1),('E4',1),('G4',1),('C5',1)],[('A4',4)],[('D5',2),('G5',2)],[('F#5',2),('D5',2)],[('E5',1.5),('D5',.5),('C5',1),('G4',1)],[('A4',4)]]
    for i,(R,T,F) in enumerate(P):
        t=i*bar
        for k,(n,o) in enumerate(((R,3),(F,3),(T,4),(F,4),(R,4),(F,4),(T,4),(F,3))): m.add(harp(H(n+str(o))),t+k*b/2,.16)
        for n,o in((R,3),(T,4),(F,4)): m.add(choir(H(n+str(o)),round(bar,3)),t,.09)
        m.add(strings(H(R+'2'),round(bar,3),900,.5),t,.10); m.add(tom(110),t,.12); m.add(tom(150),t+2.5*b,.08)
    m.mel(choir,ml,4*bar*0+0,b,.0) if 0 else None; m.mel(horn,ml,0,b,.17); m.mel(strings,ml,8*bar,b,.2,0,br=2800,a=.14); m.mel(bell,[[(n,l) for n,l in q] for q in ml],8*bar,b,.07) if 0 else None; m.mel(piano,[[('G5',2),('E5',2)],[('F#5',3),('D5',1)],[('E5',2),('B5',2)],[('G5',4)]],16*bar,b,.34); M.save('hollow',room(m.b,.6),drive=1.4)
def crown(): # far too sweet, and it slips
    b=60/104; bar=3*b; m=Song(32*bar); P=[('C','E','G'),('A','C','E'),('F','A','C'),('G','B','D'),('C','E','G'),('E','G','B'),('F','A','C'),('G','B','F')]
    ml=[[('G5',2),('E5',1)],[('A5',2),('E5',1)],[('F5',1),('A5',1),('C6',1)],[('B5',3)],[('C6',2),('G5',1)],[('E5',1),('G5',1),('B5',1)],[('A5',2),('F5',1)],[('D5',3)]]
    for r in range(4):
        de=[1,1,1.0,.0][r]; 
        for i,(R,T,F) in enumerate(P):
            t=(r*8+i)*bar; sl=1 if r<2 else (1-.0035*i if r==2 else .972+.0035*i)
            m.add(strings(H(R+'3')*sl,round(bar,3),1600,.2),t,.08); [m.add(harp(H(n+'4')*sl),t+k*b,.10) for k in(1,2) for n in(T,F)]
            [m.add(choir(H(n+'4')*sl,round(bar,3)),t,.055) for n in(R,T,F)]
            if r==3: m.add(strings(H('F#4'),round(bar,3),900,.8),t,.05)
            x=t
            for n,l in ml[i]: m.add(bell(hz(n)*sl),x,.2); m.add(strings(hz(n)*sl,round(l*b,3),3000,.1),x,.10); x+=l*b
    M.save('crown',room(m.b,.55),drive=1.3)
def lamp(): # under everything
    b=1.0; m=Song(56); n=m.n; t=np.arange(n)/SR; 
    for f,g in((36.7,.5),(55,.25),(73.6,.2)): k=round(f*n/SR)/(n/SR); m.b+=np.sin(2*np.pi*k*t+2*np.sin(2*np.pi*t/(n/SR)*4))*g*(.7+.3*np.sin(2*np.pi*t/(n/SR)*5+f))*.35
    for i in range(14): x=i*4; q=[('D3','Eb4'),('D3','A3'),('C#3','G3'),('D3','G#3')][i%4]; [m.add(strings(hz(z),4.2,800,1.6),x,.07) for z in q]; m.add(choir(hz(['D4','Eb4','C4','C#4'][i%4]),3.6),x+.4,.07)
    for x,z in((2,'D5'),(6,'A5'),(11,'G5'),(15,'E5'),(24,'D5'),(29,'A5'),(33,'G#5'),(38,'E5'),(46,'D4'),(50,'C#5')): y=piano(hz(z),2.4,.5); m.add(y[::-1],x,.35); m.add(y,x+len(y)/SR,.25)
    for x in(8,9.1,27,28.1,44,45.1): m.add(timp(hz('D1')),x,.5)
    for x in(19,41): m.add(swell(3.0),x,.10)
    M.save('lamp',room(m.b,.9),drive=1.3)
def final():
    b=60/160; bar=4*b; m=Song(40*bar); P1=[('F','Ab','C'),('Db','F','Ab'),('Ab','C','Eb'),('Eb','G','Bb'),('Bb','Db','F'),('F','Ab','C'),('Db','F','Ab'),('C','E','G')]; P2=[('Db','F','Ab'),('Eb','G','Bb'),('C','Eb','G'),('F','Ab','C'),('Bb','Db','F'),('Eb','G','Bb'),('Ab','C','Eb'),('C','E','G')]
    X=[[('F5',2),('C6',2)],[('Bb5',2.5),('G5',1.5)],[('Ab5',2),('Eb5',2)],[('G5',3),('Bb5',1)],[('Db6',1.5),('C6',.5),('Bb5',1),('F5',1)],[('Ab5',2),('C6',2)],[('F6',2),('Eb6',1),('Db6',1)],[('C6',2),('E5',2)]]
    for s,(P,sh) in enumerate(((P1,0),(P1,0),(P2,0),(P1,0),(P2,0))):
        for i,(R,T,F) in enumerate(P):
            t=(s*8+i)*bar; N=lambda n,o:H(n+str(o)); big=s in(1,2,4)
            for k in range(8): m.add(strings(N(R,2 if k%4!=2 else 3),round(b*.35,3),1700,.01),t+k*b/2,.25)
            if s!=3:
                for k in range(16): m.add(strings(N(*[(R,4),(F,4),(R,5),(T,5)][k%4]),round(b*.16,3),4400,.008,3),t+k*b/4,.08)
            for n,o in((R,4),(T,4),(F,4)): m.add(choir(N(n,o),round(bar,3)),t,.13 if big else .09)
            for bt in(0,1.5,2.5): [m.add(piano(N(R,o),round(b,3),.95),t+bt*b,.2) for o in(2,3)]
            for bt in(0,.75,1.5,2.5,3.25): m.add(timp(H('F2') if R in('F','Db','Ab','Bb') else H('C2')),t+bt*b,.32 if bt==0 else .2)
            for bt in(1,3): m.add(snr(),t+bt*b,.18)
            m.add(kick(),t,.4); m.add(kick(),t+2*b,.35)
            if i in(0,4): m.add(cym(2.2),t,.14)
            if s in(0,3): m.add(horn(N(R,3),round(bar*.9,3)),t,.2); m.add(horn(N(F,3),round(bar*.9,3)),t,.14)
        t=s*8*bar
        if s in(1,4): m.mel(strings,X,t,b,.26,0,br=4600,a=.03); m.mel(horn,X,t,b,.26,-12); m.mel(choir,X,t,b,.12,0)
        if s==2: m.mel(horn,T2,t,b,.28,-9); m.mel(strings,T2,t,b,.25,3,br=4400,a=.05)
        if s==3: m.mel(piano,[[('F5',4)],[('C6',3),('-',1)],[('Bb5',3),('G5',1)],[('Ab5',4)],[('Db6',2),('C6',2)],[('Bb5',1),('C6',1),('Eb6',2)],[('F6',3),('Db6',1)],[('C6',2),('G5',2)]],t,b,.4)
    M.save('final',room(m.b,.4),drive=2.0)
def sunrise(): # his theme, whole at last
    b=60/72; bar=4*b; m=Song(24*bar); P=[('D','F','A'),('C','E','G'),('Bb','D','F'),('F','A','C'),('G','Bb','D'),('D','F','A'),('Bb','D','F'),('C','E','G')]+[('F','A','C'),('C','E','G'),('D','F','A'),('Bb','D','F'),('F','A','C'),('C','E','G'),('Bb','D','F'),('F','A','C')]*2
    a=[[('D5',2),('A5',2)],[('G5',2.5),('E5',1.5)],[('F5',4)],[('-',4)],[('D5',2),('A5',2)],[('G5',2.5),('E5',1.5)],[('F5',4)],[('G5',4)]]; c=[[('A5',2),('C6',2)],[('Bb5',2.5),('G5',1.5)],[('A5',3),('F5',1)],[('D5',2),('F5',2)],[('A5',2),('F6',2)],[('E6',2.5),('C6',1.5)],[('D6',2),('Bb5',1),('G5',1)],[('F5',4)]]
    for i,(R,T,F) in enumerate(P):
        t=i*bar
        for k,(n,o) in enumerate(((R,2),(F,3),(R,4),(T,4),(F,4),(R,5),(F,4),(T,4))): m.add(piano(H(n+str(o)),round(b*2,3),.45),t+k*b/2,.24)
        if i>=4: [m.add(strings(H(n+str(o)),round(bar,3),1600 if i<8 else 2600,.5),t,.07 if i<8 else .10) for n,o in((R,2),(F,3),(T,4),(F,4))]
        if i>=8: [m.add(choir(H(n+'4'),round(bar,3)),t,.10) for n in(R,T,F)]; m.add(timp(H('F2')),t,.25)
        if i in(8,16): m.add(cym(3.0),t,.2)
    m.mel(piano,a,0,b,.6); m.mel(strings,c+c,8*bar,b,.26,0,br=3800,a=.12); m.mel(horn,c+c,8*bar,b,.22,-12); m.mel(strings,c,16*bar,b,.14,12,br=5000,a=.12); m.add(swell(round(bar,3)),7*bar,.12); M.save('sunrise',room(m.b,.6),drive=1.5)
for f in (sys.argv[1:] or ['battle','title','win','lose','fx','fight','rim','home','tower','grey','hollow','crown','lamp','final','sunrise']): (M.fx if f=='fx' else globals()[f])()
