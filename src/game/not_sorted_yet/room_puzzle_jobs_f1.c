// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > not sorted yet > room_puzzle_jobs_f1.c */
/* GAME.BIN (File 1): two puzzle jobs of the rooms: three pieces that open something once all are in their places, and
   a dial that must be set to two numbers in turn. */

#include "common.h"
#include "room_puzzle_jobs_f1.h"
#include "world_state.h"

/* Hides a room model, given by its number in the room, or shows it.
   File 1 only. */
#define HIDE_MODEL(n)                                        \
    w->slot = (u8)resolve_resource_byte_id_table32(n);       \
    models->flags[w->slot] |= 0x80
#define SHOW_MODEL(n)                                        \
    w->slot = (u8)resolve_resource_byte_id_table32(n);       \
    models->flags[w->slot] &= 0x7F

/* The puzzle of the three pieces: shows each piece in its place once its event flag is set, or sets that flag and shows
   it when a player has just put it there. With all three in place the room's camera watches while the thing they work
   turns and is lifted, and event flag 0x81 is set. When event flag 0x82 is set later, it turns again and the other part
   is lifted. The job starts at the state the flags give.
   File 1 only. */
void Job_RunThreePieces(PiecesJob *j) {
    PiecesWork *w = &j->w;
    PuzzleModels *models = &D_00470090;
    s16 placed = 0;
    s16 seen = 0;
    PartMoveTask *part;

    switch (j->step) {
    case 0:
        HIDE_MODEL(7);
        if (gEventFlags[4] & 2) {
            if (gEventFlags[1] & 0x2000) {
                j->step = 6;
            } else {
                j->step = 3;
            }
            HIDE_MODEL(3);
            HIDE_MODEL(2);
            HIDE_MODEL(1);
            HIDE_MODEL(4);
            SHOW_MODEL(5);
            HIDE_MODEL(6);
            SHOW_MODEL(7);
            HIDE_MODEL(8);
            HIDE_MODEL(9);
            HIDE_MODEL(10);
            HIDE_MODEL(11);
            HIDE_MODEL(12);
            SHOW_MODEL(13);
        } else {
            j->step = 1;
            HIDE_MODEL(3);
            HIDE_MODEL(2);
            HIDE_MODEL(1);
            SHOW_MODEL(4);
            HIDE_MODEL(5);
            HIDE_MODEL(6);
            SHOW_MODEL(7);
            SHOW_MODEL(8);
            HIDE_MODEL(9);
            SHOW_MODEL(10);
            HIDE_MODEL(11);
            SHOW_MODEL(12);
            HIDE_MODEL(13);
        }
        break;
    case 1:
        if (gEventFlags[5] & 0x20) {
            placed++;
            seen++;
            SHOW_MODEL(3);
        } else if (gEventFlags[1] & 0x200) {
            SHOW_MODEL(3);
            request_bank2_sound_remapped(0, 0xB0);
            EvFlag_PutAsOurs(0xA5, 1);
            if (D_0048AC10.flags[2] & 0x40000) {
                placed++;
            }
        }
        if (gEventFlags[5] & 0x40) {
            placed++;
            seen++;
            SHOW_MODEL(2);
        } else if (gEventFlags[1] & 0x400) {
            SHOW_MODEL(2);
            request_bank2_sound_remapped(0, 0xB0);
            EvFlag_PutAsOurs(0xA6, 1);
            if (D_0048AC10.flags[2] & 0x80000) {
                placed++;
            }
        }
        if (gEventFlags[5] & 0x80) {
            placed++;
            seen++;
            SHOW_MODEL(1);
        } else if (gEventFlags[1] & 0x800) {
            SHOW_MODEL(1);
            request_bank2_sound_remapped(0, 0xB0);
            EvFlag_PutAsOurs(0xA7, 1);
            if (D_0048AC10.flags[2] & 0x100000) {
                placed++;
            }
        }
        if (gEventFlags[4] & 2) {
            j->step = 2;
            break;
        }
        if (placed == 3) {
            j->step = 2;
            publish_selected_notification_ID_duration_and_active_record_candidate(3, 0xFFFF);
            w->wait = 15;
            HIDE_MODEL(3);
            HIDE_MODEL(2);
            HIDE_MODEL(1);
            HIDE_MODEL(4);
            SHOW_MODEL(5);
        } else if (seen != placed) {
            j->step = 5;
            publish_selected_notification_ID_duration_and_active_record_candidate(3, 0xFFFF);
            w->wait = 30;
        }
        break;
    case 2:
        if (--w->wait == 0) {
            j->step = 3;
        }
        break;
    case 3:
        j->step = 4;
        w->wait = 120;
        if ((part = create_callback_task(j, Task_TurnRoomModelAboutY)) != NULL) {
            part->model = resolve_resource_byte_id_table32(5);
            request_bank2_sound_remapped(0, 0xC0);
        }
        if ((part = create_callback_task(j, Task_LiftRoomModelByCurve)) != NULL) {
            part->model = resolve_resource_byte_id_table32(12);
            part->curve = 0;
        }
        break;
    case 4:
        if (--w->wait == 0) {
            j->step = 10;
            EvFlag_PutAsOurs(0x81, 1);
        }
        break;
    case 5:
        if (--w->wait == 0) {
            j->step = 1;
            RoomCamera_ReleaseForced();
        }
        break;
    case 6:
        if (gEventFlags[4] & 4) {
            j->step = 7;
            HIDE_MODEL(3);
            HIDE_MODEL(2);
            HIDE_MODEL(1);
            HIDE_MODEL(4);
            SHOW_MODEL(5);
            HIDE_MODEL(6);
            SHOW_MODEL(7);
            SHOW_MODEL(8);
            HIDE_MODEL(9);
            SHOW_MODEL(10);
            HIDE_MODEL(11);
            HIDE_MODEL(12);
            SHOW_MODEL(13);
        }
        break;
    case 7:
        j->step = 8;
        w->wait = 300;
        if ((part = create_callback_task(j, Task_TurnRoomModelAboutY)) != NULL) {
            part->model = resolve_resource_byte_id_table32(5);
            request_bank2_sound_remapped(0, 0xC0);
        }
        if ((part = create_callback_task(j, Task_LiftRoomModelByCurve)) != NULL) {
            part->model = resolve_resource_byte_id_table32(13);
            part->curve = 1;
        }
        break;
    case 8:
        if (--w->wait == 0) {
            j->step = 9;
            SHOW_MODEL(9);
            SHOW_MODEL(11);
        }
        break;
    case 9:
    case 10:
        break;
    }
}

