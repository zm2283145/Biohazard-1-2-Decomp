/* BOTH GAMES | game > player > player_5.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "doormot.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#ifndef VERSION_F2
#include "world_state.h"
#endif

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *obj);
void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 b);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
extern u8 gOptionsHalfRate[];
extern u16 D_006E77B0[][4];
void Job_SendOwnKind4ToStep5(void *h);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
typedef struct MotionSet MotionSet;
void initialize_each_bank_track_and_store_motion_selector_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, f32 start, f32 blend);

/* Action one's base state again: idle motion 0x2050 (what the held and played motion states end in). */
#define RETURN_TO_ACTION_ONE_IDLE(o, blend) \
    (o)->motionKind = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, blend); \
    activate_actor_animation_track_banks(o)

u8 Zone_CheckLiftFloor(s32 which, DrawObjFull *o);

s16 Char_GetTurnSpeed(DrawObjFull *o);

void Effect_RecordHeight(DrawObjFull *o);
void play_footstep_sound(DrawObjFull *o, s8 kind);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 a);

s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);

typedef struct MotRec {
    s32 motion;
    f32 start;
    f32 blend;
} MotRec;
extern MotRec D_006DF0A0[];
extern MotRec D_006DF0C0[];

s32 is_session_submode_1_or_2(void);
void decrement_room_grid_object_capacity(u8 id);
void increment_room_grid_object_capacity(u8 id);

void set_actor_room_grid_object_approach_coordinate_and_facing_candidate(DrawObjFull *o, u8 id);
extern u8 gClaimHolders[];         /* per mark: who holds it (0xFF none) */
extern s16 gClaimTimes[];
extern s16 D_0048AE50[];        /* its value */
extern s16 gClaimCounts[];
extern u8 gNetMsg[][0x60];
extern u8 D_0048BE24[][0x10];
extern u8 D_0048BE28[][0x10];
extern u16 D_0048BE2C[][8];
void Net_SendFlagWord(s32 row, s32 bit, s32 on, s32 col);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void Switch_ShowState(u8 room, u8 bit);
void Door_SetLockedAndBindPose(u8 a, u8 b, u8 c);
void dispatch_routed_resource_operation(u16 a, u8 b, u8 c, u8 *data);
#ifdef VERSION_F2
void route_claim_slot_owner_timer_update(s8 a, s8 b, s8 c, s16 d);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 i, s32 take, s16 value);
void Net_RecvFlagMsg(u8 *m);
#else
void route_claim_slot_owner_timer_update(s32 a, s32 b, s32 c, s16 d);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 i, s32 take, s16 value);
void Net_RecvFlagMsg();
#endif
void EvFlag_Set(u32 n);
void EvFlag_Clear(u32 n);

#ifdef VERSION_F2
s32 is_session_offline(void);
#endif
void FlagWord_Clear(s32 row, s32 bit, s32 col);
void FlagWord_Set(s32 row, s32 bit, s32 col);

#ifndef VERSION_F2
MotRec D_006DF0A0[2] = {
    { 8246, 0.0f, 8.0f },
    { 65535, 0.0f, 0.0f },
};

MotRec D_006DF0C0[5] = {
    { 12351, 0.0f, 8.0f },
    { 12364, 0.0f, 8.0f },
    { 12362, 0.0f, 8.0f },
    { 12352, 0.0f, 8.0f },
    { 65535, 0.0f, 0.0f },
};

u16 D_006E77B0[6][4] = {
    { 0x2050, 0x2050, 0x2050, 0x1028 },
    { 0x2050, 0x2050, 0x2050, 0x1028 },
    { 0x102A, 0x102A, 0x2050, 0x1029 },
    { 0x102B, 0x102B, 0x102C, 0x2050 },
    { 0x102B, 0x102B, 0x102C, 0x2050 },
    { 0x2050, 0x2050, 0x2050, 0x2050 },
};

s16 D_006E77E0[8] = {
    8244, 8245, 8246, 8247, 8248, 8246, 0, 0,
};
#endif

#ifndef VERSION_F2
f32 D_006E76F0[2][4][6] = {
    {
        { 34.0f, 34.0f, 30.0f, 36.0f, 26.0f, 28.0f },
        { 34.0f, 34.0f, 30.0f, 36.0f, 26.0f, 28.0f },
        { 34.0f, 36.0f, 44.0f, 48.0f, 48.0f, 28.0f },
        { 34.0f, 36.0f, 44.0f, 48.0f, 48.0f, 28.0f },
    },
    {
        { 20.0f, 34.0f, 30.0f, 36.0f, 26.0f, 28.0f },
        { 20.0f, 34.0f, 30.0f, 36.0f, 26.0f, 28.0f },
        { 34.0f, 36.0f, 44.0f, 48.0f, 48.0f, 28.0f },
        { 34.0f, 36.0f, 44.0f, 48.0f, 48.0f, 28.0f },
    },
};
#endif

