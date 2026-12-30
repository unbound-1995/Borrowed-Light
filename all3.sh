cd /home/claude/game/art
r(){ [ -s $D/$1_$2.raw ] || ./renderg $1 $2 0 $4 $4 $5 $6 $7 $D/$1_$2.raw $3 $8; }
# the room set, seen from higher up
export PIT=.62; D=q; C=1.399
for f in 0 1 2 3 11 13 14 17 18 19 20 21 22 23 24; do for w in 20 21 22 23; do r $w $f 16 64 24.6 $C 3 22.5; done; done
for w in 1 2 3 4 5 6 7 8 9 10 11 12 13 14; do for f in 0 2 17 19 21 23; do r $w $f 8 64 24.6 $C 3 45; done; done
for w in 110 111 112 113 114 115; do for f in 0 1 2; do r $w $f 8 64 24.6 $C 3 45; done; done
for p in "213 33 1.043" "214 48 .717" "223 48 .717" "211 40 .86"; do set -- $p; for f in 0 1; do r $1 $f 1 64 $2 $3 4 0; done; done
# the open land and battles
export PIT=.30; D=m; H=1.191
for f in $(seq 0 24); do for w in 20 21 22 23; do r $w $f 32 64 24.6 $H 3 11.25; done; done
for f in 0 1 2 3 10 11 12 13 14 15 16 17 19 21 23; do r 1 $f 32 64 24.6 $H 3 11.25; done
for f in 0 1 2 3 4 5 6 7 8 9 10 13 14 15 16 17 19 21 23; do r 2 $f 32 64 24.6 $H 3 11.25; r 4 $f 32 64 24.6 $H 3 11.25; done
for f in 0 1 2 3 4 5 6 7 8 9 10 12 13; do r 3 $f 32 64 24.6 $H 3 11.25; done
for f in 0 1 2 3 4 6 7; do r 110 $f 32 64 24.6 $H 3 11.25; done
for w in 111 112 113 114 115; do for f in 0 1 2 3 6 7; do r $w $f 24 64 24.6 $H 3 15; done; done
for w in 9 10 14; do for f in 0 2 5 8 13 14; do r $w $f 24 64 24.6 $H 3 15; done; done
for w in 6 7 8; do for f in 0 2; do r $w $f 16 64 24.6 $H 3 22.5; done; done
for f in 0 1 6 7 2 3 4 5; do for w in 101 102 103 104; do r $w $f 24 128 25 2.28 2 15; done; done
for f in 0 2 5 7 8 11 13 15; do  r 100 $f 24 128 22.6 2.594 2 15; done
for w in 202 203 205 207 208 210 212 213 214 218 222 223 216 219 220 200; do case $w in 202|212) P=19;; 203) P=11;; 207) P=22;; 214|223) P=48;; 213) P=33;; 219|205) P=38;; 210) P=33;; 218) P=46;; 216) P=30;; *) P=24.6;; esac; C=$(python3 -c "print(round(28/.955/$P,3))"); r $w 0 16 64 $P $C 3 22.5; case $w in 213|214) r $w 1 16 64 $P $C 3 22.5;; esac; done
echo ok > m/ok
