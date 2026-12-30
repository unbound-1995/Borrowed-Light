import numpy as np,sys
from PIL import Image
N=sys.argv[1].split(); ims=[]
for n in N:
    W,H,oy,gw,gh,_=np.fromfile(f'rm/{n}.hdr',np.int32); ims.append(Image.fromarray(np.fromfile(f'rm/{n}.rgb',np.uint8).reshape(H,W,3)))
WW=1600; x=y=mh=0; pos=[]
for i in ims:
    if x+i.width>WW: x=0;y+=mh+6;mh=0
    pos.append((x,y)); x+=i.width+6; mh=max(mh,i.height)
im=Image.new('RGB',(WW,y+mh),(60,0,60))
for i,p in zip(ims,pos): im.paste(i,p)
im.save('/tmp/rooms.png')
