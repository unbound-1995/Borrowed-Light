// Borrowed Light. Everything here was made for this game.
#include "gba.h"
#include "scene.h"
#include "rpg.h"
#include "battle.h"
#include "field.h"
#include "story.h"
#include "menus.h"
#include "deeds.h"
static int sunleft(int i){ return !(sv.sun[landn]>>i&1); }
#include "main.h"
