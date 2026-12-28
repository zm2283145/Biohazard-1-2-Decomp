// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > item actions > use_at_spot_and_swing_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters using an item at a spot, and an item that moves along curves. */

#include "common.h"
#include "use_at_spot_and_swing_f2.h"

Vec3 D_007198D0 = {
    7.0f,
    149.0f,
    40.0f,
};

/* Runs the use of an item at a spot, asking the server first when we play together. Returns 1 when it is over.
   Runs as entry 6 of the table that dispatch_selected_inventory_command reads.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Item_UseAtSpotWithServer(SpotItemUser *o, u8 *item) {
    u8 h;

    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 6)) {
        return 1;
    }
    switch (D_00389745[0]) {
    case 0:
        D_00389745[0] = 2;
        if ((h = o->hand) != 0 && h == *item) {
            o->events |= 0x40;
            o->use = o->hand;
            ItemSlot_PutAway(o->hand);
            o->hand = 0;
            o->weaponKind = 0;
        }
        break;
    case 1:
        if (o->motionKind != 0x17) {
            D_00389745[0]++;
        }
        break;
    case 2:
        D_00389745[0]++;
        o->use = *item;
        o->act[0] = 1;
        o->act[1] = 0x24;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, *item);
        if (is_session_offline() == 1) {
            ItemSlot_Release(*item, 0xFF);
        }
        break;
    case 3:
        if (o->act[1] != 0x24) {
            return 1;
        }
        if (o->pressed & 0x10) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->use);
            D_00389745[0]++;
            o->timer3 = 0x4B0;
        }
        if (!is_session_submode_1_or_2()) {
            D_00389745[0] = 5;
        }
        turn_actor_yaw_to_stick_heading((DrawObjFull *)o);
        break;
    case 4:
        if (o->act[1] != 0x24) {
            return 1;
        }
        if (is_session_submode_1_or_2() == 1) {
            if (o->answer != 0 && o->answerTo != o->request) {
                o->answer = 0;
            }
            switch (o->answer) {
            case 1:
                remove_item_object_for_actor(o, 0, o->use);
                D_00389745[0]++;
                break;
            case 2:
                D_00389745[0] = 3;
                break;
            default:
                if (o->timer3 != 0) {
                    o->timer3--;
                }
                if (o->timer3 == 0) {
                    D_00389745[0] = 3;
                }
                break;
            }
            o->answer = 0;
        }
        break;
    case 5:
        if (o->act[1] != 0x24) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x25;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        return 1;
    }
    return 0;
}

/* Moves an item in the room along two curves, how it turns and how high it is, while its owner's motion runs.
   create_class_two_actor_callback hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Task_MoveItemAlongKeyCurves(CurveSwingTask *task) {
    ActorF2 *owner;
    s32 n;
    SwingItem *item;
    s32 j;
    ItemCurveKey *k;
    f32 v[2];
    Vec3 ofs;
    f32 *y;

    item = task->item;
    owner = task->owner;
    if (owner->act[0] != 1 || (owner->act[1] != 0xB6 && owner->act[1] != 0x40) || owner->unk212 != 0x125) {
        task->step = 0xFF;
    }
    switch (task->step) {
    case 0:
        task->step++;
        task->key = 0;
        task->frame = 0;
        task->item = (SwingItem *)ItemObj_New(0x193, 0);
        if (task->item == NULL) {
            task->step = 0xFF;
            return;
        }
        ofs = D_007198D0;
        flvecRotY(&ofs, D_00239CB0 * (f32)(s32)(u16)owner->rot[1] / 65536.0f);
        func_003404F0(task->at, owner->pos, &ofs.x);
        item = task->item;
        item->flags |= 0x80000000;
        Effect_LinkRandomPairToActor(owner, item);
    case 1:
        for (n = 0, y = &v[1]; n < gOptionsHalfRate[0] + 1; n++) {
            if (task->frame == 0x62) {
                item->flags &= ~0x80000000;
            }
            for (j = 0; j < 2; j++) {
                k = &D_2497F8[j][task->key];
                v[j] = (k[1].value - k[0].value) * (f32)(task->frame - k[0].frame) / (f32)(k[1].frame - k[0].frame) -
                       -k[0].value;
            }
            task->frame++;
            if (k[1].frame <= task->frame) {
                k++;
                task->key++;
            }
            if (k[1].frame < 0) {
                task->step++;
            }
            flmatInit(&item->mat);
            flmatRotX33(&item->mat, v[0]);
            item->pos[0] = task->at[0];
            item->pos[1] = task->at[1] + *y;
            item->pos[2] = task->at[2];
        }
        break;
    default:
        if (task->item != NULL) {
            ItemObj_Free(task->item);
        }
        Task_Free(task);
        break;
    }
}
