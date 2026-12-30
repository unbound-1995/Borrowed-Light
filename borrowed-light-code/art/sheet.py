import numpy as np, subprocess
from PIL import Image, ImageDraw, ImageFont
def R(w,f,yaw,W,H,ppm,cy,n=1,step=0,ss=3):
    subprocess.run(['./render',*map(str,[w,f,yaw,W,H,ppm,cy,ss,'/tmp/s.rgba',n,step])],check=True)
    a=np.fromfile('/tmp/s.rgba',np.uint8).reshape(n,H,W,4); return [Image.fromarray(x,'RGBA') for x in a]
B=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',26); S=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',18)
im=Image.new('RGB',(1600,1500),(24,27,40)); d=ImageDraw.Draw(im)
names=[(0,'Caelum Vance','The wickman'),(1,'Odile Renn','Keeper of the true ledger'),(2,'Bram Tull','The farmer'),(3,'Vesper',"Caelum's shadow")]
for i,(w,n,s) in enumerate(names):
    x=i*400; d.rounded_rectangle((x+12,12,x+388,700),14,fill=(36,41,60))
    t=R(w,0,-22,376,430,186,1.12)[0]; im.paste(t,(x+12,20),t)
    for k,yaw in enumerate((60,150)):
        t=R(w,0,yaw,150,170,70,1.12)[0]; im.paste(t,(x+40+k*170,450),t)
    d.text((x+30,628),n,font=B,fill=(255,236,190)); d.text((x+30,662),s,font=S,fill=(170,180,205))
d.rounded_rectangle((12,716,1588,1488),14,fill=(36,41,60))
for (f,yaw,x) in ((0,-24,0),(7,-40,500),(11,18,1010)):
    t=R(9,f,yaw,560,640,112,2.15)[0]; im.paste(t,(x+20,730),t)
d.text((40,1390),'The Collector',font=B,fill=(255,236,190)); d.text((40,1428),'First boss: standing, striking, and with its furnace open',font=S,fill=(170,180,205))
im.save('/home/claude/out/borrowed-light-characters.png')
