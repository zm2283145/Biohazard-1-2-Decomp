/* FILE 1 ONLY | game > player > player_f1.c */
/* Player. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_step.h"

extern ItemSlot D_003967D0[];

s16 Char_GetHeldWeaponKind(void *o);
void Char_SaveStart(DrawObjFull *o);
s32 classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate(DrawObjFull *o, u8 *first, u8 *second);
s8 Item_Combine(u8 a, u8 b);
s16 Item_GetCombineKind(u8 a, u8 b);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, s32 id);

typedef struct {
    u8 pad0[0xA];
    u8 step;            /* 0xA */
    u8 pad0B[0xB43 - 0xB];
    s8 mode;            /* 0xB43 */
    f32 blend;          /* 0xB44 */
    u8 padB48[0xB7C - 0xB48];
    s16 pendingTrack;   /* 0xB7C */
} ScriptedView;

extern u8 D_0048CD00[];
extern u8 D_0048D990[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void configure_actor_motion_with_node_layout_admission_candidate(f32 blend, DrawObjFull *o, s8 mode);
void advance_actor_motion_with_temporary_node_track_ids_candidate(f32 tick, DrawObjFull *o);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);

/* The animation speed factor (1, or 0.5 when the actor's flag is set) and the blend length factor (1 or 2). */
f32 select_scripted_animation_tick_factor_one_or_half_from_b40(DrawObjFull *o);
f32 select_scripted_blend_duration_factor_one_or_two_from_b40(DrawObjFull *o);

/* The NPC cycle record at 0x10A4 of an NPC (npcs.c). */
typedef struct NpcCycle NpcCycle;

void advance_face_motion_weights_and_apply_node_matrices_candidate(void);
void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void tick_actor_route_endpoint_and_room_transfer_sequence_candidate(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                    /* 0x2 */
    u8 pad3[0x8 - 0x3];
    u8 unk8;                    /* 0x8 */
    u8 pad9[0x92 - 0x9];
    s16 unk92;                  /* 0x92 */
    u8 pad94[0x148 - 0x94];
    u8 unk148;                  /* 0x148 */
    u8 pad149[0x1E4 - 0x149];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0x520 - 0x264];
    s16 unk520;                 /* 0x520 */
    u8 pad522[0x54F - 0x522];
    u8 unk54F;                  /* 0x54F */
    u8 pad550[0xCA8 - 0x550];
    u16 unkCA8;                 /* 0xCA8: the weapon in hand */
} MotionActor;
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);

/* The slot update message: the slot, whether it is set, and how often it was set. */
typedef struct {
    s8 kind;
    s8 size;
    s8 pad2;
    s8 type;
    s8 slot;
    s8 set;
    s16 count;
    u8 tail[0x28];
} ClaimMsg;

extern u8 D_0048AE20[];
extern s16 D_0048AE30[];
extern s16 D_0048AE70[];
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 type, void *msg, s32 a, s32 b);

/* The table of an effect's parts: their ids and the parts themselves. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} PartTable;
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
void func_00620530(Obj250L *e);
s8 evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment(Obj250L *e, void *part, s16 id, s16 arg);
extern Thing *D_0023BE00;
extern Thing *D_0023BE04;
extern Thing *D_00386BA0[];

typedef struct {
    u8 pad0[0x22];
    u16 flags;
    u8 pad24[0x78 - 0x24];
} Actor78F;

typedef struct {
    u8 pad[0x1124];
    Vec3 goal;
} GoalView;

extern Actor78F D_003614F0[];
extern Vec3 D_006FB840;

void Npc_WalkTo(Npc *n, f32 *pos);
f32 Char_GetDistance(void *a, void *b);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, u8 kind);
void advance_class64_script_phase(Npc *n);
void func_005F3C90(Npc *n);

typedef struct {
    Vec3 v[5];
} Pos5;

extern Pos5 D_006FB800;

/* Combines two held items: a recipe that applies at once is done on the spot, anything else starts the combine action
   on the actor. Returns 1 when nothing further is waiting, 0 when the action started. */
