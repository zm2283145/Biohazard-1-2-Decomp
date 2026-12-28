/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_33_f2.c */
/* File 2 code that has no folder of its own yet: the scripted motion steps 0xD7 and 0xD8 of action 1, the start of a
 * character with no health left (two identical copies), the crow's move steps 3 and 4 (action 1), the tentacle tip's
 * check of a saved pose, two room task steps that play a sound, and two small enemy and job steps. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "effect.h"

extern u8 D_00717390[];
#undef D_00717398
#define D_00717398 ((u8 *)(((u8 *)D_00717390) + 0x8))

void announce_own_player_left_room(s32 id);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);
s32 is_locally_controlled_actor(void *o);
/* The row of the crow's random wait table (Enemy.waitRow, which Character does not name). */
#define CROW_WAIT_ROW(o) FIELD(o, u8, 0xCA2)
void Crow_SetMotion(DrawObjFull *o, s32 motion, f32 start);
void Crow_TakeOffOrChooseNextStepF2();
void Crow_ChooseNextMoveStep();
s32 Thing_PickTarget(DrawObjFull *o, s32 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void Effect_StartAtTargetBone(void *o);
/* match: the original leaves two pointers in a1 and a2 when it calls flmatInit, so this file declares it with more
   arguments and keeps its own declarations of the maths functions instead of including vu0.h. */
void flmatInit();

Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);

void flmatGetTrans(void *trans, const void *lpmat);

void update_camera_adjusted_effect(Obj250L *e);

void Vec3_Sub();
f32 flvecCalcLength(const void *lpvec);

/* The action, position and heading the actor saved, as thing.h names them for File 1 (0x18 lower there). */
typedef struct {
    u8 pad0[0xCBC];
    Vec3 unkCA4;        /* 0xCBC: the position to restore */
    Vec3 unkCB0;        /* 0xCC8: the way to it */
    u8 padCD4[2];
    s16 unkCBE;         /* 0xCD6: the heading to restore */
    s16 unkCC0;         /* 0xCD8: the turn to it */
    u8 unkCC2[4];       /* 0xCDA: the saved action, its step and sub-steps */
    u8 padCDE[4];
    u8 unkCCA;          /* 0xCE2: which of two ranges it is in */
} SavedPlace;

extern u16 gOptionsRoom[];

void func_005AAE20(u8 *a);
s32 Task_Free(void *p);
extern void (*jtbl_007502E0[])(Thing *t);
void Actor_QueueReaction(Thing *t, s32 code);

u8 D_00717390[16] = {
    0x10, 0, 0, 0, 0xFC, 2, 0xFC, 2, 0x10, 0, 0, 0, 0xFD, 2, 0xFD, 2,
};

Vec3 D_006D54F8 = {
    0.0f,
    -10.0f,
    20.0f,
};

