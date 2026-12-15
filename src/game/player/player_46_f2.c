// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > player_46_f2.c */
/* Player. */

#include "common.h"
#include "doormot.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "motionm.h"

extern s16 D_00249E28[];
extern DrawObjFull D_00476DD0[];
extern s8 D_0038AE14[];
extern s8 D_0048BF88[];
extern u8 D_0048C01D[];
extern u8 D_0048C026[];
void *memset(void *p, s32 c, u32 n);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
s32 serialize_actor_state_message_candidate(void *, s32);
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 a);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(void *p, s32 a, u8 b);
void remove_item_object_for_actor(DrawObjFull *o, s32 a, u8 b);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
s32 is_session_submode_1_or_2();
s32 is_locally_controlled_actor(void *o);
void func_00631C50(DrawObjFull *o);
void func_0063A420(void *o);
void func_0063AAE0(void *o);
void func_0063E180(DrawObjFull *o);
void Char_ChangeVirusGauge(DrawObjFull *o, s32 amount, s8 mode);
void func_006BC0C0(void);
void func_0063CA10(DrawObjFull *o);
s32 func_00634500(DrawObjFull *o);
void func_005A3A60(DrawObjFull *o);
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, s32 amount, s32 b);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
void restore_actor_by_mode(DrawObjFull *o, s32 a);
void func_0068FCB0(DrawObjFull *o, s32 a);

/* match: a view of the character with a named member per byte this function reads (one address register per FIELD
   otherwise). */
typedef struct {
    u8 pad115[0x115];
    u8 syncFlags;
    u8 pad138[0x22];
    s32 damage;
    u8 pad13D[0x1];
    u8 reaction;
    u8 pad13F[0x1];
    u8 hitPending;
    u8 hitStrength;
    u8 pad143[0x2];
    u8 hitFlags;
    u8 pad148[0x4];
    u8 attackerKind;
    u8 attackerSlot;
    u8 attackerKind2;
    u8 pad14E[0x3];
    u16 gaugeChange;
    u8 floorKind;
    u8 effectBits;
    u8 padC5E[0xC6E - 0x152];
    u16 bleedHealth;
} HitView;

/* One phase of an effect (its mode, step, sub-step and timer). */
typedef struct Phase {
    u8 pad0[8];
    u8 mode;   /* 0x08 */
    u8 step;   /* 0x09 */
    u8 sub;    /* 0x0A */
    u8 padB[3];
    s16 timer; /* 0x0E */
} Phase;

/* A thing of kind 0x2C as its motion events read it: its motion layers, its health and its two phases. */
typedef struct {
    u8 pad0[0x1E4];
    ThingLayer layers[6]; /* 0x1E4 */
    u8 pad2A4[0x540 - 0x2A4];
    s16 unk540; /* 0x540: health */
    s16 unk542; /* 0x542: maximum health */
    u8 pad544[0xD38 - 0x544];
    struct Phase *phaseA; /* 0xD38 */
    struct Phase *phaseB; /* 0xD3C */
} CharActor;

typedef struct Pair {
    f32 f[2];
} Pair;

extern Pair D_0024A610;
extern u8 D_24B1D0;

s32 animation_event_crosses_frame_candidate_00543460(void *o, s32 layer, f32 frame, f32 speed);
void request_spatial_actor_sound_bank12(void *o, s32 a, s32 b);
void func_00595390(s32 a, s32 b, s32 c, s32 d, f32 e);
void func_00710D60(s32 frame, void *t, s32 a, s32 idx, f32 speed);
void func_00710C10(s32 frame, void *o, s32 idx, f32 speed);
void func_00710C80(s32 frame, CharActor *o, s32 kind, s32 second, f32 speed);

/* Applies the hit this character took this frame: a fall into a pit kills it, a bleeding character loses reserve
   health, otherwise it takes the damage and reacts with action 3 (action 5 for strong hits). File 2 adds the virus
   gauge change and the extra effect bits.
   match: the attacker tests are switches and the early returns are separate ifs. */
