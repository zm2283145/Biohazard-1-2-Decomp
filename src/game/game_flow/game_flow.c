/* BOTH GAMES | game > game flow > game_flow.c */
/* Game flow. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "talkcond.h"
#include "game.h"
#include "thing.h"
#include "job.h"
#include "camera.h"
#include "zone.h"
#include "vu0.h"

extern u16 D_003967D6[][30];
extern u8 D_0048C01A[];
extern s16 *D_006E3850[];
void func_00340560(f32 *out, const f32 *a, const f32 *b);
u16 random_number(s32 n);
void func_340560(f32 *a, f32 *b, f32 *c);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

/* An entry of D_003614F0 (0x78 bytes), the NPCs' records. */
typedef struct {
    u8 unk0[0x22];
    u16 flags; /* 0x22 */
    u8 unk24[0x78 - 0x24];
} NpcRecord;

extern NpcRecord D_003614F0[];

/* A random number from 0 to the limit the table holds for the difficulty, the row `base` and a room item of id 0x19E
   to 0x1A1; 0 for any other item. */
s32 random_content_value_by_difficulty(s16 base, u8 index) {
    u16 id = D_003967D6[index][0];
    s16 *table;
    s32 range;

    if (id < 0x19E || id > 0x1A1) {
        return 0;
    }
    table = D_006E3850[D_0048C01A[0] & 3];
    if ((u32)(id - 0x19E) >= 4) {
        return 0;
    }
    range = table[base + (id - 0x19E) * 8] + 1;
    return random_number(1) % range;
}

/* Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0 to 7),
   less than 500 away. Keeps the way there, the turn and whether it is more than 200 away. */
s32 prepare_short_saved_transform_reentry_delta_candidate(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            func_340560(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Starts action 1, step 8 without saving where it starts. */
void enter_actor_family_saved_transform_interpolation_state(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 8);
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* The same for a variant E actor with a saved target of kind 8, 9, 12 or 13; it does not note whether the place is
   more than 200 units away. */
s32 prepare_variant_e_delta(DrawObjFull *o) {
    SavedTargetThing *v = (SavedTargetThing *)o;
    s32 result = 0;
    f32 dist;

    if (v->hasSaved == 1) {
        u8 kind = v->savedKind;

        if (kind != 13 && kind != 12 && kind != 9 && kind != 8) {
            return 0;
        }
        func_00340560(v->toTarget, v->savedPos, o->unk38);
        dist = flvecCalcLength(v->toTarget);
        v->turnError = v->savedYaw - o->unk92;
        if (dist >= 500.0f) {
            return 0;
        }
        result = 1;
    }
    return result;
}

/* Starts action 1, step 0xD without saving where it starts. */
void enter_variant_e_saved_state_interpolation_without_initializer_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD);
}

/* Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (variant
   F: 0 to 8), less than 500 away. Keeps the way there, the turn and whether it is more than 200 away. */
s32 prepare_variant_f_saved_transform_interpolation_if_near_candidate(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (t->hasSaved == 1) {
        switch (t->savedKind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_340560(t->toTarget, t->savedPos, t->pos);
            d = flvecCalcLength(t->toTarget);
            t->turnError = t->savedYaw - t->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->farBand = 0;
            } else {
                t->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Starts action 1, step 9 without saving where it starts. */
void enter_variant_f_saved_transform_interpolation_without_initializer_candidate(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 9);
}

/* Flags the NPC's record, clears its script bytes, puts it in action 0 and, unless its status says otherwise, shows
   it. */
void initialize_actor_6d6de0_command_fields(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    r->flags |= 9;
    n->unkFD0[3] = 0;
    n->unkFD0[2] = 0;
    n->unkFD0[1] = 0;
    n->unkFD0[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->unkFB8[0] = 0;
    n->unkFB7 = 0;
    n->unkFCF = 1;
    if (!(n->unkBA0 & VER(0x80000, 0x8000000))) {
        if (n->unkFB7 != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 0;
        n->visible = 1;
    }
}

/* Flags the NPC's record, clears its script bytes and puts it in action 0. */
void initialize_actor_6ed9c0_record_flags(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    r->flags |= 9;
    n->unkFD0[3] = 0;
    n->unkFD0[2] = 0;
    n->unkFD0[1] = 0;
    n->unkFD0[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->unkFB8[0] = 0;
    n->unkFB7 = 0;
    n->unkFCF = 1;
}
