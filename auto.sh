# auto.sh name seed choices class frames shots
OUT=$1 sh build.sh -DAUTO=$2 -DCHOICES=$3 -DCLASS=$4 $X 2>&1 | grep -E "error"; mkdir -p /tmp/$1; rm -f /tmp/$1/*; /tmp/play/target/release/play build/$1.gba /tmp/$1 "" "$6 $5"; python3 full.py /tmp/$1/save.bin
