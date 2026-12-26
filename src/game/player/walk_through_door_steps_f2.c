// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > walk_through_door_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters who walk out of a room through a door, or come in through one. */

#include "common.h"
#include "enums/condition.h"
#include "walk_through_door_steps_f2.h"
#include "enums/actor_type.h"

/* Finds the floor at `spot` for the character, who stays where it is.
   File 2 only. */
static inline void stand_on_floor_at(DrawObjFull *o, f32 *spot) {
    Vec3 at = *(Vec3 *)o->pos;

    *(Vec3 *)o->pos = *(Vec3 *)spot;
    o->pos[1] = at.y;
    Char_UpdateFloor(o);
    *(Vec3 *)o->pos = at;
}

/* Draws our own character where its model still is on the way.
   File 2 only. */
static inline void hold_model_back(DrawObjFull *o, f32 **bones) {
    if (o->kind == gGame.playerNo) {
        bones[2][0x124 / 4] -= o->moveSum[2];
        bones[2][0x78 / 4] -= o->moveSum[2];
        stop_root(o);
    }
}

/* Holds the model back by the way that is left.
   File 2 only. */
static inline void draw_model_back(DrawObjFull *o) {
    ObjModel *m = o->model;

    ((f32 *)m->unk828)[0x124 / 4] -= o->moveSum[2];
    ((f32 *)m->unk828)[0x78 / 4] -= o->moveSum[2];
    o->rootMove[0] = 0.0f;
    o->rootMove[1] = 0.0f;
    o->rootMove[2] = 0.0f;
}

/* Lets the model come after the character; there, it goes on with its next step.
   File 2 only. */
static inline void hold_until_there(DrawObjFull *o) {
    o->moveSum[2] -= flAbs(o->rootMove[2]);
    if (!(o->moveSum[2] <= 0.0f)) {
        draw_model_back(o);
    } else {
        switch (o->act[1]) {
        case 0x43:
            o->act[2]++;
            break;
        case 0x66:
            start_step(o, 1, 0x74);
            serialize_actor_state_message_candidate(o, 1);
            break;
        }
        stop_root(o);
    }
}

