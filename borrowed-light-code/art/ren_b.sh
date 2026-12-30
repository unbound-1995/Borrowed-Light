cd /home/claude/game/art; export PIT=.62 BARE=1; mkdir -p b
r(){ ./renderl $1 $2 0 64 64 24.6 1.399 3 b/$1_$2.raw $3 $4; }
for f in 0 1 2 3 11 13 14 17 18 19 20 21 22 23 24; do for w in 20 21 22 23; do r $w $f 16 22.5; done; done
for w in 1 2 4 15; do for f in 0 2 17 19 21 23; do r $w $f 8 45; done; done