/* File 1 only. */
void actor_action_one_state0f_motion205d(DrawObjFull *o) {
    o->moveFlags |= 0xF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x205D, 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        switch (Zone_CheckLiftFloor(0, o)) {
        case 0:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(o, o->motionSpeed);
            o->act[2] = 2;
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        break;
    }
}

/* File 1 only. */
void actor_action_one_state10_motion205e(DrawObjFull *o) {
    o->moveFlags |= 0xF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x205E, 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        switch (Zone_CheckLiftFloor(1, o)) {
        case 0:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(o, o->motionSpeed);
            o->act[2] = 2;
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        break;
    }
}

/* Both games. */
void actor_action_one_state18_align(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
        o->status |= VER(0x10000, 0x2000000);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 2;
            o->motionKind = 0xA;
        }
        break;
    case 2:
        o->act[2]++;
        o->motionKind = 0xA;
        *(Vec3 *)o->pos = *(Vec3 *)((u8 *)o + CHR_VER(0xC34, 0xC44));
        o->unk92 = o->moveHeading;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, 4.0f);
        break;
    case 3:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->doorAction].frame[(u8)o->motionGroup],
                o->motionSpeed)) {
            Actor_StartDoorModelProgram(o, o->doorModel);
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->status &= ~VER(0x10000, 0x2000000);
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, void *b);
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
s32 pickup_confirmation_ui_service(DrawObjFull *o, s32 a);
extern f32 D_00239D30;          /* 2 pi */
#ifdef VERSION_F2
extern f32 D_00239CB0;          /* the same, where File 2 keeps it */
#endif

#ifdef VERSION_F2
s32 func_005C8600(DrawObjFull *o);
#endif

/* Action one, step 0x1A: (0) walks to its spot (unless within 40), (10) plays motion 0x204A and slides to where its
   root travel takes it, logging event 0xF when it is ours, (12) turns a quarter left, tells the others and (20)
   holds motion 0x2025. From step 30 it waits for the pickup confirmation (only ours online) and then holds 0x2025.
   A motion change goes back to step 0, or to 20 from step 20 on.
   File 2 sets status bit 0x800, clears unkD10, starts the align with a blend of -16 or -8 and asks its own copies
   of 2 pi and the pickup confirmation.
   Both games. */
void Char_AlignAndHoldForPickupConfirm(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0xD;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->status |= VER(0x20000000, 0x800);
    if (Char_TakeMotionChange(o)) {
        if (o->act[2] >= 20) {
            o->act[2] = 20;
        } else {
            o->act[2] = 0;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xD;
        o->unkD10[0] = VER(1, 0); /* File 2 clears it */
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2] = 10;
    case 10:
        o->act[2]++;
        o->motionKind = 0xD;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x204A, 0.0f, VER(-10.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f));
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, *(void **)((u8 *)o->model + 0x824));
        flvecRotY(v, VER_LABEL(D_00239D30, D_00239CB0) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
        if (is_locally_controlled_actor(o) == 1) {
            Log_EventRecordWithValues(0xF, 0, 0);
        }
        break;
    case 11:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 12:
        o->act[2] = 20;
        o->rot[1] += 0x4000;
        serialize_actor_state_message_candidate(o, 1);
    case 20:
        o->act[2]++;
        o->motionKind = 0xD;
        o->motionSpeed = 1.0f;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2025, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 21:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 30:
        o->act[2]++;
        o->motionKind = 9;
        break;
    case 31:
        if (is_session_submode_1_or_2() == 1 && o->kind != gGame.playerNo) {
            break;
        }
        if (VER_LABEL(pickup_confirmation_ui_service(o, 0), func_005C8600(o))) { /* File 2 asks its own copy */
            o->act[2]++;
            o->motionKind = 0xD;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 32:
        o->act[2]++;
        Char_StartMotion(o, 0x2025, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 33:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    }
}

/* File 1 only. */
void actor_action_one_state1b_root_distance(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->status |= 0x20000000;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xD;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->status |= 0x20000;
    case 1:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x204B, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        FIELD(o, f32, CHR(0xC40)) = o->rootMove[0];
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        FIELD(o, f32, CHR(0xC40)) += o->rootMove[0];
        if (!(flAbs(FIELD(o, f32, CHR(0xC40))) < 120.0f)) {
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotion(o, 0x2024, 0.0f, 10.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            Job_SendOwnKind4ToStep5(o);
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        if (is_locally_controlled_actor(o) == 1) {
            FIELD(o, u8, CHR(0xFAA)) = 0;
        }
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Plays motion 0x204C, then returns the actor to its idle state when it ends.
   File 1 only. */
void actor_action_one_state1c_motion204c(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xE;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x204C, 0.0f, 3.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        }
        if (o->unk1E4 >= 5.0f && o->unk1E4 < 42.0f) {
            o->moveFlags |= 4;
        }
        break;
    }
}

/* File 1 only. */
void actor_action_one_state1d_motion_three(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xF;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[3] = 0;
        FIELD(o, f32, CHR(0xC34)) = o->standPos[0];
        FIELD(o, f32, CHR(0xC3C)) = o->standPos[2];
        FIELD(o, f32, CHR(0xC38)) = o->pos[1];
        FIELD(o, s16, CHR(0xC4C)) = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2] = 0xA;
    case 0xA:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203A, 0.0f, 3.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203D, 0.0f, 3.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2040, 0.0f, 3.0f);
            break;
        }
        break;
    case 0xB:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 0xC:
        o->act[2] = 0x14;
        o->motionSpeed = 1.0f;
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        o->unk92 += -0x8000;
        break;
    case 0x14:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    }
}

