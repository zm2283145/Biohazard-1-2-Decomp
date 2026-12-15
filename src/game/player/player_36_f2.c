/* FILE 2 ONLY | game > player > player_36_f2.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "enemy.h"
#include "savedtarget.h"
#include "actor_f2.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "message.h"
#include "ctrl.h"
#include "vu0.h"

extern EnemySet D_0071A030[];
extern u32 D_0048AD90[];
extern void (*jtbl_0071C470[])(ActorD *a);
extern void (*jtbl_0071F6D0[])(ActorD *a);
extern void (*jtbl_0071F6F0[])(ActorD *a);
s32 func_00620530(RenderWork *p);
s32 get_first_room_owner(u16 slot);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
u8 sample_child_transform_with_flags_and_actor_offsets_candidate(RenderWork *p, RenderChild *part, s16 id, s16 a);
void activate_actor_animation_track_banks(ActorD *a);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 action);
void func_005D9860(ActorD *a, s32 x, s32 y);
void func_005DA1D0(ActorD *a, s32 i);
void func_006290E0(ActorD *a, s32 act, s32 step);
void func_0062E170(ActorD *a);
void release_render_work_child_matrix_records_candidate(RenderWork *e);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorD *a, s32 motion);
extern f32 D_006F4DC8[][3];
void attach_contact_descriptor_from_three_banks_to_owner_packet(ActorD *a, s32 x, s32 y);
RoomObjRec *func_0063E290(ActorD *a);
s32 func_0063E440(RoomObjRec *rec, f32 *out);
s32 func_0063E600(RoomObjRec *rec, f32 *out);
s32 func_0063E650(RoomObjRec *rec, f32 *pos, f32 *out);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(ActorD *a);

extern DrawObjFull D_00476DD0[];
f32 func_0063BCD0(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
/* A thing in the room's pool: 0xDB0 bytes, 4 more than Thing has for File 2. */
typedef struct {
    u8 pad[0xDB0];
} ThingSlot;
extern Npc D_003E8230[];
extern ThingSlot D_003FFCA0[];
s32 serialize_actor_state_message_candidate(void *, s32);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);

extern s32 D_00720940[];
extern void (*f2_D_00720130[])(ActorF2 *a);
void func_0065A670(ActorF2 *a, s32 x);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);
s8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(ActorF2 *a);
void func_00604750(ActorF2 *a, f32 c, s32 n, f32 d, s32 m);
s32 func_0065A590(ActorF2 *a);

extern NpcRecord D_003614F0[];
extern ActorFlagsF2 *D_24AFBC;
void Zone_CheckFloorSwitches(void *a);
void update_held_item(void *a);
void func_00639F40(void *a);
void Char_UpdateHeadLook(void *a, u8 mode);
void Char_UpdateFace(void *a);

/* A job that sends one player's actor an interaction code: its step at 4, a countdown at 0xC, the proxy id at 0x60 and
   the player at 0x100. */
typedef struct {
    u8 pad00[4];
    s8 step; /* 0x04 */
    u8 pad05[7];
    s16 timer; /* 0x0C */
    u8 pad0E[0x60 - 0xE];
    u8 proxy; /* 0x60 */
    u8 pad61[0x100 - 0x61];
    u8 player; /* 0x100 */
} ProxyJob;
extern void *D_24B2EC;
extern void (*D_00750160[])(ActorF2 *a);
extern s16 D_0071A140[];
extern s16 D_0071A146[];
extern u8 D_0023BF7C;
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_006F21E0(ActorF2 *a, s32 motion);
void *memset(void *dst, s32 c, u32 n);
void func_00708430(ActorF2 *a);
void func_00708780(ActorF2 *a);
s32 func_00708350(ActorF2 *a);
s32 gate_related_actor_admission_by_room_owner_authority_candidate(ActorF2 *a, void *p, s32 c, s32 d, f32 range);
void Job_Clear(void *j);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void func_005B29C0(ActorF2 *a, s32 b);
void find_linked_interaction_proxy_kind_one_by_id_candidate(s32 id, s32 player);
void publish_actor_pending_interaction_code_candidate(ActorF2 *a, s32 code);

/* An effect job: the values it was started with are the words from 0x60; 0x68 and 0x100 are read by one handler
   each. */
