/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_f1.c */
/* Mutant shark Neptune (type 26). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "neptune_shark.h"

void *memset(void *, int, int);
extern u8 gFrameStep;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern s16 D_006FC5D4[];
extern s32 D_0048BF78[];
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s32 a);
void set_actor_6ce_descriptor_after_track_count_scan_candidate(f32 f, Thing *t, s32 a, s32 b, s32 c);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);

extern Vec4f **D_006F4CE8[];

typedef struct {
    u8 pad0[VER(0xCE8, 0xCE8)];
    s8 grabbed;
} NeptuneGrabView;

extern DrawObjFull gPlayers[];
/* match: declared s32 so the call site tests $v0 without s8 sign-extension shifts */
s32 Thing_Notices(Thing *t, void *p, u32 range, s32 a, f32 far);

/* Sets up Neptune's target, collision spheres, shadow, water height (-1280) and turn speeds, or its floating corpse
   pose when already dead.
   File 1 only. */
void Neptune_Init(Thing *t) {
    DrawObjFull *p;
    Vec4f *q;

    p = &gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    D_0023BFAC = (Thing *)p;
    t->target = p;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    Neptune_StartIdleAction(t);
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
   bites the grabbed victim (motion 8) or recovers (motion 9).
   File 1 only. */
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
            Geom_PitchAndHeadingTo(&ang.x, D_0023BFAC->pos, ref);
            v[2] = 400.0f;
            v[0] = 0.0f;
            v[1] = 0.0f;
            rotate_xyz_by_three_packed_signed16_angles_candidate(ang, v, out);
            t->pos[0] = D_0023BFAC->pos[0] + out[0];
            t->pos[2] = D_0023BFAC->pos[2] + out[2];
            Geom_PitchAndHeadingTo(&ang.x, t->pos, D_0023BFAC->pos);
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
            Neptune_ResetForNextAttack(t);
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
   spots the target within 500 units.
   File 1 only. */
void Neptune_SwimAndSpotTarget(Thing *t) {
    if (!(Neptune_TargetPlayerInAction21(t) & 0xFF)) {
        Neptune_ResetForNextAttack(t);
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
            t->unkCE4 = 240 / gFrameStep;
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
            t->unkCE4 = 240 / gFrameStep;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, (D_0048BF78[0] & 1) + 2, 10, 0);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (Enemy_IsRunByThisMachine(t) != 0 &&
            Thing_Notices(t, D_0023BFAC, 0x5550, 0, 500.0f) != 0) {
            Neptune_StartIdleOrAttackAction(t);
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

extern s16 D_0023B0A8[4];
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);

/* Action 1, steps 1 to 3: swims from route node to route node. It starts its attack once it has a target, turns
   around when its next node is out of view, and picks the next node when it comes within 150 units.
   File 1 only. */
void Neptune_SwimRoute(Thing *t) {
    f32 dist;
    f32 dx;
    f32 dz;

    if (Neptune_TargetPlayerInAction21(t)) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
        t->timer1 = D_0023B0A8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->tellOthers = 0x3B;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (D_006FC5D4[0] != t->motionTracks[0].motion) {
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 0, 10, 0);
        }
        break;
    case 1:
        dx = t->goalPos[0] - t->pos[0];
        dz = t->goalPos[2] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (t->unkCE4 == 0 && Thing_IsInView(t, t->goalPos, 0x6388) == 0) {
            t->act[2] = 3;
            t->unkCE4 = 240 / gFrameStep;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, (D_0048BF78[0] & 1) + 2, 10, 0);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            break;
        }
        if (dist <= 150.0f) {
            t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
        }
        if (t->targetHidden != 0) {
            t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                                        t, (SeePos *)t->goalPos, 0x2D8, 0x3FFC, 0);
        } else {
            t->rot[1] = t->rot[1] + (s16)periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                                        t, (SeePos *)t->goalPos, 0x16C, 0x3FFC, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            Neptune_ResetForNextAttack(t);
        }
        return;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2] = 1;
            t->timer0 = 6 / gFrameStep;
            t->rot[1] ^= 0x8000;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 0, 0, 0);
        }
        break;
    }
}
