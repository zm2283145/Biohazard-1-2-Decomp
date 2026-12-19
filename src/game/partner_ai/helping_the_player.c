// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > helping_the_player.c */
/* SINGLE.BIN, the computer-controlled partner: bringing the player an item, handing it over, and treating the
   player. */
#include "partner_ai.h"

extern f32 D_006E6EE4[];        /* the share of the maximum health below which danger means healing */
void admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate(DrawObjFull *obj, u8 a);
void admit_target_actor_resource_use_set_turn_delta_and_apply_effect_candidate(DrawObjFull *obj, DrawObjFull *other, u8 item);

/* The partner's step bringing the player an item (player's unk54F 0x15): walks within 80 of it,
   hands over unk1090 when the place admit_single_inventory_item gives allows, gives up after 300 frames or when the
   player is busy or gone.
   Both games. */
s32 run_reference_item_goal(DrawObjFull *obj) {
    s32 quit = 0;
    DrawObjFull *p = &gPlayers[0];
    f32 dist = D_00386110[obj->kind][gPlayers[0].kind].dist;
    F3 pos;

    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkTimer[0] = 300;
        obj->unk1080 = 2;
        if (dist <= 80.0f) {
            obj->thinkStep[0]++;
            goto near;
        }
        obj->thinkStep[0]++;
        pos = *(F3 *)p->pos;
        if (set_single_actor_navigation_destination(obj, pos.v, p->room) == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        break;
    case 1:
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (dist <= 80.0f || (obj->navResult == 1 && obj->aiStep == 0)) {
        near:
            if (p->motionKind == 0x15) {
                obj->itemFound = admit_single_inventory_item(obj, (u8)obj->wantItem, &obj->itemPlace);
                if (obj->itemFound != 0) {
                    if (!test_single_actor_busy_state(obj)) {
                        obj->thinkStep[0]++;
                        set_single_actor_action_and_clear_substates(obj, 8);
                    }
                } else {
                    obj->thinkStep[0] = 4;
                    obj->thinkTimer[0] = 0xF;
                    set_single_actor_action_and_clear_substates(obj, 0);
                }
            }
        }
        if (p->motionKind != 0x15) {
            quit = 1;
        }
        break;
    case 2:
        if (obj->motionKind != 9) {
            break;
        }
        obj->thinkStep[0]++;
        /* fallthrough */
    case 3:
        if (obj->motionKind != 9 && obj->aiStep == 0) {
            obj->inventoryEvents = 0xF;
            if (service_inventory_event_mask(obj)) {
                return 1;
            }
            quit = 1;
        }
        break;
    case 4:
        break;
    }
    if (test_single_actor_goal_interruption_mask(obj, 0x99E)) {
        quit = 1;
    }
    if (obj->thinkTimer[0] == 0) {
        quit = 1;
    } else {
        obj->thinkTimer[0]--;
    }
    if (p->room != obj->room) {
        quit = 1;
    }
    if (quit) {
        if (obj->unk1080 != 2) {
            obj->unk1080 = 2;
        }
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* Thinking step bringing the player the item unk108C: within 80 of it, holds it out (movement 9),
   giving up after 0x96 frames or when the player, the room or the item changed.
   File 1 only. */
s32 run_owned_item_reference_goal(DrawObjFull *obj) {
    s32 stop = 0;
    DrawObjFull *p = gPlayers;
    f32 dist = D_00386110[obj->kind][gPlayers[0].kind].dist;
    F3 pos;

    obj->unk108A = 0;
    if (test_single_actor_goal_interruption_mask(obj, 0x986)) {
        stop = 1;
    }
    if (test_other_single_actor_busy_state((s32)obj, p)) {
        stop = 1;
    }
    if (p->room != obj->room) {
        stop = 1;
    }
    if ((u8)Char_GetItemPlace(obj, obj->unk108C[0]) == 0xFF) {
        stop = 1;
    }
    if (stop) {
        if (obj->motionKind == 0x15) {
            obj->thinkStep[0] = 4;
            if (obj->aiStep == 9) {
                obj->moveSubStep[0] = 2;
            }
        } else {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
    }
    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkTimer[0] = 0x96;
        if (dist <= 80.0f) {
            obj->thinkStep[0] = 2;
            set_single_actor_action_and_clear_substates(obj, 9);
        } else {
            obj->thinkStep[0]++;
            pos = *(F3 *)p->pos;
            if (set_single_actor_navigation_destination(obj, pos.v, p->room) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
        }
        break;
    case 1:
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (dist <= 80.0f) {
            if (!test_single_actor_busy_state(obj)) {
                obj->thinkStep[0]++;
                set_single_actor_action_and_clear_substates(obj, 9);
            }
        } else if (obj->navResult == 1 && obj->aiStep == 0) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
        break;
    case 2:
        if (obj->motionKind != 0x15) {
            break;
        }
        obj->thinkStep[0]++;
        /* fallthrough */
    case 3:
        if (obj->thinkTimer[0] == 0) {
            obj->thinkStep[0]++;
            obj->moveSubStep[0] = 2;
        } else {
            obj->thinkTimer[0]--;
        }
        /* fallthrough */
    case 4:
        if (obj->motionKind != 0x15 && obj->aiStep == 0) {
            obj->inventoryEvents = 0xF;
            if (service_inventory_event_mask(obj)) {
                return 1;
            }
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
        break;
    }
    return 0;
}

/* Fetching step: (0) goes to the first player while it faces it, until Char_StartPickUp stops asking for
   item unk1090, (1) once the item's owner isn't that player, on (with remark 0xB for a plain item), (2)
   done when the weapon is no longer 9.
   Both games. */
void request_reference_facing_669340(DrawObjFull *obj) {
    DrawObjFull *p = gPlayers;
    s32 r = -1;
    ItemSlot *e;

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->wantHeading = get_yaw_between_points(obj->pos, p->pos);
        r = derive_actor_steering_mode(obj, -2);
        if ((u16)((u16)((u16)obj->unk92 - obj->wantHeading) + 0x4000) < 0x8000) {
            r = -1;
            if (Char_StartPickUp(obj, obj->wantItem) == 0) {
                obj->moveSubStep[0]++;
            }
        }
        break;
    case 1:
        e = &gRoomItems[obj->wantItem];
        if ((u16)e->owner != p->kind + 1) {
            obj->moveSubStep[0]++;
            if (e->itemId < 10000) {
                Partner_QueueAdLib(obj, 0xB);
            }
        }
        break;
    case 2:
        if (obj->motionKind != 9) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
    obj->unkFF2[0] = 0;
    apply_actor_steering_flags(obj, r);
}

/* Which item the partner obj (a medic, 7) would use on player: its own healing item (slot 0x1C,
   item 0x131) when the player is in danger with health under that share; with the player's
   0xBA0 bit 0 set, the first of slots 0xA-0x12 holding item 0x12D. 1 with *item set, or 0.
   Both games. */
s8 select_single_character_seven_item_for_other_actor_candidate(DrawObjFull *obj, DrawObjFull *player, u8 *item) {
    u8 *slots;
    f32 lim;
    u8 k;
    s32 i;
    u8 sel;

#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 or its unk10BA 0x100 */
    if (obj->flags & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 0x100) {
        return 0;
    }
#endif
    if (obj->character != 7) {
        return 0;
    }
    slots = obj->extraItems;
    lim = player->maxHp * D_006E6EE4[0] / 100.0f;
    if (!(player->status & 8) && player->condition == 2 && player->hp > 0 &&
        player->hp < lim) {
        k = slots[0x1C];
        if (k != 0 && gRoomItems[k].active != 0 && gRoomItems[k].itemId == 0x131) {
            *item = k;
            return 1;
        }
    }
    if (player->status & 1) {
        sel = 0;
        for (i = 0; i < 9; i++) {
            k = slots[0xA + i];
            if (k != 0 && gRoomItems[k].active != 0 && gRoomItems[k].itemId == 0x12D) {
                sel = k;
                break;
            }
        }
        if (sel != 0 && gRoomItems[sel].itemId == 0x12D) {
            *item = sel;
            return 1;
        }
    }
    return 0;
}

/* Moving step: admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate (action 0x15) facing player 0.
   Both games. */
void request_reference_facing_669270(DrawObjFull *obj) {
    DrawObjFull *me = &gPlayers[0];

    obj->unkFF2[0] = 0;
    switch (obj->moveSubStep[0]) {
    case 0:
        admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate(obj, obj->unk108C[0]);
        if (obj->motionKind == 0x15) {
            obj->moveSubStep[0]++;
        }
        obj->wantHeading = get_yaw_between_points(obj->pos, me->pos);
    case 1:
        break;
    case 2:
        obj->unkFF2[0] = 1;
        if (obj->motionKind != 0x15) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
    apply_actor_steering_flags(obj, -1);
}

/* Moving step: admit_target_actor_resource_use_set_turn_delta_and_apply_effect_candidate on player 0 (action 0x12) with Partner_QueueAdLib 0xC.
   Both games. */
void run_single_reference_request_6694c0(DrawObjFull *obj) {
    DrawObjFull *me = &gPlayers[0];

    obj->unkFF2[0] = 0;
    switch (obj->moveSubStep[0]) {
    case 0:
        admit_target_actor_resource_use_set_turn_delta_and_apply_effect_candidate(obj, me, obj->wantItem);
        if (obj->motionKind == 0x12) {
            obj->moveSubStep[0]++;
            Partner_QueueAdLib(obj, 0xC);
        }
        obj->wantHeading = get_yaw_between_points(obj->pos, me->pos);
    case 1:
        break;
    }
    apply_actor_steering_flags(obj, -1);
}

/* The partner's step following the player: walks to it while it can (select_single_character_seven_item_for_other_actor_candidate), waits near it (within
   80) for 300 frames and gives up; 1 while service_inventory_event_mask takes over.
   Both games. */
s32 run_char_reference_item_goal(DrawObjFull *obj) {
    s32 quit = 0;
    DrawObjFull *p = &gPlayers[0];
    f32 dist = D_00386110[obj->kind][gPlayers[0].kind].dist;
    F3 pos;
    u8 item;

    if (test_single_actor_goal_interruption_mask(obj, 0xF86)) {
        quit = 1;
    }
    if (test_other_single_actor_busy_state((s32)obj, p)) {
        quit = 1;
    }
    if (p->room != obj->room) {
        quit = 1;
    }
    if (quit) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        return 0;
    }
    quit = 0;
    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkTimer[0] = 300;
        if (dist <= 80.0f) {
            obj->thinkStep[0] = 2;
            set_single_actor_action_and_clear_substates(obj, 0xA);
        } else {
            obj->thinkStep[0]++;
            pos = *(F3 *)p->pos;
            if (set_single_actor_navigation_destination(obj, pos.v, p->room) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
        }
        break;
    case 1:
        if (select_single_character_seven_item_for_other_actor_candidate(obj, p, &item) == 0) {
            quit = 1;
            break;
        }
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (dist <= 80.0f) {
            if (!test_single_actor_busy_state(obj)) {
                obj->thinkStep[0]++;
                set_single_actor_action_and_clear_substates(obj, 0xA);
            }
        } else if (obj->navResult == 1 && obj->aiStep == 0) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
        break;
    case 2:
        if (obj->thinkTimer[0] == 0) {
            obj->thinkStep[0]++;
            obj->moveSubStep[0]++;
        } else {
            obj->thinkTimer[0]--;
        }
        /* fallthrough */
    case 3:
        if (obj->motionKind != 0x12) {
            obj->inventoryEvents = 0xF;
            if (service_inventory_event_mask(obj)) {
                return 1;
            }
            quit = 1;
        }
        break;
    }
    if (quit) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}
