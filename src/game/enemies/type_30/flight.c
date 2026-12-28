/* BOTH GAMES | game > enemies > type 30 > flight.c */
/* Type 30. Flight, attachment to the target and reactions to a hit. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "enemy_type30.h"

#ifdef VERSION_F2
#define configure_all_animation_tracks_from_category_motion_descriptor_candidate func_0057CC60
#endif

extern void *D_0023AC38[];
extern void *D_0023AC3C[];
extern ThingVec4 *D_0023AC40[];
extern u8 gEnemySetTimer[];
extern f32 D_00239E14;
extern f32 kTwoPi;

typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 entered;
    u8 padC2C[VER(0xC40 - 0xC2C, 0xC5C - 0xC49)];
    f32 rate;
    u8 padC44[VER(0xD00 - 0xC44, 0xD18 - 0xC60)];
    Vec3 velocity;
    u8 targetKindPlusOne;
    u8 slot;
} FlightView;

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;

extern Row60 D_0071A05A[];
extern Row60 gEnemySetsDead[];

void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void flvecRotY(f32 *v, f32 angle);
void Enemy_ForgetTargets(Enemy *t);
void Enemy30_SetStepTimers(Enemy *t);
f32 read_category_resource_float_at_bba_index(Enemy *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Enemy *t, s16 motion, f32 start, f32 blend);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Enemy *t, s32 motion);
void initialize_variant_f_vertical_flight_count_from_height_candidate_005DDCD0(Enemy *t, f32 height, f32 speed);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Enemy *t, s32 action);
s8 tick_actor_animation_tracks_candidate(Enemy *t, f32 speed);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(Enemy *t, s32 action, s32 step);

Vec3 D_006DAD50 = { 0.0f, 0.0f, 10.0f };

/* Type30_LeapAtTarget picks a distance and height, then aims for the third offset. */
Vec3 D_006DAD70 = { 100.0f, 200.0f, 300.0f };

Vec3 D_006DAD80 = { 100.0f, 150.0f, 150.0f };

Vec3 D_006DAD90 = { 0.0f, 17.0f, 13.0f };

Vec3 D_006DADA0 = { 0.0f, 0.0f, 2.0f };

Vec3 D_006DADB0 = { 0.0f, 0.0f, 10.0f };

Vec3 D_006DADC0 = { 0.0f, 0.0f, 10.0f };

Vec3 D_006DADD0 = { 0.0f, 0.0f, -10.0f };

/* Both games. */
static inline void set_category_scale(Enemy *t) {
    f32 scale = read_category_resource_float_at_bba_index(t);

    t->scale[2] = scale;
    t->scale[1] = scale;
    t->scale[0] = scale;
}

/* Start hidden unless the record already has a saved action.
   File 2 only. */
#ifdef VERSION_F2
void initialize_actor_60bd20(Enemy *t) {
    FlightView *v = (FlightView *)t;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023AC38[0];
    t->unk1D8 = D_0023AC3C[0];
    t->unkC70 = *D_0023AC40[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 3;
    t->unk552 = 0xB;
    FIELD(t, u8, VER(0xCE8, 0xD00)) = 0;
    FIELD(t, u8, VER(0xCFC, 0xD14)) = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    v->targetKindPlusOne = 0;
    v->slot = 0;
    gEnemySetTimer[t->set] = 0xFF;
    set_category_scale(t);
    t->unkC27 = 0;
    if (v->entered != 0) {
        t->act[0] = 1;
        t->act[1] = 1;
        v->entered = 1;
    } else {
        t->act[0] = 5;
        t->act[1] = 0;
        v->entered = 0;
        t->visible = 0;
    }
    configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy_ForgetTargets(t);
    Enemy30_SetStepTimers(t);
    t->unkC36 = 1;
}
#endif

/* The height above the landing threshold and then the playback rate share a field.
   Both games. */
static inline void set_flight_rate(Enemy *t, FlightView *v) {
    f32 height;

    height = t->pos[1] - (25.0f + t->unk170);
    v->rate = height;
    if (height <= D_00239E14) {
        v->rate = D_00239E14;
    }
    initialize_variant_f_vertical_flight_count_from_height_candidate_005DDCD0(t, v->rate, 10.0f);
    if (t->timer1 > 0) {
        v->rate = FIELD(t, f32, 0x1E8) / (f32)t->timer1;
    } else {
        v->rate = 1.0f;
    }
}

/* Both games. */
static inline void start_flight(Enemy *t, FlightView *v, Vec3 *step) {
    flvecRotY(&step->x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    v->velocity.x = step->x;
    v->velocity.z = step->z;
}

/* Both games. */
static inline void reset_flight_record(Enemy *t, FlightView *v) {
    t->visible = 1;
    set_category_scale(t);
    t->hp = t->maxHp;
    t->unkC2E = 0;
    gEnemySetsDead[t->set].v = 0;
    v->entered = 1;
    D_0071A05A[t->set].v = 1;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
}

/* Both games. */
static inline void move_in_flight(Enemy *t, FlightView *v) {
    v->velocity.y -= t->unkD0;
    func_003404F0(t->pos, t->pos, &v->velocity.x);
}

/* Use the flight time to set the playback rate, then switch to motion 7 on landing.
   Both games. */
void Type30_BallisticEntry(Enemy *t) {
    FlightView *v = (FlightView *)t;
    Vec3 step = D_006DAD50;

    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 6);
        start_flight(t, v, &step);
        set_flight_rate(t, v);
        reset_flight_record(t, v);
        break;
    case 1:
        move_in_flight(t, v);
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 7);
        } else {
            tick_actor_animation_tracks_candidate(t, v->rate);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 1, 1);
        }
        break;
    }
}