typedef struct {
    u8 pad00[0x60];
    s32 w[6]; /* 0x60 */
} EffectJob;
extern Vec3 D_0074FD70[];
s16 *func_005521C0(s32 a, f32 *m, Vec3 *pos, s32 id);
void func_00709C60(ActorF2 *a, s32 x, f32 blend);
void func_00709E40(ActorF2 *a, f32 blend);
void func_0070DE40(ActorF2 *a, u8 x, u8 y);
s32 func_0070FC40(ActorF2 *a, s32 x, s32 y);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s32 scen);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(ActorF2 *a, void *b, s32 c, s16 d);
extern ActorF2 *D_24AFAC;
void apply_three_signed_angles_to_selected_model_node_matrix40(ActorF2 *t, u8 node, s16 *ang);
void func_00703860(ActorF2 *t);
void func_007038F0(ActorF2 *t);
void func_007039B0(ActorF2 *t);
void func_00703A00(ActorF2 *t);
extern void (*D_00750150[])(ActorF2 *);
s32 func_00704D90(ActorF2 *a, s32 x, f32 y);
void func_007086A0(ActorF2 *a);

/* Runs the handler for the actor's current step; on the first tick it first sets the actor's alpha (0xCE7) to full and
   its 0x115 flag. */
void dispatch_step_5D7DE0(ActorD *a) {
    a->unk32 = 0xFF;
    if (a->act[2] == 0) {
        a->unkCE7 = 0xFF;
        a->unk115 |= 1;
    }
    jtbl_0071C470[a->act[1]](a);
}

/* Holds the actor hidden: step 0 hides it, step 1 ends the action when the scene flags ask for it, otherwise, once we
   own its room and the flag of its enemy set is raised, it places the actor and starts action 5 step 1. */
void hold_actor_hidden_until_scene_ready(ActorD *a) {
    u32 flags;

    a->unk546 |= 5;
    a->unkCB0 |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        break;
    case 1:
        flags = D_0048AD90[1];
        if ((flags & 0x100000) != 0 || (flags & 0x10000000) != 0) {
            a->act[2] = 0xFF;
            break;
        }
        if ((flags & 0x400000) != 0 && (flags & 0x800000) == 0) {
            break;
        }
        if (D_0048BF7D[0] == get_first_room_owner(a->unk1E2)) {
            if (D_0071A030[a->unkBB0].unk2E != 0) {
                func_005DA1D0(a, 2);
                a->unkC48 = 2;
                D_0071A030[a->unkBB0].unk2A = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
                func_005D9860(a, 5, 1);
            }
        }
        break;
    }
}

/* Render work that follows an actor's pose: it starts with a 60 tick pause, then shows only while the source actor is
   in action 1 step 0xB6 or 0x40 with motion 0x125, copies the target's offset, samples each child's transform and winds
   down by 2 a tick. */
void update_pose_following_effect(RenderWork *rw) {
    ActorD *target;
    ActorD *src;
    RenderChild **list;
    s32 i;

    if (rw->state == 0) {
        rw->state++;
        rw->visible = 0;
        rw->unkC = 0x3C;
        rw->unk1F8 = (s32)rw->unk1F4->data;
        rw->unkBC = 0.5f;
        rw->unkB8 = 0.5f;
        rw->unkB4 = 0.5f;
    }
    if (rw->unkC > 0) {
        rw->unkC--;
        return;
    }
    src = rw->unk28;
    target = rw->unk24;
    if (src->act[0] != 1 || (src->act[1] != 0xB6 && src->act[1] != 0x40) || src->unk212 != 0x125) {
        rw->visible = 0;
        rw->unkE = -1;
    } else {
        rw->visible = 1;
        *(Vec3 *)rw->ofs = *(Vec3 *)target->unk200;
    }
    list = rw->list;
    if (rw->unkE < 0) {
        release_render_work_child_matrix_records_candidate(rw);
        func_00620530(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        s32 id = *((s16 *)list + i);

        rw->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(rw, list[i + 8], id, 4);
    }
    rw->unkE -= 2;
    rw->unk10 += 2;
}

/* While the actor has a target, plays motion 0x12 with a contact descriptor, waits for the animation (timed from a
   table) and then responds to the target. */
void play_target_motion_then_respond(ActorD *a) {
    if (a->target != NULL) {
        switch (a->act[2]) {
        case 0:
            a->act[2]++;
            a->unk115 &= 0xFE;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x12);
            attach_contact_descriptor_from_three_banks_to_owner_packet(a, 0x17, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(a, D_006F4DC8[a->unkBB8.byte[1]][0]) > 0) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(a);
            }
            break;
        }
    }
}

