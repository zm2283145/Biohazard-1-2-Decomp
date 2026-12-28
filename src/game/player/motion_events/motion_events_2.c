/* BOTH GAMES | game > player > motion events > motion_events_2.c */
/* Sounds, attacks and effects that go with each character motion. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "motion.h"
#include "model.h"
#include "gamedecl.h"
#include "shot.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "vu0.h"

/* (0x44 bytes each, by DrawObjFull.unkCA8) */
typedef struct {
    u8 heavy;           /* 0x00: (1) a weapon with its own walk */
    u8 unk1[0x43];
} WeaponMot;

/* Effect events: 0 a muzzle (D_006D5C40[c]'s offset from bone b), 1 ..., 2 at its feet,
   3/6 by b, 4/5 the weapon in hand's. */
typedef struct {
    f32 ry;
    f32 rx;
    f32 dy;
    f32 ofs[3];
} MuzzleDef;            /* 0x18 */

typedef struct {
    u8 unk0[0x1C];
    u8 *obj;            /* 0x1C */
    u8 unk20[0x3C - 0x20];
} HeldItem;

extern WeaponMot D_006E5944[];
extern MuzzleDef D_006D5C40[];
extern HeldItem gRoomItems[];
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void play_footstep_sound(DrawObjFull *o, s8 se);
void request_class0_actor_sound(DrawObjFull *o, s32 se);
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se);
void request_actor_sound_or_class1_remap(DrawObjFull *o, u16 se);
void Task_KeepItemInHand(void);
void emit_model_node_audio_selected_by_kind_and_surface_table_candidate(DrawObjFull *o, s32 a);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, u8 a, s32 b);
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item);
void Weapon_SelectMotionSet(DrawObjFull *o, s32 a);
void Effect_SpawnContactByKind(s32 a, Mat44 *m, f32 *pos, s32 b);
void create_random_surface_mark(DrawObjFull *o);
void Player_PutAwayHandItem(DrawObjFull *o);
void func_00631C50(DrawObjFull *o);
void Effect_StartOwnerEffect(DrawObjFull *o, s32 b);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 b);
void Effect_SpawnInZone(f32 *pos);
void Effect_StartLocalFlight(DrawObjFull *o, void *mtx, s32 n);
void func_005610A0(DrawObjFull *o, void *mtx, s32 n);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void Effect_FollowParentAndPlaySound(void *e);
void func_005B3D10(DrawObjFull *o, void *obj);
void Effect_SpawnTintedAtSurface(DrawObjFull *o, f32 *pos);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, u16 b, s32 c, f32 speed);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

MuzzleDef D_006D5C40[5] = {
    { 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f, 0.0f } },
    { 0.0f, -1.3962634f, 8.0f, { 0.0f, 0.0f, 0.0f } },
    { 0.0f, -1.1868238f, 10.0f, { 0.0f, 0.0f, 0.0f } },
    { 3.1415927f, -1.3962634f, 10.0f, { 0.0f, 0.0f, 0.0f } },
    { 0.0f, -1.3962634f, 8.0f, { 0.0f, -20.0f, 0.0f } },
};

/* Motion events: each fires when layer 1's (0's for MotEvent_Footstep0) motion passes frame. */

/* MotEvent_Footstep: motion event, footstep.
   A footstep: sound se, then one of 12/13.
   File 1 only. */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        play_footstep_sound(o, se);
        request_class0_actor_sound(o, (random_number(1) & 0xFFFF) % 2 + 12);
    }
}

/* MotEvent_Footstep0: motion event, footstep 0.
   MotEvent_Footstep on layer 0.
   File 1 only. */
void MotEvent_Footstep0(s32 frame, DrawObjFull *o, s32 se, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 0, frame, speed)) {
        play_footstep_sound(o, se);
        request_class0_actor_sound(o, (random_number(1) & 0xFFFF) % 2 + 12);
    }
}

/* MotEvent_Sound: motion event, sound.
   Sound base (or one of the n from it).
   Both games. */
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        if (n != 0) {
            request_class0_actor_sound(o, (u16)base + (u16)random_number(1) % (u16)n);
        } else {
            request_class0_actor_sound(o, (u16)base);
        }
    }
}

/* MotEvent_Sound through request_class1_actor_sound_bank13.
   File 1 only. */
void emit_alternate_actor_audio_range_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        if (n != 0) {
            request_class1_actor_sound_bank13(o, (u16)base + (u16)random_number(1) % (u16)n);
        } else {
            request_class1_actor_sound_bank13(o, (u16)base);
        }
    }
}

/* Motion event: request_actor_sound_or_class1_remap's sound se.
   Both games. */
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        request_actor_sound_or_class1_remap(o, se);
    }
}

/* The weapon in hand's effect (Task_KeepItemInHand's) gets its timer set.
   Both games. */
void create_actor_effect_callback_after_resource_frame_crossing_candidate(s32 frame, DrawObjFull *o, f32 speed) {
    s16 *p;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame,
            speed) && o->handItem != 0 && (p = create_callback_task(o,
            Task_KeepItemInHand)) != NULL) {
        p[6] = gOptions.halfRate ? 0x20 : 0x40;
    }
}

/* Motion event: emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, a).
   Both games. */
void emit_model_node_audio_selector_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, a);
    }
}

/* Motion event: request_bank2_sound_remapped's sound a at o.
   Both games. */
