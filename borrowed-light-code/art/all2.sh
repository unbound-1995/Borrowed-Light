r(){ [ -s n/$1_$2.raw ] || ./renderg $1 $2 0 $4 $4 $5 $6 $7 n/$1_$2.raw $3 $8; }
for f in 0 1 6 7 2 3 4 5; do for w in 101 102 103 104; do r $w $f 24 128 $([ $w = 101 ] && echo 25 || echo 27) $([ $w = 101 ] && echo 2.2 || echo 2.12) 2 15; done; done
for w in $(seq 200 223); do case $w in 202|212) P=19;; 203) P=11;; 207) P=22;; 214|223) P=48;; 213|217) P=33;; 219|205) P=38;; 210) P=33;; 218|211) P=46;; 216) P=30;; *) P=24.6;; esac; C=$(python3 -c "print(round(28/.98/$P,3))"); r $w 0 16 64 $P $C 3 22.5; case $w in 213|214|221) r $w 1 16 64 $P $C 3 22.5;; esac; done
for w in 5 6 7 8 11 12 13; do for f in 0 2; do r $w $f 16 64 24.6 1.16 3 22.5; done; done
for f in $(seq 0 24); do r 0 $f 32 64 24.6 1.16 3 11.25; done
for f in 0 1 2 3 10 11 12 13 14 15 16; do r 1 $f 32 64 24.6 1.16 3 11.25; done
for f in 0 1 2 3 4 5 6 7 8 9 10 13 14 15 16; do r 2 $f 32 64 24.6 1.16 3 11.25; r 4 $f 32 64 24.6 1.16 3 11.25; done
for f in 0 1 2 3 4 5 6 7 8 9 10 12 13; do r 3 $f 32 64 24.6 1.16 3 11.25; done
for f in 0 1 2 3 4 6 7; do r 110 $f 32 64 24.6 1.16 3 11.25; done
for w in 111 112 113 114 115; do for f in 0 1 2 3 6 7; do r $w $f 24 64 24.6 1.16 3 15; done; done
for w in 9 10 14; do for f in 0 2 5 8 11 13 14; do r $w $f 24 64 24.6 1.16 3 15; done; done
echo ok > n/ok