/* Runs the handler for the actor's current step after flagging its enemy set (0x10), marking it when it has no health
   left and, on the first tick, showing it with full colour. */
void dispatch_step_62C6B0(ActorD *a) {
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    D_0071A030[a->unkBB0].unk45 |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
    }
    jtbl_0071F6D0[a->act[1]](a);
}

/* Starts a category motion chosen by the action's variant, waits for the animation to end, then switches to the
   follow-up action. */
void play_category_motion_then_follow_up(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, a->act[3] + 0x1C);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_0062E170(a);
        }
        break;
    }
}

/* Plays reaction motion 0x21 and, when the animation ends, switches to action 4 step 0. */
void play_reaction_then_enter_action_4(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x21);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_006290E0(a, 4, 0);
        }
        break;
    }
}

/* Runs the handler for the actor's current step after marking it when it has no health left and, on the first tick,
   showing it with full colour. */
void dispatch_step_62CF20(ActorD *a) {
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkBB8.byte[3] = 0;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
    }
    jtbl_0071F6F0[a->act[1]](a);
}

/* Reaction action: step 0 starts the motion (turning the actor a little when it was playing motion 0x23 or 0x24; an
   actor with no health left goes to step 2), step 1 counts down and starts action 4 step 1 or 2 by its health, step 2
   waits for the animation to end. */
void run_reaction_motion_steps(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unk520 == 0x23 || a->unk520 == 0x24) {
            a->rot[1] += 0xE39;
        }
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x25);
        activate_actor_animation_track_banks(a);
        if (a->unk540 <= 0) {
            a->act[2] = 2;
        }
        break;
    case 1:
        if (--a->unkE < 0) {
            if (a->unk540 > 0) {
                func_006290E0(a, 4, 1);
            } else {
                func_006290E0(a, 4, 2);
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_006290E0(a, 4, 2);
        }
        break;
    }
}

/* Sends the actor to its dying state or to a recovery state by its flags, drops what it holds and tells the
   others. */
void select_terminal_or_recovery_action_from_ba0_and_actor143_flags_candidate(DrawObjFull *o, s32 step) {
    if ((o->unkBA0 & 0x200000) || (FIELD(o, u8, 0x143) & 8)) {
        o->unk544 = 0;
        o->unkBA0 |= 0x210000;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        Char_DropHeldItems(o, 0);
    } else {
        o->unk544 = 0;
        o->unkBA0 &= ~0x68;
        o->unkBA0 |= 0x8;
        o->act[0] = 1;
        o->act[1] = 0x60;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
    }
}

/* Returns a character by type and number: 0 a player, 1 an NPC, 2 the enemy that an enemy set placed. */
void *Char_Get(u8 type, u8 n) {
    void *p = NULL;

    switch (type) {
    case 0:
        p = &D_00476DD0[n];
        break;
    case 1:
        p = &D_003E8230[n];
        break;
    case 2:
        p = &D_003FFCA0[D_0071A030[n].obj];
        break;
    }
    return p;
}

/* Returns the current player's virus percentage. */
f32 Player_GetVirusPercent(void) {
    return func_0063BCD0(&D_00476DD0[D_0048BF60.unk1D]);
}

/* Tells whether the actor is hidden, flagged out, or in one of the action 1 states that must not be broken off. */
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(DrawObjFull *o) {
    if (o->visible == 0) {
        return 1;
    }
    if (o->unkBA0 & 0x1C8) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 0;
    }
    switch (o->unk54F) {
    case 8:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x27:
    case 0x2B:
    case 0x30:
    case 0x31:
    case 7:
    case 0x44:
    case 0x46:
        return 1;
    }
    return 0;
}

/* Carries the actor along with the room object it stands on (one whose word at 0x2C is set), unless its flags forbid
   it; returns whether it moved. */
s32 nudge_actor_by_surface_offset(ActorD *a) {
    RoomObjRec *rec;
    f32 delta[3];

    if ((a->unkBB8.word & 0x1000000) != 0) {
        return 0;
    }
    if ((a->unk546 & 1) != 0) {
        return 0;
    }
    rec = func_0063E290(a);
    if (rec == NULL) {
        return 0;
    }
    if (rec->used == 0) {
        return 0;
    }
    if (rec->unk2C == 0) {
        return 0;
    }
    delta[0] = 0.0f;
    delta[1] = 0.0f;
    delta[2] = 0.0f;
    if (func_0063E440(rec, delta) == 0) {
        if (func_0063E600(rec, delta) == 0) {
            a->pos[0] += delta[0];
            a->pos[1] += delta[1];
            a->pos[2] += delta[2];
            return 1;
        }
    }
    if (func_0063E650(rec, a->pos, delta) == 0) {
        a->pos[0] += delta[0];
        a->pos[1] += delta[1];
        a->pos[2] += delta[2];
        return 1;
    }
    return 0;
}

