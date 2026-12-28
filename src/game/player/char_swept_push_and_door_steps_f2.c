// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_swept_push_and_door_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* Steps of File 2's characters: swept off, letting go of a thing, hit by a door; and how they keep off a wall. */

#include "common.h"
#include "char_swept_push_and_door_steps_f2.h"

MotRef D_00718ED0[2] = {
    {{144, 0, 1, 1}},
    {{144, 0, 51, 51}},
};

u16 D_007329F0[1000] = {
    0x3053, 0x3054, 0x3055, 0x3059, 0x305A, 0x305B, 0x305C, 0x305D, 0x305E, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 117,
    125, 176, 2, 2, 2, 2, 3, 3, 127, 178, 4, 4, 128, 179, 5, 5, 129, 178, 6, 6, 130, 180, 7, 7, 131, 181, 8, 8, 132,
    179, 9, 9, 133, 179, 10, 10, 134, 10, 11, 11, 135, 11, 12, 12, 12, 0, 13, 13, 13, 0, 14, 14, 138, 179, 15, 15,
    139, 15, 16, 119, 140, 178, 17, 120, 141, 179, 18, 121, 142, 178, 19, 122, 143, 178, 20, 123, 144, 179, 21, 124,
    145, 178, 22, 22, 146, 0, 23, 23, 147, 0, 24, 24, 24, 0, 25, 25, 25, 0, 26, 26, 26, 0, 27, 27, 151, 178, 28, 28,
    152, 178, 29, 29, 153, 178, 30, 30, 30, 0, 31, 31, 31, 0, 32, 32, 32, 0, 33, 33, 33, 0, 34, 34, 34, 0, 35, 35, 35,
    0, 36, 36, 36, 0, 37, 37, 37, 0, 38, 38, 38, 0, 39, 39, 39, 0, 40, 40, 40, 0, 41, 41, 41, 0, 42, 42, 42, 0, 43,
    43, 156, 0, 44, 44, 157, 0, 45, 45, 158, 0, 46, 46, 159, 0, 47, 47, 160, 0, 48, 48, 161, 0, 49, 49, 162, 0, 50,
    50, 163, 0, 51, 51, 164, 0, 52, 52, 165, 182, 53, 53, 166, 183, 54, 54, 167, 184, 55, 55, 168, 185, 56, 56, 169,
    186, 57, 57, 57, 176, 58, 58, 58, 58, 59, 59, 59, 59, 60, 60, 60, 60, 61, 61, 61, 61, 62, 62, 62, 62, 63, 63, 63,
    63, 64, 64, 64, 64, 65, 65, 65, 65, 66, 66, 66, 66, 67, 67, 67, 67, 68, 68, 68, 68, 69, 69, 69, 69, 70, 70, 70,
    70, 71, 71, 71, 71, 72, 72, 72, 72, 73, 73, 73, 73, 74, 74, 74, 74, 75, 75, 75, 75, 76, 192, 76, 76, 77, 193, 77,
    77, 78, 78, 78, 78, 79, 79, 79, 79, 80, 117, 125, 176, 81, 117, 125, 176, 82, 117, 125, 176, 83, 83, 83, 0, 84,
    84, 84, 0, 85, 85, 172, 172, 86, 86, 86, 86, 87, 87, 87, 87, 88, 88, 88, 88, 89, 89, 89, 89, 90, 90, 90, 90, 91,
    91, 91, 91, 92, 92, 92, 92, 93, 93, 93, 93, 94, 94, 94, 94, 95, 95, 95, 95, 96, 96, 96, 96, 97, 97, 97, 97, 98,
    98, 98, 98, 99, 99, 99, 99, 100, 100, 100, 100, 101, 101, 101, 101, 102, 102, 102, 102, 103, 103, 103, 103, 104,
    104, 104, 104, 105, 105, 105, 105, 106, 106, 106, 106, 107, 107, 107, 107, 108, 108, 108, 108, 109, 109, 109, 109,
    110, 110, 110, 110, 111, 111, 111, 111, 112, 112, 112, 112, 113, 113, 113, 113, 114, 114, 114, 114, 115, 115, 115,
    0, 116, 116, 116, 0, 1, 117, 125, 176, 1, 117, 125, 176, 1, 117, 125, 176, 0, 0, 0, 0, 187, 218, 218, 176, 188,
    188, 188, 2, 189, 189, 127, 178, 190, 190, 128, 179, 191, 191, 129, 178, 192, 192, 130, 180, 193, 193, 131, 181,
    194, 194, 132, 179, 195, 195, 133, 179, 10, 10, 134, 10, 11, 11, 135, 11, 198, 12, 136, 0, 199, 13, 137, 0, 200,
    14, 138, 179, 201, 15, 139, 15, 202, 202, 140, 178, 203, 203, 141, 179, 204, 204, 142, 178, 205, 205, 143, 178,
    206, 206, 144, 179, 207, 207, 145, 178, 1, 1, 1, 0, 209, 23, 147, 0, 24, 24, 24, 0, 25, 25, 25, 0, 26, 26, 26, 0,
    27, 27, 151, 178, 28, 28, 152, 178, 215, 29, 29, 178, 30, 30, 30, 0, 31, 31, 31, 0, 32, 32, 32, 0, 33, 33, 33, 0,
    34, 34, 34, 0, 35, 35, 35, 0, 36, 36, 36, 0, 37, 37, 37, 0, 38, 38, 38, 0, 39, 39, 39, 0, 40, 40, 40, 0, 41, 41,
    41, 0, 42, 42, 42, 0, 43, 43, 156, 0, 44, 44, 157, 0, 45, 45, 158, 0, 46, 46, 159, 0, 47, 47, 160, 0, 48, 48, 161,
    0, 49, 49, 162, 0, 50, 50, 163, 0, 51, 51, 164, 0, 52, 52, 165, 182, 53, 53, 166, 183, 54, 54, 167, 184, 55, 55,
    168, 185, 56, 56, 169, 186, 57, 57, 57, 176, 58, 58, 58, 58, 59, 59, 59, 59, 60, 60, 60, 60, 61, 61, 61, 61, 62,
    62, 62, 62, 63, 63, 63, 63, 64, 64, 64, 64, 65, 65, 65, 65, 66, 66, 66, 66, 67, 67, 67, 67, 68, 68, 68, 68, 69,
    69, 69, 69, 70, 70, 70, 70, 71, 71, 71, 71, 72, 72, 72, 72, 73, 73, 73, 73, 74, 74, 74, 74, 75, 75, 75, 75, 76,
    192, 76, 76, 77, 193, 77, 77, 78, 78, 78, 78, 79, 79, 79, 79, 208, 208, 125, 176, 210, 210, 125, 176, 1, 1, 1,
    176, 83, 83, 83, 0, 84, 84, 84, 0, 85, 85, 85, 172, 86, 86, 86, 86, 87, 87, 87, 87, 88, 88, 88, 88, 89, 89, 89,
    89, 90, 90, 90, 90, 91, 91, 91, 91, 92, 92, 92, 92, 93, 93, 93, 93, 94, 94, 94, 94, 95, 95, 95, 95, 96, 96, 96,
    96, 97, 97, 97, 97, 98, 98, 98, 98, 99, 99, 99, 99, 100, 100, 100, 100, 101, 101, 101, 101, 102, 102, 102, 102,
    103, 103, 103, 103, 104, 104, 104, 104, 105, 105, 105, 105, 106, 106, 106, 106, 107, 107, 107, 107, 108, 108, 108,
    108, 109, 109, 109, 109, 110, 110, 110, 110, 111, 111, 111, 111, 112, 112, 112, 112, 113, 113, 113, 113, 114, 114,
    114, 114, 115, 115, 115, 0, 116, 116, 116, 0, 187, 218, 1, 0, 187, 218, 1, 0, 187, 218, 1, 0, 187, 218, 1, 0, 187,
    218, 1, 0, 187, 218, 1, 0, 187, 218, 1, 0, 187, 218, 1, 0, 187, 218, 1, 0,
};