/* The player at this machine.
   File 1 only. */
#define OUR_PLAYER ((DrawObjFull *)((u8 *)gPlayers + gGamePlayerNo[0] * 0x10E0))

/* Puts the dial's own matrix where the model stands, but not turned.
   File 1 only. */
#define TAKE_PLACE_OF(slot)                                  \
    j->pose.m[3][0] = models->pose[slot].m[3][0];            \
    j->pose.m[3][1] = models->pose[slot].m[3][1];            \
    j->pose.m[3][2] = models->pose[slot].m[3][2];            \
    j->pose.m[3][3] = models->pose[slot].m[3][3]

/* Gives the player and the camera back and ends the job.
   File 1 only. */
#define LEAVE_DIAL()                                         \
    if (gRoomCamerasCurrent[0] == 3 || gRoomCamerasCurrent[0] == 4) { \
        RoomCamera_ReleaseForced();                          \
    }                                                        \
    Actor_QueueReaction(OUR_PLAYER, 0);                      \
    Job_Clear(j)

/* The puzzle of the dial: the player turns it to one of twelve places and presses the button, twice; the pair wanted is
   one of two for the difficulty. When both are right and event flag 0x84 was set, the lock turns, the thing it holds
   slides open and event flags 0x85, 0x8F, 0x23 and 0x87 are set. It ends as well after 18000 frames, on cancel, and
   when the player gets busy or another player has opened it.
   File 1 only. */