extern Vec3 D_006DADC0;

void attach_contact_descriptor_from_three_banks_to_owner_packet(Enemy *t, u8 id, s32 mode);
s32 Enemy_HasTouchedCharacter(Enemy *t);
s32 Type30_PickFreeSlot(Enemy *t);

/* Try to attach to the target during the jump. If no slot opens up, finish the landing instead.
   Both games. */
void Type30_JumpAndAttach(Enemy *t) {
    FlightView *v = (FlightView *)t;
    Vec3 step = D_006DADC0;

    if (!t->target) {
        return;
    }
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->contactFlags &= 0xFE;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 6);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x15, 1);
        start_flight(t, v, &step);
        set_flight_rate(t, v);
        reset_flight_record(t, v);
        break;
    case 1:
        move_in_flight(t, v);
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            t->contactFlags |= 1;
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 7);
        } else {
            if ((s8)Enemy_HasTouchedCharacter(t) &&
                (s8)Type30_PickFreeSlot(t)) {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 2, 1);
            }
            tick_actor_animation_tracks_candidate(t, v->rate);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 1, 4);
        }
        break;
    }
}

extern Vec3 D_006DADA0;
extern Vec3 D_006DADB0;

void activate_actor_animation_track_banks(Enemy *t);
void func_005DDFB0(Enemy *t);
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(Enemy *t);
u8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(Enemy *t);

/* Both games. */
static inline void update_attachment(Enemy *t, Enemy *target) {
    if ((u8)test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(target)) {
        t->act[2]++;
    } else if (target->act[0] == 3 && target->act[1] == 0x41) {
        t->hp = 0;
        save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 3, 2);
        t->act[2] = 10;
        FIELD(t, Enemy *, 0x11C) = target;
    } else if (FIELD(target, u8, VER(0x54F, 0x54B)) == 0xA0 ||
               (FIELD(target, u8, VER(0x54F, 0x54B)) == 0x90 && target->hitStrength == 2)) {
        t->act[2]++;
    } else if (t->timer0 < 0) {
        t->act[2]++;
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->timer1 < 0) {
            t->act[2]++;
        } else if (t->timer1 % 5 == 0) {
            t->contactFlags &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x14, 1);
        }
    }
    t->timer0 -= calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(target);
    func_005DDFB0(t);
}

/* The last action byte packs the attachment in two nibbles. Turn away before jumping off.
   Both games. */
void Type30_LatchAndRelease(Enemy *t) {
    FlightView *v = (FlightView *)t;
    Vec3 step = D_006DADA0;
    Vec3 offset = D_006DADB0;
    Enemy *target = t->target;

    if (!target) {
        return;
    }
    if (t->act[2] < 2) {
        t->unk54A |= 1;
    }
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 8);
        activate_actor_animation_track_banks(t);
        t->timer1 = 10;
        t->timer0 = 25;
        v->targetKindPlusOne = (t->act[3] >> 4) & 0xF;
        v->slot = t->act[3] & 0xF;
        func_005DDFB0(t);
        break;
    case 1:
        update_attachment(t, target);
        break;
    case 2:
        t->act[2]++;
        t->rot[1] += 0x8000;
        t->rot[0] = 0;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 6);
        flvecRotY(&offset.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] -= offset.x;
        t->pos[2] -= offset.z;
        t->contactFlags |= 1;
        start_flight(t, v, &step);
        v->targetKindPlusOne = 0;
        v->slot = 0;
        set_flight_rate(t, v);
        break;
    case 3:
        move_in_flight(t, v);
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 7);
        } else {
            tick_actor_animation_tracks_candidate(t, v->rate);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 1, 4);
            } else {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 6);
            }
        }
        break;
    }
}

