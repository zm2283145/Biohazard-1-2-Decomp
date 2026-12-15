/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_35_f2.c */
/* Not sorted yet. */

#include "common.h"
#include "object.h"
#include "job.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"

extern u8 D_007173A0[];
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
void func_006050D0(DrawObjFull *o);
void spawn_linked_effects_72_73_74(DrawObjFull *o);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 a, s32 b);

u16 random_number(s32 a);
f32 flConvertStoR(u16 a);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
    s32 variant, s32 flags, void *update);
void count_down_effect_callback_delay(Obj250L *e);
extern u8 D_0071F5A2[];
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
    s32 variant, s32 flags);
void update_effect_with_random_yaw(Obj250L *e);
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
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_00340FC0(f32 s, const f32 *dir, const f32 *p, f32 *out);
extern f32 D_00306338[];
void func_00340210(s16 rx, s16 ry, s16 rz, Mat44 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

void func_005B9FC0(DrawObjFull *o, s32 motion, f32 start);
void func_005B9AF0(DrawObjFull *o, s32 act, s32 step);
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
    u8 handler;             /* 0x141: its entry in D_006F74F0 */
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
    u8 set;                 /* 0xB98: its entry in D_0071A030 */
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

extern void (*D_006F74F0[])(HitThing *t, u8 a);
extern u8 D_00470090[];
extern u8 D_0030659C[];

/* The standing ready-weapon action of a player: takes the weapon out, starts the aim, the fire or the reload
   from the buttons, and counts down the repeat delay. Returns 1 when it started another action. */

/* A key of a move: the offset it reaches and the frame it is reached at (a negative frame ends the list). */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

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
extern u8 D_0030659C[];

/* The first time a player enters one of the listed room pairs, raises its event flag and starts the scene's matrix
   curve task and sound; returns the kind it started (2 when the pair was already done, 0 when it is not listed). */

/* A 4x4 matrix copied as one block. */
typedef struct {
    f32 m[16];
} Pose16;

/* match: the sum as a call keeps the matrix height as the first operand. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

extern MoveKey *D_0024A5F0;         /* the fixed lift keys */
extern u8 D_00470090[];

/* Plays one motion of action 0x25 once, then returns the actor to its standing action and motion 0x2050. */
void func_0054DA80(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x25;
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
        o->unk54F = 0;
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

/* Starts effect 0x62 at ofs with a random turn about Y, counting down `life` first, scaled by scale unless that is
   1. */
void func_005B10D0(f32 *ofs, s16 life, f32 scale) {
    Mat44 m;
    Obj250L *fx;

    flmatInit((f32 *)&m);
    flmatRotY33((f32 *)&m, flConvertStoR(random_number(1)));
    fx = create_child_render_work_and_optional_parent_matrix_candidate(&m, ofs, D_0071F5A2[0], 0x62, 0, 0x1A193,
        count_down_effect_callback_delay);
    if (fx != NULL) {
        fx->unkC = life;
        if (scale != 1.0f) {
            fx->unkB4[2] = scale;
            fx->unkB4[1] = scale;
            fx->unkB4[0] = scale;
            fx->unk23E = 4;
        }
    }
}

/* Starts the effect group a request names: kind 0 the one func_005B2C80 makes, kind 1 effects 0x81 and 0xC2 (the second
   held for 3), kind 2 effect 0x41 counting down 0x1A. */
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
        create_child_render_work_and_optional_parent_matrix_candidate(NULL, at, D_0071F5C1[0], 0x81, 0, 0x1A193,
            update_effect_with_random_yaw);
        fx = create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, at, D_0071F602[0], 0xC2, 0,
            0x1A193);
        if (fx != NULL) {
            fx->unkC = 3;
        }
        break;
    case 2:
        fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, at, D_0071F581[0], 0x41, 0, 0x1A193,
            count_down_effect_callback_delay);
        if (fx != NULL) {
            fx->unkC = 0x1A;
        }
        break;
    }
}