/* Both games. */
void actor_action_one_state1e_motion_three(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        o->motionKind = 0xF;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[3] = 0;
    case 1:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203C, 0.0f, 3.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203F, 0.0f, 3.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2042, 0.0f, 3.0f);
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        or_primary_animation_track_flags_82(o);
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Both games. */
void actor_action_one_state39_anchor(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xF;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[3] = 0;
        o->pos[0] = o->standPos[0];
        o->pos[2] = o->standPos[2];
        o->unk92 = o->standHeading;
    case 1:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    }
}

/* Plays motion 0x204D, then returns the actor to its idle state when it ends.
   File 1 only. */
void actor_action_one_state20_motion204d(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x11;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x204D, 0.0f, 3.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_47_f2.c.
   File 1 only. */
void actor_action_one_states21_22_motion(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x21:
            o->motionKind = 0x12;
            FIELD(o, MotRec *, CHR(0xB8C)) = D_006DF0A0;
            break;
        case 0x22:
            o->motionKind = 0x13;
            FIELD(o, MotRec *, CHR(0xB8C)) = D_006DF0C0;
            break;
        }
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        /* match: the record pointer is read through an integer address, so no register keeps it across the calls */
        Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + CHR(0xB8C)))->motion, (*(MotRec **)((s32)o + CHR(0xB8C)))->start, (*(MotRec **)((s32)o + CHR(0xB8C)))->blend);
        FIELD(o, MotRec *, CHR(0xB8C)) += 1;
        if (o->kind != gGame.playerNo) {
            FIELD(o, s16, CHR(0xC4E)) = 0;
            o->timer0 = 0;
        }
        break;
    case 3:
        if (o->timer0 != 0) {
            o->timer0--;
            o->unk92 += FIELD(o, s16, CHR(0xC4E));
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            if ((*(MotRec **)((s32)o + CHR(0xB8C)))->motion == 0xFFFF) {
                o->act[2]++;
            } else {
                Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + CHR(0xB8C)))->motion, (*(MotRec **)((s32)o + CHR(0xB8C)))->start, (*(MotRec **)((s32)o + CHR(0xB8C)))->blend);
                FIELD(o, MotRec *, CHR(0xB8C)) += 1;
            }
        }
        break;
    case 5:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, u8 kind, u8 item);
void remove_item_object_for_actor(DrawObjFull *o, s32, u8 item);
void *create_callback_task(void *owner, void *fn);
void start_owned_resource_action_nine_and_request_remote_actor_voice_then_cleanup_models_candidate(void *t);
void Eff_StepBonePeriodicD0(void *t);

/* Plays motions 0x2051 and 0x2056; at frame 70 of the second it starts the action nine task and the periodic bone
   effect, then waits for a pick-up (pickUpAsked 2) to go on to action 0x25. With flag 0x400 the local player drops
   the item in use and goes to action 0x25 at once.
   File 1 here (File 2 has its own).
   Both games. */
void actor_action_one_state24_request_wait_and_motion_candidate(DrawObjFull *o) {
    u8 cond = o->condition;
    u8 *t;

    o->moveFlags |= 0xD;
    o->flags |= 0x100;
    if ((o->flags & 0x400) && o->kind == gGame.playerNo) {
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->useItem);
        remove_item_object_for_actor(o, 0, o->useItem);
        o->unkC64 = 0;
        o->act[0] = 1;
        o->act[1] = 0x25;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        return;
    }
    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->act[2] = 0;
        break;
    case 2:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->motionKind = 0x15;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        o->condition = 0;
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        o->condition = cond;
        Char_StartMotion(o, 0x2056, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (!(o->motionTracks[1].frame < 70.0f)) {
            o->act[2] = 10;
            t = create_callback_task(o, start_owned_resource_action_nine_and_request_remote_actor_voice_then_cleanup_models_candidate);
            if (t != NULL) {
                t[0x80] = 0;
            }
            create_callback_task(o, Eff_StepBonePeriodicD0);
        }
        break;
    case 10:
    case 0x14:
        if (o->kind == gGame.playerNo && o->pickUpAsked == 2) {
            o->pickUpAsked = 0;
            o->act[0] = 1;
            o->act[1] = 0x25;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
        }
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    }
}

/* Plays motion 0x2057, then at the end of its animation plays motion 0x2051 and returns the actor to action 1.
   Both games. */
