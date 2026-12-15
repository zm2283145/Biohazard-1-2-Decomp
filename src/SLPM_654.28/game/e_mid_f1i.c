/* GAME.BIN (File 1): actor setup and drop routines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* The members of a dropping actor that object.h does not name yet: its vertical speed and gravity, the alignment mode, the state bytes at 0xC2B and 0xC36, the drop height, the reference vector and the surface offset. */
typedef struct {
    u8 pad0[0xAC];
    f32 fallSpeed;
    u8 padB0[0xD0 - 0xB0];
    f32 gravity;
    u8 padD4[VER(0xBA3, 0xBBB) - 0xD4];
    s8 alignMode;
    u8 padBA4;
    s8 unkBA5;
    u8 padBA6[VER(0xC2B, 0xC48) - VER(0xBA6, 0xBBE)];
    s8 unkC2B;
    u8 padC2C[VER(0xC36, 0xC54) - VER(0xC2C, 0xC49)];
    s8 unkC36;
    u8 padC37[VER(0xC40, 0xC5C) - VER(0xC37, 0xC55)];
    f32 dropHeight;
    u8 padC44[VER(0xD00, 0xD18) - VER(0xC44, 0xC60)];
    f32 refVec[3];
    u8 padD0C[VER(0xD2C, 0xD44) - VER(0xD0C, 0xD24)];
    f32 surfaceOfs;
} DropView;

/* Four floats copied as one value. */
typedef struct {
    f32 v[4];
} Vec4f;

/* The members of an actor that object.h does not name yet: the look bytes at 0xBE8, its saved state byte at 0xC2B and flags at 0xC94. */
typedef struct {
    u8 pad0[0x551];
    s8 unk551;
    u8 unk552;
    s8 unk553;
    u8 pad554[0xBE8 - 0x554];
    u8 look[4];
    u8 padBEC[0xC2B - 0xBEC];
    u8 unkC2B;
    u8 padC2C[0xC36 - 0xC2C];
    s8 unkC36;
    u8 padC37[0xC70 - 0xC37];
    Vec4f unkC70;
    u8 padC80[0xC94 - 0xC80];
    u32 flags;
    u8 padC98[0xCE8 - 0xC98];
    s8 unkCE8;
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;
} SetupView;

