/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_f1.c */
/* Mutant shark Neptune (type 26). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

typedef struct {
    u8 pad0[0xCE4];
    s16 cool0;
    s16 cool1;
} CoolView;
extern Thing *D_0023BFAC;
extern void (*D_006FC480[])(Thing *t);
extern void (*D_006FC4A0[])(Thing *t);
typedef struct {
    s16 v[4];
} Rot4;
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void func_0069BBE0(Thing *t);
void func_00658630(Thing *t);
void *memset(void *, int, int);
void force_actor_6ce_height_minus_1280(u8 *o);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void forward_actor_6f18a0_transition_one(Thing *t);
extern void (*jtbl_006FC4C0[])(Thing *t);
extern void (*jtbl_006FC4D0[])(Thing *t);
extern u8 D_0023BF7C;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern s16 D_006FC5D4[];
extern s32 D_0048BF78[];
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s32 a);
void set_actor_6ce_descriptor_after_track_count_scan_candidate(f32 f, Thing *t, s32 a, s32 b, s32 c);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
void reset_actor_6ce_route_shape(Thing *t);
typedef struct {
    u8 pad0[0xCE4];
    s16 wait;
} TimerView;
extern void (*D_0023B0A0[2])(Thing *);
extern void (*jtbl_006FC4E0[])(Thing *);

extern Vec4f **D_006F4CE8[];
void func_006050D0(Thing *t);
void select_actor_6ce_primary_one_variant(Thing *t);

/* Runs a 6ce actor for one frame: clears its per-frame flags and speed, keeps its last position, picks its target,
   reacts to a hit, runs the handler for its action and counts down its two cooldowns. */
void func_0069A200(Thing *t) {
    t->unk54A = 0x18;
    if (t->unk4 == 0) {
        t->unk54A |= 5;
    }
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC37 = 0;
    t->unkC94 &= ~0x201;
    t->unkBA5 = 0x63;
    t->unkC82 = 0;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk4E4[2] = 0;
    t->unk4E4[1] = 0;
    t->unk4E4[0] = 0;
    FIELD(t, s8, 0xCE8) = 0;
    if ((D_0023BFAC = t->target) != NULL) {
        t->unkBD4 = Thing_GetPlayerDistance(t, D_0023BFAC->kind);
    }
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0);
    if (t->parts[75] != 0) {
        func_0069BBE0(t);
    }
    if (t->unk4 != 0) {
        D_006FC480[t->act[0]](t);
    } else {
        D_006FC4A0[t->act[0]](t);
    }
    if (t->unkC82 == 0) {
        func_00658630(t);
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
    force_actor_6ce_height_minus_1280((u8 *)t);
    if (((CoolView *)t)->cool0 > 0) {
        FIELD(t, s16, 0xCE4) = ((CoolView *)t)->cool0 - 1;
    } else {
        FIELD(t, s16, 0xCE4) = 0;
    }
    if (((CoolView *)t)->cool1 > 0) {
        FIELD(t, s16, 0xCE6) = ((CoolView *)t)->cool1 - 1;
    } else {
        FIELD(t, s16, 0xCE6) = 0;
    }
    enqueue_work_pointer_with_tags2_7(t);
    forward_actor_6f18a0_transition_one(t);
}

/* Runs the handler for the actor's current substate. */
void func_0069A620(Thing *t) {
    jtbl_006FC4C0[t->act[1]](t);
}

/* Sets two actor flags and runs the handler for its current substate. */
void func_0069AC90(Thing *t) {
    t->unkBA5 = 1;
    t->unk54A |= 0x4;
    jtbl_006FC4D0[t->act[1]](t);
}

/* Actor 6CE rise-and-drop sequence: act[2] steps the main motion (rise, hold, turn around, fall) while act[3] runs
   a second, shorter vertical step in parallel. */
void func_0069ACD0(Thing *t) {
    TimerView *tv = (TimerView *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x41;
    case 0:
        t->act[2] = 1;
        t->act[3] = 0;
        t->visible = 1;
        construct_actor_attached_type32_effect_unless_definition_excludes_candidate(t, 1);
        t->pos[1] = -1380.0f;
        if (D_006FC5D4[0] != (u16)t->layers[0].frame) {
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 0, 0xA, 0);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->pos[0] <= 500.0f)) {
            t->act[2]++;
            t->unk32 = 0xFF;
            t->act[3] = 2;
            t->pos[1] = -1280.0f;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 5, 0xA, 0);
        }
        break;
    case 2:
        t->unk32 = 0xFF;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, (D_0048BF78[0] & 1) + 2, 0xA, 0);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] ^= 0x8000;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 0, 0, 0);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[0] -= 1.0f;
        if (t->pos[0] < 250.0f) {
            t->act[2]++;
            FIELD(t, f32, 0xCDC) = -6.0f;
            t->unkD0 = 0.0f;
        }
        break;
    case 5:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[1] += FIELD(t, f32, 0xCDC);
        FIELD(t, f32, 0xC4) += t->unkD0;
        if (t->pos[1] <= -1380.0f) {
            reset_actor_6ce_route_shape(t);
            tv->wait = 0x78 / D_0023BF7C;
            tv->wait += (s16)(random_number(1) & 0x3F);
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        t->act[3]++;
        FIELD(t, f32, 0xCDC) = 10.0f;
        t->unkD0 = 0.0f;
        break;
    case 1:
        t->pos[1] += FIELD(t, f32, 0xCDC);
        FIELD(t, f32, 0xC4) += t->unkD0;
        if (!(t->pos[1] < -1280.0f)) {
            t->act[3]++;
            t->pos[1] = -1280.0f;
        }
        break;
    }
}

/* Copies the player's position into the actor and runs the handler for its substate. */
void func_0069B3E0(Thing *t) {
    *(Vec3 *)t->unkC44 = *(Vec3 *)D_0023BFAC->pos;
    D_0023B0A0[t->act[1]](t);
}

/* Flags the actor's slot and runs the handler for its substate. */
void func_0069B6D0(Thing *t) {

    D_0071A075[t->set * 0x60] |= 0x10;
    jtbl_006FC4E0[t->act[1]](t);
}

/* Resets the actor's shape and colour fields to the defaults of its variant and puts it in its first action. */
void reset_actor_6ce_route_shape(Thing *t) {
    Vec4f *q;

    func_006050D0(t);
    select_actor_6ce_primary_one_variant(t);
    t->unk1A8 = *(void **)0x23B0B8;
    t->unk1D8 = *(void **)0x23B0C0;
    q = D_006F4CE8[0][t->unk4];
    t->unkC70 = *q;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
}
