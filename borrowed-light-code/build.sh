# sh build.sh [extra compiler flags] ; result in build/$OUT
set -e
cd /home/claude/game; O=${OUT:-game}
python3 -c "
import math
open('build/d/s_walk.pcm','wb').write(bytes(int(((x^128)-128)*.4)&255 for x in open('build/d/s_step.pcm','rb').read())) # quiet footsteps
print('static const short sine[1024]={'+','.join(str(round(4096*math.sin(i*math.pi/512))) for i in range(1024))+'};')" > src/sine.h
arm-none-eabi-gcc -mcpu=arm7tdmi -mthumb -mthumb-interwork -O2 -Wall -Wno-misleading-indentation -Wno-unused -ffreestanding -fno-builtin -nostartfiles -nostdlib -Isrc "$@" -T src/gba.ld src/start.s src/game.c -lgcc -o build/$O.elf
arm-none-eabi-objcopy -O binary build/$O.elf build/$O.gba
O=$O python3 - <<'P'
import os
f='build/'+os.environ['O']+'.gba'; b=bytearray(open(f,'rb').read())
b[4:0xA0]=bytes.fromhex("24FFAE51699AA2213D84820A84E409AD11248B98C0817F21A352BE199309CE2010464A4AF82731EC58C7E83382E3CEBF85F4DF94CE4B09C194568AC01372A7FC9F844D73A3CA9A615897A327FC039876231DC7610304AE56BF38840040A70EFDFF52FE036F9530F197FBC08560D68025A963BE03014E38E2F9A234FFBB3E0344780090CB88113A9465C07C6387F03CAFD625E48B380AAC7221D4F807")
b[0xA0:0xAC]=b'BORROWEDLGHT'; b[0xAC:0xB2]=b'BLXE01'; b[0xB2]=0x96; b[0xBD]=(-(sum(b[0xA0:0xBD])+0x19))&255
open(f,'wb').write(b); print(round(len(b)/1048576,2),'MB')
P