/* The members of an actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x551];
    s8 unk551;
    u8 unk552;
    u8 pad553[0xBA3 - 0x553];
    u8 alignMode;
    u8 padBA4[0xBE8 - 0xBA4];
    u8 look[4];
    u8 padBEC[0xC36 - 0xBEC];
    s8 unkC36;
    u8 padC37[0xC70 - 0xC37];
    Vec4f unkC70;
    u8 padC80[0xC89 - 0xC80];
    s8 unkC89;
    s8 unkC8A;
    u8 padC8B[0xC94 - 0xC8B];
    u32 flags;
    u8 padC98[0xCE8 - 0xC98];
    s8 unkCE8;
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;
    u8 padCFD[0xD00 - 0xCFD];
    f32 hitNormal[3];
    f32 hitPoint[3];
    u8 padD18[0xD31 - 0xD18];
    s8 unkD31;
} StartView;

extern u8 D_0023BF7C;
extern f32 D_00239E14;
extern u8 D_0071A000[][0x60];
extern s32 D_0023AC98[];
extern s32 D_0023AC9C[];
extern Vec4f *D_0023ACA0[];
extern s32 D_0023AC38[];
extern s32 D_0023AC3C[];
extern u8 D_386310[];
extern Vec4f *D_0023AC40[];
extern s32 D_0023AB50[];
extern s32 D_0023AB58[];
extern Vec4f **D_006F4CA4[];
extern u16 D_003065AA[];

void clear_actor_upper_body_turn_interpolation_offsets_candidate(DrawObjFull *o);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(DrawObjFull *o);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(DrawObjFull *o, s16 motion, f32 start, f32 blend);
void func_005DD730(DrawObjFull *o);
void func_006050D0(DrawObjFull *o);
void func_340310(s16 x, s16 y, s16 z, f32 *m);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void initialize_actor_primary_four_motion_or_current_action_variant_candidate(DrawObjFull *o);
void *memset(void *p, s32 c, u32 n);
s32 probe_along_yaw_offset_solid(DrawObjFull *o, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach);
f32 read_category_resource_float_at_bba_index(DrawObjFull *o);
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(DrawObjFull *o, f32 *v);
void request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(DrawObjFull *o, s32 motion);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion, f32 start);
void reset_actor_5fa_state_counters_and_seed_primary_one_wait_candidate(DrawObjFull *o);
void set_ballistic_timer(DrawObjFull *o, f32 height, f32 speed);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 act, s32 step);

/* A drop from a height: plays the start motion with a ballistic timer, falls with the frame rate stretched to the timer until the animation ends, lands on the surface and then resets the actor's record state. */
void tick_height_drop(DrawObjFull *o) {
    DropView *v = (DropView *)o;
    f32 height;

    o->unk54A |= 5;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        v->alignMode = 2;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x13, 0.0f);
        height = o->unk38[1] - v->surfaceOfs;
        v->dropHeight = height;
        if (height == 0.0f) {
            v->dropHeight = D_00239E14;
        }
        set_ballistic_timer(o, v->dropHeight, 0.0f);
        o->unkE *= D_0023BF7C;
        break;
    case 1:
        v->unkBA5 = 1;
        v->fallSpeed -= v->gravity;
        o->unk38[1] += v->fallSpeed;
        if (tick_actor_animation_tracks_candidate(o, 20.0f / (f32)o->unkE) > 0) {
            o->act[2]++;
            v->alignMode = 0;
            reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(o, v->refVec);
            o->unk38[1] = v->surfaceOfs;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x14, 0.0f);
        }
        if (o->unk38[1] < v->surfaceOfs) {
            o->unk38[1] = v->surfaceOfs;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            v->unkC2B = 0;
            D_0071A000[o->unkB98][0x5A] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0);
        }
        break;
    }
}

/* Sets up a 0x6055E0-family actor: builds its rotation matrix, resets its shadow, draw, collision and look state, and starts it in the action its saved record asks for (a saved state, the hurt state, or idle). */
void initialize_actor_6055e0(DrawObjFull *o) {
    SetupView *v = (SetupView *)o;

    func_340310(o->unk90, o->unk92, o->unk94, (f32 *)o->unk50);
    o->visible = 1;
    v->unk553 = 1;
    o->unkF0 = 1.0f;
    o->unkC80[0] = 0;
    o->unk520 = -1;
    o->unk1A8 = D_0023AC98[0];
    o->unk1D8 = D_0023AC9C[0];
    v->unkC70 = *D_0023ACA0[0];
    *(Vec4f *)&o->unk1AC = v->unkC70;
    *(Vec4f *)&o->unk1BC = *(Vec4f *)&o->unk1AC;
    v->flags |= 0x201;
    o->unk190 = 0x20FFFF;
    *(s32 *)o->unk194 = 0;
    v->unk551 = 4;
    v->unk552 = 0x11;
    v->unkCE8 = 0;
    v->unkCFC = 0;
    clear_actor_upper_body_turn_interpolation_offsets_candidate(o);
    memset(v->look, 0, 4);
    memset(&o->unkC, 0, 8);
    if (v->unkC2B != 0) {
        o->act[0] = 5;
        o->act[1] = v->unkC2B - 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
    } else if (D_0071A000[o->unkB98][0x75] & 3) {
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[2] = 5;
        o->act[3] = 0;
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        if (o->unk544 <= 0) {
            o->unk544 = o->unk546;
        }
        clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(o);
    }
    v->unkC36 = 1;
    initialize_actor_primary_four_motion_or_current_action_variant_candidate(o);
}

