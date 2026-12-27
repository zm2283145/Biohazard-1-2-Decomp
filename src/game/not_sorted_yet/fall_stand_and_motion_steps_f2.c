/* FILE 2 ONLY | game > not sorted yet > fall_stand_and_motion_steps_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* File 2 code with no folder of its own yet: a falling pose (a body part or an item that tumbles and falls), putting a
   character back to standing, a task for a sound that sits at a place, and small enemy steps and updates that start
   or move on an animation.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "motionm.h"
#include "options.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "ver.h"
#include "sce.h"
#include "actor_f2.h"
#include "vu0.h"
#include "actor_step.h"
#include "enemy_update.h"
#include "engine_sound_decls.h"
#include "shared_decls.h"
#include "player_movement.h"
#include "enemy_ai.h"
#include "fall_stand_and_motion_steps_f2_decls.h"
#include "crowd_debug_move_figure_f2.h"

/* A falling-pose effect (a body part or an item that tumbles forward and lands). */
typedef struct FallingPose {
    u8 pad00;
    s8 visible; /* 0x001 */
    u8 pad02[0x8 - 0x2];
    u8 step; /* 0x008 */
    u8 pad09[0x28 - 0x9];
    void *owner; /* 0x028: the actor it came from */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3]; /* 0x038 */
    u8 pad44[0x90 - 0x44];
    s16 angle[3]; /* 0x090 */
    u8 pad96[0xC4 - 0x96];
    f32 fallSpeed; /* 0x0C4 */
    u8 padC8[0xD0 - 0xC8];
    f32 gravity; /* 0x0D0 */
    u8 padD4[0x115 - 0xD4];
    u8 flags115; /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floorY; /* 0x170 */
} FallingPose;

/* The smoothing block of a positional sound task: gain and pan move from their old value to a new one over four
   updates. */
typedef struct SoundSmoothing {
    s16 gainFrames; /* 0x00: updates left for the gain */
    s16 panFrames; /* 0x02 */
    s32 gain; /* 0x04: the value sent to the sound */
    s32 pan; /* 0x08 */
    s32 gainTarget; /* 0x0C */
    s32 panTarget; /* 0x10 */
    f32 gainStep; /* 0x14 */
    f32 panStep; /* 0x18 */
    s16 id; /* 0x1C: the sound */
    u8 option; /* 0x1E: the sound option the sound was started with */
    u8 pad1F;
} SoundSmoothing;

typedef struct PositionalSoundTask {
    u8 pad00[8];
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 id; /* 0x0C */
    u8 pad0E[0x70 - 0xE];
    f32 pos[3]; /* 0x70: where the sound is */
    u8 pad7C[0x80 - 0x7C];
    SoundSmoothing smooth; /* 0x80 */
} PositionalSoundTask;

void Sound_StartFromBank(void *o, s32 a, s32 b);
void Shot_HideAndFree(void *o);
void request_spatial_actor_sound_bank12(DrawObjFull *owner, s32 sound, s32 a);
s32 compute_placed_sound_volume_pan(f32 *pos, s32 a, s32 *out1, s32 *out2);
void Actor_SetTrackRestartMarks(DrawObjFull *t);

s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);   /* > 0: the motion has ended */
void Enemy_PlayOrContinueMotion(Thing *t, s32 a);

extern void (*D_00750340[])(ActorF2 *);

/* The actor's rotation and position, copied whole. */
typedef struct Rot4 {
    s16 v[4];
} Rot4;
typedef struct Pos3 {
    f32 v[3];
} Pos3;

char D_0070BBD0[] = "NUMBER %d";

char D_0070BBE0[32] = "POS = %f, %f, %f";

