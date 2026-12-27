/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_35_f2.c */
/* File 2 code that has no folder of its own yet: the scripted motion step 0xD9, effect starters, the crow's hurt steps
 * (action 3, steps 1 and 2: Crow_HurtAndTakeOffStepF2) and hide step (action 5, step 3: Crow_HideStepF2), the tentacle
 * tip's glide and death steps, and a model slot that is raised along a curve. */

#include "common.h"
#include "room_model_keys.h"
#include "object.h"
#include "job.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"

extern u8 D_0071A05A[];

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void set_variant_f_action_state_and_initialize_counters_candidate(DrawObjFull *o, s32 act, s32 step);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(DrawObjFull *o, s32 motion, f32 start);
void Enemy_ForgetTargets();
void spawn_linked_effects_72_73_74(DrawObjFull *o);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 a, s32 b);

u16 random_number(s32 a);
f32 flConvertStoR(u16 a);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Effect_WaitThenStart(Obj250L *e);
extern u8 D_0071F5A2[];
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void Effect_UpdateSimple(Obj250L *e);
void func_005B2C80(f32 *pos, s16 life, s32 a, s32 b, f32 scale);
extern u8 D_0071F5C1[];
extern u8 D_0071F602[];
extern u8 D_0071F581[];

/* A request to start an effect: its kind, where, and how long. */
typedef struct {
    s32 kind;           /* 0x00: 0, 1 or 2 */
    s32 pos[3];         /* 0x04 */
    s16 life;           /* 0x10 */
} EffectRequest;
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void Vec3_AddScaledDirection(f32 s, const f32 *dir, const f32 *p, f32 *out);
extern f32 gCameraPos[];
void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

void Crow_SetMotion(DrawObjFull *o, s32 motion, f32 start);
void Crow_StartActionF2(DrawObjFull *o, s32 act, s32 step);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_3404F0(f32 *out, f32 *a, f32 *b);

typedef struct {
    u8 pad0[0xCBC];
    f32 savedPos[3];    /* 0xCBC */
    f32 delta[3];       /* 0xCC8 */
    s16 count;          /* 0xCD4 */
    s16 savedYaw;       /* 0xCD6 */
    s16 turn;           /* 0xCD8 */
    u8 saved[4];        /* 0xCDA */
    s16 savedC;         /* 0xCDE */
    s16 savedE;         /* 0xCE0 */
    u8 flag;            /* 0xCE2 */
} ActorLerp;

/* An enemy as the hit-reaction code sees it. */
typedef struct HitThing {
    s8 active;              /* 0x000 */
    s8 visible;             /* 0x001 */
    u8 type;                /* 0x002 */
    u8 pad3;
    u8 unk4;                /* 0x004: 6 and 9 are the two kinds with their own reaction */
    u8 pad5[3];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 pad0C[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x115 - 0x94];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *held;             /* 0x11C: the object it is holding or held by */
    u8 pad120[0x138 - 0x120];
    s32 unk138;             /* 0x138 */
    u8 pad13C[4];
    u8 unk140;              /* 0x140: how it was hit: 1 or 2 count as a hard hit */
    u8 handler;             /* 0x141: its entry in gHitEffects */
    u8 pad142;
    u8 unk143;              /* 0x143: bit 4 raises the alarm */
    u8 pad144[0x544 - 0x144];
    s16 hp;                 /* 0x544 */
    u8 pad546[0xB1E - 0x546];
    u8 unkB1E;              /* 0xB1E: 1 hit by the held object, 6 hit */
    u8 behind;              /* 0xB1F: the held object is behind it */
    u8 padB20[0xB24 - 0xB20];
    struct HitThing *unkB24;    /* 0xB24: the one that hit it */
    u8 padB28[0xB98 - 0xB28];
    u8 set;                 /* 0xB98: its entry in gEnemySets */
    u8 padB99[2];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[2];
    u8 unkB9E;              /* 0xB9E */
    u8 padB9F[0xBA3 - 0xB9F];
    u8 unkBA3;              /* 0xBA3 */
    u8 padBA4[0xBE8 - 0xBA4];
    u8 lastAct[2];          /* 0xBE8: action and step before this update */
    u8 padBEA[0xCEF - 0xBEA];
    u8 unkCEF;              /* 0xCEF */
    u8 padCF0[0xD1C - 0xCF0];
    u8 slots[0x10];         /* 0xD1C */
} HitThing;

extern void (*gHitEffects[])(HitThing *t, u8 a);
extern u8 D_00470090[];
extern u8 gOptionsHalfRate[];

/* The standing ready-weapon action of a player: takes the weapon out, starts the aim, the fire or the reload
   from the buttons, and counts down the repeat delay. Returns 1 when it started another action. */

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
typedef struct {
    u8 pad0[0x74];
    SlotTask *children[2]; /* 0x74 */
    u8 pad7C;
    u8 done;                /* 0x7D: how many of its children have finished */
} SlotOwner;