#ifdef NON_MATCHING /* 27 words differ, all in step 5's angle: the game loads 65536.0f before it works out
   w->at * 30, this loads it after. The game's order came only with the line in a loop that runs once
   (`i = 0; do { angle = ...; i++; } while (i < 1);`), and nothing shows the original had one: that is a trick, so the
   function stays a draft. Tried without a match: the plain line (here), no cast, a u32 cast, deg folded
   into the line, a macro, inline helpers with f32 and u16 parameters, a float local for 65536.0f, the product the
   other way round, and `for (i = 0; i < 1; i++)` */
void Job_RunDialPuzzle(DialJob *j) {
    DialWork *w = &j->w;
    PuzzleModels *models = &D_00470090;
    PartMoveTask *part;
    Mat44 turn;
    s16 k;
    s16 n;
    u16 deg;
    s16 angle;

    if ((D_00477970[gGamePlayerNo[0]].status & 0x20000) || test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        if (j->step < 4) {
            j->step = 14;
        } else {
            j->step = 7;
        }
    }
    /* match: event flag 0x87, but read as a word of the scene data, or its word is kept for case 1 */
    if ((D_0048AC10.flags[0x64] & 0x80) && !(D_0048AC10.flags[2] & 0x80)) {
        if (j->step < 4) {
            j->step = 14;
        } else {
            j->step = 13;
        }
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        Actor_QueueReaction(OUR_PLAYER, 0x28);
        OUR_PLAYER->reactionPending = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate(3, 0xFFFF);
        w->codes[0][0] = 3;
        w->codes[0][1] = 5;
        w->codes[1][0] = 3;
        w->codes[1][1] = 5;
        w->codes[2][0] = 10;
        w->codes[2][1] = 1;
        w->codes[3][0] = 10;
        w->codes[3][1] = 1;
        w->codes[4][0] = 7;
        w->codes[4][1] = 8;
        w->codes[5][0] = 7;
        w->codes[5][1] = 8;
        w->codes[6][0] = 2;
        w->codes[6][1] = 10;
        w->codes[7][0] = 2;
        w->codes[7][1] = 10;
        w->at = 0;
        w->solved = 0;
        w->opening = 0;
        break;
    case 1:
        j->step = 3;
        if (gEventFlags[4] & 0x10) {
            w->dial = 4;
            w->solved = 1;
        } else {
            w->dial = 6;
        }
        break;
    case 3:
        j->step = 4;
        k = gGameDifficulty[0] * 2;
        n = k + (random_number(0) & 1);
        w->code[0] = w->codes[n][0];
        w->code[1] = w->codes[n][1];
        w->at = 0;
        w->timeLeft = 18000;
        flmatInit(&j->pose);
        w->slot = (u8)resolve_resource_byte_id_table32(w->dial + 1);
        TAKE_PLACE_OF(w->slot);
        models->pose[w->slot] = j->pose;
        flmatInit(&j->pose);
        w->slot = (u8)resolve_resource_byte_id_table32(w->dial);
        TAKE_PLACE_OF(w->slot);
        models->pose[w->slot] = j->pose;
        bind_model_slot_to_external_pose_and_copy_current_pose(w->slot, &j->pose);
        display_indexed_task_message_without_extra_parameter_candidate(0xE5, 0x28);
        w->wait = 45;
        break;
    case 4:
        if (--w->wait <= 0) {
            j->step = 5;
        }
        break;
    case 5:
        if (--w->timeLeft == 0) {
            j->step = 7;
            break;
        }
        if (w->tries == 2) {
            if (w->solved == 1) {
                if (w->right == 2) {
                    j->step = 8;
                    EvFlag_PutAsOurs(0x85, 1);
                    EvFlag_PutAsOurs(0x8F, 1);
                    PlayerFlag_Put(0x47, 1, j->player);
                    w->wait = 60;
                } else {
                    j->step = 7;
                }
            } else {
                j->step = 7;
            }
            break;
        }
        if (gMenuPad.pressed & 4) {
            if (--w->at >= 12) {
                w->at = 11;
            }
            request_bank2_sound_remapped(0, 0xA9);
        } else if (gMenuPad.pressed & 8) {
            if (++w->at >= 12) {
                w->at = 0;
            }
            request_bank2_sound_remapped(0, 0xA9);
        }
        if (D_0048C020[0] & 0x20) {
            j->step = 9;
            if (w->code[w->tries] == w->at) {
                w->right++;
            }
            w->tries++;
            play_bank_sound_default(0xC, 0);
        }
        if (D_0048C020[0] & 0x10) {
            j->step = 7;
        }
        deg = w->at * 30;
        angle = (s32)(0.5f + 65536.0f * deg / 360.0f);
        func_00340310((u16)angle, 0, 0, &turn);
        flmatMul33(&j->pose, &models->pose[w->slot], &turn);
        TAKE_PLACE_OF(w->slot);
        break;
    case 6:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 7, 5);
        display_indexed_task_message_and_two_confirmation_strings_candidate(0, 1);
        break;
    case 7:
        j->step = 12;
        if (D_0048AC14[0] & 0x100000) {
            PlayerFlag_Put(0x34, 0, j->player);
            PlayerFlag_Put(0x35, 1, j->player);
        }
        break;
    case 8:
        if (--w->wait <= 0) {
            j->step = 10;
            w->wait = 18;
            w->opening = 1;
            publish_selected_notification_ID_duration_and_active_record_candidate(4, 0xFFFF);
        }
        break;
    case 9:
        j->step = 4;
        if (w->tries == 2) {
            w->wait = 1;
            break;
        }
        w->at = 0;
        models->pose[w->slot] = j->pose;
        unbind_model_slot_and_clear_external_pose_pointer(w->slot);
        w->dial++;
        w->slot = (u8)resolve_resource_byte_id_table32(w->dial);
        j->pose = models->pose[w->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(w->slot, &j->pose);
        display_indexed_task_message_without_extra_parameter_candidate(0x92, 0x28);
        w->wait = 45;
        break;
    case 10:
        if (--w->wait <= 0) {
            j->step = 11;
            w->wait = 80;
            if ((part = create_callback_task(j, Task_TurnRoomModelByCurve)) != NULL) {
                part->model = resolve_resource_byte_id_table32(0);
            }
            if ((part = create_callback_task(j, Task_SlideRoomModelAlongX)) != NULL) {
                part->model = resolve_resource_byte_id_table32(2);
            }
        }
        break;
    case 11:
        if (--w->wait <= 0) {
            j->step = 12;
            EvFlag_PutAsOurs(0x23, 1);
        }
        break;
    case 12:
        j->step = 0;
        w->tries = 0;
        w->right = 0;
        models->pose[w->slot] = j->pose;
        unbind_model_slot_and_clear_external_pose_pointer(w->slot);
        if (w->opening == 1) {
            EvFlag_PutAsOurs(0x87, 1);
        }
        LEAVE_DIAL();
        break;
    case 13:
        j->step = 0;
        w->tries = 0;
        w->right = 0;
        models->pose[w->slot] = j->pose;
        unbind_model_slot_and_clear_external_pose_pointer(w->slot);
        LEAVE_DIAL();
        break;
    case 14:
        if (D_0048AC14[0] & 0x100000) {
            PlayerFlag_Put(0x34, 0, j->player);
            PlayerFlag_Put(0x35, 1, j->player);
        }
        LEAVE_DIAL();
        break;
    }
}
#endif
