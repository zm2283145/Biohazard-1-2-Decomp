/* FILE 1 ONLY | game > enemies > thanatos > thanatos_7_f1.c */
/* Thanatos Tyrant (type 43). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

s16 func_00346C50(const f32 *a, const f32 *b);
extern u8 D_0023BF7C;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
typedef struct {
    u8 v[0x60];
} Rec60;
extern Rec60 D_0071A030[];
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s32 scen);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(Thing *t, void *b, s32 c, s16 d);
void func_006C4410(void);
void func_006050D0(Thing *t);
void PlayerFlag_Put(s32 flag, s32 a, s32 b);

extern s16 D_0023C000;
extern u8 D_0023BFF8;
extern s16 D_0023B2F0[4];
extern DrawObjFull *D_0023BFF4;
extern u8 D_00707BA0[][4];
extern u8 D_00707BE0[][4];
extern u8 D_00707BE3[];
extern u8 D_00707C20[][4];
extern u8 D_00707C23[];

s32 func_006C45B0(Thing *t);
s8 func_006C4A00(Thing *t);
s16 draw_signed_byte_row_value_divide_clock(u8 row);

/* Sets the turn rate (0x9A) and the frame count (0xC) needed to face point p. */
void func_006C1270(Thing *t, Vec3 *p, s16 rate) {
    Vec3 v = *p;
    u32 d;
    u32 cur;
    s32 step;

    d = (u16)func_00346C50(t->pos, &v.x);
    cur = (u16)t->rot[1];
    if (d < cur) {
        d += 0x10000;
    }
    d -= cur;
    /* @bug: turning back takes 0x10000 - d, not d - 0x8000, so the count is right only for a quarter turn. */
    if (d > 0x8000) {
        step = rate * D_0023BF7C;
        t->unk9A = -step;
        FIELD(t, s16, 0xC) = (d - 0x8000) / step;
    } else {
        step = rate * D_0023BF7C;
        t->unk9A = step;
        FIELD(t, s16, 0xC) = d / step;
    }
}

/* Maps the frame of motion 0xC8 (low byte, bits 0x7E, so the 0x8C case never comes up) to 0x18, 0x1A, 0x28 or 0x2A; 0
   for other frames or when the target is within 300 units, 1 in another motion. */
s32 func_006C21E0(Thing *t) {
    if (t->unkBD4 <= 300.0f) {
        return 0;
    }
    if ((u16)t->layers[0].frame == 0xC8) {
        switch ((u8)((u8)(u32)t->layers[0].unk0 & 0x7E)) {
        case 0x1A:
            return 0x2A;
        case 0x30:
            return 0x18;
        case 0x3E:
            return 0x1A;
        case 0x6C:
            return 0x28;
        case 0x8C:
            return 0x18;
        default:
            return 0;
        }
    }
    return 1;
}

/* Advances the record route of this actor's slot, samples its first route point and updates the actor's record
   position from the resolved descriptor with a random 0 to 7 variant. */
void func_006C31B0(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&D_0071A030[t->set]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&D_0071A030[t->set], seq);
    }
    sample_first_route_point_with_unrestricted_following_node_candidate(&pt, a, (s8)t->scenario);
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(t, b, 0x23, random_number(1) & 7);
}

/* Two-step timer tick (act[2] 0 and 1): sets a countdown, then calls func_006C4410 and func_006050D0 when it ends;
   runs the actor's animation and sets player flag 0x50 every frame. */
void func_006C3B20(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, s16, 0xC) = 0xB4 / D_0023BF7C;
        break;
    case 1:
        if (--FIELD(t, s16, 0xC) <= 0) {
            func_006C4410();
            func_006050D0(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Picks a new four-step action for the actor from the table row the dice choose and arms its wait, unless the actor's
   state check refuses. */
void func_006C44D0(Thing *t) {
    s32 i;

    if (func_006C45B0(t) == 0) {
        func_006C4A00(t);
        D_0023BFF8 = random_number(1) & 0xF;
        /* match: the index is copied in the condition; using the counter itself loads it again */
        for (D_0023C000 = 0; (i = D_0023C000) < 4; D_0023C000++) {
            t->act[i] = D_00707BA0[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->unkE = D_0023B2F0[random_number(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
    }
}

/* As func_006C44D0 for a three-step row: also copies the row's fourth byte into the actor and clears the last step. */
void func_006C4640(Thing *t) {
    s32 i;

    if (func_006C45B0(t) == 0) {
        D_0023BFF8 = random_number(1) & 0xF;
        for (D_0023C000 = 0; (i = D_0023C000) < 3; D_0023C000++) {
            t->act[i] = D_00707BE0[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkD65 = D_00707BE3[D_0023BFF8 * 4];
        t->unkE = D_0023B2F0[random_number(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
    }
}

/* As func_006C4640, also timing its next move from the actor's step row; for a player in danger (condition 2) step 2
   becomes step 1. */
void func_006C4730(Thing *t) {
    s32 i;

    if (func_006C45B0(t) == 0) {
        D_0023BFF8 = random_number(1) & 0xF;
        for (D_0023C000 = 0; (i = D_0023C000) < 3; D_0023C000++) {
            t->act[i] = D_00707C20[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->unkD65 = D_00707C23[D_0023BFF8 * 4];
        t->unkE = D_0023B2F0[random_number(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        t->unk12 = draw_signed_byte_row_value_divide_clock(t->unkC88);
        if (D_0023BFF4->unkB9B == 2 && t->act[1] == 2) {
            t->act[1] = 1;
        }
    }
}
