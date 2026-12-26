#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > zombie_player_interest.h */
#ifndef ZOMBIE_PLAYER_INTEREST_H
#define ZOMBIE_PLAYER_INTEREST_H

#include "common.h"
#include "thing.h"

/* match: zombies' steps saw the last number as a byte; the function itself takes a whole number (enemy_ai.h). */
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, u8 b);

#endif
#endif
