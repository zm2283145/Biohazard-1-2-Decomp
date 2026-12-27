/* BOTH GAMES | game > player > commands > commands.c */
/* Starting, refusing and cancelling a character's actions. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "vu0.h"
#include "shot.h"
#include "gamedecl.h"

void Char_SaveStart(DrawObjFull *o);
s32 check_action_button_for_local_player(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
s32 Npc_GetLifeState(void *n);
void tick_actor_related_record_retry_sequence_candidate(void *n, void *b);
void publish_zero_actor_transition_payload_candidate(u8 slot);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(void *o, u8 kind);
s32 Char_CheckNothingAfterCondition(DrawObjFull *o);
s32 resume_turn_step_from_held_button(DrawObjFull *o, u8 dir);
s32 is_session_submode_1_or_2(void);
s32 test_registry_entity_owned_by_current_local_actor(s32 kind, u8 slot);
void play_footstep_sound(DrawObjFull *o, s8 kind);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

typedef struct {
    s16 v[4];
} Rot4;
void activate_actor_animation_track_banks(Thing *t);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
extern u8 gOptionsHalfRate[];

s32 Char_CheckWalk(DrawObjFull *o, u8 set);
s32 Char_CheckTurnPressed(DrawObjFull *o, u8 dir);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 Char_CheckNothingAfterStickFlick(DrawObjFull *o);

#ifdef VERSION_F2
extern u8 D_003614F0[];  /* the NPC records, 0x78 bytes each */
#endif
/* Runs an NPC's conversation turn while it lives; when it is dying or dead, notes that (state 3 or 4) and tells the
   others.
   Both games. */
void Command_RouteResult(Npc *o) {
#ifdef VERSION_F2
    /* File 2 first takes the scripted request from the NPC's record (once it has one) and walks it in way 8 */
    u8 *rec = D_003614F0 + o->slot * 0x78;
    s32 r = Npc_GetLifeState(o);

    if (r == 0) {
        switch (o->scriptStep[2]) {
        case 0:
            if (FIELD(rec, u16, 0x54) != 0) {
                o->scriptRequest = FIELD(rec, u16, 0x54);
                FIELD(o, u16, 0xFF2) = FIELD(rec, u16, 0x56);
                o->unk114F = 1;
                o->scriptKind = 1;
                o->way = 0xFF;
                if (!(o->status & 0x8000000)) {
                    if (o->way != 8) {
                        o->act[0] = 0;
                        o->act[1] = 0;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        o->wayStep[0] = 0;
                    }
                    o->way = 8;
                    o->visible = 1;
                }
                o->scriptStep[2]++;
            } else if (!(o->status & 0x8000000)) {
                if (o->way != 0) {
                    o->act[0] = 0;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    o->wayStep[0] = 0;
                }
                o->way = 0;
                o->visible = 1;
            }
            break;
        case 1:
            if (o->scriptKind == 0) {
                o->scriptRequest = FIELD(rec, u16, 0x54);
                FIELD(o, u16, 0xFF2) = FIELD(rec, u16, 0x56);
                o->unk114F = 1;
                o->scriptKind = 1;
                o->way = 0xFF;
                if (!(o->status & 0x8000000)) {
                    if (o->way != 8) {
                        o->act[0] = 0;
                        o->act[1] = 0;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        o->wayStep[0] = 0;
                    }
                    o->way = 8;
                    o->visible = 1;
                }
            }
            break;
        }
        tick_actor_related_record_retry_sequence_candidate(o, (u8 *)o + 0x10C0);
        return;
    }
#else
    s32 r = Npc_GetLifeState(o);

    if (r == 0) {
        if (!(o->status & 0x80000)) {
            if (o->way != 0) {
                o->act[0] = 0;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                o->wayStep[0] = 0;
            }
            o->way = 0;
            o->visible = 1;
        }
        tick_actor_related_record_retry_sequence_candidate(o, (u8 *)o + CHR(0x10A4));
        return;
    }
#endif
    if (r == 1) {
        o->state = 3;
    } else {
        o->state = 4;
        o->hp = 0;
        publish_zero_actor_transition_payload_candidate(o->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 0);
}

/* Waits for an NPC's life to settle: alive, it is shown again and goes to state 2 with its way dropped; dead, it goes
   to state 4. Online, the player who owns the NPC tells the others.
   Both games. */
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *o) {
    s32 r;

    /* match: integer-address read of the step byte, so the later accesses don't share its address register */
    switch (*(s8 *)((s32)o + CHR_VER(0x1140, 0x1158))) {
    case 0:
        if (is_session_submode_1_or_2() == 1 && test_registry_entity_owned_by_current_local_actor(1, o->slot)) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 1);
        }
        FIELD(o, s8, CHR_VER(0x1140, 0x1158)) += 1;
        break;
    case 1:
        r = Npc_GetLifeState(o);
        if (r == 0) {
            FIELD(o, u8, CHR_VER(0x1140, 0x1158)) = 0;
            o->state = 2;
            if (!(o->status & VER(0x80000, 0x8000000))) {
                if (o->way != 0) {
                    o->act[0] = 0;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    o->wayStep[0] = 0;
                }
                o->way = 0;
                o->visible = 1;
            }
            if (is_session_submode_1_or_2() == 1 && test_registry_entity_owned_by_current_local_actor(1, o->slot)) {
                pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 1);
            }
        } else if (r == 2) {
            FIELD(o, u8, CHR_VER(0x1140, 0x1158)) = 0;
            o->state = 4;
            publish_zero_actor_transition_payload_candidate(o->slot);
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 6);
        }
        break;
    }
}

