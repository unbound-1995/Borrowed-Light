# Borrowed Light: assets, exactly as the game uses them
Copy the `build` folder next to `src` and `build.sh` from the code download, and `build.sh` has everything it needs
(change the `/home/claude/game` path in it first).

All of these are raw data with no headers, so picture and music apps won't open them directly.
- `x_*` heroes, people and enemies outdoors and in fights; `q_*` the same in rooms; `b_*` bosses
- `r_*` rooms (`t` picture, `k` and `m` depth, `w` where you can walk, `l` light, `p` colors)
- `l_*` open lands; `st_*` story pictures; `mp_*` maps and the Ledger (one byte a pixel); `ports` portraits
- `*_p.bin`, `spal.bin` colors, 16-bit GBA format
- `s_*.pcm` sound effects: signed 8-bit, mono, 26758 Hz
- other `.pcm`: music, packed to 4 bits (`audio/adpcm.c` in the code download is the packer)
