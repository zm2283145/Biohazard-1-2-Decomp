// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > climb_and_press_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* Jobs of File 2 that keep the player busy: climbing at a spot, pressing along, and resetting a counter. */

#include "common.h"
#include "enums/character.h"
#include "climb_and_press_jobs_f2.h"

u16 D_007510D0[54][4] = {
    {0, 0, 0, 0},
    {3, 1, 0, 0},
    {0, 0, 0, 0},
    {3, 1, 2, 0},
    {0, 0, 0, 0},
    {0, 0, 2, 0},
    {3, 1, 0, 0},
    {3, 1, 0, 0},
    {3, 1, 0, 0},
    {0, 0, 0, 0},
    {3, 1, 2, 0},
    {0, 0, 0, 0},
    {0, 0, 2, 0},
    {0, 0, 2, 0},
    {0, 2, 0, 0},
    {3, 1, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 2, 0},
    {3, 1, 0, 0},
    {0, 0, 0, 0},
    {3, 1, 2, 0},
    {0, 0, 0, 0},
    {0, 0, 2, 0},
    {3, 1, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 2, 0},
    {0, 0, 2, 0},
    {3, 1, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 1, 0},
    {0, 1, 0, 0},
    {0, 0, 0, 2},
    {0, 0, 0, 0},
    {0x7770, 0xBCD6, 1, 0},
    {0xFBB1, 0xBC0E, 2, 0},
    {0xF998, 0xBC8E, 3, 0},
    {0, 0, 6, 0},
    {0, 0, 0xFFFF, 0xFFFF},
    {0, 0, 0, 0},
    {0, 0x4342, 1, 0},
    {0, 0x4342, 61, 0},
    {0x1284, 0xBF0E, 110, 0},
    {0xF6BE, 0x3FB8, 113, 0},
    {0x1284, 0xBF0E, 115, 0},
    {0, 0, 0xFFFF, 0xFFFF},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
};

