# shot.sh name jump keys frames   (starts at once, no title)
OUT=$1 sh build.sh "-DJUMP=$2" "-DNOFOE=${NF:-gone=0xFFFFFFFF;setobjs()}" 2>&1 | grep -E "error"; mkdir -p /tmp/$1; rm -f /tmp/$1/*; /tmp/play/target/release/play build/$1.gba /tmp/$1 "$3" "$4"
