/* BOTH GAMES | game > enemies > targeting > hit_effects.c */
/* The hit kind selects a handler. All nonzero kinds use the same one. */
#include "enemy_hit.h"

void (*gHitEffects[])(Thing *t, u8 enemyType) = {
    Enemy_NoHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect, Enemy_ShowHitEffect, Enemy_ShowHitEffect,
    Enemy_ShowHitEffect,
};