/* Stands the character up again: action 1, step 0, with its standing motion.
   File 2 only. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    ActorF2 *a = (ActorF2 *)o;

    a->motionKind = 0;
    o->actionFlags &= ~1;
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 1;
    a->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    activate_actor_animation_track_banks(o);
}

/* Starts a step of an action.
   File 2 only. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Step 0x90: is swept off by who hit it: falls into the water where there is some, else takes a hit; then gets up.
   Runs when func_0059CC00 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepSweptOff(DrawObjFull *o) {
    ActorF2 *a = (ActorF2 *)o;
    u8 kind = 0;

    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        a->unkD14 = 1;
        Char_SaveStart(o);
        if (Char_Get(a->hitterType, a->hitterIndex) == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        Coll_GetFloorHeight((Vec3 *)o->pos, &kind, 2);
        if (a->inWater == 0 || kind == 2) {
            a->hitStrength = 2;
            start_step(o, 3, 0);
        } else {
            Char_StartMotionRef(o, 0.0f, 20.0f, &D_00718ED0[(u8)o->motionGroup]);
            request_random_actor_sound_variant(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((ActorF2 *)a, 1.0f) != 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptionsHalfRate[0] ? 30 : 60;
        Coll_GetFloorHeight((Vec3 *)o->pos, &kind, 3);
        if (kind == 3) {
            start_step(o, 1, 0x4A);
        } else {
            stand_again(o, 10.0f);
        }
        break;
    }
}

/* Motion kinds 0x38 and 0xA: goes to a door's spot and strikes the door, which then throws it back.
   Runs as entry 179 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
extern f32 D_002491B4;
void Char_StepHitByOwnDoor(DrawObjFull *o) {
    ActorF2 *a = (ActorF2 *)o;

    o->moveFlags |= 0xD;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x38;
        a->unkD14 = 1;
        Char_SaveStart(o);
        a->unkBC0 = 1.0f;
        o->moveStart[0] = a->standPos[0];
        o->moveStart[2] = a->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = a->standHeading;
        Char_StepToDoorSpot(o, 1);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1) != 0) {
            o->act[2] = 1;
            o->motionKind = 0xA;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0xA;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->rot[1] = o->moveHeading;
        a->unkBC0 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, (s16)(a->doorAction == 0x33 ? 0x202D : 0x202E), 0.0f, -10.0f);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 0.0f, a->unkBC0) != 0) {
            Actor_StartDoorModelProgram(o, (u8)o->doorModel);
        }
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 10.0f, a->unkBC0) != 0) {
            a->unk11C = 0;
            a->hitterType = 0xFF;
            a->hitterIndex = 0xFF;
            a->hitterOwnerType = 0xFF;
            a->hitterOwnerIndex = 0xFF;
            a->damage = 0;
            o->hurtStep = 0;
            a->hitStrength = 1;
            a->hitMotion = 0xB;
            a->hitKind = 0;
            a->hitFlags = 0;
            o->hitDir[0] = 0.0f;
            o->hitDir[1] = 0.0f;
            o->hitDir[2] = -1.0f;
            flvecRotY(o->hitDir, D_002491B4 * (f32)(s32)(u16)(o->rot[1] + 0x7FFF + 1) / 65536.0f);
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
            o->act[0] = 3;
            o->act[1] = o->hurtStep;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        tick_actor_animation_tracks_candidate((ActorF2 *)a, a->unkBC0);
        break;
    }
}

/* Step 0x6C: puts its weapon away and goes behind a door to hide, for 1 to 10 seconds.
   Runs as entry 108 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepGoIntoHiding(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    o->status |= 0x800;
    if (Char_TakeMotionChange(o) != 0) {
        stand_again(o, 10.0f);
        serialize_actor_state_message_candidate(o, 1);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B;
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        set_resource_instance_high_flag(o->handItem, 0);
        if (is_locally_controlled_actor(o) == 1) {
            Log_EventRecordWithValues(0x10, 0, 0);
        }
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_0071DC58);
        activate_actor_animation_track_banks(o);
        Player_StartYawModelTask(o, (u8)o->doorModel, 4);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)o, 1.0f) == 1) {
            o->timer3 = gOptionsHalfRate[0] ? (random_number(1) % 540 + 60) / 2 : random_number(1) % 540 + 60;
            start_step(o, 1, 0x6D);
            o->rot[1] += 0x8000;
            serialize_actor_state_message_candidate(o, 1);
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 0.0f, D_0071DC78);
        }
        break;
    }
}

/* Motion kind 0xB: climbs off a thing of the room, with another motion for a high one, and gives its place on it free.
   Runs as entry 55 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepClimbOffRoomModel(DrawObjFull *o) {
    o->moveFlags |= 0xF;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->status |= 0x1000000;
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB;
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
        ((ActorF2 *)o)->unkBC0 = 1.0f;
        o->rot[1] = (s16)o->act[3] << 8;
        o->act[2] = 1;
    case 1:
        o->act[2]++;
        if (o->status & 0x1000000) {
            o->status &= ~0x1000000;
            if (is_session_submode_1_or_2() == 1) {
                if (is_session_up() == 0) {
                    func_0068AA90(o->unkCB0, o->kind);
                }
            } else {
                func_0068AA90(o->unkCB0, o->kind);
            }
        }
        or_primary_animation_track_flags_82(o);
        switch ((u32)func_0068B270(o->unkCB0)) {
        case 100:
        default:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071DF20);
            break;
        case 200:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071DF28);
            break;
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)o, ((ActorF2 *)o)->unkBC0) > 0) {
            o->act[2]++;
            func_0068AA90(o->unkCB0, o->kind);
            o->unkCB0 = 0;
        }
        break;
    case 3:
        stand_again(o, 10.0f);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    }
}

/* Starts a motion by the kind of weapon and the condition: the first of two (`how` 0), the second (1), or none (2).
   Runs when Char_StepAimWhileWalking calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StartWeaponKindMotion(DrawObjFull *o, s32 how) {
    ShortVec4 ref;
    s32 n = random_number(1) % 3;
    u16 motion = D_006E5945[(u16)o->weaponKind].kind;

    switch ((u8)how) {
    case 0:
        motion = D_006F17B2[(u16)motion].id[o->aimHeight];
        ref = *(ShortVec4 *)Char_GetMotionRef(o, motion);
        break;
    case 1:
        switch ((u16)motion) {
        case 8:
            motion = D_007329F0[n * 3 + o->aimHeight];
            ref = *(ShortVec4 *)Char_GetMotionRef(o, motion);
            break;
        default:
            motion = D_006F17BA[(u16)motion].id[o->aimHeight];
            ref = *(ShortVec4 *)Char_GetMotionRef(o, motion);
            break;
        }
        break;
    case 2:
        return;
    }
    func_005A5000(o, (MotRef *)&ref, 0.0f, 10.0f, 0);
    o->motion = motion;
}

/* Moves the character back from what stands within 200 units ahead: 41 units away from it, or 141 from a thing of the
   room.
   Runs when initialize_numeric_action27_contact calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_KeepOffWallAhead(DrawObjFull *o) {
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 from;
    Vec3 to;
    Vec3 off;

    from.x = 0.0f;
    from.y = 10.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 10.0f;
    to.z = 200.0f;
    flvecRotY(&from, D_00239CB0 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
    flvecRotY(&to, D_00239CB0 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
    /* match: the vectors are read and written through two views here, so that no address is kept in a register */
    ((f32 *)&from)[0] += ((Vec3 *)o->pos)->x;
    ((f32 *)&from)[1] += ((Vec3 *)o->pos)->y;
    ((f32 *)&from)[2] += ((Vec3 *)o->pos)->z;
    ((f32 *)&to)[0] += ((Vec3 *)o->pos)->x;
    ((f32 *)&to)[1] += ((Vec3 *)o->pos)->y;
    ((f32 *)&to)[2] += ((Vec3 *)o->pos)->z;
    if (Grid_ShortenSegment(&from.x, &to.x, &hit.x, &normal.x, -1, 0, &kind) != 0) {
        ((f32 *)&off)[0] = 0.0f;
        ((f32 *)&off)[1] = 0.0f;
        ((f32 *)&off)[2] = (kind & 0x8000) ? 141.0f : 41.0f;
        flvecRotY(&off, D_00239CB0 * (f32)(s32)(u16)(o->rot[1] + 0x7FFF + 1) / 65536.0f);
        ((f32 *)&hit)[1] = o->pos[1];
        ((Vec3 *)o->pos)->x = hit.x + off.x;
        ((Vec3 *)o->pos)->y = hit.y + off.y;
        ((Vec3 *)o->pos)->z = hit.z + off.z;
    }
}