/* Starts action 1 at step sel, or at 0x71 or 0x72 for pending interaction 0xD or 0xE, and tells the others.
   Both games. */
void set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate(DrawObjFull *o, u8 sel) {
    switch (o->reaction) {
    case 0xD:
        sel = 0x71;
        break;
    case 0xE:
        sel = 0x72;
        break;
    }
    o->act[0] = 1;
    o->act[1] = sel;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the actor in action 1 with substate 0x8C when it was in one of 0x88 to 0x8B and substate 0x8D otherwise,
   and saves its start state.
   Both games. */
void set_actor_secondary8c_or8d(DrawObjFull *o) {
    switch (o->act[1]) {
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
        o->act[0] = 1;
        o->act[1] = 0x8C;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    default:
        o->act[0] = 1;
        o->act[1] = 0x8D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Sets up an actor whose health is gone: clears its flags and counters, puts it in action 1 and starts motion
   0x2050.
   Both games. */
void initialize_actor_zero_health_flags(DrawObjFull *o) {
    o->status &= ~VER(0xA8, 0x68);
    o->status |= VER(0x18, 8);
    o->prevCondition = 3;
    o->condition = 3;
    o->hp = 0;
    o->motionKind = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
    activate_actor_animation_track_banks((Thing *)o);
    serialize_actor_state_message_candidate(o, 1);
}

/* Puts the actor back at its saved position and facing, clears its tilt and its motion vector.
   Both games. */
void restore_actor_saved_transform(Thing *t) {
    *(Vec3 *)t->pos = *(Vec3 *)((u8 *)t + 0xABC);
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->rot[0] = 0;
    t->rot[1] = t->standHeading;
    t->rot[2] = 0;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    FIELD(t, s16, VER(0x548, 0x544)) = FIELD(t, s16, VER(0x548, 0x544)) & -2;
    FIELD(t, s32, VER(0xB90, 0xBA8)) = 0;
    t->rootMove[0] = 0.0f;
    t->rootMove[1] = 0.0f;
    t->rootMove[2] = 0.0f;
}

/* Puts the actor in action 1, substate 0, saves its start state and publishes the change.
   Both games. */
void set_actor_action_one_secondary_0(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

/* Puts the actor in action 1, substate 0, sets two flags and sends its state to the other players.
   File 1 only. */
void set_actor_action_one_snapshot(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    o->status |= 0x200000;
    o->unkBD0 = 1;
    serialize_actor_state_message_candidate(o, 1);
}

/* Returns 0.
   File 1 only. */
s32 func_005F5520(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5530(void) {
    return 0;
}

/* Byte 0xD10 is 5, with a footstep, in a frame where a button is pressed, else 1; button 0x20 starts action 1, step
   0x6E. Returns 1 when it did.
   File 1 only. */
s32 route_actor_f78_flag_to_d10_mode_and_optional_secondary6e_candidate(DrawObjFull *o) {
    if (o->ctrl.pressed != 0) {
        o->unkD10[0] = 5;
        play_footstep_sound(o, 0);
    } else {
        o->unkD10[0] = 1;
    }
    if (o->ctrl.pressed & 0x20) {
        o->act[0] = 1;
        o->act[1] = 0x6E;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F55C0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F55D0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F55E0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F55F0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5600(void) {
    return 0;
}

/* Nothing for our player while D_0048BF7E names it. Obstacles, the action button, zones; down starts step 0xDE;
   walking, turning.
   Both games. */
s32 preempt_actor_category_zero_control(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1 && D_0048BF7E[0] == o->kind + 1) {
        return 0;
    }
    if (Char_CheckNothingAfterStickFlick(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = 0xDE;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 2)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    return 0;
}

/* Obstacles, the action button, zones, walking, pressing left or right; letting go of both starts step 0x74.
   Both games. */
s32 preempt_actor_control_chain(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 2)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurnPressed(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & 0xC)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* A player's checks (obstacle, the action button, zones, turning); then, with up let go, a turning step or action 1,
   step 0x74. Returns 1 when an action started.
   Both games. */
s32 preempt_actor_control_chain_or_select_secondary74_when_f80_bit1_clear_candidate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (resume_turn_step_from_held_button(o, 2)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Obstacles, the action button, zones; letting go of up starts a turning step or step 0x74; turning; with up held
   step 0x77 goes on at sub-step 1.
   Both games. */
s32 preempt_actor_control_chain_or_select(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (resume_turn_step_from_held_button(o, 2)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 0x77;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* A player's checks (obstacle, zones, turning); then, with down let go, action 1, step 0x74. Returns 1 when an
   action started.
   Both games. */
s32 preempt_actor_reduced_control_chain_or_select_secondary74_when_f80_bit2_clear_candidate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* A player's checks (obstacle, zones); then, with down let go, action 1, step 0x74; after the check for turning,
   with down held, step 0x7A at sub-step 1. Returns 1 when an action started.
   Both games. */
s32 preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = 0x7A;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5CF0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5D00(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5D10(void) {
    return 0;
}

/* On the first step sets the actor's metric to 10 and its timer to 30 frames (15 while gOptionsHalfRate is set); 0.
   match: a one-case switch gives the original's branch over the return
   File 1 only. */
s32 seed_actor_cdd_and_edge_timer(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 10;
        o->timer3 = gOptionsHalfRate[0] ? 0xF : 0x1E;
        break;
    }
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5D60(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F5FE0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F6040(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F60A0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F60B0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F60C0(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005F61B0(void) {
    return 0;
}
