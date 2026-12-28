// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > hurt > struck_f2.c */
/* A character is hit, File 2: the step that makes it stagger, fall, slide, or slump against a wall.

   How the games differ: File 1's step is Char_StepStruck in hurt.c.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "game_player_decls.h"
#include "game_player_hurt_decls.h"
#include "hurt_blown_away.h"
#include "struck_f2.h"
#include "enums/condition.h"

/* A full turn, in radians. */
#define TWO_PI 6.2831855f

Vec3 D_00719120 = {
    0.0f, 0.0f, 1.0f,
};

FlightDef gFlightDefs[4] = {
    { 4.0f, 250.0f, 1.5f, 0.1f, 16.0f },
    { 4.0f, 250.0f, 1.5f, 0.1f, 16.0f },
    { 4.0f, 150.0f, 2.5f, 0.1f, 16.0f },
    { 4.0f, 150.0f, 2.5f, 0.1f, 16.0f },
};

/* A character is hit.

   What the player sees: the character flinches toward or away from the blow. A light hit is a stagger; a hard hit
   (strength 2) throws it down and it slides along the floor. With a wall right behind it, it staggers on the spot, or
   slumps down against the wall if the wall can be leaned on. In deep water it has its own two animations.
   When the game runs it: once a frame while the character is in this step of the hurt action.
   In: o, the character. Out: nothing.

   The pieces, by the number in act[2]:
        0       work out which way it is knocked (act[3]: 1 forwards, 0 backwards) and start the animation
        1, 2    play the stagger to its mark; then back to standing
        3, 4    the throw of a hard hit: fly back, slowing, until it meets the floor
        5, 6    hit the floor and slide to a stop; then 0xFF
        10-12   slump against the wall; then action 1, step 0x81 (sitting against a wall)
        0xFF    lie knocked down (Char_KnockDownF2)

   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void func_0059D490(DrawObjFull *o) {
    Vec3 dir = gStruckDirection;
    u8 kind;
    u8 ground;
    DrawObjFull *by;
    FlightDef *d;
    f32 frames;
    f32 floor;
    s32 blocked;
    s32 back;
    u8 condition;
    s16 motion;
    s16 way;
    s32 hit;
    f32 zero[3];

    o->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    /* A hit with any strength makes it safe from more hits for now; hit flag 1 takes that away again. */
    if (o->hitStrength) {
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    if (o->hitFlags & 1) {
        o->noHitTimer = 0;
    }
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x90; /* what others see it doing: 0x90, "being shoved or knocked over" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        /* A hit of strength 0: safe from hits for 10 frames of game time only. */
        if (o->hitStrength == 0) {
            o->noHitTimer = gOptions.halfRate ? 5 : 10;
        }
        /* Its cry: sound 8 or 9 for hit flag 1; otherwise one of its two usual cries and the hit effect. */
        if (o->hitFlags & 1) {
            request_class0_actor_sound(o, random_number(1) % 2 + 8);
        } else {
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        /* Which way is it knocked? Hurt step 0xC: forwards or backwards at random, and no wall test. */
        if (o->hurtStep == 0xC) {
            o->act[3] = random_number(1) & 1;
            blocked = 0;
        } else {
            /* Otherwise find who hit it. For a shot (hitter type 9) that is the shot's owner; hurt step 0x55 has
               nobody. */
            switch (o->hitterType) {
            case 9:
                if (o->hurtStep == 0x55) {
                    by = NULL;
                } else {
                    switch (o->hitterOwnerType) {
                    case 0:
                    case 1:
                        by = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
                        break;
                    default:
                        by = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
                        break;
                    }
                }
                break;
            default:
                by = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
                break;
            }
            /* Nobody to blame: use the hit's own direction, turned round; if that points up or down, use the way the
               character faces (at random for a light hit, straight back for a hard one). */
            if (by == NULL || by->active == 0) {
                dir = *(Vec3 *)o->hitDir;
                /* Written this way so it rebuilds the original exactly; the game plays the same. match: y as the
                   vector's second number, or its address is kept */
                if (!(flAbs(((f32 *)&dir)[1]) < 1.0f) || o->hurtStep == 0xC) {
                    if (o->hitStrength == 0) {
                        dir.x = o->forward[0] * (random_number(1) ? -1.0f : 1.0f);
                        dir.y = o->forward[1] * (random_number(1) ? -1.0f : 1.0f);
                        dir.z = o->forward[2] * (random_number(1) ? -1.0f : 1.0f);
                    } else {
                        dir.x = -1.0f * o->forward[0];
                        dir.y = -1.0f * o->forward[1];
                        dir.z = -1.0f * o->forward[2];
                    }
                } else {
                    dir.x *= -1.0f;
                    dir.y *= -1.0f;
                    dir.z *= -1.0f;
                }
            /* Somebody: the line from them to the character; or, when the hit names an angle (unk14C), the attacker's
               heading turned by it. */
            } else if (o->unk14C == 0) {
                dir.x = o->pos[0] - by->pos[0];
                dir.y = o->pos[1] - by->pos[1];
                dir.z = o->pos[2] - by->pos[2];
                flvecNormalize(&dir.x);
            } else {
                flvecRotY(&dir.x, TWO_PI * (s32)(u16)(by->rot[1] + ((s16)o->unk14C << 8)) / 65536.0f);
            }
            /* act[3] is 1 when that direction is forwards for the character. Turn the character to line up with it
               (facing along it, or with its back to it). */
            o->act[3] = (flvecInnerProduct(o->forward, &dir.x) < 0.0f) ^ 1;
            if (dir.x == 0.0f) {
                dir.x = 0.0001f;
            }
            o->rot[1] = flConvertRtoS(flArcTan2(dir.x, dir.z));
            if (o->act[3] == 0) {
                o->rot[1] += 0x8000;
            }
            /* Is there a wall 60 units that way? "blocked" becomes 1 for a wall, 2 for a wall it can slump against. */
            hit = Char_ProbeAhead(o, 0x1FFFF, 0, o->act[3] ? 60.0f : -60.0f);
            blocked = hit != 0;
            if (blocked) {
                blocked = Char_LookUpMotionVariantEntry(o, 0x1FF) != 0;
            }
            if ((hit & 0x9000) && (((hit & 0xFFFF0000) >> 16) & 0x800)) {
                blocked = 2;
            }
        }
        /* Standing in deep water (floor kind 3): one of two water animations, by the hit's strength, and nothing else.
           */
        if (o->inWater) {
            ground = 0;
            Coll_GetFloorHeight(o->pos, &ground, 0xFF);
            if (ground == 3) {
                if (o->act[3]) {
                    o->rot[1] += 0x8000;
                }
                o->act[3] = 0;
                switch (o->hitStrength) {
                case 0:
                    Char_StartMotion(o, 0x1045, 0.0f, 10.0f);
                    break;
                case 1:
                case 2:
                default:
                    Char_StartMotion(o, 0x1046, 0.0f, 10.0f);
                    break;
                }
                break;
            }
        }
        /* A plain wall: stagger on the spot (0x1021 or 0x1022). No wall: the animation for this hit and side; a hard
           hit goes on to the throw (piece 3). */
        if (blocked != 2) {
            if (blocked) {
                Char_StartMotion(o, o->act[3] ? (s16)0x1022 : (s16)0x1021, 0.0f, 10.0f);
            } else {
                if (o->act[1] == 0x4A) {
                    o->act[3] = random_number(1) & 1;
                }
                o->unk_C32 = select_hit_response_motion(o, o->act[3] != 0);
                motion = o->unk_C32;
                if (o->act[1] != 0x40 && o->hitStrength == 0) {
                    condition = o->condition;
                    o->condition = CONDITION_FINE;
                    Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
                    o->condition = condition;
                }
                Char_StartMotion(o, motion, 0.0f, 10.0f);
                if (o->hitStrength == 2) {
                    o->act[2] = 3;
                    Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
                }
            }
        } else {
            /* A wall to slump against: stand 50 units out from it, back or front to the wall, and go to piece 10. */
            o->act[2] = 10;
            o->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
            zero[0] = 0.0f;
            zero[1] = 0.0f;
            zero[2] = 0.0f;
            way = Geom_HeadingTo(zero, o->probeNormal);
            o->rot[1] = o->startHeading;
            o->pos[0] = o->probeHit[0] + 50.0f * Angle_Sin16(way);
            o->pos[2] = o->probeHit[2] + 50.0f * Angle_Cos16(way);
            o->act[3] = o->rot[1] - way >= 0x8000;
            o->rot[1] = way;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    case 1:
        /* Piece 1: play the stagger to its mark. */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (o->motionTracks[1].event & 0x40) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f); /* the standing animation, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        /* Piece 3: the throw. Its distance, braking and fall come from the table gFlightDefs (one row forwards, one
           backwards). No "break" at its end: piece 4 follows at once. */
        o->act[2]++; /* on to the next piece */
        d = &gFlightDefs[o->act[3]];
        frames = o->motionTracks[0].unk8;
        if (frames == 0.0f) {
            frames = o->motionTracks[0].endFrame;
        }
        frames = FRAMES(frames);
        o->vel[0] = 0.0f;
        o->vel[2] = d->distance / frames;
        o->vel[1] = 0.0f;
        o->accel[2] = d->brake / FRAME_STEPS;
    case 4:
        d = &gFlightDefs[o->act[3]];
        o->moveFlags |= 0xA; /* for this frame: it keeps its floor, it moves as far as its animation does */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        /* Piece 4: from frame 4 on, move at the throw's speed, braking, and start to fall. */
        if (!(o->motionTracks[0].frame < 4.0f)) {
            *(Vec3 *)o->pushLocal = *(Vec3 *)o->vel;
            o->pushLocal[2] *= o->act[3] ? 1.0f : -1.0f;
            o->vel[1] -= d->gravity / FRAME_STEPS;
            o->vel[2] -= o->accel[2];
            if (o->vel[2] < 0.0f) {
                o->vel[2] = 0.0f;
                o->accel[2] = 0.0f;
            }
        }
        /* Has it reached the floor (or the water's surface, with status flag 0x1000000)? Then, once the animation is
           far enough, on to piece 5. */
        floor = Coll_GetFloorHeight(o->pos, &kind, 0xFF) - 0.1f;
        if (o->status & 0x1000000) {
            floor = D_00397214[0] + func_0068B270(o->unkCB0);
        }
        if (o->pos[1] + o->vel[1] < floor) {
            o->moveFlags &= ~2;
            if (!(o->motionTracks[0].frame < o->motionTracks[0].unk8)) {
                o->act[2]++; /* on to the next piece */
                break;
            }
        }
        /* Early in the throw (up to frame 14 or 16): a wall in the way stops it: stagger on the spot, or slump. */
        back = (o->act[3] != 0) ^ 1;
        if (o->motionTracks[0].frame <= (back ? 16.0f : 14.0f)) {
            hit = Char_ProbeAhead(o, 0x1FFFF, 0, back ? -60.0f : 60.0f);
            blocked = hit != 0;
            if (blocked) {
                blocked = Char_LookUpMotionVariantEntry(o, 0x1FF) != 0;
            }
            if ((hit & 0x9000) && (((hit & 0xFFFF0000) >> 16) & 0x800)) {
                blocked = 2;
            }
            switch (blocked) {
            case 0:
                break;
            case 1:
                o->act[2] = 1;
                Char_StartMotion(o, o->act[3] ? (s16)0x1022 : (s16)0x1021, 0.0f, 10.0f);
                break;
            case 2:
                o->act[2] = 10;
                o->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
                /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                or_primary_motion_track_flags_82(o);
                Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)&D_006D57D0[(o->act[3] ? 12 : 11) * 8]);
                break;
            }
        }
        break;
    case 5:
        /* Piece 5: landing. Start the lying animation for that side, and spread the speed left over the slide's frames.
           It tilts to lie flat on the floor; effect 0x41 starts where it lands. */
        o->act[2]++; /* on to the next piece */
        d = &gFlightDefs[o->act[3]];
        Char_StartMotion(o, o->act[3] ? 0x1040 : 0x1042, 0.0f, 10.0f);
        o->timer0 = FRAMES(d->slideFrames);
        o->accel[2] = o->vel[2] / o->timer0;
        o->vel[2] -= o->accel[2];
        o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        o->timer0--;
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / FRAMES(o->motionTracks[0].endFrame);
        Effect_Spawn41AtActor(o);
        break;
    case 6:
        /* Piece 6: slide to a stop; when the animation ends, piece 0xFF. */
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        if (o->timer0 != 0) {
            o->vel[2] -= --o->timer0 != 0 ? o->accel[2] : o->vel[2];
            o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        }
        break;
    case 10:
        /* Pieces 10 to 12: slump down the wall; then sit against it (action 1, step 0x81). */
        o->act[2]++; /* on to the next piece */
        o->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)&D_006D57D0[(o->act[3] == 0 ? 11 : 12) * 8]);
        break;
    case 11:
        o->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 12:
        o->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        break;
    case 0xFF:
        Char_KnockDownF2(o, 0);
        break;
    }
    /* The push from all this is never more than 10 units a frame, either way. */
    if (o->pushLocal[2] > 10.0f) {
        o->pushLocal[2] = 10.0f;
    }
    if (o->pushLocal[2] < -10.0f) {
        o->pushLocal[2] = -10.0f;
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: an early return
           keeps the slots after the branches above empty. */
        return;
    }
}
