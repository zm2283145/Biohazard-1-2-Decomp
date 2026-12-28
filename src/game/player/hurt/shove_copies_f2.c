/* FILE 2 ONLY | game > player > hurt > shove_copies_f2.c */
/* File 2's second, third and fourth copies of the shove step (Char_StepShoved in hurt.c), the same code at other
   addresses, each with its own table of shove motions. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "talkcond.h"
#include "doormot.h"
#include "effect.h"
#include "zone.h"
#include "task.h"

void Char_SaveStart(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void activate_actor_animation_track_banks(DrawObjFull *o);
void Char_Recover(DrawObjFull *o, s32 cond);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_KnockDown(DrawObjFull *o);
s16 func_346C50(f32 *from, f32 *to);
void *Char_Get(u8 type, u8 n);
void request_random_actor_sound_variant(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_007190A0[];   /* each copy has its own motion table */
extern f32 D_00239DD8;
extern f32 D_00239CDC;
void Char_KnockDownF2(DrawObjFull *o, s32 a);


/* Character fields these handlers share, named by what they hold. */
typedef struct {
    u8 pad00[0x12];
    s16 alignFrames;     /* 0x12: frames left of an alignment */
    u8 pad14[0x11C - 0x14];
    s32 knockLatch;      /* 0x11C */
    u8 pad120[0x12C - 0x120];
    f32 knockDir[3];     /* 0x12C: direction of the knock */
    s32 knockDamage;     /* 0x138: health taken by the knock */
    u8 pad13C;
    u8 knockNextState;   /* 0x13D: state to enter afterwards */
    u8 knockKind;        /* 0x13E */
    u8 pad13F;
    u8 knockPower;       /* 0x140 */
    u8 pad141[0x148 - 0x141];
    u8 contact[4];       /* 0x148: kind and slot of the actor in contact, then two more ids */
    u8 facingFlags;      /* 0x14C: 0x80 set when facing away */
    u8 pad14D[0x1E8 - 0x14D];
    f32 motionLength;    /* 0x1E8: frames of the current motion */
    u8 pad1EC[0x1F1 - 0x1EC];
    s8 motionEvents;     /* 0x1F1: event bits of the motion (0x10 at the grab frame) */
} CharView;
#define V(o) ((CharView *)(o))
#define CHAR_KIND(o) ((u8)(o)->motionGroup)

u8 D_00718F30[32] = {
    0x90, 0, 0, 0, 2, 0, 2, 0, 0x90, 0, 0, 0, 1, 0, 1, 0, 0x90, 0, 0, 0, 0x34, 0, 0x34, 0, 0x90, 0, 0, 0, 0x33, 0,
    0x33, 0,
};

u8 D_007190A0[32] = {
    0x90, 0, 0, 0, 0x0A, 0, 0x0A, 0, 0x90, 0, 0, 0, 9, 0, 9, 0, 0x90, 0, 0, 0, 0x3C, 0, 0x3C, 0, 0x90, 0, 0, 0, 0x3B,
    0, 0x3B, 0,
};

u8 D_007190E0[32] = {
    0x90, 0, 0, 0, 2, 0, 2, 0, 0x90, 0, 0, 0, 1, 0, 1, 0, 0x90, 0, 0, 0, 0x34, 0, 0x34, 0, 0x90, 0, 0, 0, 0x33, 0,
    0x33, 0,
};

u8 D_00719100[32] = {
    0x90, 0, 0, 0, 2, 0, 2, 0, 0x90, 0, 0, 0, 1, 0, 1, 0, 0x90, 0, 0, 0, 0x34, 0, 0x34, 0, 0x90, 0, 0, 0, 0x33, 0,
    0x33, 0,
};

/* The shove step again (0x005A19E0).
   File 2 only. */
