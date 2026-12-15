/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_42_f2.c */
#include "common.h"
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

void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void request_random_actor_sound_variant(DrawObjFull *o);
void *Char_Get(u8 type, u8 n);
s32 func_00346C50(const f32 *a, const f32 *b);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_00718EE0[][8];
extern u8 D_00718F50[][8];
extern u8 D_00718FD0[][8];
extern u8 D_00719020[][8];
extern u8 D_007190C0[][8];
void Char_DropHeldItems(DrawObjFull *o, s32 a);

/* Kills a character with an attack: turns it toward or away from the attacker, plays the motion D_00718EE0 gives for
   that side, then drops its items and leaves it dead (action 4, substate 4). Without an attacker it goes back to
   standing. */
void func_0059F690(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        attacker = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (attacker == NULL) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50(o->unk38, attacker->unk38);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->unkB99 * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->unkB99 * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718EE0[idx]);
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
        o->unkBA0 |= 0x140;
        o->unk544 = 0;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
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

/* Kills a character with an attack: turns it toward or away from the attacker, plays the motion D_00718F50 gives for
   that side, then drops its items and leaves it dead (action 4, substate 4). Without an attacker it goes back to
   standing. */
void func_0059FE70(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        attacker = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (attacker == NULL) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50(o->unk38, attacker->unk38);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->unkB99 * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->unkB99 * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718F50[idx]);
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
        o->unkBA0 |= 0x140;
        o->unk544 = 0;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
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

/* Kills a character with an attack: turns it toward or away from the attacker, plays the motion D_00718FD0 gives for
   that side, then drops its items and leaves it dead (action 4, substate 4). Without an attacker it goes back to
   standing. */
void f2_func_005A0720(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        attacker = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (attacker == NULL) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50(o->unk38, attacker->unk38);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->unkB99 * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->unkB99 * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718FD0[idx]);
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
        o->unkBA0 |= 0x140;
        o->unk544 = 0;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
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

/* Kills a character with an attack: turns it toward or away from the attacker, plays the motion D_00719020 gives for
   that side, then drops its items and leaves it dead (action 4, substate 4). Without an attacker it goes back to
   standing. */
void func_005A1530(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        attacker = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (attacker == NULL) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50(o->unk38, attacker->unk38);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->unkB99 * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->unkB99 * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00719020[idx]);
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
        o->unkBA0 |= 0x140;
        o->unk544 = 0;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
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

/* Kills a character with an attack: turns it toward or away from the attacker, plays the motion D_007190C0 gives for
   that side, then drops its items and leaves it dead (action 4, substate 4). Without an attacker it goes back to
   standing. */
void func_005A1C60(DrawObjFull *o) {
    DrawObjFull *attacker;
    s16 yaw;
    s16 idx;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        attacker = Char_Get(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (attacker == NULL) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        } else {
            yaw = func_00346C50(o->unk38, attacker->unk38);
            if (flAbs((s16)(yaw - o->unk92)) < 16384.0f) {
                idx = (u8)o->unkB99 * 2;
                o->unk92 = yaw;
            } else {
                idx = (u8)o->unkB99 * 2 + 1;
                o->unk92 = yaw + 0x8000;
            }
            Char_StartMotionRef(o, 0.0f, 10.0f, D_007190C0[idx]);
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
        o->unkBA0 |= 0x140;
        o->unk544 = 0;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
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
