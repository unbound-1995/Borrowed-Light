# Short voice sounds for talking: a buzz through two mouth shapes, one pair for each kind of speaker.
import numpy as np
SR=26758; O='/home/claude/game/build/d/'
V={1:(128,520,1150),2:(205,560,1750),3:(88,430,900),4:(182,480,1450),5:(330,900,2400),6:(74,380,1900),7:(290,680,2100)}
def res(x,f,bw):
    r=np.exp(-np.pi*bw/SR); a1=2*r*np.cos(2*np.pi*f/SR); y=np.zeros(len(x)); p=q=0.
    for i,s in enumerate(x): v=s+a1*p-r*r*q; y[i]=v; q=p; p=v
    return y
for k,(f0,a,b) in V.items():
    for j,m in enumerate('ab'):
        n=448*4; t=np.arange(n)/SR; f=f0*(1+.10*j)*(1-.8*t); ph=np.cumsum(f)/SR; x=(ph%1)*2-1
        if k==5: x=np.sign(np.sin(2*np.pi*ph))
        if k==6: x=.35*x+np.random.default_rng(6).normal(size=n)*.5
        y=res(x,a*(1+.18*j),110)/1.5+res(x,b*(1-.08*j),190) ; y*=np.minimum(1,t*180)*np.exp(-t*34)*np.minimum(1,(n-np.arange(n))/300)
        y=y/np.abs(y).max()*(38 if k!=5 else 26); (y.astype(np.int8)).tofile(O+f's_v{k}{m}.pcm')