void Char_StepShoved2(DrawObjFull *o) {
    s16 side;
    s16 yaw;
    u8 *t;
    s16 idx;

    o->moveFlags |= 0x18;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]);
        if (t == NULL) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        side = !(V(o)->facingFlags & 0x80);
        yaw = func_346C50(o->pos, (f32 *)(t + 0x38));
        if (flAbs((f32)(s16)(yaw - o->unk92)) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->unk92 = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->unk92 = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_007190A0 + idx * 8);
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        if (o->act[3] == 0) {
            o->unk92 += 0x4000;
            flmatRotY33((f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40), D_00239DD8);
        } else {
            o->unk92 -= 0x4000;
            flmatRotY33((f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40), D_00239CDC);
        }
        Char_KnockDownF2(o, 1);
        break;
    }
}

/* The shove step again (0x005A2130).
   File 2 only. */
void Char_StepShoved3(DrawObjFull *o) {
    s16 side;
    s16 yaw;
    u8 *t;
    s16 idx;

    o->moveFlags |= 0x18;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]);
        if (t == NULL) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        side = !(V(o)->facingFlags & 0x80);
        yaw = func_346C50(o->pos, (f32 *)(t + 0x38));
        if (flAbs((f32)(s16)(yaw - o->unk92)) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->unk92 = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->unk92 = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_00719100 + idx * 8);
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        if (o->act[3] == 0) {
            o->unk92 += 0x4000;
            flmatRotY33((f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40), D_00239DD8);
        } else {
            o->unk92 -= 0x4000;
            flmatRotY33((f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40), D_00239CDC);
        }
        Char_KnockDownF2(o, 1);
        break;
    }
}

/* The shove step once more (0x0059FBD0): after the turn it also stores the angle at 0x114 of bone 0x824.
   File 2 only. */
void Char_StepShoved4(DrawObjFull *o) {
    s16 side;
    s16 yaw;
    u8 *t;
    s16 idx;

    o->moveFlags |= 0x18;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]);
        if (t == NULL) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        side = !(V(o)->facingFlags & 0x80);
        yaw = func_346C50(o->pos, (f32 *)(t + 0x38));
        if (flAbs((f32)(s16)(yaw - o->unk92)) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->unk92 = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->unk92 = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_00718F30 + idx * 8);
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        if (o->act[3] == 0) {
            o->unk92 += 0x4000;
            flmatRotY33((f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40), D_00239DD8);
            *(f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x114) = D_00239DD8;
        } else {
            o->unk92 -= 0x4000;
            flmatRotY33((f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x40), D_00239CDC);
            *(f32 *)(*(u8 **)((u8 *)o->model + 0x824) + 0x114) = D_00239CDC;
        }
        Char_KnockDownF2(o, 1);
        break;
    }
}

extern u8 D_007190E0[];

/* Char_StepShoved with the side picked at random and its own table of motions (D_007190E0).
   File 2 only. */
void func_005A1EA0(DrawObjFull *o) {
    s16 side;
    s16 yaw;
    u8 *t;
    s16 idx;

    o->moveFlags |= 0x18;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        t = Char_Get(V(o)->contact[0], V(o)->contact[1]);
        if (t == NULL) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        side = random_number(1) & 1;
        yaw = func_346C50(o->pos, ((DrawObjFull *)t)->pos);
        if (flAbs((f32)(s16)(yaw - o->rot[1])) < 16384.0f) {
            side = !side;
            idx = (side & 1) + CHAR_KIND(o) * 2;
            o->rot[1] = yaw;
        } else {
            side = side ? 1 : 0;
            idx = side + CHAR_KIND(o) * 2;
            o->rot[1] = yaw + 0x8000;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, D_007190E0 + idx * 8);
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        o->act[3] = side;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        if (o->act[3] == 0) {
            o->rot[1] += 0x4000;
            flmatRotY33(((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local[0], D_00239DD8);
        } else {
            o->rot[1] -= 0x4000;
            flmatRotY33(((FlBone **)((Slot1468 *)o->model)->blockTable)[1]->local[0], D_00239CDC);
        }
        Char_KnockDownF2(o, 1);
        break;
    }
}