void Char_TakePendingHit(DrawObjFull *o) {
    HitView *hit = (HitView *)o;
    s16 hp;
    s32 id;

    if (D_0048BF88[0] != 0 || D_0048C01D[0] != 0) {
        hit->hitPending = 0;
        return;
    }
    if (hit->hitPending == 0) {
        return;
    }
    hit->hitPending = 0;
    hit->syncFlags |= 1;
    if (o->type == 0 && hit->floorKind == 2 && hit->reaction == 9) {
        o->unkBA0 |= 0x210000;
        o->unk544 = 0;
        o->unkBA0 |= 0x40;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        hit->syncFlags |= 1;
        serialize_actor_state_message_candidate(o, 5);
        return;
    }
    if (o->unkBA0 & 0x1008) {
        return;
    }
    if (o->type == 1 && test_first_room_owner_by_session_mode(D_0048BF60.unk1D) == 0) {
        return;
    }
    if (o->unkBD0 != 0 && hit->attackerKind == 0) {
        return;
    }
    if ((D_0048C026[0] & 2) && o->act[0] >= 3) {
        switch (hit->attackerKind) {
        case 0:
        case 1:
            return;
        }
        switch (hit->attackerKind2) {
        case 0:
        case 1:
            return;
        }
    }
    if (hit->reaction >= 0x10 && hit->reaction < 0x40) {
        hit->reaction = 0;
    }
    if (o->unkBA0 & 0x20) {
        if ((s16)hit->bleedHealth - D_00249E28[hit->hitStrength] <= 0) {
            hit->bleedHealth = 1;
        } else {
            hit->bleedHealth -= D_00249E28[hit->hitStrength];
        }
        if (hit->reaction >= 0x10) {
            hit->reaction = 1;
        }
        o->act[0] = 3;
        o->act[1] = hit->reaction;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        hit->syncFlags |= 1;
        return;
    }
    if (hit->attackerKind == 0 && is_locally_controlled_actor(o) == 1 && (D_00476DD0[hit->attackerSlot & 3].unkBA0 & 0x20)) {
        func_0034B7D0(0x25, (u16)(((D_00476DD0[hit->attackerSlot].unkB98 & 0xF) << 12) | (D_00476DD0[hit->attackerSlot].unkBB4 & 0xFFF)), 0);
    }
    if ((hit->hitFlags & 2) && !(o->unkBA0 & 0x10000000)) {
        set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 1);
    }
    if ((hit->hitFlags & 4) && !(o->unkBA0 & 0x10000000) && Char_FindItemSlot(o, 0x1A2) == 0) {
        set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 2);
    }
    if (hit->effectBits & 1) {
        restore_actor_by_mode(o, 3);
        func_0068FCB0(o, 1);
    }
    if (hit->effectBits & 2) {
        restore_actor_by_mode(o, 2);
        func_0068FCB0(o, 2);
    }
    if (hit->effectBits & 4) {
        o->unkBA4 |= 8;
        func_0068FCB0(o, 0);
    }
    if (hit->damage < 0) {
        func_0068FCB0(o, 3);
    }
    o->unkC64 = 0;
    o->unkAB8 = 0;
    o->unkAD4 = 0;
    if (is_locally_controlled_actor(o) == 1) {
        clear_gameplay_ui_owner_gate_and_close_candidate();
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x16) {
        if (o->type == 0) {
            id = o->kind + 1;
        } else {
            id = o->unkBB4 + 5;
        }
        {
            /* match: compared through a local; read in the test itself, the branch's operands swap. */
            u16 owner = D_003967D0[o->unkC7A].owner;

            if (owner != id) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            }
        }
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x24) {
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->unkC7F);
        remove_item_object_for_actor(o, 0, o->unkC7F);
    }
    if (o->type == 0 && o->act[0] == 2 && o->act[1] == 0xB) {
        o->unkBA0 |= 0x80000000;
        func_00631C50(o);
    }
    func_0063A420(o);
    func_0063AAE0(o);
    func_0063E180(o);
    if (hit->gaugeChange != 0) {
        Char_ChangeVirusGauge(o, hit->gaugeChange, 0);
    }
    if (disabled_feature_query_zero(0xAD) == 0) {
        if (is_locally_controlled_actor(o) == 1) {
            func_006BC0C0();
        }
    }
    func_0063CA10(o);
    if (hit->reaction >= 0x80) {
        if (is_locally_controlled_actor(o) == 1 && !(hit->hitFlags & 1)) {
            D_0038AE14[0] = 1;
        }
        if (o->unkBA0 & 0x2000) {
            return;
        }
        if (o->unkBA0 & 0x68) {
            return;
        }
        if (func_00634500(o) != 0) {
            return;
        }
        o->act[0] = 5;
        o->act[1] = (s8)hit->reaction - 0x80;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        memset(o->unkB1C, 0, sizeof(o->unkB1C));
    } else {
        hp = o->unk544;
        if (hit->damage > 0) {
            if (is_locally_controlled_actor(o) == 1) {
                D_0038AE14[0] = 1;
            }
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
        } else {
            if (hit->reaction != 0xA) {
                request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
            }
        }
        if (gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, (s16)hit->damage, 0) != 0) {
            o->unk544 = 0;
            if (func_00634500(o) != 0) {
                return;
            }
            func_005A3A60(o);
            if (hp > 1) {
                o->unk544 = 1;
            }
            o->act[0] = 3;
            o->act[1] = hit->reaction;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 5);
        } else {
            if (func_00634500(o) != 0) {
                return;
            }
            func_005A3A60(o);
            o->act[0] = 3;
            o->act[1] = hit->reaction;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 5);
        }
    }
    hit->syncFlags |= 1;
    if (is_session_submode_1_or_2() == 1 && o->type == 1) {
        o->unkBA0 |= 0x80000;
        serialize_actor_state_message_candidate(o, 5);
        o->unkBA0 &= ~0x80000;
    }
}

