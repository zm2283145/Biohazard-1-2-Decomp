// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > enemy_pack_interest_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 tells the other machines whom an enemy is after. */

#include "common.h"
#include "enemy_pack_interest_f2.h"

/* The part of an interest that is sent.
   match: the number goes through 16 bits.
   File 2 only. */
static inline s32 get_sent_interest(s32 v) {
    return (u16)v & 0x1FF0;
}

/* Picks the four targets the enemy wants most, players and computer characters, writes them to `out` as (interest,
   kind, number) in one number each, and forgets the others.
   File 2 only. */
void Enemy_PackTopInterests(InterestedEnemy *o, u16 *out) {
    s16 i;
    s16 k;
    s16 m;
    u16 value[4];
    u16 kind[4];
    u16 id[4];
    u16 *p = out;

    for (i = 0; i < 4; i++, p++) {
        *p = 0;
        value[i] = 0;
        kind[i] = 0;
        id[i] = 0;
    }
    if (o->knowsPlayers) {
        for (i = 0; i < 4; i++) {
            if (o->interest[0][i] != 0) {
                for (k = 0; k < 4; k++) {
                    if (!(value[k] > o->interest[0][i])) {
                        for (m = 3; k < m; m--) {
                            value[m] = value[m - 1];
                            kind[m] = kind[m - 1];
                            id[m] = id[m - 1];
                        }
                        value[k] = o->interest[0][i];
                        kind[k] = 0;
                        id[k] = i;
                        break;
                    }
                }
            }
        }
    }
    if (o->knowsNpcs) {
        for (i = 0; i < 10; i++) {
            if (o->interest[1][i] != 0) {
                for (k = 0; k < 4; k++) {
                    if (!(value[k] > o->interest[1][i])) {
                        for (m = 3; k < m; m--) {
                            value[m] = value[m - 1];
                            kind[m] = kind[m - 1];
                            id[m] = id[m - 1];
                        }
                        value[k] = o->interest[1][i];
                        kind[k] = 1;
                        id[k] = i;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < 10; i++) {
        o->interest[0][i] = 0;
        o->interest[1][i] = 0;
    }
    for (i = 0; i < 4; ++i, ++out) {
        if (value[i] != 0) {
            o->interest[kind[i]][id[i]] = get_sent_interest(value[i]);
            value[i] &= 0x1FF0;
            value[i] |= id[i];
            kind[i] <<= 13;
            value[i] |= kind[i];
            *out = value[i];
        }
    }
}
