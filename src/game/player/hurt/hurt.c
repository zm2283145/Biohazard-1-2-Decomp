/* BOTH GAMES | game > player > hurt > hurt.c */
/* Falling, getting up, being shoved and dying. */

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
#include "hurt_terminal_step.h"

void Char_SaveStart(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void activate_actor_animation_track_banks(DrawObjFull *o);
void Char_Recover(DrawObjFull *o, s32 cond);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void Char_KnockDown(DrawObjFull *o);
s16 func_346C50(f32 *from, f32 *to);
void *Char_Get(u8 type, u8 n);
void request_random_actor_sound_variant(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern f32 D_00239DD8;
extern f32 D_00239CDC;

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
/* The character index, as a row number. */
#define CHAR_KIND(o) ((u8)(o)->motionGroup)

extern u8 gOptionsHalfRate[];
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *o);

s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void Effect_SpawnDoorBreak(u8 model);
void construct_positioned_dual_pool_transient(Thing *t, f32 *pos);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, u16 dmg, s32 a);
extern f32 D_00239DD4;

s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);

s32 is_locally_controlled_actor(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
void set_head_node_height_by_mode(DrawObjFull *o, s32 a);
void Char_StepStruck(void *o);

u8 D_006D6E60[48] = {
    144, 0, 0, 0, 1, 0, 1, 0, 144, 0, 0, 0,
    2, 0, 2, 0, 144, 0, 0, 0, 3, 0, 3, 0,
    144, 0, 0, 0, 51, 0, 51, 0, 144, 0, 0, 0,
    52, 0, 52, 0, 144, 0, 0, 0, 53, 0, 53, 0,
};

#ifdef VERSION_F2
u8 D_006D6E90[32] = {
    0x90, 0, 0, 0, 6, 0, 6, 0, 0x90, 0, 0, 0, 5, 0, 5, 0, 0x90, 0, 0, 0, 0x38, 0, 0x38, 0, 0x90, 0, 0, 0, 0x37, 0,
    0x37, 0,
};

u8 D_006D6ED0[32] = {
    0x90, 0, 0, 0, 3, 0, 3, 0, 0x90, 0, 0, 0, 4, 0, 4, 0, 0x90, 0, 0, 0, 0x35, 0, 0x35, 0, 0x90, 0, 0, 0, 0x36, 0,
    0x36, 0,
};
#else
u8 D_006D6E90[32] = {
    144, 0, 0, 0, 2, 0, 2, 0, 144, 0, 0, 0,
    1, 0, 1, 0, 144, 0, 0, 0, 52, 0, 52, 0,
    144, 0, 0, 0, 51, 0, 51, 0,
};

u8 D_006D6ED0[32] = {
    144, 0, 0, 0, 3, 0, 3, 0, 144, 0, 0, 0,
    4, 0, 4, 0, 144, 0, 0, 0, 53, 0, 53, 0,
    144, 0, 0, 0, 54, 0, 54, 0,
};
#endif

/* Sets up an actor forced to zero health: flags it, drops its held items and moves it to action 4.
   File 1 only. */
void enter_secondary_three_forced_zero_health(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->status |= 0x40000800;
        o->hp = 0;
        o->status |= 0x20;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        break;
    }
}

/* Clears the character's status (Char_Recover 3) and puts it back in action 1, step 0 with motion 0x2050.
   File 1 only. */
void Char_RestoreBaseMotion(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    Char_Recover(o, 3);
    o->motionKind = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
    activate_actor_animation_track_banks(o);
}

/* Plays the get-up motion after a fall, cut short when in danger, and returns to the idle state.
   Both games; File 2 moved one status bit and can skip the blend.
   Both games. */
