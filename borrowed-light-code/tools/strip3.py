import sys,glob,numpy as np
from PIL import Image
fs=sorted(glob.glob(sys.argv[2]+'/*.rgba')); c=int(sys.argv[1]) if len(sys.argv)>1 else 4; r=(len(fs)+c-1)//c
im=Image.new('RGB',(c*484,r*324))
for i,f in enumerate(fs):
    a=np.fromfile(f,np.uint8).reshape(160,240,4)[...,:3]; im.paste(Image.fromarray(a).resize((480,320),0),((i%c)*484,(i//c)*324))
im.save('/tmp/strip.png')