/* Has the player climb at a zone that no one else has claimed: he goes to the spot, climbs, and the zone's flag is set.

extern union {

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x1]; u8 v[1]; } f_D_00491367;
} D_491366;
#undef D_00491367
#define D_00491367 (D_491366.f_D_00491367.v)
    u8 _non_gp[16];
    struct { u8 _pad[0x4]; u8 v[1]; } f_D_004912DA;
} D_004912D6;
#undef D_004912DA
#define D_004912DA (D_004912D6.f_D_004912DA.v)
   Runs as entry 0 of the table that Scr_TriggerRoomModelTurn, Zone_StartInteractionForCharacter and
   script_op_start_actor_callback read.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RunClimb(Job *j) {
    ClimbJob *w = (ClimbJob *)j;
    DrawObjFull *me;
    ClimbZone *zone;
    f32 ofs[4];
    f32 at[4];
    Mat44 m;

    if (func_0058EBD0() != 0) {
        if (j->step != 6) {
            j->step = 7;
        }
    } else if (j->step == 6) {
        D_00491359[0] = 2;
    } else {
        D_00491359[0] = 3;
    }
    me = &gPlayers[gGame.playerNo];
    zone = (ClimbZone *)j->args[1];
    if ((((ActorF2 *)me)->unkBB8 & 0x4000000) && j->step != 6 && j->step != 7) {
        j->step = 7;
        Actor_QueueReaction(me, 0);
    }
    switch (j->step) {
    case 0:
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 1, 300);
        j->step++;
        j->unk3 = 9;
        Actor_QueueReaction(me, 5);
        w->done = 0;
        break;
    case 1:
        switch (classify_timed_claim_slot_against_local(j->args[0])) {
        case 0:
            j->step = 2;
            break;
        case 1:
            Actor_QueueReaction(me, 0);
            j->step = 7;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        w->wait = 32;
        func_00340310(0, zone->heading, 0, &m);
        flmatGetTrans(at, &D_00470090.at[zone->model]);
        me->doorAction = 19;
        ((ClimbSpot *)me)->heading = zone->heading;
        ((ClimbSpot *)me)->model = zone->model;
        flvecApplyMat33(ofs, &gZoneKind14Offset[0], &m);
        func_003404F0(&((ClimbSpot *)me)->at, at, ofs);
        Actor_QueueReaction(me, 4);
        j->step = 3;
        break;
    case 3:
        if (--w->wait == 0) {
            Actor_QueueReaction(me, 15);
            j->step = 4;
        }
        break;
    case 4:
        if (me->character == CHARACTER_MARK) {
            if (((ActorF2 *)me)->unkBB4 == 0) {
                str_play_vol(D_00755920, 60, 1);
            }
            j->step = 8;
            j->unkC = 30;
            break;
        }
        j->step = 5;
    case 5:
        func_00340310(0, zone->heading, 0, &m);
        flmatGetTrans(at, &D_00470090.at[zone->model]);
        ((ClimbSpot *)me)->heading = zone->heading;
        ((ClimbSpot *)me)->model = zone->model;
        flvecApplyMat33(ofs, &gZoneKind14Offset[0], &m);
        func_003404F0(&((ClimbSpot *)me)->at, at, ofs);
        Actor_QueueReaction(me, 17);
        j->step = 6;
        if (zone->how == 1) {
            EvFlag_PutAsOurs(zone->flag, 1);
        } else if (zone->how == 2) {
            PlayerFlag_Put(zone->flag, 1, j->player);
        }
        break;
    case 6:
        if (me->motionKind == 43 && me->act[1] == 109 && w->done != 0) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
            Actor_QueueReaction(me, 28);
            j->step = 7;
        }
        break;
    case 9:
        if (D_00491290[0] == 0 && (((ActorAltF2 *)me)->unkBBC & 0x40)) {
            j->step = j->unk3;
            j->unk3 = 9;
            break;
        }
        Actor_QueueReaction(me, 0);
    case 7:
        if (zone->how == 2) {
            PlayerFlag_Put(zone->flag, 0, j->player);
        }
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 0, 0);
        Job_Clear(j);
        break;
    case 8:
        if (w->done != 0) {
            Actor_QueueReaction(me, 39);
            j->step = 7;
        } else if (--j->unkC < 0) {
            Actor_QueueReaction(me, 16);
            j->step = 7;
        }
        break;
    }
}

/* Shows lines one after another, with a sound for each, and waits for the button after every one; then it sets its
   flag.
   Runs as entry 1 of the table that Job_DispatchC reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RunPressAlong(Job *j) {
    PressAlongArgs *w = (PressAlongArgs *)j->args;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || func_0058EBD0() != 0) {
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        return;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
    case 1:
        if (--w->wait == 0) {
            j->step++;
            w->hold = 60;
            w->blink = 20;
            w->heard = 0;
            w->second = 0;
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
            D_47C804[gGame.playerNo].v = 2;
        }
        break;
    case 2:
        w->want = D_007510D0[w->row][w->left];
        if (w->heard == 0) {
            if (w->want == 1) {
                request_bank1_sound_no_owner(0, 0x18);
                w->heard = 1;
            }
            if (w->want == 2) {
                request_bank1_sound_no_owner(0, 0x19);
                w->heard = 1;
            }
        }
        if (--w->blink == 0) {
            w->second ^= 1;
            w->blink = 20;
        }
        if (w->hold != 0) {
            w->hold--;
            display_indexed_task_message_without_extra_parameter_candidate(w->msg, 1);
        } else {
            display_indexed_task_message_without_extra_parameter_candidate(w->msg + w->second, 1);
            if (D_00491360[0] & 0x20) {
                w->left--;
                w->want = D_007510D0[w->row][w->left];
                if (w->want == 0) {
                    request_bank1_sound_no_owner(0, 0x1A);
                }
                w->heard = 0;
                w->msg += 2;
                w->hold = 60;
                if (w->left == 0) {
                    j->step++;
                    w->hold = 0;
                }
            }
        }
        break;
    case 3:
        if (w->flag != 0) {
            PlayerFlag_Put(w->flag, 1, j->player);
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    }
}

/* Shows how many are left of what an enemy set counts and asks whether to count one off.
   Runs as entry 0 of the table that CollisionProxy_StartJobOnTouch reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskToResetSetCounter(Job *j) {
    s32 *args = j->args;
    ActorF2 *o = (ActorF2 *)args[1];
    char line[256];
    char num[16];
    char wide[16];
    char *a;
    char *b;

    set_callback_cancel_phase(j, 6, 1);
    switch (j->step) {
    case 0:
        publish_selected_notification_ID_duration_and_active_record_candidate(*(u8 *)&args[0], 0xFFFF);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        j->unk3 = 6;
        D_004912DA[0] = 0;
        clear_slots_over_limit(0);
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        if (D_0071A05A[o->set].v == 0xFF) {
            j->step = 1;
        } else if (D_0071A05A[o->set].v == 0) {
            j->step = 3;
            j->unkC = 90;
        } else {
            j->step = 2;
        }
        break;
    case 2:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 4, 6);
        display_two_cached_confirmation_strings(1);
        sprintf(num, D_00751898, D_0071A05A[o->set].v);
        Text_WidenToDoubleByte(num, wide);
        a = get_interaction_prompt_string(0x25);
        b = get_interaction_prompt_string(0x26);
        sprintf(line, D_007518A0, a, wide, b);
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 24, line);
        create_text_message_unless_suppressed(0, 0x50, 0x198, 1, 24, get_interaction_prompt_string(0x24));
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 4, 6);
        display_two_cached_confirmation_strings(1);
        create_text_message_unless_suppressed(0, 0x50, 0x198, 1, 24, get_interaction_prompt_string(0x24));
        break;
    case 3:
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 24, get_interaction_prompt_string(0x27));
        if (--j->unkC == 0) {
            j->step = 6;
        }
        break;
    case 4:
        D_00491367[0] = 1;
        EnemySet_StepCounter(0);
        j->step = 5;
    case 5:
        if (D_00491367[0] != 0) {
            break;
        }
    case 6:
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        RoomCamera_ReleaseForced();
        Job_Clear(j);
        break;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char D_00751898[] = "%d";

char D_007518A0[32] = "<p1><c7>%s<c2>%s<c7>%s";
