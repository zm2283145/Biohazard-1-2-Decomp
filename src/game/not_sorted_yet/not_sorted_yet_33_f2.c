/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_33_f2.c */
/* Not sorted yet. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "actor_step.h"

extern u8 D_00717390[];
extern u8 D_00717398[];

void request_room_owner_by_session_mode(s32 id);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);
s32 is_locally_controlled_actor(void *o);
void func_005B9FC0(DrawObjFull *o, s32 motion, f32 start);
void func_005B9910(DrawObjFull *o);
void func_005B97A0(DrawObjFull *o);
s32 Thing_PickTarget(DrawObjFull *o, s32 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void request_actor_bone_offset_child_resource64_with_callback580230_candidate(void *o);
/* match: the original leaves two pointers in a1 and a2 when it calls flmatInit, so this file declares it with more
   arguments and keeps its own declarations of the maths functions instead of including vu0.h. */
void flmatInit(f32 *m, ...);

Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);

void flmatGetTrans(void *trans, const void *lpmat);

extern Vec3 D_006D54F8;
void update_camera_adjusted_effect(Obj250L *e);

void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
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

extern u16 D_003137BC[];
extern u8 D_0074ED10[];
extern u8 D_0074FF10[];

void func_005AAE20(u8 *a);
void func_005436F0(void *task);
extern void (*jtbl_007502E0[])(Thing *t);
void publish_actor_pending_interaction_code_candidate(Thing *t, s32 code);

