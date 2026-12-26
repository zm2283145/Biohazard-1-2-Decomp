#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > enemy_pack_interest_f2.h */
#ifndef ENEMY_PACK_INTEREST_F2_H
#define ENEMY_PACK_INTEREST_F2_H

#include "common.h"

/* An enemy, as far as its interest in the players and the computer characters. */
typedef struct {
    u8 unk0[0xC00];
    s16 interest[2][10];    /* 0xC00 */
    u8 unkC28[0xC3C - 0xC28];
    u8 knowsPlayers;        /* 0xC3C */
    u8 knowsNpcs;           /* 0xC3D */
} InterestedEnemy;

void Enemy_PackTopInterests(InterestedEnemy *o, u16 *out);

#endif
#endif