struct SlotTask {
    u8 pad0[4];
    u8 moveIndex;           /* 0x04: its entry in D_0023B320 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;              /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    SlotOwner *owner;      /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];           /* 0x30: the slot's matrix when it started; moved along x */
    u8 pad70[0x10];
    f32 angle;              /* 0x80: (the yaw task) its angle in degrees */
    f32 angleStep;          /* 0x84: degrees per frame */
};
extern u8 D_00470090[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void request_bank2_sound_remapped(f32 *pos, s32 a);
extern u8 gOptionsHalfRate[];

/* The first time a player enters one of the listed room pairs, raises its event flag and starts the scene's matrix
   curve task and sound; returns the kind it started (2 when the pair was already done, 0 when it is not listed). */

/* A 4x4 matrix copied as one block. */
typedef struct {
    f32 m[16];
} Pose16;

u8 D_007173A0[16] = {
    0x10, 0, 0, 0, 0xFE, 2, 0xFE, 2, 0x10, 0, 0, 0, 0xFF, 2, 0xFF, 2,
};

/* match: the sum as a call keeps the matrix height as the first operand.
   File 2 only. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

extern MoveKey *D_0024A5F0;         /* the fixed lift keys */
extern u8 D_00470090[];

/* Step 0xD9 of action 1: plays one scripted motion of the character once, then returns it to its standing action
   and motion.
   File 2 only. */
void Char_StepScriptedMotionD9(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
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
        Char_StartMotionRef(o, D_007173A0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Starts effect 0x62 at a point with a random turn about the vertical axis, after `life` frames, and scales it
   unless `scale` is 1.
   File 2 only. */
void Effect_StartTurnedDelayed(f32 *ofs, s16 life, f32 scale) {
    Mat44 m;
    Obj250L *fx;

    flmatInit((f32 *)&m);
    flmatRotY33((f32 *)&m, flConvertStoR(random_number(1)));
    fx = Effect_Spawn(&m, ofs, D_0071F5A2[0], 0x62, 0, 0x1A193,
        Effect_WaitThenStart);
    if (fx != NULL) {
        fx->timer0 = life;
        if (scale != 1.0f) {
            fx->velocity[2] = scale;
            fx->velocity[1] = scale;
            fx->velocity[0] = scale;
            fx->unk23E = 4;
        }
    }
}

/* Starts the effect group a request names: kind 0 a flame group, kind 1 effects 0x81 and 0xC2 (the second held for
   3 frames), kind 2 effect 0x41 with a 26-frame delay.
   File 2 only. */
void func_005B3A50(EffectRequest *req) {
    f32 at[3];
    Obj250L *fx;
    s32 kind = req->kind;
    s16 life;

    at[0] = req->pos[0];
    at[1] = req->pos[1];
    at[2] = req->pos[2];
    life = req->life;
    switch (kind) {
    case 0:
        func_005B2C80(at, life, 1, 1, 1.0f);
        break;
    case 1:
        Effect_Spawn(NULL, at, D_0071F5C1[0], 0x81, 0, 0x1A193,
            Effect_UpdateSimple);
        fx = Effect_SpawnStandard(NULL, at, D_0071F602[0], 0xC2, 0,
            0x1A193);
        if (fx != NULL) {
            fx->timer0 = 3;
        }
        break;
    case 2:
        fx = Effect_Spawn(NULL, at, D_0071F581[0], 0x41, 0, 0x1A193,
            Effect_WaitThenStart);
        if (fx != NULL) {
            fx->timer0 = 0x1A;
        }
        break;
    }
}

/* Starts effect 0x62 at a random point near an actor's matrix, moved 30 units toward the camera.
   File 2 only. */
void Effect_StartNearMatrixTowardCamera(Mat44 *m) {
    f32 at[3];
    f32 dir[3];
    u16 r;

    r = random_number(1);
    at[0] = 42.0f + (r & 0xF);
    at[1] = 109.0f + ((r >> 8) & 0x1F);
    at[2] = 0.0f;
    flvecApplyMat33_2(at, (f32 *)m);
    at[0] += m->m[3][0];
    at[1] += m->m[3][1];
    at[2] += m->m[3][2];
    PointToPoint(dir, gCameraPos, at);
    Vec3_AddScaledDirection(30.0f, dir, at, at);
    Effect_SpawnStandard(NULL, at, D_0071F5A2[0], 0x62, 0, 0x1A193);
}

/* Starts three ground effects (0x28 with a random spin, 0x29 and 0x2A) just above the floor under a point, all
   turned a quarter turn.
   File 2 only. */
void Effect_StartThreeGroundEffects(DrawObjFull *o, f32 *ofs) {
    Mat44 m;
    f32 at[3];
    u8 kind;
    Obj250L *fx;

    flmatInit((f32 *)&m);
    Mtx_RotAngles(0x4000, 0x4000, 0, &m);
    func_003404F0(at, o->pos, ofs);
    at[1] += 100.0f;
    at[1] = 1.0f + Coll_GetFloorHeight(at, &kind, 0xFF);
    fx = Effect_Spawn(&m, at, -1, 0x28, 0, 0x1A193,
        Effect_UpdateSimple);
    if (fx != NULL) {
        FIELD(fx, s16, 0x94) = random_number(1);
        fx->unk23E = 2;
    }
    Effect_SpawnStandard(&m, at, -1, 0x29, 0, 0x1A193);
    Effect_SpawnStandard(&m, at, 0, 0x2A, 0, 0x1A193);
}

/* Action 3, steps 1 and 2: plays motions 0x18, 0x14 and 0x16 one after another, then takes to the air (action 1,
   step 8) with motion 7 from frame 20.
   File 2 only. */
void Crow_HurtAndTakeOffStepF2(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Crow_SetMotion(o, 0x18, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            Crow_SetMotion(o, 0x14, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            Crow_SetMotion(o, 0x16, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Crow_SetMotion(o, 7, 20.0f);
            activate_actor_animation_track_banks(o);
            Crow_StartActionF2(o, 1, 8);
        }
        break;
    }
}

/* Action 5, step 3: hides the crow, takes it out of play and marks its set.
   File 2 only. */
void Crow_HideStepF2(Thing *t) {
    t->visible = 0;
    t->moveFlags = 0x1F;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x209;
    FIELD(t, u8, 0xC48) = 3;
    D_0071A05A[t->set * 96] = 3;
}

/* Moves the crow by what its motion moves it this frame, turned by its heading and scaled by its size and speed.
   File 2 only. */
void Crow_MoveByMotionStepF2(Thing *t) {
    Mat44 turn;
    Mat44 scale;
    f32 move[3];

    flmatInit((f32 *)&turn);
    func_00340310(0, t->rot[1], 0, &turn);
    if (!(t->moveFlags & 8)) {
        flmatMakeScale((f32 *)&scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul2((f32 *)&turn, (f32 *)&scale);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(move, t->rootMove, (f32 *)&turn);
    move[0] *= t->moveScale;
    move[1] *= t->moveScale;
    move[2] *= t->moveScale;
    t->pos[0] += move[0];
    t->pos[1] += move[1];
    t->pos[2] += move[2];
}

/* Glides the tentacle tip over 20 frames to the place and heading another player sent, then puts it back in the
   action it had saved.
   File 2 only. */
void TentacleTip_GlideToSentPose(DrawObjFull *o) {
    ActorLerp *l = (ActorLerp *)o;

    FIELD(o, s16, 0x546) = 5;
    FIELD(o, u8, 0xC9E) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 2, 0.0f);
            activate_actor_animation_track_banks(o);
        } else {
            select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 1, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_3404F0((f32 *)((u8 *)o + 0x38), l->delta, (f32 *)((u8 *)o + 0x38));
        o->unk92 = o->unk92 + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)o->pos = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->timer0 = l->savedC;
            o->timer1 = l->savedE;
        }
        break;
    }
}

/* The tentacle tip's death: plays motion 0xA with its linked effects and a sound, drops its target and health, and
   goes to action 4, step 3 when the motion ends.
   File 2 only. */
void TentacleTip_DieMotionA(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 0xA, 0.0f);
        Enemy_ForgetTargets(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->hp = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 4, 3);
        }
        break;
    }
}

