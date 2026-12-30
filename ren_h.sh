cd /home/claude/game/art; export MAT=1
r(){ [ -s $D/$1_$2.raw.mat ] || ./renderl $1 $2 0 64 64 24.6 $C 3 $D/$1_$2.raw $3 $4; }
for w in 20 21 22 23 1 2 4; do PIT=.17 ./renderl $w 0 23 32 32 85 1.65 4 hp/$w.raw; done; PIT=.17 ./renderl 110 0 23 32 32 45 1.2 4 hp/110.raw
export PIT=.62 BARE=1; D=b; C=1.399
for f in 0 1 2 3 11 13 14 17 18 19 20 21 22 23 24; do for w in 20 21 22 23; do r $w $f 16 22.5; done; done
for w in 1 2 4 15; do for f in 0 2 17 19 21 23; do r $w $f 8 45; done; done
for f in 0 1 2; do r 110 $f 8 45; done
unset BARE; export PIT=.30; D=h; C=1.191
for f in $(seq 0 24); do for w in 20 21 22 23; do r $w $f 32 11.25; done; done
for f in 0 1 2 3 10 11 12 13 14 15 16 17 19 21 23; do r 1 $f 32 11.25; done
for f in 0 1 2 3 4 5 6 7 8 9 10 13 14 15 16 17 19 21 23; do r 2 $f 32 11.25; r 4 $f 32 11.25; done
for f in 0 1 2 3 4 6 7; do r 110 $f 32 11.25; done
for f in $(seq 25 32); do for w in 20 21 22 23; do D=b C=1.399 PIT=.62 BARE=1 r $w $f 16 22.5; D=h C=1.191 PIT=.30 r $w $f 32 11.25; done; for w in 1 2 4; do D=b C=1.399 PIT=.62 BARE=1 r $w $f 8 45; D=h C=1.191 PIT=.30 r $w $f 32 11.25; done; done
echo ok > h/ok
