cd /home/claude/game/art; export MAT=1
r(){ ./renderl $1 $2 0 64 64 24.6 $C 3 $D/$1_$2.raw $3 $4; }
for f in $(seq 25 32); do
 export PIT=.62 BARE=1; D=b; C=1.399; for w in 20 21 22 23; do r $w $f 16 22.5; done; for w in 1 2 4; do r $w $f 8 45; done
 unset BARE; export PIT=.30; D=h; C=1.191; for w in 20 21 22 23 1 2 4; do r $w $f 32 11.25; done
done