/* The tentacle tip's death: plays motion 0xB with its linked effects and a sound, drops its target and health, and
   goes to action 4, step 3 when the motion ends.
   File 2 only. */
void TentacleTip_DieMotionB(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 0xB, 0.0f);
        Enemy_ForgetTargets(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->hp = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 4, 3);
        }
        break;
    }
}

#pragma push
#pragma opt_loop_invariants off
/* A task that raises a model slot along a keyframed curve, with a sound at the start, and unbinds the slot when the
   curve ends.
   File 2 only. */
void ModelSlot_RaiseAlongCurve(SlotTask *t) {
    u8 *base = D_00470090;
    MoveKey *key;
    f32 y;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        request_bank2_sound_remapped(NULL, 0x9B);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A5F0[t->key];
            y = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            y += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
            }
            t->pose[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose[13] = Raised(((f32 *)(base + (t->slot << 6)))[0xB54 / 4], y);
            t->pose[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        Task_Free(t);
        break;
    }
}
#pragma pop

#include "actor_f2.h"
extern void (*jtbl_249820[1])(Thing *);

void func_005B96A0(Thing *t);
void Enemy_SetFullColour();

/* Action 10: runs its step from jtbl_249820 (func_005B96C0).
   File 2 only. */
void func_005B96A0(Thing *t) {
    jtbl_249820[t->act[1]](t);
}

/* Action 10, step 0: keeps the crow off the floor, unhittable and out of others' notice; shows it at full colour
   flying (motion 7 from frame 20) for ten frames per unit of its parameter 8, then takes to the air (action 1,
   step 8).
   File 2 only. */
void func_005B96C0(Thing *t) {
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->timer1 = t->params[8] * 10;
        t->unkD27 = 0;
        Crow_SetMotion((DrawObjFull *)t, 7, 20.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        Enemy_SetFullColour((ActorF2 *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            Crow_StartActionF2((DrawObjFull *)t, 1, 8);
        }
        break;
    }
}