/* Which side of a thing of the room is within 200 units ahead, 10 units to one side: 1 to 4, or 0 when there is none.
   Runs when Char_CheckStruggleFree, play_side_motion_and_classify_collision and Char_StepSideRoll call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
u8 Char_FindSideOfRoomModel(DrawObjFull *o, s16 side) {
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 from;
    Vec3 to;
    f32 x;

    if (side == 0) {
        x = 0.0f;
    } else if (side == 0x4000) {
        x = 10.0f;
    } else {
        x = -10.0f;
    }
    from.x = x;
    from.y = 10.0f;
    from.z = 0.0f;
    to.x = x;
    to.y = 10.0f;
    to.z = 200.0f;
    flvecRotY(&from, D_00239CB0 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
    flvecRotY(&to, D_00239CB0 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
    /* match: the vectors are read and written through two views here, so that no address is kept in a register */
    ((f32 *)&from)[0] += ((Vec3 *)o->pos)->x;
    ((f32 *)&from)[1] += ((Vec3 *)o->pos)->y;
    ((f32 *)&from)[2] += ((Vec3 *)o->pos)->z;
    ((f32 *)&to)[0] += ((Vec3 *)o->pos)->x;
    ((f32 *)&to)[1] += ((Vec3 *)o->pos)->y;
    ((f32 *)&to)[2] += ((Vec3 *)o->pos)->z;
    if (Grid_ShortenSegment(&from.x, &to.x, &hit.x, &normal.x, -0x7000, 0, &kind) != 0) {
        if (!(kind & 0x9000)) {
            return 0;
        }
        switch (((kind & 0xFFFF0000) >> 16) & 0xF00) {
        case 0x200:
            return 1;
        case 0x400:
            return 2;
        case 0x100:
            return 3;
        }
    }
    return kind & 0x8000 ? 4 : 0;
}