/* Motion events of things of kind 0x2C (D_00718320): the sounds, attacks, effects and camera shakes of each motion as
   its listed frames pass, then, while it lives, the sounds of motions 0x12D and 0x192 on its layers 3 to 5. */
void MotionEvents_007102B0(CharActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x35, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x186, t, 0x35, 2, speed);
        break;
    case 0x66:
        if (t->unk540 > t->unk542 / 2) {
            func_00710C80(0x8C, t, 0, 0, speed);
            func_00710C80(0x8E, t, 0, 1, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x9E, t, 0, 0xCC, speed);
        } else {
            func_00710C80(0x8C, t, 1, 0, speed);
            func_00710C80(0x8E, t, 1, 1, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x9E, t, 0, 0x1F, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0x35, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD2, t, 0x35, 2, speed);
        func_00710C10(0x9E, t, 0, speed);
        func_00710D60(0x9E, t, 0xC2, 0xC, speed);
        break;
    case 0x67:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0x35, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA6, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD2, t, 0x35, 2, speed);
        func_00710C10(0xA6, t, 0, speed);
        func_00710D60(0xA6, t, 0x92, 6, speed);
        break;
    case 0x68:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 2, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 2, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 1, 0, speed);
        func_00710C10(0x54, t, 0, speed);
        func_00710C10(0x40, t, 0, speed);
        func_00710D60(0x30, t, 0x92, 0x26, speed);
        func_00710D60(0x40, t, 0x92, 6, speed);
        func_00710D60(0x4A, t, 0x92, 0x26, speed);
        func_00710D60(0x54, t, 0x92, 0x22, speed);
        func_00710D60(0x54, t, 0xC2, 0xC, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 2, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 2, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 0, 0, speed);
        func_00710C10(0x40, t, 0, speed);
        func_00710C10(0x54, t, 0, speed);
        func_00710D60(0x30, t, 0x92, 0x26, speed);
        func_00710D60(0x40, t, 0x92, 0x26, speed);
        func_00710D60(0x4A, t, 0x92, 0x22, speed);
        func_00710D60(0x4A, t, 0xC2, 0xC, speed);
        func_00710D60(0x54, t, 0x92, 6, speed);
        break;
    case 0x6A:
    case 0x6B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0x12, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0x12, 0, speed);
        func_00710D60(0x14, t, 0xC2, 0, speed);
        break;
    case 0x6C:
    case 0x6D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0x14, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x72, t, 0x14, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x35, 2, speed);
        func_00710D60(0x34, t, 0xC2, 0, speed);
        break;
    case 0x6E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0x35, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, t, 0, 0, speed);
        func_00710C10(0x70, t, 0, speed);
        func_00710D60(0x70, t, 0x92, 6, speed);
        break;
    case 0x6F:
        func_00710C80(0, t, 2, 0, speed);
        func_00710C80(0, t, 2, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x68, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 4, 0, speed);
        func_00710C10(0x68, t, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x92, t, 0x11, 0, speed);
        break;
    case 0x71:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0x35, 2, speed);
        func_00710C10(0x24, t, 0, speed);
        func_00710D60(0x24, t, 0xC2, 0xC, speed);
        break;
    case 0x78:
    case 0x79:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0x33, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 8, 0, speed);
        break;
    case 0x7A:
    case 0x7B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0x33, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9C, t, 0x17, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAE, t, 0xB, 0, speed);
        func_00710C10(0xAE, t, 1, speed);
        func_00710D60(0xAE, t, 0x81, 0x1E, speed);
        func_00710D60(0xAE, t, 0x81, 0x22, speed);
        break;
    case 0x7C:
    case 0x7D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0x16, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0x35, 2, speed);
        break;
    case 0x7E:
    case 0x7F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0x12, 0, speed);
        break;
    case 0x80:
    case 0x81:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0x37, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0x11, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0x11, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0x11, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0x11, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 0x11, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x92, t, 0x11, 0, speed);
        break;
    case 0x82:
    case 0x83:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0x35, 2, speed);
        break;
    }

    if (t->unk540 > 0) {
        if ((u16)t->layers[3].frame == 0x12D) {
            if (animation_event_crosses_frame_candidate_00543460(t, 3, 34.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x13, 0);
            }
        }
        if ((u16)t->layers[4].frame == 0x192) {
            if (animation_event_crosses_frame_candidate_00543460(t, 4, 12.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            } else if (animation_event_crosses_frame_candidate_00543460(t, 4, 26.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            }
        }
        if ((u16)t->layers[5].frame == 0x192) {
            if (animation_event_crosses_frame_candidate_00543460(t, 5, 12.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            } else if (animation_event_crosses_frame_candidate_00543460(t, 5, 26.0f, speed)) {
                request_spatial_actor_sound_bank12(t, 0x17, 0);
            }
        }
    }
}

/* Shakes the camera by entry idx of D_0024A610 when the thing's motion passes the frame. */
void func_00710C10(s32 frame, void *o, s32 idx, f32 speed) {
    Pair p;

    if (animation_event_crosses_frame_candidate_00543460(o, 0, frame, speed)) {
        p = D_0024A610;
        func_00595390(0, 0, 6, 0, p.f[idx]);
    }
}

/* Moves the first or second phase of the thing into its next mode when its motion passes the frame:
   kinds 0 and 1 start mode 2 (when it was in mode 1), kind 2 starts mode 4. */
void func_00710C80(s32 frame, CharActor *o, s32 kind, s32 second, f32 speed) {
    Phase *p;

    if (animation_event_crosses_frame_candidate_00543460(o, 0, frame, speed)) {
        if (second == 0) {
            p = o->phaseA;
        } else {
            p = o->phaseB;
        }
        if (p != NULL) {
            if (kind == 0 || kind == 1) {
                if (p->mode == 1) {
                    p->mode = 2;
                    p->step = 0;
                    p->sub = kind;
                    p->timer = 0x78 / D_24B1D0;
                }
            } else if (kind == 2) {
                p->mode = 4;
                p->step = 0;
                p->sub = 0;
            }
        }
    }
}