s32 combine_items(DrawObjFull *o, u8 first, u8 second) {
    s32 kind;
    u8 pending;

    if (D_003967D0[first].active == 0) {
        return 1;
    }
    if (D_003967D0[second].active == 0) {
        return 1;
    }
    kind = Item_GetCombineKind(first, second) & 0xFF;
    switch (kind) {
    case 7:
    case 8:
    case 0x16:
    case 0x17:
        switch (Item_Combine(first, second)) {
        case 3:
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, second);
            break;
        }
        o->unkCA8 = Char_GetHeldWeaponKind(o);
        return 1;
    }
    pending = classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate(o, &first, &second);
    switch (pending) {
    case 0:
    case 0xFF:
        return 1;
    }

    o->unk54F = 0x1C;
    o->act[0] = 1;
    o->act[1] = 0x40;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    o->unkCAA[0] = first;
    o->unkCAA[1] = second;
    o->act[3] = pending;
    return 0;
}

/* Starts a scripted actor's motion on its first step and advances it afterwards, applying a pending second track
   motion. */
void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(DrawObjFull *o) {
    s32 pending;
    ScriptedView *v = (ScriptedView *)o;

    o->unk54A |= 0x17;
    switch (v->step) {
    case 0:
        v->step++;
        o->unk54F = 0x14;
        o->unkBA8 = 1.0f;
        o->motions[0] = o->unkB40 == 1 ? D_0048D990 : D_004B9AF0;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        configure_actor_motion_with_node_layout_admission_candidate(v->blend * select_scripted_blend_duration_factor_one_or_two_from_b40(o), o, v->mode);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        advance_actor_motion_with_temporary_node_track_ids_candidate(select_scripted_animation_tick_factor_one_or_half_from_b40(o), o);
        break;
    }
    pending = v->pendingTrack;
    if (pending != 0 && o->unk54D != 1) {
        configure_actor_animation_track_candidate(o, D_0048CD00, (s16)pending, 2, 0.0f, 0.0f);
        v->pendingTrack = 0;
    }
}

/* (empty) */
void func_0064A660(void) {
}

/* Calls advance_face_motion_weights_and_apply_node_matrices_candidate. */
void func_0064A6E0(void) {
    advance_face_motion_weights_and_apply_node_matrices_candidate();
}

/* Plays the sounds of the primary motions of the 67d440 actor family as their listed frames pass. */
void request_sound_crossings_for_primary_clip67d440_family_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x68:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 8, 2, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 8, 2, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0, 2, speed);
        break;
    case 0x98:
    case 0x99:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        break;
    case 0x9A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        break;
    case 0x9B:
    case 0x9C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        break;
    case 0x9E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 2, 0, speed);
        break;
    case 0x9D:
    case 0x9F:
    case 0xA0:
    case 0xA1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 3, 0, speed);
        break;
    case 0xA2:
    case 0xA5:
    case 0xA7:
    case 0xA9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0xE, 0, speed);
        break;
    case 0xA4:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 2, 0, speed);
        break;
    case 0xAB:
    case 0xAC:
    case 0xAD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 2, 0, speed);
        break;
    case 0xAE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x42, t, 0, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0xA, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 2, 0, speed);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0xC, 0, speed);
        break;
    case 0x136:
    case 0x141:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 4, 0, speed);
        break;
    case 0x137:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 2, 0, speed);
        break;
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 4, 0, speed);
        break;
    case 0x139:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 2, 0, speed);
        break;
    case 0x13B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 7, 0, speed);
        break;
    case 0x13C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 7, 0, speed);
        break;
    case 0x192:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0xC, 0, speed);
        break;
    case 0x196:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0xA, 0, speed);
        break;
    case 0x1F6:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0xC, 0, speed);
        break;
    case 0x1FE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0xA, 0, speed);
        break;
    }
}

/* Claims or releases a player's timed slot and, in a running session, sends the new state to the other players. */
void claim_timed_slot(s32 slot, s32 set, s16 time, u8 owner) {
    ClaimMsg msg;
    u8 *claimed;
    u8 held;

    if (is_session_submode_1_or_2() == 1 && is_idle() == 0) {
        if (set != 0) {
            held = D_0048AE20[slot];
            if (held != 0xFF && held != D_0048BF7D[0]) {
                D_0048AE30[slot] = 0;
            }
            D_0048AE30[slot] = time;
            D_0048AE70[slot]++;
        } else {
            D_0048AE30[slot] = time;
        }
        msg.slot = slot;
        msg.kind = 2;
        msg.size = 8;
        msg.type = 3;
        msg.set = set;
        msg.count = D_0048AE70[slot];
        func_001AF000(5, &msg, 1, 4);
        return;
    }
    if (set != 0) {
        claimed = &D_0048AE20[slot];
        held = *claimed;
        if (held != 0xFF && held != owner) {
            D_0048AE30[slot] = 0;
            return;
        }
        *claimed = owner;
        return;
    }
    D_0048AE20[slot] = 0xFF;
}

