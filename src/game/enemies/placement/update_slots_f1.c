/* FILE 1 ONLY | game > enemies > placement > update_slots_f1.c */
/* Room placement maps the enemy type to a slot in D_006D7110.
   Unlisted types use the default update in slot zero. */
#include "common.h"
#include "enemy_types.h"

s16 D_006D7040[62] = {
    [ENEMY_LICKER] = 1,
    [ENEMY_ZOMBIE] = 2,
    [ENEMY_DOG] = 3,
    [ENEMY_RAT] = 4,
    [ENEMY_CROW] = 5,
    [ENEMY_GIANT_BEE] = 6,
    [ENEMY_GIANT_SPIDER] = 7,
    [ENEMY_GIANT_MOTH] = 8,
    [ENEMY_CATERPILLAR] = 9,
    [ENEMY_CROWD] = 10,
    [ENEMY_QUEEN_LEECH] = 11,
    [ENEMY_REGIS_LICKER] = 12,
    [ENEMY_ALPHA_HUNTER] = 13,
    [ENEMY_GAMMA_HUNTER] = 14,
    [ENEMY_NEPTUNE] = 15,
    [ENEMY_LEECHMAN] = 16,
    [ENEMY_G_MUTANT] = 17,
    [30] = 18,
    [ENEMY_SCISSORTAIL] = 19,
    [ENEMY_LOW_DETAIL_ZOMBIE] = 20,
    [ENEMY_COCOON] = 21,
    [ENEMY_THANATOS] = 22,
    [52] = 23,
    [ENEMY_TENTACLE_TIP] = 24,
    [ENEMY_RUSTED_RODS] = 25,
    [58] = 26,
    [ENEMY_SEVERED_ARMS] = 27,
    [60] = 28,
    [ENEMY_TYPEWRITER] = 29,
};
