import sys,glob,numpy as np
from PIL import Image
fs=sorted(glob.glob(sys.argv[2]+'/*.rgba')); c=int(sys.argv[1]) if len(sys.argv)>1 else 4; r=(len(fs)+c-1)//c
im=Image.new('RGB',(c*364,r*244))
for i,f in enumerate(fs):
    a=np.fromfile(f,np.uint8).reshape(160,240,4)[...,:3]; im.paste(Image.fromarray(a).resize((360,240),Image.BICUBIC),((i%c)*364,(i//c)*244))
im.save('/tmp/strip.png')