void actor_action_one_state25_completion(DrawObjFull *o) {
    u8 cond = o->condition;

    o->moveFlags |= 0xD;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x15;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x2057, 0.0f, 4.0f);
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (((s8 *)o->unk204)[13] & 0x40) {
            o->condition = 0;
            Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
            o->condition = cond;
            activate_actor_animation_track_banks(o);
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

/* Both games. */
void actor_action_one_state2d_snap(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        *(Vec3 *)o->pos = *(Vec3 *)((u8 *)o + 0xABC);
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, gOptionsHalfRate[0] ? 0xF : 0x1E);
    case 1:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2054, 0.0f, 0.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 3:
    case 0xFF:
        o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->motionTracks[0].event & 0x40) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        } else {
            RETURN_TO_ACTION_ONE_IDLE(o, 0.0f);
        }
        break;
    }
}

/* File 1 only. */
void actor_action_one_states45_5c_consume(DrawObjFull *o) {
    f32 left;

    o->moveFlags |= 0x1F;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, gOptionsHalfRate[0] ? 0xF : 0x1E);
        o->motionSpeed = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, (s16)(o->act[1] == 0x45 ? 0x205D : 0x205E), 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        FIELD(o, f32, CHR(0xC48)) = o->walkOn;
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        /* match: the first read at 0xC48 as an integer address keeps the later store from sharing its base */
        left = *(f32 *)((s32)o + CHR(0xC48)) - flAbs(o->rootMove[1]);
        FIELD(o, f32, CHR(0xC48)) = left;
        if (left <= 0.0f) {
            o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    }
}

/* Plays motion 0x2018, then returns the actor to its idle state when it ends.
   File 1 only. */
void actor_action_one_state46_motion2018(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1D;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2018, 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
    default:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

#ifdef VERSION_F1
extern f32 D_006E76F0[][4][6];  /* pick-up motions' frame to take the item (shared motions, condition, height) */
extern s16 D_006E77E0[];        /* the pick-up motions by height */

/* Action 1 sub-action 0x2E, a scripted pick-up: (0) plays the pick-up motion for its height (act[3]; 5 and over
   only wait), (1) until the frame it takes the item at, (2) waits for the scripted reaction (unkBD0) to clear,
   telling the others (online only our own player), (3-4) plays the rest of the motion, then stands.
   File 1 only. */
void Char_StepScriptedPickUp(DrawObjFull *o) {
    u8 cond = o->condition;

    if (o->status & 8) {
        cond = 3;
    }
    o->moveFlags |= 0xC;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xF0;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (o->act[3] > 4) {
            o->act[2] = 10;
            break;
        }
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[o->act[3]], 0.0f, 10.0f);
        break;
    case 1:
        if (!(o->motionTracks[0].frame < D_006E76F0[(u8)o->motionGroup][cond][o->act[3]])) {
            o->act[2]++;
        }
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 2:
        if (is_session_submode_1_or_2() == 1) {
            if (o->kind == gGame.playerNo && o->unkBD0 == 0) {
                o->act[2]++;
                serialize_actor_state_message_candidate(o, 1);
            }
        } else if (o->unkBD0 == 0) {
            o->act[2]++;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[o->act[3]], D_006E76F0[(u8)o->motionGroup][cond][o->act[3]], 10.0f);
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        break;
    case 10:
        if (o->unkBD0 == 0) {
            o->act[2] = 0xFF;
        }
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 0xFF:
    default:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}
#endif

/* Plays motion 0x2017, then returns the actor to its idle state when it ends or passes frame 18.
   Both games. */