/* Tick of an effect that follows a matrix and carries parts: copies the followed matrix, applies the offset, restarts
   when asked and evaluates the parts' scalar tracks until its lifetime (counted down by two) runs out. */
void tick_follow_effect(Obj250L *e) {
    Mat44 m;
    PartTable *pt;
    s32 i;

    if (e->unk8[0] == 0) {
        e->unk8[0] = 1;
        e->unk1 = 1;
    }
    if (e->unk23C & 1) {
        e->unk50 = *(Mat44 *)e->target;
        if (e->unk23C & 8) {
            flmatInit((f32 *)&m);
            func_00340310(*(s16 *)e->unk90, e->unk92, *(s16 *)e->unk94, (f32 *)&m);
            flmatMul33_2((f32 *)&e->unk50, (f32 *)&m);
        }
        flvecApplyMat33(e->ofs, (f32 *)&e->unkC0[0x18], (f32 *)&e->unk50);
    }
    if (e->unkE < 0 && (e->unk23C & 2)) {
        e->unkE = e->unk240;
        e->unk10 = 0;
    }
    pt = (PartTable *)e->partIds;
    if (e->unkE < 0) {
        if (!(e->unk23C & 4)) {
            release_render_work_child_matrix_records_candidate(e);
            func_00620530(e);
        }
    } else {
        for (i = 0; i < e->nparts; i++) {
            s32 id = pt->ids[i];   /* match: an int local keeps the argument loads in the original's order */

            e->unkF4[i] = evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment(
                e, pt->parts[i], id, e->unk23E);
        }
        e->unkE -= 2;
        e->unk10 += 2;
    }
}

/* Takes one thing out of the room's thing list, queues it in D_00386BA0 (up to 10) and clears its 0x1170 bytes,
   keeping its kind. Returns 0 when the queue is full. */
s32 func_006511E0(Thing *t) {
    u8 kind;

    if (D_0023BDFC == 0xA) {
        return 0;
    }
    kind = t->kind;
    D_00386BA0[D_0023BDFC] = t;
    D_0023BDFC++;
    if (D_0023BE04 == t) {
        if (t->next == NULL) {
            D_0023BE00 = NULL;
            D_0023BE04 = NULL;
        } else {
            t->next->prev = NULL;
            D_0023BE04 = t->next;
        }
        memset(t, 0, 0x1170);
        t->kind = kind;
        return 1;
    } else if (D_0023BE00 == t) {
        if (t->prev == NULL) {
            D_0023BE00 = NULL;
            D_0023BE04 = NULL;
        } else {
            t->prev->next = NULL;
            D_0023BE00 = t->prev;
        }
        memset(t, 0, 0x1170);
        t->kind = kind;
        return 1;
    } else {
        t->prev->next = t->next;
        t->next->prev = t->prev;
        memset(t, 0, 0x1170);
        t->kind = kind;
        return 1;
    }
}

/* Marks the actor's record (D_003614F0) with flags 9, clears the action bytes and the held state, and selects the
   script start from the byte-0x1040 word: 0x28 for 9, 0x14 for 6, 0 otherwise. */