/* State dispatcher of an enemy's free actions: runs func_00604750, which counts how often it came close to a player,
   looks for a target in steps 3 to 6, 0xB and 0xC, and on the first step shows the enemy at its type's size and sets
   its collision mask and its value from D_00720940. Every frame it runs the handler for its step from f2_D_00720130,
   and below step 7 it may go after an item pickup. */
void func_00654900(ActorF2 *a) {
    f32 size;

    func_00604750(a, a->unkBE4, a->unkCA8, a->unkBE8, 0x11);
    if ((a->act[1] >= 3 && a->act[1] <= 6) || a->act[1] == 0xB || a->act[1] == 0xC) {
        Thing_PickTarget(a, 0xFA);
    }
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unk54F = 1;
        a->unkCE7 = 0xFF;
        if (a->unk5 != 2 && a->act[1] < 0xA) {
            if (((ActorAltF2 *)a)->unkBBB >= a->unkBC4 + 1) {
                func_0065A670(a, 1);
            } else {
                func_0065A670(a, 0);
            }
            size = read_category_resource_float_at_bba_index(a);
            a->unkB4 = a->unkB8 = a->unkBC = size;
        }
        if (is_idle() == 1 && a->unk5 != 2) {
            a->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(a);
        }
        if (a->unk5 == 0) {
            a->unk1A8 = D_00720940[a->unk5];
        }
    }
    f2_D_00720130[a->act[1]](a);
    if (a->act[1] < 7) {
        func_0065A590(a);
    }
}

/* Runs the per-frame update of every active actor in the list that is in the local player's room. */
void func_00651660(void) {
    ActorFlagsF2 *n = D_24AFBC;

    while (n != NULL) {
        /* @bug: the list does not advance here, so an inactive actor in it would hang the game. */
        if (n->active == 0) {
            continue;
        }
        if (n->unk1E2 != D_00476DD0[D_0048BF7D[0]].unk1E2) {
            n = n->next;
            continue;
        }
        Zone_CheckFloorSwitches(n);
        n->unkBBC &= ~0x80;
        if (n->unkBB8 & 0x80000000) {
            update_held_item(n);
        }
        func_00639F40(n);
        Char_UpdateHeadLook(n, 6);
        n->unkFBB = 0;
        Char_UpdateFace(n);
        n = n->next;
    }
}

/* Marks the first free record of an NPC model as not placed (File 2 skips records with the byte at 3 set). */
s32 Npc_UnplaceModel(u32 model) {
    u8 i;

    for (i = 0; i < 64; i++) {
        if (model == D_003614F0[i].unk4) {
            if (D_003614F0[i].unk3 == 0) {
                D_003614F0[i].unk7 &= 0xFE;
                break;
            }
        }
    }
    return 0;
}

/* Once, hands the player's actor the interaction proxy named by the job (its own position and heading become the place
   to stand), then waits 150 frames and ends the job. */
void func_006E7BD0(ProxyJob *job) {
    ActorF2 *a;

    if (job->step == 0) {
        a = (ActorF2 *)&D_00476DD0[job->player];
        find_linked_interaction_proxy_kind_one_by_id_candidate(job->proxy, job->player);
        a->unkAC8 = a->rot[1];
        *(Vec3 *)a->unkABC = *(Vec3 *)a->pos;
        a->unkACC = 100.0f;
        a->unkAEA = 0;
        publish_actor_pending_interaction_code_candidate(a, 0x1D);
        job->step = 1;
        job->timer = 0x96;
    }
    if (--job->timer < 0) {
        Job_Clear(job);
    }
}

/* Puts the actor into its start pose: builds its matrix from its rotation, clears its counters and flags and starts
   action 4 (hidden) when event flag 0x55 is up, otherwise action 1. */