/* Plays one motion of action 0x25 and ticks its animation. */
void func_0054D8A0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk553 = 0;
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
        Char_StartMotionRef(o, D_00717390, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays another motion of action 0x25 and ticks its animation. */
void func_0054D990(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk553 = 0;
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
        Char_StartMotionRef(o, D_00717398, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Starts a child render effect at the offset D_006D54F8 turned by its target's yaw and carried by one of the target's
   bone matrices (bone 14, or 21 when the target's variant entry is not 1). */
void request_actor_bone_offset_child_resource64_with_callback580230_candidate(void *o) {
    Vec3 off;
    f32 pos[3];
    f32 rot[16];
    Thing *t;
    s32 bone;

    off = D_006D54F8;
    t = ((Obj250L *)o)->target;
    if (t != 0) {
        ThingDef *defs = D_00357500[t->kind].defs;
        flmatInit(rot, &off, &D_006D54F8);
        func_00340210(0, t->rot[1], 0, rot);
        bone = defs[t->def].unk5 != 1 ? 21 : 14;
        flvecApplyMat33((f32 *)&off, (f32 *)&off, *(f32 **)(t->model->unk820 + bone * 4));
        flmatGetTrans(pos, *(f32 **)(t->model->unk820 + bone * 4));
        func_003404F0(pos, pos, (f32 *)&off);
        create_child_render_work_and_optional_parent_matrix_candidate((Mat44 *)rot, pos, 0, 0x64, 0, 0x1A193, update_camera_adjusted_effect);
    }
}

/* Sets up an actor whose health is gone: flags it, stops its motion, requests its room owner and plays its death
   sound. */
void func_005A3510(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xA0;
        o->unkBA0 |= 0x140;
        o->unkD10[0] = 1;
        o->unk544 = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_0048BF60.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Sets up an actor whose health is gone: flags it, stops its motion, requests its room owner and plays its death
   sound. */
void func_005A35F0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xA0;
        o->unkBA0 |= 0x140;
        o->unkD10[0] = 1;
        o->unk544 = 0;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->type == 0) {
            request_room_owner_by_session_mode(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_0048BF60.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        break;
    case 1:
        break;
    }
}

/* Plays motion 3, then at each loop either picks the next state, or counts down a wait while it looks for a
   target. */
void func_005B6080(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B9FC0(o, 3, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (FIELD(o, s16, 0x12) != 0) {
            func_005B9910(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            func_005B97A0(o);
        } else if (Thing_PickTarget(o, 0xFA)) {
            o->act[2]++;
            o->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(o, u8, 0xCA2));
        }
        break;
    case 2:
        if (FIELD(o, s16, 0x12) != 0) {
            func_005B9910(o);
        } else {
            t = o->unkC - 1;
            o->unkC = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 0xFA)) {
                    func_005B9910(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays motion 4, then at each loop either picks the next state, or counts down a wait while it looks for a
   target. */
void func_005B61E0(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B9FC0(o, 4, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (FIELD(o, s16, 0x12) != 0) {
            func_005B9910(o);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            func_005B97A0(o);
        } else if (Thing_PickTarget(o, 0xFA)) {
            o->act[2]++;
            o->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(o, u8, 0xCA2));
        }
        break;
    case 2:
        if (FIELD(o, s16, 0x12) != 0) {
            func_005B9910(o);
        } else {
            t = o->unkC - 1;
            o->unkC = t;
            if (t < 0) {
                if (Thing_PickTarget(o, 0xFA)) {
                    func_005B9910(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* When the actor's saved action is 1 and its step one of the first seven, works out the way and the turn back to the
   saved position and which of two ranges it is in; returns 1 when it is between 10 and 500 units away. */
s32 func_005BD5C0(Thing *t) {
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
            func_00340560(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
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

/* Task step: in room variant 6 starts the scenario sound D_0074ED10, then ends the task. */
/* match: a one-case switch gives the original's branch over the call (an if compiles to other branches). */
void func_006F8060(void *task) {
    switch (D_003137BC[0]) {
    case 6:
        func_005AAE20(D_0074ED10);
        break;
    }
    func_005436F0(task);
}

/* Task step: in room variant 0xE starts the scenario sound D_0074FF10, then ends the task. */
/* match: the same one-case switch. */
void func_006FDDF0(void *task) {
    switch (D_003137BC[0]) {
    case 0xE:
        func_005AAE20(D_0074FF10);
        break;
    }
    func_005436F0(task);
}

/* Sets the actor's flags (unk54A to 0x17, 0x309 in unkC94) and its byte 0x32 to 0xFF, then runs the handler for its
   current action. */
void func_00709610(Thing *t) {
    t->unk54A = 0x17;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x309;
    jtbl_007502E0[t->act[0]](t);
}

/* Resets the actor to kind 3 and tells the other actor to wait for an interaction (code 5). */
void func_00714200(Thing *t, Thing *other) {
    t->unk4 = 1;
    t->unk5 = 0;
    t->index = 0;
    t->kind = 3;
    publish_actor_pending_interaction_code_candidate(other, 5);
}

Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);

void flmatSetTrans(void *lpmat, f32 x, f32 y, f32 z);
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, void *def, void *parts, s32 mask);

/* Spawns child effect 0x65 at the target enemy's bone offset (bone 14 or 21) and binds its matrix records. */
void Eff_SpawnBoneFollow65(void *o) {
    Vec3 off = D_006D5508;
    f32 pos[3];
    void *grp[2];
    f32 rot[16];
    Thing *t;
    Obj250L *c;
    s32 bone;

    t = ((Obj250L *)o)->target;
    if (t != 0) {
        ThingDef *defs = D_00357500[t->kind].defs;
        flmatInit(rot, &off, &D_006D5508);
        func_00340210(0, t->rot[1], 0, rot);
        bone = defs[t->def].unk5 != 1 ? 21 : 14;
        flvecApplyMat33((f32 *)&off, (f32 *)&off, *(f32 **)&t->model->unk820[bone * 4]);
        flmatGetTrans(pos, *(f32 **)&t->model->unk820[bone * 4]);
        func_003404F0(pos, pos, (f32 *)&off);
        if ((c = create_render_work_for_resolved_resource_candidate(0x65)) != NULL) {
            select_render_work_resource_variant_candidate(c, 0x65, 0);
            resolve_global_scene_track_header_and_relative_group_pointer((s32)c, grp, (u16)c->unk206);
            c->update = update_child_resource65_delay_follow_and_detach_work_candidate;
            c->unk4 = 0;
            c->draw = func_00343030;
            c->kind = 5;
            c->ofs[0] = pos[0];
            c->ofs[1] = 0.0f;
            c->ofs[2] = pos[2];
            flmatCopy((f32 *)&c->unk50, rot);
            c->mtx = &c->unk50;
            c->flags = 0x1A193;
            initialize_render_work_child_matrix_records_candidate(c, grp[0], grp[1], -1);
            c->target = o;
        }
    }
}

/* Emits child effects 0x66 at the work matrix offset and 0x67 snapped onto the floor beneath it. */
void Eff_StepBoneFollow65Children(Obj250L *e) {
    Mat44 m;
    Vec3 pos;
    Thing *owner = e->target;

    flmatCopy(&m, &e->unk50);
    flmatGetTrans(&pos, &m);
    flmatSetTrans(&m, 0.0f, 0.0f, 0.0f);
    pos.x += e->pos.x;
    pos.y += owner->pos[1];
    pos.z += e->pos.z;
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, &pos.x, 0, 0x66, 0, 0x1A193);
    flmatInit((f32 *)&m);
    Coll_PutOnFloor(&pos.x, (f32 *)&m, 0xFF);
    flmatGetTrans(&pos, &m);
    pos.y += 3.0f;
    flmatSetTrans(&m, 0.0f, 0.0f, 0.0f);
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, &pos.x, 0xFFFF, 0x67, 0, 0x1A193);
}