/* Goes to its place at a door by sliding there while its motion plays.
   Runs when Char_StepToDoorSpot calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_SlideToDoorSpot(DrawObjFull *o) {
    f32 d[3];
    MotInfo info;
    MotRef ref;
    f32 n;
    f32 near;
    s16 m;
    u32 w;

    switch (o->act[2]) {
    case 0:
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        if (o->status & 0x20) {
            Char_StartMotion(o, 0x2003, 0.0f, -16.0f);
            o->timer3 = gOptions.halfRate != 0 ? 8 : 16;
            o->act[2] = 0xF0;
            break;
        }
        switch (o->doorAction) {
        case 1:
        case 3:
        case 5:
        case 9:
        case 0x21:
        case 0x27:
        case 0x2A:
        case 0x2E:
        case 0x33:
        default:
            m = 0x201B;
            near = 40.0f;
            if ((u16)((s16)func_00346C50(o->pos, o->moveStart) - o->moveHeading) < 0x8000) {
                m = 0x201C;
                near = 40.0f;
            }
            break;
        case 2:
        case 4:
        case 6:
        case 0xA:
        case 0x22:
        case 0x28:
        case 0x13:
        case 0x34:
            m = 0x201C;
            near = 40.0f;
            if ((u16)((s16)func_00346C50(o->pos, o->moveStart) - o->moveHeading) > 0x8000) {
                m = 0x201B;
                near = 40.0f;
            }
            break;
        }
        d[0] = o->moveStart[0] - o->pos[0];
        d[1] = o->moveStart[1] - o->pos[1];
        d[2] = o->moveStart[2] - o->pos[2];
        if (!(flAbs(flvecCalcLength(d)) <= near)) {
            Char_StartMotion(o, m, 0.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f);
            w = *(u32 *)&D_006E78F0[o->doorAction];
            if (w & 0xF000) {
                ref = *Char_GetMotionRef(o, w & 0xFFFF);
                Char_UnpackMotionRef(o, &info, &ref);
                Actor_StartTrackMotionSet1(o, info.frame1, 1, 0.0f, -1.0f * o->motionTracks[0].endFrame);
                o->motionTracks2[1].endFrame = 0.0f;
            } else if (w & 0xFFF) {
                Actor_StartTrackMotionSet1(o, w & 0xFFF, 1, 0.0f, -1.0f * o->motionTracks[0].endFrame);
                o->motionTracks2[1].endFrame = 0.0f;
            }
            o->timer3 = gOptions.halfRate != 0 ? o->motionTracks[0].endFrame / 2.0f : o->motionTracks[0].endFrame;
            o->act[2] = 0xF1;
        } else {
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, -16.0f);
            o->timer3 = gOptions.halfRate != 0 ? 8 : 16;
            o->act[2] = 0xF0;
        }
        break;
    case 0xF0:
    case 0xF1:
        if (o->timer3 != 0) {
            switch (o->act[2]) {
            case 0xF0:
                n = gOptions.halfRate != 0 ? 8 : 16;
                break;
            case 0xF1:
                n = gOptions.halfRate != 0 ? o->motionTracks[0].endFrame / 2.0f : o->motionTracks[0].endFrame;
                break;
            }
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, n - o->timer3, n);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, n - o->timer3, n);
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
                return 1;
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        break;
    }
    return 0;
}

/* Step 0x67: goes to the door, waits until it has opened by itself, and walks out, forwards or backwards as it stands.
   Runs as entry 103 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Char_WalkThroughDoorAndLeave(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->motionKind = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        goal_from_spot(o);
        o->act[2] = 0;
        Char_StepToDoorSpot(o, 0);
        if (o->atDoor != 0 && o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        o->status |= 0x2000000;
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
        place_at_goal(o);
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        o->act[2] = 0;
        o->moveSum[2] = o->walkOn;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, Char_GetBlendByCondition(o));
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
        if (o->type == ACTOR_TYPE_PLAYER && o->atDoor != 0 && !((f32)o->timer0++ < D_006E78FC[o->doorAction * 4])) {
            o->act[3]++;
            Char_SetStopStatus(o);
        }
    case 5:
        Char_StepWalk(o);
        o->motionKind = 0xA;
        o->moveSum[2] -= o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            if (o->atDoor == 0) {
                o->status &= ~0x2000000;
                stand_again(o, 10.0f);
            } else {
                o->act[3] = 8;
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 15 : 30);
            }
        }
        break;
    case 6:
        if (o->type == ACTOR_TYPE_PLAYER && o->atDoor != 0 && !((f32)o->timer0++ < D_006E78FC[o->doorAction * 4])) {
            o->act[3]++;
            Char_SetStopStatus(o);
        }
    case 7:
        actor_action_one_states_09_0a_0b(o);
        o->motionKind = 0xA;
        o->moveSum[2] += o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            if (o->atDoor == 0) {
                o->status &= ~0x2000000;
                stand_again(o, 10.0f);
            } else {
                o->act[3] = 8;
                Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 15 : 30);
            }
        }
        break;
    case 8:
        if (o->type == ACTOR_TYPE_NPC) {
            stand_again(o, 10.0f);
        } else if (o->fadeTime == 0) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
        }
        break;
    }
}
#endif

/* Steps 0x2C and 0x68: comes in through a door. Our own character is put at the end of its way at once, and its model
   follows.
   Runs as entries 44 and 104 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepWalkInFromDoor(DrawObjFull *o) {
    f32 v[3];
    f32 **bones = (f32 **)((BonesOfModel *)o->model)->bones;

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->noHitTimer = 0xFF;
    o->moveFlags |= 0x4000;
    if (o->doorAction == 0x31) {
        o->flags |= 0x4000000;
    }
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[2] = 0;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->motion = 0;
        o->rot[1] = o->standHeading;
        start_actor_ce8_highbyte_increase(o, 0, gOptions.halfRate ? 15 : 30);
        if (o->kind == gGame.playerNo) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = o->walkOn;
            flvecRotY(v, kGpTwoPi * (f32)(s32)(u16)o->rot[1] / 65536.0f);
            ((Vec3 *)o->pos)->x += ((Vec3 *)v)->x;
            ((Vec3 *)o->pos)->y += ((Vec3 *)v)->y;
            ((Vec3 *)o->pos)->z += ((Vec3 *)v)->z;
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        }
        o->moveSum[2] = o->walkOn;
        switch (o->act[1]) {
        case 0x68:
            o->motionKind = 0xA;
            Actor_StartDoorModelProgram(o, o->doorModel);
            or_primary_animation_track_flags_82(o);
            Char_StartMotion(o, 0x2051, 0.0f, 0.0f);
            activate_actor_animation_track_banks(o);
            o->act[3] = 1;
            o->timer0 = gOptions.halfRate ? 30 : 60;
            break;
        default:
            o->motionKind = 0x44;
            Char_StepWalk(o);
            o->act[3] = 2;
            o->timer0 = 0;
            break;
        }
        if (o->kind == gGame.playerNo) {
            stand_on_floor_at(o, o->standPos);
        }
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            hold_model_back(o, bones);
        } else {
            o->noHitTimer = gOptions.halfRate ? 30 : 60;
            stop_root(o);
            stand_again(o, 10.0f);
        }
        break;
    case 1:
        if (o->timer0 == 0) {
            o->act[3] = 2;
            o->act[2] = 0;
            or_primary_animation_track_flags_82(o);
            if (o->kind == gGame.playerNo) {
                bones[2][0x124 / 4] = 0.0f;
                bones[2][0x78 / 4] = 0.0f;
            }
            o->motionKind = 1;
            Char_StepWalk(o);
            o->motionKind = 0x44;
        } else {
            o->timer0--;
            tick_actor_animation_tracks_candidate(o, 1.0f);
        }
        if (o->act[1] == 0x68) {
            o->motionKind = 0xA;
        }
        if (o->kind == gGame.playerNo) {
            stand_on_floor_at(o, ((BonesOfModel *)o->model)->bones[2]->m[3]);
        }
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            hold_model_back(o, bones);
        } else {
            o->noHitTimer = gOptions.halfRate ? 30 : 60;
            stop_root(o);
            start_step(o, 1, 0);
            serialize_actor_state_message_candidate(o, 1);
            stand_again(o, 10.0f);
        }
        break;
    case 2:
        o->motionKind = 1;
        Char_StepWalk(o);
        o->motionKind = 0x44;
        if (o->act[1] == 0x68) {
            o->motionKind = 0xA;
        }
        if (o->kind == gGame.playerNo) {
            stand_on_floor_at(o, ((BonesOfModel *)o->model)->bones[2]->m[3]);
        }
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            hold_model_back(o, bones);
        } else {
            o->noHitTimer = gOptions.halfRate ? 30 : 60;
            stop_root(o);
            start_step(o, 1, 0);
            serialize_actor_state_message_candidate(o, 1);
            stand_again(o, 10.0f);
        }
        break;
    }
}

/* Step 0x3A: comes in through a door as far as what stands ahead of it lets it.
   Runs as entry 58 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Char_StepProbeWalkTo(DrawObjFull *o) {
    Vec3 v;

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->motionKind = 0x44;
        o->act[2] = 0;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, gOptions.halfRate ? 15 : 30);
        o->motionSpeed = 1.0f;
        o->motion = 0;
        o->rot[1] = o->standHeading;
        if (Char_ProbeAhead(o, -1, 0, o->walkOn)) {
            v = *(Vec3 *)o->probeHit;
            v.y = o->pos[1];
            o->moveSum[2] = flvecCalcDistance(o->pos, &v) - 55.0f;
        } else {
            o->moveSum[2] = o->walkOn;
        }
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = o->moveSum[2];
        flvecRotY(&v, kGpTwoPi * (s32)(u16)o->rot[1] / 65536.0f);
        o->pos[0] += v.x;
        o->pos[1] += ((f32 *)&v)[1];
        o->pos[2] += ((f32 *)&v)[2];
        *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        o->motionKind = 1;
        Char_StepWalk(o);
        o->motionKind = 0x44;
        stand_on_floor_at(o, ((f32 **)&o->model->unk828)[0] + 12);
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            draw_model_back(o);
        } else {
            o->act[3] = 2;
            break;
        }
        o->act[3] = 1;
        break;
    case 1:
        o->motionKind = 1;
        Char_StepWalk(o);
        o->motionKind = 0x44;
        stand_on_floor_at(o, ((f32 **)&o->model->unk828)[0] + 12);
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            draw_model_back(o);
        } else {
            o->act[3]++;
        }
        break;
    case 2:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stop_root(o);
        stand_again(o, 10.0f);
        break;
    }
}
#endif

/* Steps 0x43 and 0x66: goes on on the other side of a door while its model catches up.
   Runs as entries 67 and 102 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Char_StepCrawlUnder(DrawObjFull *o) {
    o->moveFlags |= 0x1D;
    o->flags |= 0x10000;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0: {
        Vec3 v;

        o->act[2]++;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->motionKind = 7;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, gOptions.halfRate ? 15 : 30);
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x2021, 0.0f, 3.0f);
        activate_actor_animation_track_banks(o);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = o->walkOn;
        o->moveSum[2] = o->walkOn;
        flvecRotY(&v, kGpTwoPi * (s32)(u16)o->rot[1] / 65536.0f);
        o->pos[0] += v.x;
        o->pos[1] += ((f32 *)&v)[1];
        o->pos[2] += ((f32 *)&v)[2];
        *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        hold_until_there(o);
        break;
    }
    case 1:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        hold_until_there(o);
        break;
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x2024, 0.0f, 10.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stop_root(o);
        stand_again(o, 10.0f);
        break;
    }
}
#endif