void func_006F2010(ActorF2 *a) {
    func_00340310(a->rot[0], a->rot[1], a->rot[2], a->unk50);
    a->visible = 1;
    a->unkC9C = 0;
    a->unk520 = -1;
    a->unk1A8 = 0;
    a->unk1D8 = 0;
    memset(&a->unkBFC, 0, 4);
    memset(&a->unkC, 0, 8);
    func_006F21E0(a, 0);
    if (D_0048AD90[2] & 0x200000) {
        a->act[0] = 4;
        a->act[1] = 0;
        a->act[2] = 0;
        a->act[3] = 0;
        a->visible = 0;
        return;
    }
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Moves to the next action step, sets a blend length from the frame rate and spreads its velocity and the return to
   level pitch over that time. */
void func_006F5200(ActorF2 *a) {
    a->act[2]++;
    a->unk115 |= 1;
    a->unkE = 0xA / D_0023BF7C;
    func_003405D0(((ActorAltF2 *)a)->unkCC, &a->unkD18, 1.0f / (f32)(a->unkE + 1));
    a->unk98 = (f32)-a->rot[0] / (f32)a->unkE;
}

/* Keeps the actor at or above its floor limit, finds the floor 500 units above its position down to it, and starts
   func_005B29C0 when it dropped through that floor this frame. */
void func_006F5440(ActorF2 *a) {
    u8 kind;
    Vec3 probe;

    if (a->unk174 != 0xFF) {
        if (!(a->unk170 < a->pos[1])) {
            a->pos[1] = a->unk170;
        }
    }
    probe = *(Vec3 *)a->pos;
    probe.y += 500.0f;
    a->unkD40 = Coll_GetFloorHeight(&probe.x, &kind, 0x81);
    if (kind == 0x81) {
        if (!(a->prevPos[1] <= a->unkD40) && a->pos[1] <= a->unkD40) {
            func_005B29C0(a, 0);
        }
    }
}

/* Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in
   action 10, 1 otherwise). */
void func_006F7030(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006F70D0(t);
    if ((u8)act == 10) {
        t->unkC36 = 0x20;
    } else {
        t->unkC36 = 1;
    }
}

/* Starts effect 12 at four positions, giving each the job's first two values, then ends the job. */
void func_006FD260(EffectJob *job) {
    f32 m[16];
    s32 i;
    s16 *e;

    flmatInit(m);
    for (i = 0; i < 4; i++) {
        e = func_005521C0(0, m, &D_0074FD70[i], 12);
        if (e != NULL) {
            e[6] = job->w[0];
            e[7] = job->w[1];
        }
    }
    Job_Clear(job);
}

/* Returns 1 while motion 0x82 is between frame 0 and 28 or motion 0xD3 is between frame 150 and 168, otherwise 0. */
s32 func_006FF560(ActorF2 *a) {
    f32 frame;

    switch (a->unk1F2) {
    case 0x82:
        frame = a->unk1E4;
        if (!(frame < 0.0f) && frame <= 28.0f) {
            return 1;
        }
        break;
    case 0xD3:
        frame = a->unk1E4;
        if (!(frame < 150.0f) && frame <= 168.0f) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Samples a node's first route point, which it does not use, and updates the actor's record with a random descriptor
   index 0 to 7. */
void func_00701590(ActorF2 *a, s32 node, s32 slot) {
    Vec3 pos;

    sample_first_route_point_with_unrestricted_following_node_candidate(&pos, (s8)node, (s8)a->unk1E2);
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(a, (void *)slot, 0x23,
                                                                              (s16)(random_number(1) & 7));
}

/* Tells whether the actor's motion at 0x1F2 is 0x6E, 0x6F or 0x70 and differs from the one at 0x212. */
s32 func_00702570(ActorF2 *a) {
    u16 second = a->unk1F2;

    if (second == a->unk212) {
        return 0;
    }
    if ((u32)(second - 0x6E) <= 1U || second == 0x70) {
        return 1;
    }
    return 0;
}

/* Applies the actor's two stored angle triples (at 0xD2C and 0xD3E) to model nodes (the first to the node at 0xD3D and
   to node 4, the second to the node at 0xD4F), or switches both off when the byte at 0xD51 is 0. */
void func_00702B90(ActorF2 *a) {
    if (a->unkD51 == 0) {
        a->unkD2C = 0;
        a->unkD3E = 0;
        return;
    }
    if (a->unkD2C != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD3D, &a->unkD2C);
        apply_three_signed_angles_to_selected_model_node_matrix40(a, 4, &a->unkD2C);
    }
    if (a->unkD3E != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD4F, &a->unkD3E);
    }
}

/* Runs the handler for the NPC's current phase (four phases). */
void func_007037C0(ActorF2 *t) {
    switch (t->unk1168) {
    case 0:
        func_00703860(t);
        break;
    case 1:
        func_007038F0(t);
        break;
    case 2:
        func_007039B0(t);
        break;
    case 3:
        func_00703A00(t);
        break;
    }
}

/* Runs the handler of the actor's current step; while the byte at 0xD6B is 0 and it finds a target it goes to
   func_00708780 or func_007086A0 instead. */
void func_00704EA0(ActorF2 *a) {
    if (a->unkD6B == 0 && Thing_PickTarget(a, 0xFA) != 0) {
        if (func_00704D90(a, 0x8000, 150.0f) != 0) {
            func_00708780(a);
            return;
        }
        func_007086A0(a);
        return;
    }
    D_00750150[a->act[1]](a);
}

/* Follows the actor's target: with no target runs func_00708430; when the target gate admits it hands over to
   func_00708780; otherwise runs the handler for the current step. */
void func_00705610(ActorF2 *a) {
    void *target = a->target;

    D_24B2EC = target;
    if (target == NULL) {
        func_00708430(a);
        return;
    }
    if (func_00708350(a) != 0 && a->unk1F2 != D_0071A140[0] && a->unk1F2 != D_0071A146[0]
        && gate_related_actor_admission_by_room_owner_authority_candidate(a, D_24B2EC, 0x4718, 0xE, 100.0f) != 0) {
        func_00708780(a);
        return;
    }
    D_00750160[a->act[1]](a);
}

/* Same test as func_00702570, for another kind's table. */
s32 func_00708A10(ActorF2 *a) {
    u16 second = a->unk1F2;

    if (second == a->unk212) {
        return 0;
    }
    if ((u32)(second - 0x6E) <= 1U || second == 0x70) {
        return 1;
    }
    return 0;
}

/* Counts the frames in which func_00708350 holds and after 30 of them sets byte 0xC54 to 0x47 and starts again. */
void func_00708F90(ActorF2 *a) {
    if (func_00708350(a) != 0) {
        a->unkD66++;
        if (a->unkD66 >= 0x1E) {
            a->unkC54 = 0x47;
            a->unkD66 = 0;
        }
    }
}

/* Same as func_00702B90, for another kind. */
void func_00709220(ActorF2 *a) {
    if (a->unkD51 == 0) {
        a->unkD2C = 0;
        a->unkD3E = 0;
        return;
    }
    if (a->unkD2C != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD3D, &a->unkD2C);
        apply_three_signed_angles_to_selected_model_node_matrix40(a, 4, &a->unkD2C);
    }
    if (a->unkD3E != 0) {
        apply_three_signed_angles_to_selected_model_node_matrix40(a, a->unkD4F, &a->unkD3E);
    }
}

