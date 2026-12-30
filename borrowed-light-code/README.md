# Borrowed Light: source code

Made by Unbound1995. Private: please don't put this in a public repository unless you want it public.

## Where to start reading
Everything is plain C, compiled as one program from `src/game.c`, which includes the rest.

| File | What is in it |
|---|---|
| `src/story.h` | The whole story: every line of dialogue, choice and scene |
| `src/deeds.h` | Forge, looks, notice boards, sunstones, prestige, side stories |
| `src/battle.h` | Turns, attacks, enemy and boss behaviour |
| `src/rpg.h` | Heroes, spells, traits, gear, levels, the save layout, dialogue box |
| `src/sky.h` | The star map (skill tree) |
| `src/grow.h` | How enemies grow with your level |
| `src/field.h` | Walking, doors, enemies on the map, people chatting |
| `src/menus.h` | Every menu, shops, settings, endings |
| `src/main.h` | Title, opening, main loop |
| `src/scene.h`, `room.h`, `land.h`, `ring.h` | Drawing: battles, rooms, open lands |
| `src/gba.h` | Screen, sound and memory basics |
| `src/areas.h`, `lands.h`, `rooms.h`, `sprites.h`, `font.h`, `sine.h` | Made by the tools below, not written by hand |

- `art/`: programs that model and draw the characters, rooms and lands, then pack them for the GBA
- `audio/`: programs that make the music and sound effects
- `tools/`: test and checking scripts

## Building
`build.sh` makes the .gba with `arm-none-eabi-gcc` and Python 3. It also needs the packed pictures and sound
in `build/d`. Run it from any directory with `sh borrowed-light-code/build.sh` after copying the packed `d` folder
from `borrowed-light-assets/build` into `borrowed-light-code/build`.

For a hosted test build, push to `main` or start the **Build test ROM** workflow from GitHub's Actions tab. Download the
`borrowed-light-test-rom` artifact from the finished run.