/* A falling pose: a body part or an item that tumbles forward and falls to the floor. It is shot kind 6 (Shot_Update
   runs it every frame). On its first frame it shows it, starts it falling at 2 game units a frame, notes the floor
   below, plays a sound and starts its bone effects. Then each frame it moves forward 1.5 game units along its facing
   and falls faster by its pull (D_00239D50, added to its fall speed each frame); when it reaches the floor it lands,
   marks itself landed, ends, and plays its owner's bank-12 sound 7 (a landing sound).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Pose_FallForward(FallingPose *e) {
    f32 rot[16];
    f32 moved[3];
    f32 forward[3];
    u8 kind;

    flmatInit(rot);
    switch (e->step) {
    /* first frame: start falling, note the floor, sound and effects */
    case 0:
        e->step++;
        e->visible = 1; /* drawn */
        e->fallSpeed = -2.0f;
        e->gravity = D_00239D50;
        e->floorY = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        Sound_StartFromBank(e, 3, 1);
        Effect_StartAtTargetBone(e);
        Eff_SpawnBoneFollow65(e);
        break;
    /* every frame: move forward and fall; at the floor, land and end */
    case 1:
        Mtx_RotAngles(e->angle[0], e->angle[1], e->angle[2], rot);
        forward[0] = 0.0f;
        forward[1] = 0.0f;
        forward[2] = 1.0f;
        flvecApplyMat33(moved, forward, rot);
        e->pos[0] += (f32)(1.5 * moved[0]);
        e->pos[2] += (f32)(1.5 * moved[2]);
        e->pos[1] += e->fallSpeed;
        if (e->pos[1] > e->floorY) {
            e->fallSpeed += e->gravity;
            break;
        }
        e->step++;
        e->pos[1] = e->floorY;
        e->flags115 |= 1; /* landed */
        Shot_HideAndFree(e);
        request_spatial_actor_sound_bank12(e->owner, 7, 0);
        break;
    }
}

/* Puts a character back to standing: action 1 (moving about), step 0, with the standing animation (0x2050) blended in
   over 10 frames (a third of a second). Nothing in the C code calls it; its code sits after File 2's action 3 handler
   (Char_RunHurtStep).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StartStanding(DrawObjFull *t);
#if 0
void Char_StartStanding(DrawObjFull *t) {
    t->unk31[1] = 0xFF; /* (what this does is not known yet) */
    t->motionKind = 0; /* what others see it doing: nothing special */
    t->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    /* Back to action 1 (moving about normally), standing. */
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 1;
    t->act[3] = 0;
    Char_SaveStart(t); /* remember where it stands as this begins */
    Char_StartMotion(t, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}
#endif

/* A task for a sound that sits at a place (a machine humming, water running): on its first frame it starts bank-2 sound
   `id` at the loudness and left-right balance that place gives for the listener (compute_placed_sound_volume_pan,
   with the hearing setting D_0021C954). Then every frame it eases them toward the new values over four frames (at once
   when the player changes the sound option, gOptions.sound). Script_PlaySoundAtPosition (a room script op) starts it;
   the player hears the sound move as they walk about.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Sound_StepPositional(PositionalSoundTask *t);
#if 0
void Sound_StepPositional(PositionalSoundTask *t) {
    SoundSmoothing *s = &t->smooth;
    s32 gain;
    s32 pan;
    s32 optionChanged;
    s32 update;

    switch (t->step) {
    /* first frame: start the sound where it is (falls through) */
    case 0:
        t->step++;
        s->option = gOptions.sound;
        s->id = t->id;
        compute_placed_sound_volume_pan(t->pos, D_0021C954[0], &s->gainTarget, &s->panTarget);
        s->gain = s->gainTarget;
        s->pan = s->panTarget;
        play_bank_sound(2, (u16)s->id, 0, s->gainTarget, s->panTarget, -1, 0);
        change_bank_sound(2, (u16)s->id, 0, s->gainTarget, s->panTarget, 0x2000);
        t->id = 4; /* the task's byte 0xC becomes 4 (what reads it is not known yet) */
        /* fall through */
    /* every frame: ease loudness and balance toward the new values */
    case 1:
        optionChanged = 0;
        if (s->option != gOptions.sound) {
            s->option = gOptions.sound;
            optionChanged = 1;
        }
        compute_placed_sound_volume_pan(t->pos, D_0021C954[0], &gain, &pan);
        if (!optionChanged) {
            if (s->gainTarget != gain) {
                s->gain = s->gainTarget;
                s->gainTarget = gain;
                s->gainFrames = 4;
                s->gainStep = (f32)(s->gainTarget - s->gain) / 4.0f;
            }
            if (s->panTarget != pan) {
                s->pan = s->panTarget;
                s->panTarget = pan;
                s->panFrames = 4;
                s->panStep = (f32)(s->panTarget - s->pan) / 4.0f;
            }
            update = 0;
            if (s->gainFrames != 0) {
                if (--s->gainFrames == 0) {
                    s->gain = s->gainTarget;
                } else {
                    s->gain = (f32)s->gain + s->gainStep;
                }
                update = 1;
            }
            if (s->panFrames != 0) {
                if (--s->panFrames == 0) {
                    s->pan = s->panTarget;
                } else {
                    s->pan = (f32)s->pan + s->panStep;
                }
                update = 1;
            }
        } else {
            update = 1;
            s->gainTarget = gain;
            s->gain = s->gainTarget;
            s->panTarget = pan;
            s->pan = s->panTarget;
        }
        if (update != 0) {
            change_bank_sound(2, (u16)s->id, 0, s->gain, s->pan, 0x2000);
        }
        return;
    }
}
#endif