void actor_action_one_state31_motion2017(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x19;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
    case 1:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x2017, 0.0f, 10.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        if (!(o->unk1E4 < 18.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
    default:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Starts motion 0x205F and holds it, ticking the animation.
   File 1 only. */
void actor_action_one_state34_motion205f_hold(DrawObjFull *o) {
    o->moveFlags |= 0xF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x205F, 0.0f, 6.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    }
}

/* File 1 only. */
void actor_action_one_state36_align(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        /* match: the first stores at 0xABC and 0xAC4 as integer addresses, so the reads below do not share a base register */
        *(f32 *)((s32)o + 0xABC) = o->pos[0];
        *(f32 *)((s32)o + 0xAC4) = o->pos[2];
        FIELD(o, u8, CHR(0xC76)) = o->act[3];
        set_actor_room_grid_object_approach_coordinate_and_facing_candidate(o, FIELD(o, u8, CHR(0xCB0)));
        FIELD(o, f32, CHR(0xC34)) = o->standPos[0];
        FIELD(o, f32, CHR(0xC3C)) = o->standPos[2];
        FIELD(o, f32, CHR(0xC38)) = o->pos[1];
        FIELD(o, s16, CHR(0xC4C)) = o->standHeading;
        o->act[3] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
    case 1:
        if (Char_StepToDoorSpot(o, 0)) {
            if (is_session_submode_1_or_2() == 1) {
                o->act[2] = 2;
                o->timer0 = 0x12C;
            } else {
                o->act[2] = 4;
            }
        }
        break;
    case 2:
        o->act[2]++;
        Char_StartMotion(o, 0x2001, 0.0f, 6.0f);
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 4:
        o->act[2]++;
        o->motionKind = 0xB;
        o->status |= 0x4000;
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode(o->kind)) {
            increment_room_grid_object_capacity(FIELD(o, u8, CHR(0xCB0)));
        }
        switch ((u32)RoomObj_GetLift(FIELD(o, u8, CHR(0xCB0)))) {
        case 100:
            o->motionSpeed = 1.0f;
            Char_StartMotion(o, 0x202B, 0.0f, 0.0f);
            break;
        case 200:
            o->motionSpeed = 1.0f;
            Char_StartMotion(o, 0x2053, 0.0f, 0.0f);
            break;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 6:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* File 1 only. */
void actor_action_one_state37_disable(DrawObjFull *o) {
    o->moveFlags |= 0xF;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->unk92 = (s16)o->act[3] << 8;
        o->act[2] = 2;
    case 2:
        o->act[2]++;
        o->status &= ~0x4000;
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode(o->kind)) {
            decrement_room_grid_object_capacity(FIELD(o, u8, CHR(0xCB0)));
        }
        switch ((u32)RoomObj_GetLift(FIELD(o, u8, CHR(0xCB0)))) {
        case 100:
            o->motionSpeed = 1.0f;
            Char_StartMotion(o, 0x202C, 0.0f, 0.0f);
            break;
        case 200:
            o->motionSpeed = 1.0f;
            Char_StartMotion(o, 0x2054, 0.0f, 0.0f);
            break;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++;
            FIELD(o, u8, CHR(0xCB0)) = 0;
        }
        break;
    case 4:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* File 1 only. */
void actor_action_one_states48_49_direct(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x20;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x48:
            FIELD(o, u8, CHR(0xCE0)) = 0;
            FIELD(o, u8, CHR(0xCE1)) = (u8)o->motionGroup != 0;
            or_primary_animation_track_flags_82(o);
            initialize_each_bank_track_and_store_motion_selector_candidate(o, o->motions[1], FIELD(o, s16, 0x522), 0.0f, 0.0f);
            break;
        case 0x49:
            FIELD(o, u8, CHR(0xCE0)) = 0;
            FIELD(o, u8, CHR(0xCE1)) = 10;
            or_primary_animation_track_flags_82(o);
            initialize_each_bank_track_and_store_motion_selector_candidate(o, o->motions[2], FIELD(o, s16, 0x522), 0.0f, 0.0f);
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (o->motionTracks[0].restart == 0) {
                FIELD(o, u8, CHR(0xFB8))++;
            }
        }
        break;
    }
}

/* Starts motion 0x1010 and holds it, ticking the animation.
   Both games. */
void actor_action_one_state4a_motion1010_hold(DrawObjFull *o) {
    o->moveFlags |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
        Char_StartMotion(o, 0x1010, 0.0f, 30.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Both games. */
void actor_action_one_states4b_4c_turn(DrawObjFull *o) {
    s16 motion;

    o->moveFlags |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x4B:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x4C:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        motion = o->act[1] == 0x4B ? 0x1013 : 0x1014;
        Char_StartMotion(o, motion, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Both games. */
void actor_action_one_states53_54_55(DrawObjFull *o) {
    o->moveFlags |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x53:
        break;
    case 0x54:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    case 0x55:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->motionKind = 0x23;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        if (o->motion != 0x1012) {
            Char_StartMotion(o, 0x1012, 0.0f, 30.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Both games. File 2 takes motion kind 0x33, keeps where the step began, picks its motion from D_006DC270 by the
   action and the character's side, and goes on to action 0x90 or 0x91.
   File 1 only. */
#ifdef VERSION_F2
extern u8 D_006DC270[];
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
/* File 2 only. */
void actor_action_one_state56_align_mode0(DrawObjFull *o) {
    u16 first;

    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        FIELD(o, f32, 0xC44) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC4C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC48) = FIELD(o, f32, 0x3C);
        FIELD(o, s16, 0xC5C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 1);
        /* fall through: File 2 takes a second step at once */
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        first = o->act[1] == 0x8E ? 0 : 5;
        first += FIELD(o, u8, 0xBB2) == 2 ? 3 : 0;
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + first * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0x8E ? 0x90 : 0x91;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}
#else
void actor_action_one_state56_align_mode0(DrawObjFull *o) {
    o->moveFlags |= 0x17;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1016, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}
#endif

/* File 1 only. */
void actor_action_one_state57_align_mode3(DrawObjFull *o) {
    o->moveFlags |= 0x17;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Char_StepToDoorSpot(o, 3);
        break;
    default:
        if (Char_StepToDoorSpot(o, 3)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1017, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        break;
    }
}

/* File 1 only. */
void actor_action_one_state58_vertical(DrawObjFull *o) {
    o->moveFlags |= 0x17;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        Effect_RecordHeight(o);
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1018, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        /* match: the first read at 0x170 as an integer address keeps the later read from sharing its base */
        if (o->pos[1] + o->rootMove[1] <= *(f32 *)((s32)o + 0x170)) {
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            o->pos[1] = o->floorY;
            o->act[2]++;
            play_footstep_sound(o, 2);
        }
        break;
    case 4:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1019, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        Eff_SpawnWaterSplash(o, 1);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Both games. */
void actor_action_one_state59_motion101a(DrawObjFull *o) {
    o->moveFlags |= 0x10;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unk31[1] = gOptionsHalfRate[0] ? 5 : 10;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x101A, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Both games. */
void actor_action_one_state5a_halfturn(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x101B, 0.0f, 20.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000; /* match: the halfturn adds the signed immediate */
        Char_StartMotion(o, 0x101C, 0.0f, 0.0f);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* File 1 only. */
void actor_action_one_state62_class(DrawObjFull *o) {
    u8 cond = o->condition;
    u16 m;

    if (o->status & 8) {
        cond = 3;
    }
    o->moveFlags |= 0x18;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x29;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        m = D_006E77B0[o->prevCondition][cond];
        if (m == 0x2050) {
            RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        } else {
            Char_StartMotion(o, (s16)m, 0.0f, 20.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        break;
    }
}

void Char_SetStopStatus(DrawObjFull *o);
void Char_StepWalk(DrawObjFull *o);
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b);
void actor_action_one_states_09_0a_0b(DrawObjFull *o);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o);
void announce_own_player_left_room(s32 id);
extern f32 D_006E78FC[];       /* D_006E78F0[].open: the frame the door opens */

/* Action one, step 0x38 (going through a door on foot): walks to the door spot (opening the door for action 0x67),
   then after 30 frames (15 at half rate) walks on through it, forward (step 4) or backward (step 6) by which way it
   faces, for the door's walk-on distance. At a door it then fades out and changes rooms; elsewhere it stands.
   File 2 starts the walk with a blend of -16 or -8, by the byte at 0xBB2, and uses its own
   status bit.
   Both games. */
void Char_WalkThroughDoorAndLeave(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->motionKind = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        o->act[2] = 0;
        Char_StepToDoorSpot(o, 0);
        if (o->atDoor && o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        o->status |= VER(0x10000, 0x2000000);
        switch (o->act[1]) {
        case 0x67:
            Actor_StartDoorModelProgram(o, o->doorModel);
            break;
        }
        break;
    case 1:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[3] = 2;
            o->timer0 = 0;
            o->motionKind = 0xA;
        }
        break;
    case 2:
        o->motionKind = 0xA;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->rot[1] = o->moveHeading;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        o->act[2] = 0;
        o->moveSum[2] = o->walkOn;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, VER(10.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f));
        activate_actor_animation_track_banks(o);
        o->act[3]++;
        o->timer0 = gOptions.halfRate ? 15 : 30;
        break;
    case 3:
        if (o->timer0 == 0) {
            if ((u16)((u16)o->rot[1] - (u16)o->standHeading + 0x4000) < 0x8000) {
                o->act[3] = 4;
            } else {
                o->act[3] = 6;
            }
            o->act[2] = 0;
            or_primary_animation_track_flags_82(o);
        } else {
            o->timer0--;
            tick_actor_animation_tracks_candidate(o, 1.0f);
        }
        break;
    case 4:
        if (o->type == 0 && o->atDoor && !((f32)o->timer0++ < D_006E78FC[o->doorAction * 4])) {
            o->act[3]++;
            Char_SetStopStatus(o);
        }
    case 5:
        Char_StepWalk(o);
        o->motionKind = 0xA;
        o->moveSum[2] -= o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            if (!o->atDoor) {
                o->status &= ~VER(0x10000, 0x2000000);
                RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
            } else {
                o->act[3] = 8;
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 15 : 30);
            }
        }
        break;
    case 6:
        if (o->type == 0 && o->atDoor && !((f32)o->timer0++ < D_006E78FC[o->doorAction * 4])) {
            o->act[3]++;
            Char_SetStopStatus(o);
        }
    case 7:
        actor_action_one_states_09_0a_0b(o);
        o->motionKind = 0xA;
        o->moveSum[2] += o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            if (!o->atDoor) {
                o->status &= ~VER(0x10000, 0x2000000);
                RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
            } else {
                o->act[3] = 8;
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 15 : 30);
            }
        }
        break;
    case 8:
        if (o->type == 1) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        } else if (o->fadeTime == 0) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
        }
        break;
    }
}

/* A flag word change of gRoomState (row, bit, on, col) told to the others (online).
   Both games. */
void Net_SendFlagWord(s32 row, s32 bit, s32 on, s32 col) {
    struct {
        u8 kind;
        u8 len;
        u8 unk2[2];
        u8 row;
        u8 bit;
        u8 on;
        u8 col;
        u8 pad[0x28];
    } m;

    if (is_session_submode_1_or_2() != 0) {
        m.kind = 1;
        m.len = 8;
        m.row = row;
        m.bit = bit;
        m.on = on;
        m.col = col;
        func_001AF000(5, &m, 0, 4);
    }
}

/* A flag message from another player (online): 0 an event flag, 1 a flag word, 2 / 3 a mark
   taken or given back (the server's word on it when we're it, is_session_up), 4 several flag
   words' values, 5 invalidate_registry_owner, 6 a room entry's byte, 7 Door_SetLockedAndBindPose, 9
   dispatch_routed_resource_operation,
   10 a player's tables.
   File 1 only. */
#ifndef VERSION_F2
typedef struct {
    u8 claim;
    u8 take;
    s16 value;
} ClaimTakeF1;

typedef struct {
    u8 claim;
    u8 holder;
    u8 granted;
    u8 unk3;
    s16 value;
} ClaimAnswerF1;

typedef struct {
    u8 room;
    u8 slot;
    s16 amount;
} DoorHitF1;

typedef struct {
    u8 kind;
    u8 unk1;
    u8 from;
    u8 unk3;
    union {
        struct {
            u16 flag;
            u8 on;
        } event;
        struct {
            u8 row;
            u8 bit;
            u8 on;
            u8 col;
        } word;
        ClaimTakeF1 take;
        ClaimAnswerF1 answer;
        struct {
            u8 count;
            u8 unk1[3];
            DoorHitF1 hits[1];
        } doors;
        struct {
            u8 set;
            u8 value;
        } released;
        struct {
            u8 room;
            u8 bit;
            u8 on;
        } lock;
        struct {
            u16 slot;
            u8 who;
            u8 op;
            u8 pos[1];
        } item;
        struct {
            u8 a;
            u8 idx;
            u8 b;
            u8 unk3;
            u16 c;
        } tbl;
    } u;
} RoomNetMsgF1;

void Net_RecvFlagMsg(RoomNetMsgF1 *m) {
    s32 i;

    if (is_session_submode_1_or_2() == 0) {
        return;
    }
    switch (m->kind) {
    case 0:
        if (m->u.event.on != 0) {
            D_0048AC10.flagOwner[m->u.event.flag] = m->from + 1;
            EvFlag_Set(m->u.event.flag);
            return;
        }
        EvFlag_Clear(m->u.event.flag);
        break;
    case 1:
        if (m->u.word.on != 0) {
            FlagWord_Set(m->u.word.row, m->u.word.bit, m->u.word.col);
            if (m->u.word.col == 2) {
                Switch_ShowState(m->u.word.row, m->u.word.bit);
            }
        } else {
            FlagWord_Clear(m->u.word.row, m->u.word.bit, m->u.word.col);
        }
        break;
    case 2: {
        ClaimTakeF1 *b = &m->u.take;

        if (is_session_up() == 0) {
            break;
        }
        if (b->take != 0) {
            if (D_0048AC10.claimHolder[b->claim] == 0xFF || D_0048AC10.claimHolder[b->claim] == m->from) {
                D_0048AC10.claimHolder[b->claim] = m->from;
                D_0048AC10.claimStamp[b->claim] = b->value;
                route_claim_slot_owner_timer_update(b->claim, m->from, 0, b->value);
            } else {
                route_claim_slot_owner_timer_update(b->claim, m->from, 1, b->value);
            }
        } else if (D_0048AC10.claimHolder[b->claim] == m->from && D_0048AC10.claimStamp[b->claim] == b->value) {
            D_0048AC10.claimHolder[b->claim] = 0xFF;
            D_0048AC10.claimStamp[b->claim] = -1;
            route_claim_slot_owner_timer_update(b->claim, 0xFF, 0, -1);
        }
        break;
    }
    case 3: {
        ClaimAnswerF1 *b = &m->u.answer;

        if (b->granted != 0) {
            if (gGame.playerNo == b->holder && D_0048AC10.claimCount[b->claim] == b->value) {
                D_0048AC10.claimTime[b->claim] = 0;
            }
        } else if (is_session_up() == 0) {
            if (gGame.playerNo == b->holder && D_0048AC10.claimCount[b->claim] != b->value) {
                request_or_release_timed_claim_slot_using_local_session_owner(b->claim, 0, 0);
                break;
            }
            D_0048AC10.claimHolder[b->claim] = b->holder;
            D_0048AC10.claimStamp[b->claim] = b->value;
        }
        break;
    }
    case 4:
        for (i = 0; i < m->u.doors.count; i++) {
            RoomCounter_Decrease(m->u.doors.hits[i].room, m->u.doors.hits[i].slot, m->u.doors.hits[i].amount);
        }
        break;
    case 5:
        if (is_session_up() != 0) {
            invalidate_registry_owner(m->from);
        }
        break;
    case 6:
        gNetMsg[m->u.released.set][0x5E] = m->u.released.value;
        break;
    case 7:
        Door_SetLockedAndBindPose(m->u.lock.room, m->u.lock.bit, m->u.lock.on);
        break;
    case 9:
        dispatch_routed_resource_operation(m->u.item.slot, m->u.item.who, m->u.item.op, m->u.item.pos);
        break;
    case 10:
        D_0048AC10.timers[m->from].on[m->u.tbl.idx] = m->u.tbl.a;
        D_0048AC10.timers[m->from].arg[m->u.tbl.idx] = m->u.tbl.b;
        D_0048AC10.timers[m->from].count[m->u.tbl.idx] = m->u.tbl.c;
        break;
    }
}
#endif

/* Mark i's state for us: 0 ours (online, only when its value is up to date), else 2 when
   gClaimTimes has it, 1 when not.
   Both games. */
s32 classify_timed_claim_slot_against_local(s32 i) {
    if (is_session_offline() == 1 || is_session_submode_1_or_2() == 0) {
        if (gGame.playerNo == gClaimHolders[i]) {
            return 0;
        }
    } else {
        if (gGame.playerNo == gClaimHolders[i] && gClaimCounts[i] == D_0048AE50[i]) {
            return 0;
        }
    }
    return gClaimTimes[i] == 0 ? 1 : 2;
}

typedef struct {
    void *anim;
    void *root;
    f32 *bones;
} DoorModelAnim;

void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *out);

