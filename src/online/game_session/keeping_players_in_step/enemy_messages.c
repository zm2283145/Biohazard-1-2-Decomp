// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | online > game session > keeping players in step > enemy_messages.c */
/* Enemies online: finding the enemy a message is about, who runs it, and packing numbers into a message bit by bit. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "thing.h"

extern Thing D_003FFCA0[50];            /* the enemies */
extern void (*D_006DC7E0[])(Thing *t);  /* per enemy type */

s32 get_first_room_owner(u16 room);
s32 is_session_submode_1_or_2(void);

/* The enemy of set, for a message about it: marked (unkC98) and returned when it is in the current room and past its
   start (action 0). In another room it only takes the place the set gives. NULL when there is none. */
Thing *resolve_active_entity_for_snapshot(EnemySet *set) {
    Thing *found;
    s8 i;
    Thing *t;

    if (D_00306590.unk10[2] == 1) {
        return NULL;
    }
    if (set->obj == 0xFF) {
        return NULL;
    }
    found = NULL;
    for (i = 0; i < 50; i++) {
        t = &D_003FFCA0[i];
        if (t->active != 0 && set->index == t->set) {
            found = t;
            break;
        }
    }
    if (found == NULL) {
        return NULL;
    }
    if (D_00306590.unk1C != set->room) {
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

/* Does nothing. */
void func_0060DE80(void) {
}

/* Empty function. */
void func_0060F2B0(void) {
}

/* Empty function. */
void func_0060F2C0(void) {
}

/* Writes the low n (1-32) bits of v into the byte stream at p from bit `bit` (0-7) on; the bit
   it ends at goes to *end. Returns where it ends. */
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

/* Reads n (1-32) bits from the byte stream at p from bit `bit` (0-7) on into *out; the bit it
   ends at goes to *end. Returns where it ends. */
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

/* Whether enemy t is ours to run: always offline, online when we own its room. */
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t) {
    s32 p;

    if (is_session_submode_1_or_2() == 1) {
        p = get_first_room_owner(t->scenario);
        if (D_0048BF60.unk1D != p) {
            return 0;
        }
    }
    return 1;
}

/* Writes v's three coordinates as 18-bit integers into the bit stream at p (append_low_order_integer_bits). */
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end) {
    s8 b = bit;

    p = append_low_order_integer_bits(v[0], p, bit, 18, &b);
    p = append_low_order_integer_bits(v[1], p, b, 18, &b);
    p = append_low_order_integer_bits(v[2], p, b, 18, &b);
    *end = b;
    return p;
}

/* Reads three signed 18-bit integers from the bit stream at p into out (read_low_order_integer_bits). */
u8 *decode_three_signed18bit_xyz_fields_to_integer_words_candidate(s32 *out, u8 *p, s8 bit, s8 *end) {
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
/* Runs the handler D_006DC7E0 holds for t's type. */
void dispatch_actor_snapshot_pose_policy(Thing *t) {
    D_006DC7E0[t->kind](t);
}

/* Whether flag 8 of enemy t is clear. */
s8 test_actor_c94_bit8_clear(Thing *t) {
    return !((t->unkC94 & 8) != 0);
}