u8 D_0074ED10[32] = {
    0, 25, 94, 0, 0, 0, 160, 194, 0, 26, 94, 0, 0, 0, 180, 194, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

u8 D_0074FF10[32] = {
    0, 1, 94, 0, 0, 0, 135, 195, 0, 6, 94, 0, 0, 0, 135, 195, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

void func_00709660();
void func_00709800();
void func_00709870();
void func_00709BF0();
void func_00709C00();

void (*jtbl_007502E0[8])(Enemy *t) = {
    (void (*)(Enemy *t))func_00709660, (void (*)(Enemy *t))func_00709800, (void (*)(Enemy *t))func_00709870,
    (void (*)(Enemy *t))func_00709BF0, (void (*)(Enemy *t))func_00709C00, NULL, NULL, NULL,
};

/* Step 0xD7 of action 1: plays one scripted motion of the character (motion class 0x25), frozen in place without a
   shadow, and keeps the animation going.
   File 2 only. */
void Char_StepScriptedMotionD7(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717390, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Step 0xD8 of action 1: plays the next scripted motion of the character (motion class 0x25) and keeps the
   animation going.
   File 2 only. */
void Char_StepScriptedMotionD8(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717398, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Starts a child effect (0x64) on its target: at a fixed offset turned by the target's heading and carried by one
   of the target's bones (bone 14, or 21 for some kinds).
   File 2 only. */
void Effect_StartAtTargetBone(void *o) {
    Vec3 off;
    f32 pos[3];
    f32 rot[16];
    Thing *t;
    s32 bone;

    off = D_006D54F8;
    t = ((Obj250L *)o)->target;
    if (t != 0) {
        ThingDef *defs = gThingKinds[t->kind].defs;
        flmatInit(rot, &off, &D_006D54F8);
        Mtx_RotAngles(0, t->rot[1], 0, rot);
        bone = defs[t->def].unk5 != 1 ? 21 : 14;
        flvecApplyMat33((f32 *)&off, (f32 *)&off, *(f32 **)(t->model->blockTable + bone * 4));
        flmatGetTrans(pos, *(f32 **)(t->model->blockTable + bone * 4));
        func_003404F0(pos, pos, (f32 *)&off);
        Effect_Spawn((Mat44 *)rot, pos, 0, 0x64, 0, 0x1A193, update_camera_adjusted_effect);
    }
}

/* Starts a character that has no health left: sets its flags, stops its motion, announces that it left the room and
   plays its death sound for the machine that runs it. Identical to Char_StartCollapseB.
   File 2 only. */
void Char_StartCollapseA(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->status |= 0x140;
        o->unkD10[0] = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGame.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Starts a character that has no health left: sets its flags, stops its motion, announces that it left the room and
   plays its death sound for the machine that runs it. Identical to Char_StartCollapseA.
   File 2 only. */
void Char_StartCollapseB(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->status |= 0x140;
        o->unkD10[0] = 1;
        o->hp = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            gGame.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Action 1, step 3: plays motion 3 once, then picks the next step, or waits and goes for a target that has come
   near.
   File 2 only. */
void Crow_MoveStep3F2(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Crow_SetMotion(o, 3, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(o);
        } else if (Thing_PickTarget(o, 0xFA)) {
            o->act[2]++;
            o->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(CROW_WAIT_ROW(o));
        }
        break;
    case 2:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        } else {
            t = o->timer0 - 1;
            o->timer0 = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 0xFA)) {
                    Crow_TakeOffOrChooseNextStepF2(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Action 1, step 4: plays motion 4 once, then picks the next step, or waits and goes for a target that has come
   near.
   File 2 only. */
void Crow_MoveStep4F2(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Crow_SetMotion(o, 4, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(o);
        } else if (Thing_PickTarget(o, 0xFA)) {
            o->act[2]++;
            o->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(CROW_WAIT_ROW(o));
        }
        break;
    case 2:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStepF2(o);
        } else {
            t = o->timer0 - 1;
            o->timer0 = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 0xFA)) {
                    Crow_TakeOffOrChooseNextStepF2(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Tells whether the tentacle tip can glide to the pose another player sent: the saved action is 1 with one of the
   first seven steps and the place is more than 10 and less than 500 units away. Keeps the way there, the turn and
   whether it is more than 200 away.
   File 2 only. */
s32 TentacleTip_CheckSavedPose(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            Vec3_Sub(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    v->unkCCA = 0;
                } else {
                    v->unkCCA = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* A task step that plays a scenario sound when the room's variant is 6, then ends the task.
   File 2 only. */
/* match: a one-case switch gives the original's branch over the call (an if compiles to other branches). */
void Task_StartRoomSoundA(void *task) {
    switch (gOptionsRoom[0]) {
    case 6:
        func_005AAE20(D_0074ED10);
        break;
    }
    Task_Free(task);
}

/* A task step that plays a scenario sound when the room's variant is 0xE, then ends the task.
   File 2 only. */
/* match: the same one-case switch. */
void Task_StartRoomSoundB(void *task) {
    switch (gOptionsRoom[0]) {
    case 0xE:
        func_005AAE20(D_0074FF10);
        break;
    }
    Task_Free(task);
}

/* Runs one frame of this enemy: sets its movement and enemy flags, makes it unhittable and runs the handler for its
   action.
   File 2 only. */
void Enemy_RunFrameUnhittable(Thing *t) {
    t->moveFlags = 0x17;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x309;
    jtbl_007502E0[t->act[0]](t);
}

/* A job step: resets the actor to type 3 and asks the other actor to wait for an interaction (reaction 5).
   File 2 only. */
void Job_ResetAndAskOtherToWait(Thing *t, Thing *other) {
    t->unk4 = 1;
    t->unk5 = 0;
    t->index = 0;
    t->kind = 3;
    Actor_QueueReaction(other, 5);
}
