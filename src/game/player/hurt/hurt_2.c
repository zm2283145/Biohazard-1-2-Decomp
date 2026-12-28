/* BOTH GAMES | game > player > hurt > hurt_2.c */
/* GAME.BIN: the players' action states that play set motions (at doors, at room objects, with the weapon in hand, when
   hit), an enemy's motion variants, item slots and two game state steps. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
extern u8 D_006D5818[];
extern u8 D_006D6E30[];
extern u8 D_006D6E40[];
extern u8 D_006D6E00[];
extern u8 D_006D6EB0[];
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
void clear_active_byte_zero_for_both_actor_animation_track_banks(DrawObjFull *o);
void request_random_actor_sound_variant(DrawObjFull *o);
DrawObjFull *Char_Get(u8 type, u8 n);
s32 func_00346C50(const f32 *a, const f32 *b);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
void Char_DropHeldItems(DrawObjFull *o, s32 a);

#ifndef VERSION_F2
u8 D_006D6E00[48] = {
    192, 0, 0, 0, 28, 0, 28, 0, 192, 0, 0, 0, 1,  0, 1,  0, 192, 0, 0, 0, 2,  0, 2,  0,
    192, 0, 0, 0, 78, 0, 78, 0, 192, 0, 0, 0, 51, 0, 51, 0, 192, 0, 0, 0, 52, 0, 52, 0,
};

u8 D_006D6E30[16] = {
    144, 0, 0, 0, 3, 0, 3, 0, 144, 0, 0, 0, 53, 0, 53, 0,
};

u8 D_006D6E40[32] = {
    144, 0, 0, 0, 1, 0, 1, 0, 144, 0, 0, 0, 2, 0, 2, 0, 144, 0, 0, 0, 51, 0, 51, 0, 144, 0, 0, 0, 52, 0, 52, 0,
};

u8 D_006D6EB0[32] = {
    144, 0, 0, 0, 1, 0, 1, 0, 144, 0, 0, 0, 2, 0, 2, 0, 144, 0, 0, 0, 51, 0, 51, 0, 144, 0, 0, 0, 52, 0, 52, 0,
};
#endif

#ifdef VERSION_F2
u8 D_006D6E40[32] = {
    0x90, 0, 0, 0, 4, 0, 4, 0, 0x90, 0, 0, 0, 7, 0, 7, 0, 0x90, 0, 0, 0, 0x36, 0, 0x36, 0, 0x90, 0, 0, 0, 0x39, 0,
    0x39, 0,
};
#endif

/* Sets up an actor whose health is gone, then ticks its animation with its root movement cleared.
   Both games. */
void enter_zero_health_stop_then_tick_animation_with_root_delta_cleared_candidate(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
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
        if (is_locally_controlled_actor(o) == 1) {
            gGame.unkA7 = 1;
            request_class0_actor_sound(o, 0);
        }
        clear_active_byte_zero_for_both_actor_animation_track_banks(o);
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* Cries out, plays motion D_006D5818 and goes on to step 0x81.
   Both games. */
void tick_secondary_three_motion_30C(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->status |= VER(0x800000, 0x2000);   /* File 2 moved this bit */
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_random_actor_sound_variant(o);
    case 1:
        o->act[2]++;
        o->motionKind = 0x27;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5818);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F2
        serialize_actor_state_message_candidate(o, 1);   /* File 2 also sends its new state */
#endif
        break;
    }
}

/* Hit by the character 0x148 and 0x149 name: turns its back to it and plays the reaction of its motion set, then
   goes on to step 0x4A. Without such a character it stands.
   File 1 only. */
void tick_related_actor_148_149_reverse(DrawObjFull *o) {
    DrawObjFull *p;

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
        p = Char_Get(o->hitterType, o->hitterIndex);
        if (p == NULL) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            o->unk92 = (s16)func_00346C50(o->pos, p->pos) + 0x8000;
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E30 + (u8)o->motionGroup * 8);
            request_random_actor_sound_variant(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = gOptions.halfRate ? 0x1EU : 0x3CU;
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        or_primary_animation_track_flags_82(o);
        break;
    }
}

/* Killed by the character 0x148 and 0x149 name: turns to face it or its back to it, whichever is nearer, plays that
   reaction, drops what it holds and dies (action 4 step 4).
   File 2 sets move flags 0x1F, status 0x140 and then 0x400000, and dies in action 4 step 8.
   Both games. */
/* match: the yaw index is computed before the yaw store in the near branch and after it in the far branch, as in the
   original; the +0x8000 stays a plain add. */
void tick_related_actor_facing_motion(DrawObjFull *o) {
    DrawObjFull *p;
    s16 yaw;
    s16 idx;

    o->moveFlags |= VER(8, 0x1F);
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
        p = Char_Get(o->hitterType, o->hitterIndex);
        if (p == NULL) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50(o->pos, p->pos);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6E40 + idx * 8);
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
        o->status |= VER(0x120, 0x140);
        o->hp = 0;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = VER(4, 8);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F2
        o->status |= 0x400000;
#endif
        serialize_actor_state_message_candidate(o, 1);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* As tick_related_actor_facing_motion for the character 0x14A and 0x14B name, with other motions, and o stands up
   again.
   File 1 only. */
void tick_related_actor_14A_14B_facing(DrawObjFull *o) {
    DrawObjFull *p;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8;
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
        p = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
        if (p == NULL) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50(o->pos, p->pos);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->motionGroup * 3 + 1;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->motionGroup * 3 + 2;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006D6E00 + idx * 8);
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

/* As tick_related_actor_facing_motion, with the motions of D_006D6EB0.
   File 1 only. */
void tick_related_actor_facing_alternate(DrawObjFull *o) {
    DrawObjFull *p;
    s16 yaw;
    s16 idx;

    o->moveFlags |= 8;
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
        p = Char_Get(o->hitterType, o->hitterIndex);
        if (p == NULL) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50(o->pos, p->pos);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->motionGroup * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->motionGroup * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006D6EB0 + idx * 8);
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
        o->status |= 0x120;
        o->hp = 0;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifndef VERSION_F2
u8 D_006D5818[8] = {
    0x10, 0, 0, 0, 0x0C, 3, 0x0C, 3,
};
#endif