typedef struct {
    s32 bone;
    Vec3 offset;
} Attachment;

#ifdef VERSION_F2
s32 test_actor_and_related_flag176_bit_zero_candidate(Enemy *t);
#endif

typedef struct {
    u8 pad0[0x820];
    FlBone *bones[0x200 / sizeof(FlBone *)];
} BoneView;

/* Bone and local offset of each slot on the target. */
Attachment gType30AttachSlots[10] = {
    { 11, { -15.0f,   0.0f,  30.0f } },
    { 11, {  15.0f,   0.0f,  30.0f } },
    { 10, {   0.0f,   0.0f,  35.0f } },
    { 11, { -15.0f,   0.0f, -30.0f } },
    { 11, {  15.0f,   0.0f, -30.0f } },
    { 10, {   0.0f,   0.0f, -35.0f } },
    {  7, {   0.0f,   0.0f, -30.0f } },
    {  4, {   0.0f,   0.0f, -30.0f } },
    {  8, {   0.0f,   0.0f, -30.0f } },
    {  5, {   0.0f,   0.0f, -30.0f } },
};

extern Enemy *gEnemyList;
f32 flvecCalcDistance(const f32 *a, const f32 *b);

/* Facing the same way opens slots 3 through 9. The original occupancy mask only covers slots 0 through 7.
   Both games. */
s32 Type30_PickFreeSlot(Enemy *t) {
    Enemy *other;
    s32 i;
    s32 first;
    s32 last;
    s32 found = 0;
    s8 closest = -1;
    u8 used = 0;
    f32 best = 10000;
    s16 angle;
    Enemy *target = t->target;

    if (!target) {
        return 0;
    }
#ifdef VERSION_F2
    if (target->type != 0) {
        return 0;
    }
    if (!(s8)test_actor_and_related_flag176_bit_zero_candidate(t)) {
        return 0;
    }
    if ((u8)test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(target)) {
        return 0;
    }
#endif
    for (other = gEnemyList; other; other = other->next) {
        FlightView *v = (FlightView *)other;

        if (other != t && other->active && other->visible && other->kind == 0x1E &&
            v->targetKindPlusOne - 1 == target->kind) {
            used |= (u8)(1 << v->slot);
        }
    }
    angle = target->rot[1] - t->rot[1];
    if (angle >= -0x4000 && angle <= 0x4000) {
        first = 3;
        last = 9;
    } else {
        first = 0;
        last = 2;
    }
    for (i = first; i <= last; i++) {
        if (!(used & (1 << i))) {
            Attachment *slot = &gType30AttachSlots[i];
            Vec3 pos = slot->offset;
            f32 distance;

            flvecRotY(&pos.x, kTwoPi * (f32)(s32)(u16)target->rot[1] / 65536.0f);
            func_003404F0(&pos.x, &pos.x, ((BoneView *)target->model)->bones[slot->bone]->world[3]);
            distance = flvecCalcDistance(t->pos, &pos.x);
            if (!(best <= distance)) {
                closest = i;
                best = distance;
            }
        }
    }
    if (closest >= 0) {
        FlightView *v = (FlightView *)t;

        v->targetKindPlusOne = target->kind + 1;
        v->slot = closest;
        found = 1;
    }
    return found;
}

#ifdef VERSION_F2
#define D_006DAE00 D_0071CC40
#endif

typedef union {
    s32 bone[4];
    u128 packed;
} PartnerBones;

extern PartnerBones D_006DAE00;
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *v, f32 scale);
void flvecApplyMat33(f32 *out, f32 *v, f32 *m);
void flvecApplyMat33_2(f32 *v, f32 *m);
void flvecNormalize(f32 *v);
f32 flArcTan2(f32 y, f32 x);
s32 Enemy_GetBearingToPlayer(Enemy *t, s8 player);

