// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | online > game session > keeping players in step > enemy_messages.c */
/* Enemies online: finding the enemy a message is about (Enemy_FindActiveOfSet), whether this machine runs an enemy,
   and packing numbers into a message bit by bit. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "thing.h"
#include "enemy_update.h"

extern Thing gEnemyPool[50];            /* the enemies */
extern void (*D_006DC7E0[])(Thing *t);  /* per enemy type */

s32 get_first_room_owner(u16 room);

/* Finds the enemy of a set for a message about it: marks and returns it when it is in the loaded room and past action
   0; in another room it only takes the position the set gives. NULL when there is none.
   File 1 only. */
Thing *Enemy_FindActiveOfSet(EnemySet *set) {
    Thing *found;
    s8 i;
    Thing *t;

    if (gOptions.unk10[2] == 1) {
        return NULL;
    }
    if (set->obj == 0xFF) {
        return NULL;
    }
    found = NULL;
    for (i = 0; i < 50; i++) {
        t = &gEnemyPool[i];
        if (t->active != 0 && set->index == t->set) {
            found = t;
            break;
        }
    }
    if (found == NULL) {
        return NULL;
    }
    if (gOptions.room != set->room) {
        found->pos[0] = set->pos[0];
        found->pos[1] = set->pos[1];
        found->pos[2] = set->pos[2];
        return NULL;
    }
    if (found->act[0] == 0) {
        return NULL;
    }
    found->unkC98 = 1;
    return found;
}

/* Does nothing.
   File 1 only. */
void func_0060DE80(void) {
}

/* Does nothing.
   File 1 only. */
void Enemy_UnusedFrameHookOne(void) {
}

/* Does nothing.
   File 1 only. */
void Enemy_UnusedFrameHookTwo(void) {
}

/* Writes the low n bits (1 to 32) of a number into a byte stream from the given bit; the bit it ends at goes to an
   output and the end of the stream is returned.
   Both games. */
u8 *append_low_order_integer_bits(s32 v, u8 *p, s8 bit, s8 n, s8 *end) {
    s8 done;
    s8 pos;
    s8 k;

    if (p == NULL) {
        return p;
    }
    if (n <= 0 || n > 32) {
        return p;
    }
    pos = bit;
    if (pos < 0 || pos >= 8) {
        return p;
    }
    for (done = 0; done < n; done += k, v >>= k) {
        k = 8 - pos;
        if (k >= n - done) {
            k = n - done;
        }
        *p &= (1 << pos) - 1;
        *p |= (v & ((1 << k) - 1)) << pos;
        pos += k;
        if (pos >= 8) {
            p++;
            pos = 0;
        }
    }
    *end = pos;
    return p;
}

/* Reads n bits (1 to 32) from a byte stream from the given bit into a number; the bit it ends at goes to an output and
   the end of the stream is returned.
   Both games. */
u8 *read_low_order_integer_bits(s32 *out, u8 *p, s8 bit, s8 n, s8 *end) {
    s8 pos;
    s8 done;
    s8 k;
    s32 v;

    if (p == NULL) {
        return p;
    }
    if (n <= 0 || n > 32) {
        return p;
    }
    pos = bit;
    if (pos < 0 || pos >= 8) {
        return p;
    }
    v = 0;
    for (done = 0; done < n; done += k) {
        k = 8 - pos;
        if (k >= n - done) {
            k = n - done;
        }
        v &= (1 << done) - 1;
        v |= (((u32)*p >> pos) & ((1 << k) - 1)) << done;
        pos += k;
        if (pos >= 8) {
            p++;
            pos = 0;
        }
    }
    *out = v;
    *end = pos;
    return p;
}

/* Tells whether this machine runs the enemy: always when playing offline, online only when it owns the enemy's room.
   Both games. */
s32 Enemy_IsRunByThisMachine(Thing *t) {
    s32 p;

    if (is_session_submode_1_or_2() == 1) {
        p = get_first_room_owner(t->scenario);
        if (gGame.playerNo != p) {
            return 0;
        }
    }
    return 1;
}

/* Writes the three coordinates of a position as 18-bit integers into the bit stream.
   Both games. */
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end) {
    s8 b = bit;

    p = append_low_order_integer_bits(v[0], p, bit, 18, &b);
    p = append_low_order_integer_bits(v[1], p, b, 18, &b);
    p = append_low_order_integer_bits(v[2], p, b, 18, &b);
    *end = b;
    return p;
}

/* Reads three signed 18-bit integers from the bit stream; the pair of encode_float_xyz.
   Both games. */
u8 *decode_int_xyz(s32 *out, u8 *p, s8 bit, s8 *end) {
    s8 b = bit;
    s32 v;
    u16 i;

    for (i = 0; i < 3; i++) {
        p = read_low_order_integer_bits(&v, p, b, 18, &b);
        if (v & 0x20000) {
            v = (v & 0x3FFFF) | 0xFFFC0000;
        }
        *out++ = v;
    }
    *end = b;
    return p;
}

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/common_update_f2.c. */
/* Runs the handler that a per-type table holds for the enemy's type (File 2 has a table of its own). Which phase of
   the enemy's update it is is not known.
   File 1 only. */
void Enemy_RunKindHandler0(Thing *t) {
    D_006DC7E0[t->kind](t);
}

/* Tells whether flag 8 of the enemy's flags is clear; what the flag means is not known.
   Both games. */
s8 test_actor_c94_bit8_clear(Thing *t) {
    return !((t->enemyFlags & 8) != 0);
}
