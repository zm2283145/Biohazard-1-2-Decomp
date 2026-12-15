/* BOTH GAMES | game > player > movement > movement_3.c */
/* Standing, walking, running, turning and aiming from the controls. */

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

/* the frames left before the request is sent again (0x12, not yet a member of the character) */
#define ITEM_WAIT(o) (*(s16 *)((o)->unk10 + 2))

s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void turn_actor_yaw_from_f80_and_snap(DrawObjFull *o);
void ItemSlot_PutAway(u8 i);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, u8 kind, u8 item);
s32 is_session_submode_1_or_2(void);
void remove_item_object_for_actor(DrawObjFull *o, s32, u8 item);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32);
extern u16 D_006DD932[][16];
extern u16 D_006DD934[][16];
s32 transition_directional_substate_phase_one_for_flag2000(DrawObjFull *o, u8 dir);

/* Player action: put away the item in hand once the pickup took it, ask the server for the new one, and keep asking
   until it answers. Returns 1 when a zone or the idle check takes over (only for our own characters). */
s32 process_sequenced_item_action_confirmation_and_retry_timeout_candidate(DrawObjFull *o) {
    u8 held;

    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    turn_actor_yaw_from_f80_and_snap(o);
    /* match: the item is copied inside the test; reading the member twice compiles to other bytes */
    if ((held = o->unkC7C) && held == o->unkC7F) {
        o->unkD92 |= 0x40;
        ItemSlot_PutAway(o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unkB34 = 0;
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7F);
        break;
    case 0xA:
        if (o->ctrl.pressed & 0x10) {
            o->act[2] = 0x14;
            ITEM_WAIT(o) = 0x4B0;
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->unkC7F);
        }
    case 0x14:
        if (is_session_submode_1_or_2() != 1) {
            break;
        }
        if (o->unkB34 != 0 && o->unkB35 != o->unkDA7) {
            o->unkB34 = 0;
        }
        switch (o->unkB34) {
        case 1:
            remove_item_object_for_actor(o, 0, o->unkC7F);
            o->act[0] = 1;
            o->act[1] = 0x25;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            break;
        case 2:
            o->act[2] = 0xA;
            break;
        default:
            if (ITEM_WAIT(o) != 0) {
                ITEM_WAIT(o) -= 1;
            }
            if (ITEM_WAIT(o) == 0) {
                o->act[2] = 0xA;
            }
            break;
        }
        o->unkB34 = 0;
        break;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/movement_f2.c. */
/* With status 0x2000, a held left or right starts the turning step of set dir at sub-step 1; returns 1 when it did. */
s32 transition_directional_substate_phase_one_for_flag2000(DrawObjFull *o, u8 dir) {
    u32 f;

    if (!(o->unkBA0 & 0x2000)) {
        return 0;
    }
    f = o->ctrl.cur;
    if (f & 8) {
        o->act[0] = 1;
        o->act[1] = D_006DD932[dir][0];
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (f & 4) {
        o->act[0] = 1;
        o->act[1] = D_006DD934[dir][0];
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Ends running when a button is let go: without up, step 0xFF in danger or on a kind 1 floor, else action 1, step
   0x32, as without button 0x10. Returns 1 when it did. */
s32 leave_motion2004_family_by_input_and_surface_candidate(DrawObjFull *o) {
    u32 f = o->ctrl.cur;

    if (!(f & 1)) {
        if (o->unkB9B >= 2) {
            o->act[2] = 0xFF;
            return 1;
        }
        if (o->unk174 == 1) {
            o->act[2] = 0xFF;
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x32;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (!(f & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 0x32;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}