/* Both games. */
static inline void set_attachment_pitch(Enemy *t, Enemy *target, Vec3 *axis) {
    flvecRotY(&axis->x, kTwoPi * (f32)(s32)(u16)-target->rot[1] / 65536.0f);
    if (axis->y != 0.0f && axis->z != 0.0f) {
        axis->x = 0.0f;
        flvecNormalize(&axis->x);
        t->rot[0] = 0x4000 - (u16)(s32)(s16)(0.5f + 65536.0f *
                    flArcTan2(axis->y, axis->z) / kTwoPi);
    }
}

/* The last four slots lie midway between two bones. The others follow a single bone.
   Both games. */
void func_005DDFB0(Enemy *t) {
    FlightView *v = (FlightView *)t;
    Attachment *slot;
    Enemy *target = t->target;
    Vec3 offset;
    Vec3 axis;
    Vec3 middle;
    PartnerBones partners = D_006DAE00;

    if (target && v->targetKindPlusOne > 0) {
        slot = &gType30AttachSlots[v->slot];
#ifdef VERSION_F2
        t->rot[0] = 0;
#endif
        if (v->slot < 6) {
            Vec3_Scale(&offset.x, &slot->offset.x, target->scale[2]);
#ifdef VERSION_F2
            flvecApplyMat33_2(&offset.x, &((BoneView *)target->model)->bones[slot->bone]->world[0][0]);
#else
            flvecRotY(&offset.x, kTwoPi * (f32)(s32)(u16)target->rot[1] / 65536.0f);
#endif
            func_003404F0(t->pos, &offset.x, ((FlBone **)target->model->blockTable)[slot->bone]->world[3]);
#ifdef VERSION_F2
            if (v->slot == 3 || v->slot == 4) {
                BoneView *model = (BoneView *)target->model;

                PointToPoint(&axis.x, model->bones[slot->bone]->world[3], model->bones[10]->world[3]);
                set_attachment_pitch(t, target, &axis);
            }
#endif
        } else {
            FlBone **bones;

            flvecApplyMat33(&offset.x, &slot->offset.x, &((BoneView *)target->model)->bones[slot->bone]->world[0][0]);
            bones = ((BoneView *)target->model)->bones;
            func_003404F0(&middle.x, bones[partners.bone[v->slot - 6]]->world[3], bones[slot->bone]->world[3]);
            Vec3_Scale(&middle.x, &middle.x, 0.5f);
            func_003404F0(t->pos, &offset.x, &middle.x);
            bones = ((BoneView *)target->model)->bones;
            PointToPoint(&axis.x, bones[slot->bone]->world[3], bones[partners.bone[v->slot - 6]]->world[3]);
            set_attachment_pitch(t, target, &axis);
        }
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)target->kind);
    }
}

extern void (*gHitEffects[])(Enemy *, u8);
#ifndef VERSION_F2
#define D_0023AB30 D_23AB30
#endif
extern u8 D_0023AB30[8];
void *Enemy_FindAttacker(Enemy *t);
void request_spatial_actor_sound_bank12(Enemy *t, s32 sound, s32 a);
void clear_class_zero_actor_d2c_word_candidate(void *o);
s32 Enemy_ApplyHitDamage(Enemy *t, void *p, s16 limit);
void Knockback_StartRandomPair(u8 *args, void *slots);

/* A hit early in the attachment shortens the hold without changing actions.
   Both games. */
s32 func_005DD8A0(Enemy *t) {
    void *held = Enemy_FindAttacker(t);
    s8 result;

    t->partner = held;
    gHitEffects[t->hitKind](t, 0x1E);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(held);
    }
    result = Enemy_ApplyHitDamage(t, held, 1000);
    if (result == 1) {
        gEnemySetsDead[t->set].v = 1;
    } else if (result == 2) {
        gEnemySetsDead[t->set].v = 2;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->act[0] == 2) {
        t->contactFlags |= 1;
        if (t->act[1] == 1 && t->act[2] < 3) {
            t->timer0 = 0;
            return 0;
        }
        t->act[0] = 3;
        t->act[1] = 2;
    } else if (t->act[0] == 3) {
        Knockback_StartRandomPair(D_0023AB30, (u8 *)t + VER(0xCD8, 0xCF0));
        return 2;
    } else if (t->act[0] == 4) {
        return 0;
    } else if (t->hitStrength == 0) {
        if (t->hp <= 0) {
            t->act[0] = 4;
            t->act[1] = 6;
        } else {
            t->act[0] = 3;
            t->act[1] = 0;
        }
    } else {
        t->act[0] = 3;
        t->act[1] = 1;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}

