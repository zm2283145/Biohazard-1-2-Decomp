// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > step_to_door_spot.c */
/* Bringing a character to the spot in front of a door, and to the right heading, before the door's motion. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "doormot.h"
#include "thing.h"
#include "game_player_decls.h"
#include "options.h"
#include "step_to_door_spot.h"
#include "enums/condition.h"

/* How far a character still has to turn.
   Both games. */
static inline s16 turn_left(DrawObjFull *o) {
    return (u16)o->moveHeading - (u16)o->rot[1];
}

/* Brings a character to the spot (moveStart) and heading (moveHeading) from which it goes through a door, a step a
   call; `how` is 0 when it walks, 1 to slide there, and 2 or 3 with other motions. From near, it turns on the spot
   while it is moved over (0xF2); from afar it starts to walk (0xF0) and walks the rest along a curve (0xF1). Returns 1
   when it is there (0xF3).
   Both games. */
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how) {
    Vec3 to;
    Vec3 ahead;
    f32 speed;
    f32 frames;
    f32 t;
    s16 heading;
#ifdef VERSION_F2
    s16 motion;
#else
    u16 motion;
#endif
    s8 done;
#ifdef VERSION_F2
    s32 status;
#else
    MotInfo info;
    MotRef ref;
#endif
    Vec3 way;

    speed = gOptions.halfRate ? 2.0f : 1.0f;
    o->moveFlags |= 0x4000;
    o->moveFlags &= ~2;
    if (how == 1 || (o->status & VER(0x80, 0x20))) {
        return Char_SlideToDoorSpot(o);
    }
    switch (o->act[2]) {
    case 0:
        ((Vec3 *)o->rootMove)->x = 0.0f;
((Vec3 *)o->rootMove)->y = 0.0f;
((Vec3 *)o->rootMove)->z = 0.0f;
#ifndef VERSION_F2
        o->stickHeading = o->moveHeading;
#endif
        o->timer3 = 0;
        ahead.x = o->moveStart[0] - o->pos[0];
        ahead.z = o->moveStart[2] - o->pos[2];
        if (Math_SafeSqrt(ahead.x * ahead.x + ahead.z * ahead.z) < 20.0f || how == 2 || how == 3) {
#ifdef VERSION_F2
            status = o->status;
            o->status &= ~0x800000;
            o->unk_C4E = Char_GetTurnSpeed(o);
            o->status = status;
#else
            o->unk_C4E = Char_GetTurnSpeed(o);
#endif
            o->timer3 = o->unk_C4E == 0 ? 0.0f : flAbs(turn_left(o) / o->unk_C4E);
            if (((s16)(o->moveHeading - o->rot[1]) < 0 ? -1 : 1) == -1) {
                switch (how) {
                case 0:
#ifndef VERSION_F2
                case 1:
#endif
                    Char_StartMotion(o, 0x2003, 0.0f, 10.0f);
                    break;
                case 2:
                    Char_StartMotion(o, 0x2021, 0.0f, 10.0f);
                    break;
                case 3:
                    Char_StartMotion(o, 0x1011, 0.0f, 20.0f);
                    break;
                }
                o->unk_C4E = -o->unk_C4E;
            } else {
                switch (how) {
                case 0:
#ifndef VERSION_F2
                case 1:
#endif
                    Char_StartMotion(o, 0x2003, 0.0f, 10.0f);
                    break;
                case 2:
                    Char_StartMotion(o, 0x2021, 0.0f, 10.0f);
                    break;
                case 3:
                    Char_StartMotion(o, 0x1011, 0.0f, 20.0f);
                    break;
                }
            }
            activate_actor_animation_track_banks(o);
            ((Vec3 *)o->rootMove)->x = 0.0f;
((Vec3 *)o->rootMove)->y = 0.0f;
((Vec3 *)o->rootMove)->z = 0.0f;
            ((Vec3 *)o->moveSum)->x = o->moveStart[0] - o->pos[0];
            ((Vec3 *)o->moveSum)->y = o->moveStart[1] - o->pos[1];
            ((Vec3 *)o->moveSum)->z = o->moveStart[2] - o->pos[2];
            if (o->timer3 < 7) {
                o->unk_C4E = o->unk_C4E * ((1.0f + o->timer3) / 6.0f);
                o->timer3 = 6;
                ((Vec3 *)o->moveSum)->x /= o->timer3;
                ((Vec3 *)o->moveSum)->y /= o->timer3;
                ((Vec3 *)o->moveSum)->z /= o->timer3;
            } else {
                ((Vec3 *)o->moveSum)->x /= o->timer3;
                ((Vec3 *)o->moveSum)->y /= o->timer3;
                ((Vec3 *)o->moveSum)->z /= o->timer3;
            }
            o->act[2] = 0xF2;
        } else {
            o->act[2] = 0xF0;
            Char_StartMotion(o, 0x2001, 0.0f, -20.0f);
        }
        break;
    case 0xF0:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->motionTracks[0].event & 0x10) {
            break;
        }
        o->act[2]++;
        ahead.x = func_003400C0(o->moveHeading);
        ahead.z = func_00340100(o->moveHeading);
        ahead.y = 0.0f;
        to.x = o->moveStart[0] - o->pos[0];
        to.y = o->moveStart[1] - o->pos[1];
        to.z = o->moveStart[2] - o->pos[2];
        ((f32 *)&to)[1] = 0.0f; /* match: and [2] below: through the array, which keeps the vector in place */
        flvecNormalize(&to.x);
        heading = flConvertRtoS(flArcTan2(to.x, ((f32 *)&to)[2]));
        t = flAbs(flvecInnerProduct(&to.x, &ahead.x));
        motion = (s16)(o->moveHeading - heading) > 0 ? 0x201B : 0x201C;
#ifdef VERSION_F2
        Char_StartMotion(o, motion, 0.0f, o->condition == CONDITION_DANGER ? -16.0f : -8.0f);
        o->timer3 = (8.0f + o->motionTracks[0].endFrame) / speed;
#else
        select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate(o, motion, motion, t);
        switch (how) {
        case 0:
            break;
        case 1:
            ref = *Char_GetMotionRef(o, (u16)D_006E78F0[o->doorAction].motion);
            Char_UnpackMotionRef(o, &info, &ref);
            configure_animation_from_actor_resource518_then_store_selected_motion_halfword(o, info.frame1, 1, 0.0f, -1.0f * o->motionTracks[0].endFrame);
            o->motionTracks2[1].endFrame = 0.0f;
            break;
        }
        o->timer3 = (o->motionTracks[0].endFrame - 12.0f) / speed;
#endif
        o->unk_C4E = turn_left(o) / o->timer3;
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        break;
    case 0xF1:
        if (o->timer3 != 0) {
            o->timer3--;
            o->rot[1] += o->unk_C4E;
            way.x = o->moveStart[0] - ((Vec3 *)o->moveSum)->x;
            way.y = o->moveStart[1] - ((Vec3 *)o->moveSum)->y;
            way.z = o->moveStart[2] - ((Vec3 *)o->moveSum)->z;
            frames = VER(o->motionTracks[0].endFrame - 12.0f, o->motionTracks[0].endFrame) / speed;
            t = plFCVFcurveInterpolateHermite((frames - o->timer3) / frames, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
            t *= flvecCalcLength(&way.x);
            flvecNormalize(&way.x);
            way.x *= t;
            way.y *= t;
            way.z *= t;
            o->pos[0] = ((Vec3 *)o->moveSum)->x + way.x;
            o->pos[1] = ((Vec3 *)o->moveSum)->y + way.y;
            o->pos[2] = ((Vec3 *)o->moveSum)->z + way.z;
        }
#ifdef VERSION_F2
        done = tick_actor_animation_tracks_candidate(o, 1.0f);
#else
        switch (how) {
        case 0:
            done = advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(o, o->motionSpeed, o->motionTracks[0].weight);
            break;
        case 1:
            dispatch_actor_category_cleanup_candidate(o, o->motionSpeed);
            advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, o->motionSpeed, 1);
            done = advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, o->motionSpeed, 0);
            blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, o->motionTracks[0].weight, 1.0f - o->motionTracks[0].weight);
            advance_actor_animation_track_and_extract_motion_candidate(o, 1, o->motionSpeed);
            break;
        }
#endif
        if (done > 0) {
            o->act[2] = 0xF3;
        }
        ((Vec3 *)o->rootMove)->x = 0.0f;
((Vec3 *)o->rootMove)->y = 0.0f;
((Vec3 *)o->rootMove)->z = 0.0f;
        break;
    case 0xF2:
        if (o->timer3-- != 0) {
            tick_actor_animation_tracks_candidate(o, 1.0f);
            ((Vec3 *)o->rootMove)->x = 0.0f;
((Vec3 *)o->rootMove)->y = 0.0f;
((Vec3 *)o->rootMove)->z = 0.0f;
            o->rot[1] += o->unk_C4E;
            o->pos[0] += ((Vec3 *)o->moveSum)->x;
            o->pos[1] += ((Vec3 *)o->moveSum)->y;
            o->pos[2] += ((Vec3 *)o->moveSum)->z;
            break;
        }
        /* fall through */
    case 0xF3:
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->rot[1] = o->moveHeading;
        return 1;
    }
    return 0;
}
