P="22.6 2.53 3"
for f in 0 1 2 3; do ./renderg 9 $f 0 128 128 $P r/9_$f.raw 48 7.5; done
H="24.6 1.16 4"
for f in 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16; do ./renderg 0 $f 0 64 64 $H r/0_$f.raw 48 7.5; done
for f in 0 1 2 3 10 11 12 13 14 15 16; do ./renderg 1 $f 0 64 64 $H r/1_$f.raw 48 7.5; done
for f in 0 1 2 3 4 5 6 7 8 9 10 13 14 15 16; do ./renderg 2 $f 0 64 64 $H r/2_$f.raw 48 7.5; done
for f in 0 1 2 3 4 5 6 7 8 9 10 12 13; do ./renderg 3 $f 0 64 64 $H r/3_$f.raw 48 7.5; done
for f in 4 5 6 7 8 9 10 11 12 13 14 15 ; do ./renderg 9 $f 0 128 128 $P r/9_$f.raw 24 15; done
echo done > r/ok