/* Both games. */
static inline f32 State5f_Add(f32 a, f32 b) {
    return a + b;
}

/* Both games. */
static inline void State5f_VecAdd(Vec3 *a, const Vec3 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

/* Action one, step 0x5F: plays the door-opening motion at the stand spot, offsets the character's position by the
   first root travel and applies the inverse scaled travel to the root and hip bones each frame until the motion ends.
   Both games. */
void actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate(DrawObjFull *o) {
    f32 v[3];
    f32 d[3];
    Mat44 m;
    DoorModelAnim *ma;
    f32 *r;

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->motionKind = 0xA;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, gOptionsHalfRate[0] != 0 ? 0xF : 0x1E);
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, 0.0f);
        ma = (DoorModelAnim *)((u8 *)o->model + 0x820);
        *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
        o->unk92 = o->standHeading;
        flCalcTransVelocity(0.0f, *(f32 *)((u8 *)o + 0x1E8), o->moveSum, ma->root);
        flmatInit((f32 *)&m);
        func_00340310(0, o->unk92, 0, &m);
        flvecApplyMat33(v, o->moveSum, (f32 *)&m);
        State5f_VecAdd((Vec3 *)o->pos, (Vec3 *)v);
        *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        o->moveSum[0] *= -1.0f;
        o->moveSum[1] *= -1.0f;
        o->moveSum[2] *= -1.0f;
        ((Vec3 *)&d[0])->x = o->moveSum[0] * (1.0f / o->scale[1]);
        ((Vec3 *)&d[0])->y = o->moveSum[1] * (1.0f / o->scale[1]);
        ((Vec3 *)&d[0])->z = o->moveSum[2] * (1.0f / o->scale[1]);
        r = ma->bones;
        r[0x11C / 4] += d[0];
        r = ma->bones;
        r[0x120 / 4] += d[1];
        r = ma->bones;
        r[0x124 / 4] += d[2];
        r = ma->bones;
        r[0x70 / 4] += d[0];
        r = ma->bones;
        r[0x74 / 4] += d[1];
        r = ma->bones;
        r[0x78 / 4] += d[2];
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 1:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->doorAction].frame[(u8)o->motionGroup],
                o->motionSpeed)) {
            Actor_StartDoorModelProgram(o, o->doorModel);
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        ma = (DoorModelAnim *)((u8 *)o->model + 0x820);
        o->moveSum[0] += *(f32 *)&o->unk4E4[0];
        o->moveSum[1] = State5f_Add(o->moveSum[1], *(f32 *)&o->unk4E4[1]);
        o->moveSum[2] = State5f_Add(o->moveSum[2], *(f32 *)&o->unk4E4[2]);
        ((Vec3 *)&d[0])->x = o->moveSum[0] * (1.0f / o->scale[1]);
        ((Vec3 *)&d[0])->y = o->moveSum[1] * (1.0f / o->scale[1]);
        ((Vec3 *)&d[0])->z = o->moveSum[2] * (1.0f / o->scale[1]);
        r = ma->bones;
        r[0x11C / 4] += d[0];
        r = ma->bones;
        r[0x120 / 4] += d[1];
        r = ma->bones;
        r[0x124 / 4] += d[2];
        r = ma->bones;
        r[0x70 / 4] += d[0];
        r = ma->bones;
        r[0x74 / 4] += d[1];
        r = ma->bones;
        r[0x78 / 4] += d[2];
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 0xFF:
        o->unk31[1] = gOptionsHalfRate[0] != 0 ? 0x1E : 0x3C;
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}