/* Starts effect 0x62 at a random point near the matrix (42 to 57 across and 109 to 140 up in its own frame), moved 30
   units along the direction func_00340410 gives from the camera. */
void func_005B3BF0(Mat44 *m) {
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
    func_00340410(dir, D_00306338, at);
    func_00340FC0(30.0f, dir, at, at);
    create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, at, D_0071F5A2[0], 0x62, 0, 0x1A193);
}

/* Starts three ground effects (0x28 with a random spin, 0x29, 0x2A) 1 above the floor under the thing's point moved by
   ofs, all turned a quarter about X and Y. */
void func_005B3F50(DrawObjFull *o, f32 *ofs) {
    Mat44 m;
    f32 at[3];
    u8 kind;
    Obj250L *fx;

    flmatInit((f32 *)&m);
    func_00340210(0x4000, 0x4000, 0, &m);
    func_003404F0(at, o->unk38, ofs);
    at[1] += 100.0f;
    at[1] = 1.0f + Coll_GetFloorHeight(at, &kind, 0xFF);
    fx = create_child_render_work_and_optional_parent_matrix_candidate(&m, at, -1, 0x28, 0, 0x1A193,
        update_effect_with_random_yaw);
    if (fx != NULL) {
        FIELD(fx, s16, 0x94) = random_number(1);
        fx->unk23E = 2;
    }
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, at, -1, 0x29, 0, 0x1A193);
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, at, 0, 0x2A, 0, 0x1A193);
}

/* Plays motions 0x18, 0x14 and 0x16 one after another, then 7 from frame 20, and hands over to action 1 step 8. */
void func_005B85D0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B9FC0(o, 0x18, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            func_005B9FC0(o, 0x14, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            func_005B9FC0(o, 0x16, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_005B9FC0(o, 7, 20.0f);
            activate_actor_animation_track_banks(o);
            func_005B9AF0(o, 1, 8);
        }
        break;
    }
}

/* Hides the actor and sets its flags and opacity for the hidden state. */
void func_005B9640(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x209;
    FIELD(t, u8, 0xC48) = 3;
    D_0071A05A[t->set * 96] = 3;
}

/* Moves an enemy by its velocity (0x4E4) turned to its heading, at its x and z scale unless bit 3 of unk54A is set
   (which this clears), and times the factor at 0xF0. */
void func_005BA1B0(Thing *t) {
    Mat44 turn;
    Mat44 scale;
    f32 move[3];

    flmatInit((f32 *)&turn);
    func_00340310(0, t->rot[1], 0, &turn);
    if (!(t->unk54A & 8)) {
        flmatMakeScale((f32 *)&scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul2((f32 *)&turn, (f32 *)&scale);
    }
    t->unk54A &= ~8;
    flvecApplyMat33(move, t->unk4E4, (f32 *)&turn);
    move[0] *= t->unkF0;
    move[1] *= t->unkF0;
    move[2] *= t->unkF0;
    t->pos[0] += move[0];
    t->pos[1] += move[1];
    t->pos[2] += move[2];
}

void func_005BB0D0(DrawObjFull *o) {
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
            *(Vec3 *)o->unk38 = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->unkC = l->savedC;
            o->unkE = l->savedE;
        }
        break;
    }
}

/* Starts motion 0xA with linked effects and a sound, then sends the actor to action 4 when the animation ends. */
void func_005BBA40(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 0xA, 0.0f);
        func_006050D0(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->unk544 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 4, 3);
        }
        break;
    }
}

/* Starts motion 0xB with linked effects and a sound, then sends the actor to action 4 when the animation ends. */
void func_005BBAF0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 0xB, 0.0f);
        func_006050D0(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->unk544 = 0;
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
void func_0070B2B0(SlotTask *t) {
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
        for (i = 0; i < D_0030659C[0] + 1; i++) {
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
        func_005436F0(t);
        break;
    }
}
#pragma pop