void Char_StepGetUp(DrawObjFull *o) {
    f32 d;

    o->moveFlags |= 0x10;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    o->status |= VER(0x2000000, 0x8000);   /* File 2 moved this bit */
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1F;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        /* File 2 starts the motion without a blend when act[3] is set. */
        Char_StartMotion(o, o->act[1] == 0x11 ? 0x103F : 0x1041, 0.0f, VER(10.0f, o->act[3] != 0 ? 0.0f : 10.0f));
        o->unk548 |= 1;
        o->tilt = 1.0f;
        if (gOptionsHalfRate[0] != 0) {
            d = V(o)->motionLength / 2.0f;
        } else {
            d = V(o)->motionLength;
        }
        o->tiltStep = -1.0f * (1.0f / d);
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->prevCondition = o->condition;
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        switch (o->condition) {
        case 2:
            if (o->act[1] == 0x11) {
                if (!(o->unk1E4 < (CHAR_KIND(o) != 0 ? 190.0f : 170.0f))) {
                    o->act[2] = 0xFF;
                }
            } else {
                if (!(o->unk1E4 < (CHAR_KIND(o) != 0 ? 190.0f : 170.0f))) {
                    o->act[2] = 0xFF;
                }
            }
            break;
        }
        break;
    case 0xFF:
    default:
        o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

extern u8 D_0023A888[8];
extern f32 D_00239CD0;
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

#ifdef VERSION_F2
void Char_KnockDownF2(DrawObjFull *o, s32 a);
void clear_active_byte_zero_for_both_actor_animation_track_banks(DrawObjFull *o);
#endif

/* Jumps up (8 a frame, falling by 3 a frame each frame; both halved at the full frame rate), drops to 40 above the
   floor, plays the landing motion 0x1042 with its dust effect and knocks the character down.
   File 2 clears the track banks instead of starting them after the motion, and knocks it down with its own routine
   (Char_KnockDownF2, with 0).
   Both games. */
void Char_StepFallAndKnockDown(DrawObjFull *o) {
    f32 jump;
    f32 gravity;
    f32 h;
    u8 kind;

    jump = -8.0f / (f32)(gOptions.halfRate ? 1 : 2);
    gravity = 3.0f / (f32)(gOptions.halfRate ? 1 : 2);
    o->moveFlags |= 0x17;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0023A888);
        VER(activate_actor_animation_track_banks, clear_active_byte_zero_for_both_actor_animation_track_banks)(o);
        o->vel[1] = jump;
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        if (!(o->unk1E4 < 32.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        h = Coll_GetFloorHeight(o->pos, &kind, 0xFF) - D_00239CD0;
        o->vel[1] -= gravity;
        o->pos[1] += o->vel[1];
        if (o->pos[1] + o->vel[1] < 40.0f + h) {
            o->act[2]++;
            o->pos[1] = 40.0f + h;
        }
        break;
    case 4:
        o->act[2]++;
        Char_StartMotion(o, 0x1042, 2.0f, 0.0f);
        spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        o->moveFlags &= ~2;
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        o->moveFlags &= ~2;
        break;
    case 6:
    case 0xFF:
#ifdef VERSION_F2
        Char_KnockDownF2(o, 0); /* File 2 knocks it down with its own routine */
#else
        Char_KnockDown(o);
#endif
        o->moveFlags &= ~2;
        break;
    }
}

/* Walks to the door spot, plays the door motion and applies the knock and damage on its hit frame.
   File 1 only. */
void Char_StepDoorHit(DrawObjFull *o) {
    s16 hp;

    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 1;
            o->motionKind = 0xA;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0xA;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->unk92 = o->moveHeading;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x202D, 0.0f, -10.0f);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 0.0f, o->motionSpeed)) {
            Actor_StartDoorModelProgram(o, o->doorModel);
        }
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 10.0f, o->motionSpeed)) {
            Effect_SpawnDoorBreak(o->doorModel);
            construct_positioned_dual_pool_transient(
                (Thing *)o, D_00470090.partMtx[(u8)o->doorModel].m[3]);
            V(o)->knockLatch = 0;
            V(o)->contact[0] = 0xFF;
            V(o)->contact[1] = 0xFF;
            V(o)->contact[2] = 0xFF;
            V(o)->contact[3] = 0xFF;
            /* match: the damage and the next state are written through integer addresses (a view member makes an
               address register). */
            *(s32 *)((s32)o + 0x138) = (s32)(D_00239DD4 * (f32)o->maxHp);
            *(u8 *)((s32)o + 0x13D) = 0;
            V(o)->knockPower = 2;
            V(o)->knockKind = 0xB;
            /* match: written through the raw address; the view member makes the compiler load the maximum health
               early. */
            *(f32 *)((u8 *)o + 0x12C) = 0.0f;
            *(f32 *)((u8 *)o + 0x130) = 0.0f;
            *(f32 *)((u8 *)o + 0x134) = 1.0f;
            flvecRotY(V(o)->knockDir, D_00239D30 * (f32)(s32)(u16)(o->unk92 + 0x8000) / 65536.0f);
            hp = o->hp;
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
            if (gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, *(u16 *)&V(o)->knockDamage, 0)) {
                o->hp = 0;
                if (hp > 1) {
                    o->hp = 1;
                }
            }
            o->act[0] = 3;
            o->act[1] = V(o)->knockNextState;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    }
}

/* Turns with or against the actor in contact, plays the drop motions for its front or back and ends in substate
   0x4A.
   Both games. */
