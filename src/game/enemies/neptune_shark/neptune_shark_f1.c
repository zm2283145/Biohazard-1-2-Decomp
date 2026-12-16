/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_f1.c */
/* Mutant shark Neptune (type 26). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "neptune_shark.h"

typedef struct {
    u8 pad0[0xCE4];
    s16 cool0;
    s16 cool1;
} CoolView;
extern void (*D_006FC480[])(Thing *t);
extern void (*D_006FC4A0[])(Thing *t);
typedef struct {
    s16 v[4];
} Rot4;
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void func_00658630(Thing *t);
void *memset(void *, int, int);
void force_actor_6ce_height_minus_1280(u8 *o);
extern void (*jtbl_006FC4C0[])(Thing *t);
extern void (*jtbl_006FC4D0[])(Thing *t);
extern u8 D_0023BF7C;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern s16 D_006FC5D4[];
extern s32 D_0048BF78[];
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s32 a);
void set_actor_6ce_descriptor_after_track_count_scan_candidate(f32 f, Thing *t, s32 a, s32 b, s32 c);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
typedef struct {
    u8 pad0[0xCE4];
    s16 wait;
} TimerView;
extern void (*D_0023B0A0[2])(Thing *);
extern void (*jtbl_006FC4E0[])(Thing *);

extern Vec4f **D_006F4CE8[];
void func_006050D0(Thing *t);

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

typedef struct {
    u8 pad0[0xCE8];
    s8 grabbed;
} NeptuneGrabView;

extern DrawObjFull D_00476DD0[];
/* match: declared s32 so the call site tests $v0 without s8 sign-extension shifts */
s32 Thing_Notices(Thing *t, void *p, u32 range, s32 a, f32 far);

/* Sets up Neptune's target, collision spheres, shadow, water height (-1280) and turn speeds, or its floating corpse
   pose when already dead. */
void Neptune_Init(Thing *t) {
    DrawObjFull *p;
    Vec4f *q;

    p = &D_00476DD0[find_first_active_player_index_from_actor_bb6_slot_list_candidate(t)];
    D_0023BFAC = (Thing *)p;
    t->target = p;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    select_actor_6ce_primary_one_variant(t);
    t->visible = 1;
    t->castsShadow = 0;
    t->enemyFlags |= 0x201;
    set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 0, 0, 0);
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->unkC82 = 0;
    t->unkCE6 = 0;
    t->enemyFlags = 0;
    t->nextNode = 0;
    t->node = 0;
    t->targetIndex = 0;
    t->maxHp = t->hp;
    for (D_0023BFB0 = 0; D_0023BFB0 < t->anims->per; D_0023BFB0++) {
        t->motionTracks[D_0023BFB0].unk1B = 0;
    }
    t->shadowDef = D_0023B0B8[0];
    t->hitShape = D_0023B0C0[0];
    q = D_006F4CE8[0][t->unk4];
    t->unkC70 = *q;
    *(Vec4f *)t->sphere = t->unkC70;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->pos[1] = -1280.0f;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 4;
    t->lookBone = 4;
    t->turnSpeed = 0x100;
    t->turnSpeed2 = 0x180;
    construct_actor_attached_type32_effect_unless_definition_excludes_candidate(t, 1);
    if (t->hp <= 0) {
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 2;
        t->act[3] = 99;
        t->noFloor = 1;
        t->pos[1] += 20.0f;
        t->shadowDef = NULL;
        set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 15, 10, 0);
    }
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
}

/* Action 2, steps 1 and 2: dives with motion 6, surfaces 400 units from its target to lunge with motion 7, and either
   bites the grabbed victim (motion 8) or recovers (motion 9). */
void Neptune_LungeAndBite(Thing *t) {
    NeptuneGrabView *gv = (NeptuneGrabView *)t;
    Angles16 ang;
    f32 v[3];
    f32 out[3];
    f32 ref[3];

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->tellOthers = 0x41;
        /* fall through */
    case 0:
        t->act[2]++;
        t->act[3] = 0;
        t->grabAnswer = 0;
        set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 6, 10, 0);
        t->unkC70 = *D_006F4CE8[0][0];
        *(Vec4f *)t->sphere = t->unkC70;
        *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            ref[0] = 1700.0f;
            ref[1] = -1280.0f;
            ref[2] = 6800.0f;
            func_00346CD0(&ang.x, D_0023BFAC->pos, ref);
            v[2] = 400.0f;
            v[0] = 0.0f;
            v[1] = 0.0f;
            rotate_xyz_by_three_packed_signed16_angles_candidate(ang, v, out);
            t->pos[0] = D_0023BFAC->pos[0] + out[0];
            t->pos[2] = D_0023BFAC->pos[2] + out[2];
            func_00346CD0(&ang.x, t->pos, D_0023BFAC->pos);
            t->rot[1] = ang.y;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 7, 10, 0);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->grabAnswer == 1) {
                t->noHitTimer = 0xFF;
                t->act[2]++;
                ((Thing *)t->found)->grabAnswer = 0x62;
                set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 8, 0, 0);
                clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            } else {
                t->act[2] = 4;
                set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 9, 10, 0);
                clear_active_byte_zero_for_both_actor_animation_track_banks(t);
                return;
            }
        }
        break;
    case 3:
        t->noHitTimer = 0xFF;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 9, 10, 0);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        }
        break;
    case 4:
        t->noHitTimer = 0xFF;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            reset_actor_6ce_route_shape(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (t->grabAnswer == 1) {
            t->act[3] = 1;
            if (Thing_TakeCandidateTarget(t) != 0) {
                t->act[3] = 2;
                gv->grabbed = 1;
            }
        }
        break;
    case 1:
        break;
    case 2:
        gv->grabbed = 1;
        break;
    }
}

/* Action 5, step 1: swims toward its goal, turning around when the goal is behind it, and switches to attack when it
   spots the target within 500 units. */
void Neptune_SwimAndSpotTarget(Thing *t) {
    if (!(func_0069ABF0(t) & 0xFF)) {
        reset_actor_6ce_route_shape(t);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (t->unkCE4 == 0 && Thing_IsInView(t, t->goalPos, 0x6388) == 0) {
            t->act[2] = 2;
            t->unkCE4 = 240 / D_0023BF7C;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, (D_0048BF78[0] & 1) + 2, 10, 0);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        if (D_006FC5D4[0] != t->motionTracks[0].motion) {
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 0, 10, 0);
        }
        break;
    case 1:
        if (t->unkCE4 == 0 && Thing_IsInView(t, t->goalPos, 0x6388) == 0) {
            t->act[2] = 2;
            t->unkCE4 = 240 / D_0023BF7C;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, (D_0048BF78[0] & 1) + 2, 10, 0);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) != 0 &&
            Thing_Notices(t, D_0023BFAC, 0x5550, 0, 500.0f) != 0) {
            select_actor_6ce_variant_primary_one(t);
            return;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 0, 0, 0);
            return;
        }
        return;
    }
    if (t->targetHidden != 0) {
        t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                                    t, (SeePos *)t->goalPos, t->turnSpeed2, 0x1FFE, 0);
    } else {
        t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                                    t, (SeePos *)t->goalPos, t->turnSpeed, 0x6AA4, 1);
    }
}