/* Sets up a 0x60BD20-family actor: builds its rotation matrix, resets its shadow, draw, collision and look state, takes its scale from its category and starts it in its saved state or the idle state. */
void initialize_actor_60bd20(DrawObjFull *o) {
    SetupView *v = (SetupView *)o;
    f32 scale;

    func_340310(o->unk90, o->unk92, o->unk94, (f32 *)o->unk50);
    o->visible = 1;
    v->unk553 = 1;
    o->unkF0 = 1.0f;
    o->unkC80[0] = 0;
    o->unk520 = -1;
    o->unk1A8 = D_0023AC38[0];
    o->unk1D8 = D_0023AC3C[0];
    v->unkC70 = *D_0023AC40[0];
    *(Vec4f *)&o->unk1AC = v->unkC70;
    *(Vec4f *)&o->unk1BC = *(Vec4f *)&o->unk1AC;
    v->flags |= 0x201;
    o->unk190 = 0x20FFFF;
    *(s32 *)o->unk194 = 0;
    v->unk551 = 3;
    v->unk552 = 0xB;
    v->unkCE8 = 0;
    v->unkCFC = 0;
    memset(v->look, 0, 4);
    memset(&o->unkC, 0, 8);
    ((u8 *)o)[0xD0C] = 0;
    ((u8 *)o)[0xD0D] = 0;
    D_386310[o->unkB98] = 0xFF;
    scale = read_category_resource_float_at_bba_index(o);
    o->unkB4[2] = scale;
    o->unkB4[1] = scale;
    o->unkB4[0] = scale;
    ((u8 *)o)[0xC27] = 0;
    if (v->unkC2B != 0) {
        o->act[0] = 1;
        o->act[1] = 1;
        v->unkC2B = 1;
    } else {
        o->act[0] = 5;
        o->act[1] = 0;
        v->unkC2B = 0;
        o->visible = 0;
    }
    configure_all_animation_tracks_from_category_motion_descriptor_candidate(o, 0, 0.0f, 0.0f);
    o->act[2] = 0;
    o->act[3] = 0;
    func_006050D0(o);
    func_005DD730(o);
    v->unkC36 = 1;
}

/* Sets up a 0x5FA-family actor: builds its rotation matrix, resets its shadow, draw, collision and look state, and starts it in its hurt state or its idle state, placed 300 above the floor and moved onto a solid wall when one is within reach. */
void initialize_actor_5fa(DrawObjFull *o) {
    StartView *v = (StartView *)o;
    u8 floorKind;

    func_340310(o->unk90, o->unk92, o->unk94, (f32 *)o->unk50);
    o->visible = 1;
    o->unkF0 = 1.0f;
    o->unkC80[0] = 0;
    o->unk520 = -1;
    v->unkC89 = 0;
    v->unkC8A = 7;
    v->flags |= 0x201;
    o->unk1A8 = D_0023AB50[0];
    o->unk1D8 = D_0023AB58[0];
    v->unkC70 = **D_006F4CA4[0];
    *(Vec4f *)&o->unk1AC = v->unkC70;
    *(Vec4f *)&o->unk1BC = *(Vec4f *)&o->unk1AC;
    o->unk190 = 0x20FFFF;
    *(s32 *)o->unk194 = 0;
    v->unkCE8 = 0;
    v->unkCFC = 0;
    memset(v->look, 0, 4);
    memset(&o->unkC, 0, 8);
    if (D_0071A000[o->unkB98][0x75] & 3) {
        request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 0x1E);
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
        o->unk544 = 0;
        return;
    }
    o->act[0] = 1;
    if (v->alignMode == 0) {
        o->act[1] = 0;
    } else {
        o->act[1] = 2;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    if (D_003065AA[0] == 0x23 && D_003065AA[1] == 0x18) {
        o->unk38[1] = -900.0f;
    } else {
        o->unk38[1] = 300.0f + Coll_GetFloorHeight(o->unk38, &floorKind, 0xFF);
    }
    if (v->alignMode == 0) {
        if (probe_along_yaw_offset_solid(o, v->hitNormal, v->hitPoint, 0, 5000.0f) != 0) {
            o->unk54A |= 1;
            func_3404F0(o->unk38, v->hitPoint, v->hitNormal);
        }
    }
    v->unk552 = 0x16;
    v->unk551 = 0x19;
    v->unkD31 = 0xF;
    reset_actor_5fa_state_counters_and_seed_primary_one_wait_candidate(o);
    v->unkC36 = 1;
}