void initialize_command_state_one(Npc *n) {
    Actor78F *a;

    a = &D_003614F0[n->slot];
    a->flags |= 9;
    n->unkFD0[3] = 0;
    n->unkFD0[2] = 0;
    n->unkFD0[1] = 0;
    n->unkFD0[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->unkFB8[0] = 0;
    n->unkFB7 = 0;
    n->unkFCF = 1;
    if (!(n->unkBA0 & 0x80000)) {
        if (n->unkFB7 != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 0;
        n->visible = 1;
    }
    switch (n->unk1040[0]) {
    case 3:
    default:
        n->unk1150 = 0;
        break;
    case 6:
        n->unk1150 = 0x14;
        break;
    case 9:
        n->unk1150 = 0x28;
        break;
    }
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_command_state_two(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void tail_enter_command_625930_without(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void tail_enter_command_625c50_from_6bda50(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void tail_enter_command_625670_from_6bda50(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void tail_route_actor_motion_10a4_from_6bda50(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6bda50_command_state_four_noop(Npc *n) {
}

/* Moves an NPC's script on one phase and clears its sub-phase state. */
void advance_class64_script_phase(Npc *n) {
    n->unkFD0[0] = 0;
    n->unk1150++;
    n->unkFD0[2] = 0;
    n->unkFD0[3] = 0;
}

/* Puts the actor in action 2, mode 9 and, when its partner is within 300 units, tells the others and moves the
   script on. */
void select_motion_nine(Npc *n) {
    DrawObjFull *p;

    switch (n->unkFD0[2]) {
    case 0:
        if (n->unkFB7 != 9) {
            n->act[0] = 2;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->visible = 1;
        n->unkFB7 = 9;
        n->unkFCD = 8;
        n->unkFD0[2]++;
    case 1:
        func_005F3C90(n);
        p = n->unk1024;
        if (p != NULL && !(300.0f <= Char_GetDistance(n, p->unk38))) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
            advance_class64_script_phase(n);
        }
        break;
    }
}

/* Walks to one of five fixed script positions chosen by idx; when within 100 units, publishes the
   transition message and advances the class 64 script phase. */
void steer_motion_seven(Npc *n, s32 idx) {
    Pos5 p = D_006FB800;
    GoalView *g = (GoalView *)n;

    g->goal.x = p.v[idx].x;
    g->goal.y = p.v[idx].y;
    g->goal.z = p.v[idx].z;
    Npc_WalkTo(n, (f32 *)&p.v[idx]);
    if (!(n->unkBA0 & 0x80000)) {
        if (n->unkFB7 != 7) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 7;
        n->visible = 1;
    }
    /* match: the guard is written `100.0f > distance` (c.le.s with the constant first, branch over the calls);
       `distance < 100.0f` makes c.lt.s/bc1f. */
    if (100.0f > Char_GetDistance(n, &g->goal)) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
        advance_class64_script_phase(n);
        return;
    }
}

/* Walks to the fixed script position (D_006FB840); within 100 units it publishes the transition message and advances
   the class 64 script phase. */
void steer_motion_two(Npc *n) {
    Vec3 p = D_006FB840;
    GoalView *g = (GoalView *)n;

    n->visible |= 1;
    g->goal.x = p.x;
    g->goal.y = p.y;
    g->goal.z = p.z;
    Npc_WalkTo(n, (f32 *)&p);
    if (!(n->unkBA0 & 0x80000)) {
        if (n->unkFB7 != 2) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 2;
        n->visible = 1;
    }
    if (100.0f > Char_GetDistance(n, &g->goal)) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
        advance_class64_script_phase(n);
        return;
    }
}

/* Returns 0. */
s32 return_zero_o2_terminal_adapter(void) {
    return 0;
}

#define SET_NPC_WAY_F1(n, w) \
    do { \
        if (!((n)->status & 0x80000)) { \
            if ((n)->way != (w)) { \
                (n)->act[0] = 0; \
                (n)->act[1] = 0; \
                (n)->act[2] = 0; \
                (n)->act[3] = 0; \
                (n)->wayStep[0] = 0; \
            } \
            (n)->way = (w); \
            (n)->visible = 1; \
        } \
    } while (0)

/* Starts movement way 8 with request 0x640 when the NPC's 0x114C flag is set, then returns to way 0 once done. */
void Npc_StepMotionEightIdle(Thing *t) {
    Npc *n = (Npc *)t;

    switch (n->scriptStep[2]) {
    case 0:
        if (n->unk_113D[0xF] != 0) {
            n->scriptStep[2] = 1;
            n->scriptRequest = 0x640;
            n->demoQueued = 1;
            n->scriptKind = 1;
            SET_NPC_WAY_F1(n, 8);
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
        } else {
            SET_NPC_WAY_F1(n, 0);
        }
        break;
    case 1:
        if (n->scriptKind == 0) {
            n->scriptStep[2]++;
            SET_NPC_WAY_F1(n, 0);
        }
        break;
    }
}