/* Starts an animation from frame `start` (blended in over 10 frames when the enemy is in action 1, at once otherwise),
   or, when that animation is already playing, moves it on one frame. The tentacle tip's steps call it every frame.
   (The name speaks of a variant, but the code does not look at one.)
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start);
#if 0
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1) {
            blend = 10.0f;
        }
        Enemy_StartMotionF2(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}
#endif

/* An enemy step: on its first frame it starts animation 2 (Enemy_PlayOrContinueMotion), then moves it on one frame
   each frame. No caller or table naming it was found in File 2's code, so which enemy uses it is not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PlayMotion2Step(Thing *t);
#if 0
void Enemy_PlayMotion2Step(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_PlayOrContinueMotion(t, 2);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}
#endif

/* Starts an animation for an enemy, blended in over 10 times gFrameStep (the game's frame step: 2 in normal play at
   30 frames a second, so 20; 1 at 60 a second), or at once in action 0. When that animation is already playing it
   moves it on one frame.
   Enemy_FallToFloorAction, Enemy_ReappearAction, Enemy_PlayMotion2Step and three other enemy steps call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PlayOrContinueMotion(Thing *t, s32 motion);
#if 0
void Enemy_PlayOrContinueMotion(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)gFrameStep;

    if (t->motion != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        }
        Enemy_StartMotionLayers(t, motion, 0.0f, blend);
        return;
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}
#endif

/* The every-frame update of enemy type 62 (not named yet; File 2's enemy update table gives it this function):
   nothing can hit it and it is not put on the floor; it saves where it stands and how it faces, runs the function of
   its action (D_00750340: 1 hide at the start, 4 hide, the others not named yet), then moves it by its pushes and
   rebuilds its turn (apply_variant_e_deltas).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFrameSavingPlace(ActorF2 *a);
#if 0
void Enemy_RunFrameSavingPlace(ActorF2 *a) {
    a->moveFlags = 0x17; /* this frame: walls do not stop it, it keeps its floor, nothing hits it, and bit 0x10 */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->noFloor = 1; /* it is not put on the floor */
    *(Pos3 *)a->prevPos = *(Pos3 *)a->pos;
    *(Rot4 *)a->prevRot = *(Rot4 *)a->rot;
    D_00750340[a->act[0]](a);
    apply_variant_e_deltas(a);
}
#endif

/* Moves one figure of the crowd with the second controller, ten game units at a time, and shows where it is. A button
   goes on to the next figure. Left over from making the game: nothing shows the words any more.
   Name: worked out from what it does.
   match: it stands after a function that works with a double, for then the compiler takes other registers here.

   Games: File 2 only.
   Versions: Japanese. */
void Crowd_DebugMoveFigure(void) {
    u32 pad;

    if (is_session_submode_1_or_2() == 1) {
        return;
    }
    pad = D_00313718[0];
    if (pad & 4) {
        gCrowdFigurePositions[D_0024B190].x += 10.0f;
    }
    if (pad & 8) {
        gCrowdFigurePositions[D_0024B190].x -= 10.0f;
    }
    if (pad & 1) {
        gCrowdFigurePositions[D_0024B190].z += 10.0f;
    }
    if (pad & 2) {
        gCrowdFigurePositions[D_0024B190].z -= 10.0f;
    }
    if (D_00313710[0] == 0x20) {
        D_0024B190++;
    }
    if (D_0024B190 >= D_0024B198) {
        D_0024B190 = 0;
    }
    disabled_positioned_debug_text_sink(2, 0x2B, D_0070BBD0, D_0024B190);
    disabled_positioned_debug_text_sink(2, 0x2C, D_0070BBE0, gCrowdFigurePositions[D_0024B190].x,
        gCrowdFigurePositions[D_0024B190].y, gCrowdFigurePositions[D_0024B190].z);
}
