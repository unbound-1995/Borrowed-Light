import numpy as np, subprocess, sys
from PIL import Image
def R(w,f,yaw,W,H,ppm,cy,ss=2):
    subprocess.run(['./renderg',*map(str,[w,f,yaw,W,H,ppm,cy,ss,'/tmp/s.rgba'])],check=True); return Image.fromarray(np.fromfile('/tmp/s.rgba',np.uint8).reshape(H,W,4),'RGBA')
im=Image.new('RGB',(1600,1500),(60,66,86)); x=y=0
def put(t,w,h):
    global x,y
    if x+w>1600: x=0;y+=h
    im.paste(t,(x,y),t); x+=w
for w,f in ((4,0),(5,0),(6,0),(7,0),(8,0),(9,0),(10,0),(11,0),(12,0),(13,0),(14,0),(0,19),(0,22),(110,0),(111,0),(112,0),(113,0),(114,0),(115,0),(112,3)): put(R(w,f,-25,160,190,78,1.05),160,190)
x=0;y=380
for w,f in ((101,0),(101,3),(102,0),(102,3),(103,0),(103,3),(104,0),(104,2)): put(R(w,f,-25,400,330,72,2.0),400,330)
x=0;y=1040
for w in range(200,224): put(R(w,0,-25,133,150,30 if w in(202,203,212) else 46,1.35 if w!=203 else 2.4),133,150)
im.save('/tmp/look2.png')