void emit_position_audio_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        request_bank2_sound_remapped(o->pos, a);
    }
}

/* MotEvent_Attack: motion event, attack.
   The hit of an attack (what: 0 by b, 1 the weapon's, 2 a thrust, 3 flag only).
   Both games. */
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed) {
    u8 k;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 1:
            k = D_006E5944[(u16)o->weaponKind].unk1[1];
            o->unkF4[0x115 - 0xF4] &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, k, 0);
            break;
        case 2:
            o->unkF4[0x115 - 0xF4] &= ~1;
            Shot_Fire(o, (Mat44 *)((u8 *)o + 0x50), o->pos, o->handItem);
            break;
        case 3:
            o->unkF4[0x115 - 0xF4] |= 1;
            break;
        case 0:
            o->unkF4[0x115 - 0xF4] &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, b, 0);
            break;
        }
    }
}

/* MotEvent_Effect: motion event, effect.
   A hit or effect at a frame of the players' motion events.
   Both games. */
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, u16 b, s32 c, f32 speed) {
    Mat44 **bones = (Mat44 **)((u8 *)o->model + 0x820);
    u8 *obj;
    u32 *e;
    f32 pos[4];
    Mat44 m;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        switch ((u16)a) {
        case 0:
            if ((u8)gGame.unk60 != 0 && o->type == 2 && o->kind == 1) {
                b = 0x12;
            }
            flmatInit(&m);
            c = (u16)c;
            flmatSetXYZ33(&m, D_006D5C40[c].rx, D_006D5C40[c].ry, 0.0f);
            ((f32 (*)[4])&m)[3][0] = D_006D5C40[c].ofs[0];
            ((f32 (*)[4])&m)[3][1] = D_006D5C40[c].ofs[1];
            ((f32 (*)[4])&m)[3][2] = D_006D5C40[c].ofs[2] + D_006D5C40[c].dy;
            flmatMul2(&m, bones[(u16)b]);
            flmatGetTrans(pos, &m);
            flmatMakeScale(&m, 1.0f, 1.0f, 1.0f);
            Effect_SpawnContactByKind(0, &m, pos, 1);
            create_random_surface_mark(o);
            return;
        case 1:
            o->status |= 0x80000000;
            VER_LABEL(Player_PutAwayHandItem, func_00631C50)(o);
            break;
        case 6:
#ifdef VERSION_F2
            if (gOptions.scenario == 0x1B && gOptions.room == 0xF)
#else
            if (gOptions.scenario == 0x23)
#endif
            {
                Effect_StartOwnerEffect(o, b);
            }
            break;
        case 3:
            Eff_SpawnWaterSplash(o, (u16)b);
            break;
        case 2:
#ifndef VERSION_F2
            Effect_SpawnInZone(o->pos);
#endif
            break;
        case 4:
            if (gRoomItems[o->handItem].obj != NULL) {
                VER_LABEL(Effect_StartLocalFlight, func_005610A0)(o,
                        gRoomItems[o->handItem].obj + 0x1C0, *(u16 *)&o->weaponKind - 1);
            }
            break;
        case 5:
            obj = gRoomItems[o->handItem].obj;
            if (obj != NULL) {
                flmatInit(&m);
                flmatCopy33(&m, (u8 *)o + 0x50);
                e = (u32 *)Effect_Spawn(&m, pos, 0xFF, (u16)b, 0, 0x1A193, Effect_FollowParentAndPlaySound);
                if (e != NULL) {
                    e[9] = (u32)o;
                    e[10] = (u32)obj;
                }
            }
            break;
#ifdef VERSION_F2
        case 8:
            func_005B3D10(o, gRoomItems[o->handItem].obj);
            break;
        case 7:
            Effect_SpawnTintedAtSurface(o, o->pos);
            break;
#endif
        }
    }
}

/* Motion event: Weapon_SelectMotionSet with 1-3 for what 2-4; what 5 runs it with 0 once, for flag 0x100000.
   Both games. */
void dispatch_actor_6b4420_control_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 what, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 0:
        case 1:
            break;
        case 5:
            if (o->flags & 0x100000) {
                Weapon_SelectMotionSet(o, 0);
                o->flags &= ~0x100000;
            }
            break;
        case 2:
            Weapon_SelectMotionSet(o, 1);
            break;
        case 3:
            Weapon_SelectMotionSet(o, 2);
            break;
        case 4:
            Weapon_SelectMotionSet(o, 3);
            break;
        }
    }
}

/* Makes effect 0x41 at the actor's height when its motion passes a frame.
   Both games. */
void spawn_node41_effect_on_bank_one_animation_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(o, 1, (f32)frame, speed)) {
        spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
    }
}

/* At frame 0x1A of motion 3 (and 0x35), an effect on node 0x14.
   File 1 only. */
void motion3_35_node14_effect_profile1_at_frame1a_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1, speed);
        break;
    }
}

/* At frame 0x12 of motion 0x12 (and 0x44), an effect on node 0x14.
   File 1 only. */
void motion12_44_node14_effect_profile1_at_frame12_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x12:
    case 0x44:
        MotEvent_Effect(0x12, o, 0, 0x14, 1, speed);
        break;
    }
}

/* At frame 0x1A of motion 3 (and 0x35), an effect on node 0x14.
   File 1 only. */
void alternate_motion3_35_node14_effect_profile1_at_frame1a_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1, speed);
        break;
    }
}
