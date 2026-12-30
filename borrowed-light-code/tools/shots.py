import sys,glob,numpy as np
from PIL import Image
fs=sorted(glob.glob('/tmp/s/*.rgba')); n=len(fs); c=min(3,n); r=(n+c-1)//c
im=Image.new('RGB',(c*490,r*330))
for i,f in enumerate(fs):
    a=np.fromfile(f,np.uint8).reshape(160,240,4)[...,:3]; im.paste(Image.fromarray(a).resize((480,320),0),((i%c)*490,(i//c)*330))
im.save('/tmp/shots.png')