void Char_StepSideDrop(DrawObjFull *o) {
    DrawObjFull *t;
    f32 d;

    o->moveFlags |= 0x1F;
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
        or_primary_animation_track_flags_82(o);
        if (Char_IsInFrontOf(o, t, 0)) {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E60 + CHAR_KIND(o) * 0x18);
            o->unk92 = t->unk92;
        } else {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E60 + (CHAR_KIND(o) * 3 + 1) * 8);
            o->unk92 = t->unk92 + 0x8000;
        }
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -30.0f, D_006D6E60 + (CHAR_KIND(o) * 3 + 2) * 8);
        break;
    case 3:
        if (V(o)->motionEvents & 0x10) {
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            d = gOptionsHalfRate[0] ? 15.0f : 30.0f;
            o->pushLocal[1] = -52.0f / d;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

#ifdef VERSION_F2
#endif

/* Turns to face the actor in contact, plays the shove reaction for its side, then knocks the character down. File 2
   also sets move flag 0x10, and knocks it down with its own routine (Char_KnockDownF2, with 1). File 2 has three
   copies of this step; this is the first (0x005A0250).
   Both games. */
void Char_StepShoved(DrawObjFull *o) {
    s16 side;
    s16 yaw;
    u8 *t;
    s16 idx;

    o->moveFlags |= VER(8, 0x18);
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6E90 + idx * 8);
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
#ifdef VERSION_F2
        Char_KnockDownF2(o, 1);
#else
        Char_KnockDown(o);
#endif
        break;
    }
}

/* File 2 sets move flag 0x10 too, keeps its fields 0x18 later (two fewer at 0x544) and knocks down with its own
   routine.
   Both games. */
void tick_related_actor_facing_motion_then_inverse_quarter_turn_response_candidate(DrawObjFull *o) {
    u8 *p;
    s16 d;
    s16 idx;

    o->moveFlags |= VER(8, 0x18);
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        FIELD(o, u8, CHR_VER(0xD10, 0xD14)) = 1;
        Char_SaveStart(o);
        p = Char_Get(o->hitterType, o->hitterIndex);
        if (p == NULL) {
            o->motionKind = 0;
            FIELD(o, s16, VER(0x548, 0x544)) &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            d = func_00346C50((f32 *)((u8 *)o + 0x38), (f32 *)(p + 0x38));
            if (flAbs((f32)(s16)(d - o->unk92)) < 16384.0f) {
                idx = FIELD(o, u8, CHR_VER(0xB99, 0xBB1)) * 2;
                o->unk92 = d;
                o->act[3] = 0;
            } else {
                idx = FIELD(o, u8, CHR_VER(0xB99, 0xBB1)) * 2 + 1;
                o->unk92 = d + 0x8000;
                o->act[3] = 1;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6ED0 + idx * 8);
            request_random_actor_sound_variant(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->noHitTimer = gOptionsHalfRate[0] ? 0x1E : 0x3C;
        if (o->act[3] == 0) {
            o->unk92 -= 0x4000;
            flmatRotY33((f32 *)(FIELD(o->model, u32, 0x824) + 0x40), D_00239CDC);
        } else {
            o->unk92 += 0x4000;
            flmatRotY33((f32 *)(FIELD(o->model, u32, 0x824) + 0x40), D_00239DD8);
        }
        VER(Char_KnockDown(o), Char_KnockDownF2(o, 1));
        break;
    }
}

/* Plays the fall of a character without health, then its lying motion; our own also plays a sound.
   Both games. */
void Char_StepDeathFall(DrawObjFull *o) {
    f32 d;

    o->moveFlags |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->motionKind = 0xA0;
            o->status |= VER(0x120, 0x140);
            o->unkD10[0] = 1;
            o->hp = 0;
            Char_SaveStart(o);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->type == 0) {
                announce_own_player_left_room(o->kind);
            }
        case 1:
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            switch (o->motion) {
            case 0x1043:
                o->act[3] = 0;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            case 0x1044:
                o->act[3] = 1;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            default:
                o->act[3] = 0;
                switch (o->condition) {
                case 0:
                case 1:
                    Char_StartMotion(o, 0x1024, 0.0f, 10.0f);
                    break;
                case 2:
                    Char_StartMotion(o, 0x1025, 0.0f, 10.0f);
                    break;
                case 3:
                    Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                    break;
                }
                break;
            }
            o->unk548 |= 1;
            o->tilt = 0.0f;
            if (gOptionsHalfRate[0] != 0) {
                d = V(o)->motionLength / 2.0f;
            } else {
                d = V(o)->motionLength;
            }
            o->tiltStep = 1.0f / d;
            break;
        case 2:
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                o->act[2]++;
            }
            break;
        case 3:
            o->act[2]++;
            set_head_node_height_by_mode(o, 0);
            or_primary_animation_track_flags_82(o);
            Char_StartMotion(o, o->act[3] ? 0x1044 : 0x1043, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            if (is_locally_controlled_actor(o) == 1) {
                gGame.unkA7 = 1;
                request_class0_actor_sound(o, 0);
            }
            break;
        case 4:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        }
    }
}

