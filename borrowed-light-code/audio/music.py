# Original music and effects for Borrowed Light, made from scratch with simple synthesis.
import numpy as np, wave
SR=36314; OUT=18157; O='/home/claude/game/build/d/'; rng=np.random.default_rng(1)
N={'C':0,'D':2,'E':4,'F':5,'G':7,'A':9,'B':11}
def hz(n): 
    s=n[1:-1]; m=N[n[0]]+(s=='#')-(s=='b')+12*(int(n[-1])+1); return 440*2**((m-69)/12)
def env(n,a,d,s,r):
    a,d,r=int(a*SR)+1,int(d*SR)+1,int(r*SR)+1; e=np.full(n+r,s,float); e[:a]=np.linspace(0,1,a)[:len(e)] if a<len(e) else 1; k=min(d,len(e)-a); e[a:a+k]=np.linspace(1,s,d)[:k]; e[n:]=np.linspace(e[n-1],0,r); return e
def osc(f,n,kind,vib=0,det=0):
    t=np.arange(n)/SR; ph=f*(1+det)*t+vib*np.sin(2*np.pi*5.6*t)*np.minimum(t*3,1)/5.6*f/100
    if kind=='sin': return np.sin(2*np.pi*ph)
    out=np.zeros(n); K=int(min(18,9000//f))
    for k in range(1,K+1):
        if kind=='saw': a=1/k
        elif kind=='sq': a=(k&1)/k
        elif kind=='brass': a=np.exp(-.32*k)*1.6
        elif kind=='soft': a=1/k**2.1
        out+=a*np.sin(2*np.pi*k*ph)
    return out
def lp(x,c):
    X=np.fft.rfft(x); f=np.fft.rfftfreq(len(x),1/SR); return np.fft.irfft(X/(1+(f/c)**4)**.5,len(x))
def hp(x,c):
    X=np.fft.rfft(x); f=np.fft.rfftfreq(len(x),1/SR); return np.fft.irfft(X*(f/c)**2/(1+(f/c)**4)**.5,len(x))
class Mix:
    def __init__(s,sec): s.n=int(sec*SR); s.b=np.zeros(s.n)
    def add(s,x,t,g=1):
        i=int(t*SR)%s.n; x=x*g
        while len(x): k=min(len(x),s.n-i); s.b[i:i+k]+=x[:k]; x=x[k:]; i=0
    def note(s,n,t,d,kind,g,a=.005,dc=.1,su=.6,r=.08,vib=0,det=0):
        e=env(int(d*SR),a,dc,su,r); s.add(osc(hz(n),len(e),kind,vib,det)*e,t,g)
def kick(): t=np.arange(int(.26*SR))/SR; return np.sin(2*np.pi*(46*t+22*(1-np.exp(-t*30))/3.2))*np.exp(-t*13)+.25*np.exp(-t*220)
def snare(): n=int(.22*SR);t=np.arange(n)/SR; return hp(rng.normal(size=n),1100)*np.exp(-t*19)*.55+np.sin(2*np.pi*185*t)*np.exp(-t*28)*.6
def hat(d=45): n=int(.09*SR);t=np.arange(n)/SR; return hp(rng.normal(size=n),6500)*np.exp(-t*d)
def anvil(f=620,d=9): n=int(.5*SR);t=np.arange(n)/SR; return sum(a*np.sin(2*np.pi*f*r*t+i) for i,(r,a) in enumerate(((1,.8),(1.47,.6),(2.09,.7),(2.76,.5),(3.61,.4),(5.4,.3))))*np.exp(-t*d)*.4
def crash(): n=int(1.6*SR);t=np.arange(n)/SR; return hp(rng.normal(size=n),3500)*np.exp(-t*3.2)
def tom(f): n=int(.35*SR);t=np.arange(n)/SR; return np.sin(2*np.pi*(f*t+f*.05*(1-np.exp(-t*18))))*np.exp(-t*9)
def rev(b,mix=.22): # wraps round, so loops stay seamless
    o=np.zeros_like(b); 
    for d,g in((.031,.5),(.047,.45),(.071,.4),(.113,.32),(.167,.25),(.241,.18),(.33,.12)): o+=np.roll(b,int(d*SR))*g
    return b+lp(o,3200)*mix
def save(name,b,peak=.95,drive=1.3,wrap=True):
    # 26758 samples a second, 448 to a frame; music is packed to 4 bits, effects stay plain
    b=b/np.abs(b).max()*drive; b=np.tanh(b)/np.tanh(drive)*peak; b=lp(b,11500); Q=448; R=26758/SR; L=int(len(b)*R)//Q*Q
    fx=name.startswith('s_')
    if wrap: b=np.interp(np.linspace(0,len(b),L,endpoint=False),np.arange(len(b)),b)
    else: b=np.interp(np.arange(L)/R,np.arange(len(b)),b); b=np.concatenate([b,np.zeros(Q)]); b[-Q:]=0
    w=wave.open(f'/home/claude/game/audio/{name}.wav','wb'); w.setparams((1,2,26758,0,'NONE','')); w.writeframes((b*32000).astype('<i2').tobytes())
    if fx:
        e=0;q=np.empty(len(b),np.int8)
        for i,v in enumerate(b*127): k=max(-128,min(127,round(v-e*.6))); e=k-(v-e*.6); q[i]=k
        q.tofile(O+name+'.pcm')
    else:
        import subprocess; (b*32000).astype('<i2').tofile('/tmp/'+name+'.s16'); subprocess.run(['./adpcm','/tmp/'+name+'.s16',O+name+'.pcm'],check=True)
    print(name,round(len(b)/26758,1),'s')
# ---------------- battle: 150 beats a minute, D minor
def battle():
    e8=.2; bar=1.6; m=Mix(40*bar); CH={'Dm':('D','F','A'),'Bb':('Bb','D','F'),'C':('C','E','G'),'Gm':('G','Bb','D'),'A':('A','C#','E'),'F':('F','A','C'),'Eb':('Eb','G','Bb')}
    secA=['Dm','Dm','Bb','C','Dm','Dm','Gm','A']; secC=['Bb','C','Dm','F','Gm','Bb','A','A']; prog=secA+secA+secA+secC+secA
    BA=[[('D5',3),('E5',1),('F5',2),('A5',2)],[('G5',3),('F5',1),('E5',2),('D5',2)],[('F5',3),('D5',1),('Bb4',2),('D5',2)],[('E5',4),('G5',2),('E5',2)],[('A5',3),('G5',1),('F5',2),('D5',2)],[('C6',3),('Bb5',1),('A5',4)],[('Bb5',3),('A5',1),('G5',2),('Bb5',2)],[('A5',4),('C#6',2),('E6',2)]]
    BB=[[('F5',1),('F5',1),('E5',1),('F5',3),('D5',2)],[('A5',1),('A5',1),('G5',1),('A5',3),('F5',2)],[('D6',3),('C6',1),('Bb5',2),('F5',2)],[('G5',2),('C6',2),('E6',4)],[('F6',3),('E6',1),('D6',2),('A5',2)],[('D6',1),('C6',1),('Bb5',1),('A5',3),('F5',2)],[('G5',2),('Bb5',2),('D6',2),('G6',2)],[('E6',4),('C#6',2),('A5',2)]]
    KK,SN=kick(),snare(); H1,H2=hat(),hat(16); AN,AN2=anvil(),anvil(930,14)
    for i,c in enumerate(prog):
        t=i*bar; R,T,Fi=CH[c]; s=i//8
        for k in range(8): # driving bass
            if s==3: 
                if k%4==0: m.note(R+'2',t+k*e8,e8*3.6,'saw',.30,su=.5)
            else: m.note(R+('2' if k%8 not in(3,6) else '3'),t+k*e8,e8*.72,'saw',.34,dc=.07,su=.45,r=.03); 
            if s!=3: m.note(R+'1',t+k*e8,e8*.7,'sin',.30,r=.03)
        for n,o in((R,'3'),(T,'4'),(Fi,'3')): # strings
            for de in(-.004,.004): m.note(n+o,t,bar*.98,'saw',.052 if s!=3 else .075,a=.09,su=.85,r=.2,det=de)
        if s in(0,3): # turning figure
            for k in range(16): m.note([R+'4',T+'5',Fi+'4',R+'5',Fi+'4',T+'5',R+'5',Fi+'5'][k%8],t+k*e8/2,e8*.42,'sq',.075 if s==0 else .095,dc=.08,su=.2)
        if s in(1,2,4):
            x=t
            for n,l in (BB if s==2 else BA)[i%8]:
                m.note(n,x,l*e8*.92,'brass',.30,a=.018,dc=.12,su=.75,r=.09,vib=.55)
                m.note(n[:-1]+str(int(n[-1])-1),x,l*e8*.92,'saw',.085 if s!=4 else .12,a=.02,su=.7)
                if s==4: m.note(n,x,l*e8*.92,'sq',.07,a=.02,su=.7,vib=.4,det=.003)
                x+=l*e8
        if s==3: # Caelum's five notes, slow and clear
            th=[('D5',6),('A5',2),('G5',5),('E5',3),('F5',8),('A5',4),('C6',4),('D5',4),('G5',4),('Bb5',6),('A5',2),('A5',8),('C#6',4),('E6',4)]
            if i==24:
                x=t
                for n,l in th: m.note(n,x,l*e8*.95,'soft',.34,a=.04,su=.8,r=.25,vib=.5); m.note(n[:-1]+str(int(n[-1])+1),x,l*e8*.9,'sin',.07,a=.03,su=.6,r=.2); x+=l*e8
        if s==3: ks=[0]; sn=[4]
        else: ks=[0,3,4] if i%2==0 else [0,2,5]; ks=[0,3,5] if s==0 else ks; sn=[2,6]
        for k in ks: m.add(KK,t+k*e8,.72)
        for k in sn: m.add(SN,t+k*e8,.40)
        for k in range(8 if s!=3 else 4): m.add(H1 if k%2==0 else H2,t+k*e8*(1 if s!=3 else 2),.10)
        if s!=3: m.add(AN,t+(3 if i%2 else 7)*e8,.17); m.add(AN2,t+(6 if i%2 else 1)*e8,.09)
        else: m.add(AN,t,.13)
        if i%8==7:
            for k in range(8): m.add(tom(190-k*13),t+(4+k*.5)*e8,.36+.02*k)
        if i%8==0: m.add(crash(),t,.16)
    save('battle',rev(m.b,.20),drive=1.7)
def title():
    b=60/66; m=Mix(16*4*b/1); ch=[('D','F','A'),('Bb','D','F'),('G','Bb','D'),('A','D','E'),('D','F','A'),('F','A','C'),('Bb','D','G'),('A','C#','E')]*2
    for i,(x,y,z) in enumerate(ch):
        t=i*4*b
        for n,o in((x,'2'),(x,'3'),(y,'4'),(z,'3')):
            for de in(-.005,0,.005): m.note(n+o,t,4*b,'soft' if o=='2' else 'saw',.10 if o=='2' else .028,a=.7,su=.9,r=.9,det=de)
        for k,(n,o) in enumerate(((x,'4'),(z,'4'),(y,'5'),(z,'4'),(x,'5'),(z,'4'),(y,'5'),(z,'5'))): m.note(n+o,t+k*b/2,b*1.6,'soft',.085,a=.004,dc=.9,su=.08,r=.5)
    # his theme, always one note short
    for t0,seq in((0,[('D5',3),('A5',1),('G5',2.5),('E5',1.5)]),(16,[('D5',3),('A5',1),('C6',2.5),('Bb5',1.5),('A5',4)]),(32,[('D5',3),('A5',1),('G5',2.5),('E5',1.5)]),(44,[('F5',2),('G5',2),('A5',4),('E5',6)])):
        x=t0*b
        for n,l in seq: m.note(n,x,l*b*.96,'soft',.27,a=.03,dc=.5,su=.6,r=.5,vib=.35); m.note(n[:-1]+str(int(n[-1])+1),x,l*b*.7,'sin',.05,a=.01,dc=.8,su=.1,r=.5); x+=l*b
    for i in range(16): m.add(anvil(420,5),(i*4+3)*b,.028)
    save('title',rev(m.b,.5),drive=1.0)
def win():
    m=Mix(7.0); e=.15
    for n,t,l in (('D5',0,1),('D5',1,1),('D5',2,1),('F5',3,3),('G5',6,3),('A5',9,2),('G5',11,1),('A5',12,2),('D6',14,10)):
        m.note(n,t*e,l*e*.93,'brass',.34,a=.012,su=.8,r=.12,vib=.4); m.note(n[:-1]+str(int(n[-1])-1),t*e,l*e*.93,'saw',.10,a=.012,su=.7)
    for n,t,l in (('D3',0,3),('D3',3,3),('Bb2',6,3),('C3',9,3),('C3',12,2),('D3',14,12)): m.note(n,t*e,l*e*.95,'saw',.22,su=.7)
    for t,c in ((3,('F4','A4')),(6,('D4','G4')),(9,('E4','G4')),(14,('F#4','A4','D5'))):
        for n in c: m.note(n,t*e,(3 if t<14 else 12)*e,'saw',.07,a=.02,su=.8,r=.4)
    for t in(0,1,2,3,6,9,12,14): m.add(kick(),t*e,.5); m.add(snare(),t*e,.22)
    m.add(crash(),14*e,.2); save('win',rev(m.b,.25)*np.minimum(1,np.linspace(4,0,m.n)),wrap=False)
def lose():
    m=Mix(8.0); x=0
    for n,l in (('D5',1.2),('A4',.6),('G4',1.2),('E4',.9),('D4',3)): m.note(n,x,l*.96,'soft',.3,a=.03,su=.7,r=.5,vib=.4); x+=l
    for t,c in ((0,('D3','F3','A3')),(1.8,('Bb2','D3','G3')),(3.0,('A2','C#3','E3')),(3.9,('D2','D3','A3'))):
        for n in c: m.note(n,t,1.4 if t<3.5 else 3,'saw',.05,a=.25,su=.8,r=.7)
    save('lose',rev(m.b,.4)*np.minimum(1,np.linspace(3,0,m.n)),drive=1.0,wrap=False)
def fx():
    T=lambda s:np.arange(int(s*SR))/SR; nz=lambda t:rng.normal(size=len(t)); S={}
    t=T(.045); S['tick']=np.sin(2*np.pi*1500*t)*np.exp(-t*70)
    t=T(.13); S['ok']=(np.sin(2*np.pi*(880+440*(t>.045))*t))*np.exp(-t*20)
    t=T(.12); S['no']=np.sign(np.sin(2*np.pi*(260-300*t)*t))*np.exp(-t*22)*.5
    t=T(.16); S['ready']=(np.sin(2*np.pi*1320*t)+.5*np.sin(2*np.pi*1980*t))*np.exp(-t*24)*.7
    t=T(.35); w=nz(t); S['slash']=hp(w,1800)*np.exp(-((t-.05)/.035)**2)*.8+hp(w,900)*np.exp(-np.maximum(t-.09,0)*24)*(t>.09)+anvil(880,14)[:len(t)]*(t>=0)*.7
    t=T(.6); S['heavy']=lp(nz(t),900)*np.exp(-t*9)*3+np.sin(2*np.pi*(52*t+4*(1-np.exp(-t*22))))*np.exp(-t*7)*1.4+np.pad(anvil(330,8),(0,len(t)))[:len(t)]*.8
    t=T(.55); S['spark']=np.sign(np.sin(2*np.pi*np.cumsum(500+900*rng.random(len(t)//40+1).repeat(40)[:len(t)])/SR))*np.exp(-t*6)*.5+hp(nz(t),4000)*np.exp(-t*8)*.5*(rng.random(len(t)//300+1).repeat(300)[:len(t)]>.4)
    t=T(.9); S['heal']=sum(np.sin(2*np.pi*f*t)*np.exp(-np.maximum(t-i*.09,0)*6)*(t>i*.09) for i,f in enumerate((587,740,880,1175,1480)))*.4
    t=T(.5); S['flare']=np.sin(2*np.pi*np.cumsum(300+1500*t)/SR)*np.exp(-((t-.2)/.13)**2)*.6+hp(nz(t),2500)*np.exp(-((t-.25)/.12)**2)*.5
    t=T(1.1); S['dark']=np.sin(2*np.pi*np.cumsum(70+30*np.sin(2*np.pi*6*t))/SR)*np.minimum(t*3,1)*np.exp(-np.maximum(t-.6,0)*6)+lp(nz(t),500)*np.minimum(t*2,1)*np.exp(-np.maximum(t-.6,0)*6)*1.6
    t=T(1.0); S['steam']=hp(nz(t),1500)*np.minimum(t*12,1)*np.exp(-t*3.2)
    t=T(1.0); S['drain']=np.sin(2*np.pi*np.cumsum(1400*np.exp(-t*2)+60*np.sin(2*np.pi*13*t))/SR)*np.minimum(t*6,1)*np.exp(-np.maximum(t-.7,0)*9)*.7
    t=T(1.6); S['boom']=lp(nz(t),700)*np.exp(-t*2.8)*3.2+np.sin(2*np.pi*(40*t+5*(1-np.exp(-t*10))))*np.exp(-t*3)*1.4+hp(nz(t),3000)*np.exp(-t*7)*.6
    t=T(.8); S['level']=sum(np.sign(np.sin(2*np.pi*f*t))*np.exp(-np.maximum(t-i*.08,0)*9)*(t>i*.08) for i,f in enumerate((523,659,784,1047,1319)))*.3
    t=T(.9); S['heart']=(np.sin(2*np.pi*(48*t+2*(1-np.exp(-t*40))))*np.exp(-t*14)+.8*np.sin(2*np.pi*46*np.maximum(t-.28,0))*np.exp(-np.maximum(t-.28,0)*13)*(t>.28))*1.6
    t=T(2.2); S['breath']=lp(hp(nz(t),500),2600)*(np.exp(-((t-.55)/.28)**2)+.8*np.exp(-((t-1.5)/.35)**2))
    t=T(1.4); S['sting']=sum(np.sin(2*np.pi*f*t*(1+.01*np.sin(2*np.pi*7*t))) for f in (311,329,466,493,698,740))*np.exp(-t*2.4)*np.minimum(t*200,1)
    t=T(.5); S['door']=lp(nz(t),400)*np.exp(-t*9)*2+np.sin(2*np.pi*np.cumsum(180+60*np.sin(2*np.pi*3*t))/SR)*np.exp(-((t-.2)/.12)**2)*.4
    t=T(.12); S['step']=lp(nz(t),1400)*np.exp(-t*40)
    t=T(.7); S['glitch']=np.sign(np.sin(2*np.pi*np.cumsum(90*2**rng.integers(0,5,len(t)//900+1).repeat(900)[:len(t)])/SR))*(rng.random(len(t)//900+1).repeat(900)[:len(t)]>.35)*.6
    t=T(.3); S['guard']=np.pad(anvil(1100,10),(0,9999))[:len(t)]+np.sin(2*np.pi*220*t)*np.exp(-t*20)*.5
    for k,v in S.items(): save('s_'+k,v*np.minimum(1,(len(v)-np.arange(len(v)))/600),peak=.8 if k in('tick','ok','no','ready','step') else .98,wrap=False)
if __name__=='__main__': battle(); title(); win(); lose(); fx()