/* Step 0 sets the x and z scales to 1.0 and calls func_00709C60, step 1 runs func_00709E40, any other step hides the
   actor. */
void func_00709800(ActorF2 *a) {
    switch (a->act[1]) {
    case 0:
        a->act[1]++;
        a->unkBC = 1.0f;
        a->unkB4 = 1.0f;
        func_00709C60(a, 0, 0.0f);
        break;
    case 1:
        func_00709E40(a, 1.0f);
        break;
    default:
        a->visible = 0;
        break;
    }
}

/* Looks up the first live actors of kind 0xF and 0x2A in the actor list and links them at 0xD38 and 0xD3C when not
   linked yet. */
void func_0070EBA0(ActorLinksF2 *a) {
    ActorF2 *p;

    if (a->unkD38 == NULL) {
        for (p = D_24AFAC; p != NULL; p = p->next) {
            if (p->active != 0 && p->kind == 0xF) {
                a->unkD38 = p;
                break;
            }
        }
    }
    if (a->unkD3C == NULL) {
        for (p = D_24AFAC; p != NULL; p = p->next) {
            if (p->active != 0 && p->kind == 0x2A) {
                a->unkD3C = p;
                return;
            }
        }
    }
}

/* Switches the actor to action 4 (step 2 when it has no health left, step 0 when func_0070FC40 allows); returns 1 when
   it switched. */
s32 func_0070F9B0(ActorF2 *a) {
    if (a->unk540 <= 0) {
        func_0070DE40(a, 4, 2);
        return 1;
    }
    if (func_0070FC40(a, 0, 0) != 0) {
        func_0070DE40(a, 4, 0);
        return 1;
    }
    return 0;
}