/* A player dying as if hit from behind: leaves its room, plays our own player's sound 0, sets the hit's direction to
   half a turn off its heading and leaves the motion to Char_StepStruck.
   File 1 only. */
void delegate_terminal_actor_motion_to_directional_response_with_reverse_yaw_vector_candidate(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->motionKind = 0xA0;
            o->status |= 0x120;
            o->unkD10[0] = 1;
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
            o->hitterType = 0xFF;
            o->hitterIndex = 0xFF;
            o->hitterOwnerType = 0xFF;
            o->hitterOwnerIndex = 0xFF;
            o->hitStrength = 2;
            o->hitMotion = 0xB;
            o->hitDir[0] = 0.0f;
            o->hitDir[1] = 0.0f;
            o->hitDir[2] = 1.0f;
            /* match: the integer address; a plain &FIELD() keeps o + 0x12C in a register from the stores above on. */
            flvecRotY((f32 *)((s32)o + 0x12C), D_00239D30 * (f32)(s32)(u16)(o->unk92 + 0x8000) / 65536.0f);
            break;
        case 0xFF:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        }
        if (o->act[2] != 0xFF) {
            Char_StepStruck(o);
        }
        o->motionKind = 0xA0;
        o->status |= 0x120;
    }
}

#ifdef VERSION_F1
/* Steps action 4 step 0 at zero health: plays the fall-to-crawl motion (0x1024..0x1026), transitions into front or back
   crawling (0x1043/0x1044) with crawlTimer scaled by the remaining virus margin, sends NPCs and offline partners
   straight to step 1, and counts crawlTimer down until Char_EnterDownOrDead or forced down status.
   File 1 only. */
void Char_StepZeroHpCrawl(DrawObjFull *o) {
    u8 cond = o->condition;
    f32 len;

    if (o->status & 8) {
        cond = 3;
    }
    o->moveFlags |= 0x18;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible == 0) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->unk_D10 = 1;
        o->status |= 0x20;
        Char_SaveStart(o);
        set_head_node_height_by_mode(o, 0);
        request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 4);
        o->hp = 0;
        /* fallthrough */
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        if (o->status & 0x18) {
            o->act[3] = 0;
            Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
        } else {
            switch (o->motion) {
            case 0x1043:
                o->act[3] = 0;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            case 0x1044:
                o->act[3] = 1;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            default:
                o->act[3] = 0;
                switch (cond) {
                case 0:
                case 1:
                    Char_StartMotion(o, 0x1024, 0.0f, 10.0f);
                    break;
                case 2:
                    Char_StartMotion(o, 0x1025, 0.0f, 10.0f);
                    break;
                case 3:
                    Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                    break;
                }
                break;
            }
        }
        o->unk548 |= 1;
        o->tilt = 0.0f;
        if (gOptions.halfRate) {
            len = o->motionTracks[0].endFrame / 2.0f;
        } else {
            len = o->motionTracks[0].endFrame;
        }
        o->tiltStep = 1.0f / len;
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xA;
        }
        break;
    case 0xA:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        set_head_node_height_by_mode(o, 0);
        o->status |= 0x20;
        o->hp = 0;
        or_primary_animation_track_flags_82(o);
        if ((u16)(func_346C50(o->pos, ((TerminalModelView *)o->model)->bone21->trans) - o->rot[1] + 0x4000) < 0x8000) {
            Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            o->act[3] = 0;
        } else {
            Char_StartMotion(o, 0x1044, 0.0f, 10.0f);
            o->act[3] = 1;
        }
        activate_actor_animation_track_banks(o);
        o->crawlTimer = (u32)(1.0f + (1.0f - Player_GetVirusPercent() / 100.0f));
        if (o->type == 1) {
            o->status |= 0x60;
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            o->act[0] = 4;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        if (o->type == 0 && is_session_offline() == 1 && o->isNpc != 0) {
            o->status |= 0x60;
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            o->act[0] = 4;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    case 0xB:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->status & 0x40000800) {
            o->status |= 0x120;
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            o->act[0] = 4;
            o->act[1] = 4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
        } else {
            if ((u32)o->virus >= gVirusMax[o->character]) {
                o->crawlTimer = 0;
            }
            if (o->crawlTimer == 0) {
                Char_EnterDownOrDead(o, o->act[3]);
            } else {
                o->crawlTimer--;
            }
        }
        break;
    }
}
#endif