/* Action 2, step 0: leaps toward its target, attaches in mid-air when a target bone slot opens, or lands into action 1
   step 4.
   Both games. */
void Type30_LeapAtTarget(Enemy *t) {
    FlightView *v = (FlightView *)t;
    Vec3 dists = D_006DAD70;
    Vec3 heights = D_006DAD80;
    Vec3 dir = { 0.0f };
    Vec3 off = D_006DAD90;
    f32 floorY;

    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 5);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2: {
        f32 dur;

        t->act[2]++;
        t->noFloor = 1;
        t->timer3 = 0;
        dur = derive_actor_60bd20_symmetric_ballistic_duration_and_vertical_step_candidate(t, (&heights.x)[t->act[3]],
                                                                                           7.0f);
        dir.z = (&dists.x)[t->act[3]] / dur;
        flvecRotY(&dir.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        v->velocity.x = dir.x;
        v->velocity.z = dir.z;
        v->rate = 28.0f / gFrameStep / dur;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 6);
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(t->pos, t->pos, &off.x);
        break;
    }
    case 3:
        t->noFloor = 1;
        func_003404F0(t->pos, t->pos, &v->velocity.x);
        v->velocity.y -= t->accel[1];
        floorY = t->floorY;
        if (tick_actor_animation_tracks_candidate(t, v->rate) > 0) {
            t->act[2]++;
        } else if (t->motionTracks[0].frame >= 14.0f) {
            if (t->timer3 == 0) {
                t->timer3 = 1;
                t->contactFlags &= ~1;
                attach_contact_descriptor_from_three_banks_to_owner_packet(t, 21, 1);
            } else {
                if ((s8)Enemy_HasTouchedCharacter(t) != 0 &&
                    (s8)Type30_PickFreeSlot(t) != 0) {
                    t->contactFlags |= 1;
                    save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 2, 1);
                    return;
                }
                if (25.0f + floorY >= t->pos[1]) {
                    t->act[2]++;
                }
            }
        }
        break;
    case 4:
        t->act[2]++;
        t->pos[1] = t->floorY;
        t->contactFlags |= 1;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 7);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 1, 4);
        }
        break;
    }
}

/* Action 3, step 2: falls backward from the held partner to the floor with motion 13, then enters action 4 at step 0 or
   step 3 by health.
   Both games. */
void Type30_FallFromTarget(Enemy *t) {
    FlightView *v = (FlightView *)t;
    Enemy *partner = t->partner;
    Vec3 diff;
    Vec3 dir;
    f32 h;

    switch (t->act[2]) {
    case 10:
        t->hp = 0;
        t->act[2] = 0;
        /* fall through */
    case 0:
        t->act[2]++;
        t->noFloor = 1;
        if (partner != NULL) {
            t->rot[1] = Enemy_GetBearingToPlayer(t, partner->kind);
            PointToPoint(&diff.x, t->pos, partner->pos);
            {
                f32 len = flvecCalcLength(&diff.x);

                if (len > 0.0f) {
                    Vec3_Scale(&v->velocity.x, &diff.x, 10.0f / len);
                } else {
                    v->velocity.z = 0.0f;
                    v->velocity.y = 0.0f;
                    v->velocity.x = 0.0f;
                }
            }
        } else {
            dir = D_006DADD0;
            flvecRotY(&dir.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
            v->velocity = dir;
        }
        h = t->pos[1] - t->floorY;
        v->rate = h;
        if (h <= D_00239E14) {
            v->rate = D_00239E14;
        }
        initialize_variant_f_vertical_flight_count_from_height_candidate_005DDCD0(t, v->rate, 0.0f);
        if (t->timer1 > 0) {
            v->rate = 20.0f / gFrameStep / t->timer1;
        } else {
            v->rate = 1.0f;
        }
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 13);
        break;
    case 1:
        t->noFloor = 1;
        v->velocity.y -= t->accel[1];
        func_003404F0(t->pos, t->pos, &v->velocity.x);
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->pos[1] = t->floorY;
        }
        tick_actor_animation_tracks_candidate(t, v->rate);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 0);
            } else {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 3);
            }
        }
        break;
    }
}

#ifdef VERSION_F2
#undef f2_D_0071CC40
void (*f2_D_0071CC40[4])() = { (void (*)())0x8, (void (*)())0x5, (void (*)())0x9, (void (*)())0x6 };
#endif

#ifndef VERSION_F2
PartnerBones D_006DAE00 = { { 8, 5, 9, 6 } };
#endif
