// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > not sorted yet > room_puzzle_jobs_f2.c */
/* GAME.BIN (File 2): a puzzle job of a room: a counter that shows how much is still to be done, twice. */

#include "common.h"
#include "enums/difficulty.h"
#include "game.h"
#include "room_puzzle_jobs_f2.h"
#include "world_state.h"

/* Hides a room model, given by its number in the room.
   File 2 only. */
#define HIDE_MODEL(n)                                                                               \
    w->slot = (u8)resolve_resource_byte_id_table32(n);                                              \
    models->flags[w->slot] |= 0x80

/* Shows a room model, given by its number in the room.
   File 2 only. */
#define SHOW_MODEL(n)                                                                               \
    w->slot = (u8)resolve_resource_byte_id_table32(n);                                              \
    models->flags[w->slot] &= 0x7F

/* Shows one of the ten digit models (6 to 15) and hides the others.
   File 2 only. */
#define SHOW_DIGIT(digit)                                                                           \
    for (k = 0; k < 10; k++) {                                                                      \
        if (digit == k) {                                                                           \
            SHOW_MODEL(k + 6);                                                                      \
        } else {                                                                                    \
            HIDE_MODEL(k + 6);                                                                      \
        }                                                                                           \
    }

/* Counts what the players have done. In the second round (event flag 0x2D) the difficulty sets how many are wanted, and
   the first round's count is taken off.
   File 2 only. */
#define COUNT_LEFT()                                                                                \
    done = (s16)func_0058B600();                                                          \
    if (gEventFlags.w[1] & 0x2000) {                                                             \
        if (gGame.difficulty == DIFFICULTY_EASY) {                                                                \
            w->wanted = 4;                                                                          \
            done = (s16)((s16)done - 2);                                                            \
        }                                                                                           \
        if (gGame.difficulty == DIFFICULTY_NORMAL) {                                                                \
            w->wanted = 5;                                                                          \
            done = (s16)((s16)done - 2);                                                            \
        }                                                                                           \
        if (gGame.difficulty == DIFFICULTY_HARD) {                                                                \
            w->wanted = 6;                                                                          \
            done = (s16)((s16)done - 3);                                                            \
        }                                                                                           \
        if (gGame.difficulty == DIFFICULTY_VERY_HARD) {                                                                \
            w->wanted = 9;                                                                          \
            done = (s16)((s16)done - 3);                                                            \
        }                                                                                           \
    }

/* Shows the lamps of the first round (two, 0x10 to 0x15) and of the second (one, 0x16 to 0x18), each lit or not by its
   event flag; none before its round is done.
   File 2 only. */
#define SHOW_LAMPS()                                                                                \
    if (gEventFlags.w[1] & 0x2000) {                                                             \
        if (gEventFlags.w[1] & 0x8000) {                                                         \
            SHOW_MODEL(0x10);                                                                       \
            HIDE_MODEL(0x11);                                                                       \
            SHOW_MODEL(0x12);                                                                       \
        } else {                                                                                    \
            SHOW_MODEL(0x10);                                                                       \
            SHOW_MODEL(0x11);                                                                       \
            HIDE_MODEL(0x12);                                                                       \
        }                                                                                           \
        if (gEventFlags.w[1] & 0x10000) {                                                        \
            SHOW_MODEL(0x13);                                                                       \
            HIDE_MODEL(0x14);                                                                       \
            SHOW_MODEL(0x15);                                                                       \
        } else {                                                                                    \
            SHOW_MODEL(0x13);                                                                       \
            SHOW_MODEL(0x14);                                                                       \
            HIDE_MODEL(0x15);                                                                       \
        }                                                                                           \
    } else {                                                                                        \
        HIDE_MODEL(0x10);                                                                           \
        HIDE_MODEL(0x11);                                                                           \
        HIDE_MODEL(0x12);                                                                           \
        HIDE_MODEL(0x13);                                                                           \
        HIDE_MODEL(0x14);                                                                           \
        HIDE_MODEL(0x15);                                                                           \
    }                                                                                               \
    if (gEventFlags.w[1] & 0x4000) {                                                             \
        if (gEventFlags.w[1] & 0x20000) {                                                        \
            SHOW_MODEL(0x16);                                                                       \
            HIDE_MODEL(0x17);                                                                       \
            SHOW_MODEL(0x18);                                                                       \
        } else {                                                                                    \
            SHOW_MODEL(0x16);                                                                       \
            SHOW_MODEL(0x17);                                                                       \
            HIDE_MODEL(0x18);                                                                       \
        }                                                                                           \
    } else {                                                                                        \
        HIDE_MODEL(0x16);                                                                           \
        HIDE_MODEL(0x17);                                                                           \
        HIDE_MODEL(0x18);                                                                           \
    }

/* This machine's player.
   File 2 only. */
#define OUR_PLAYER ((DrawObjFull *)((u8 *)gPlayers + gGamePlayerNo[0] * 0x1100))

/* This machine's player looks on (reaction 5), and room camera n is forced on if the puzzle has one.
   File 2 only. */
#define WATCH(n)                                                                                    \
    Actor_QueueReaction(OUR_PLAYER, 5);                                                             \
    gPlayers[gGamePlayerNo[0]].reactionPending = 2;                                                 \
    if (j->w.camera != 0xFF) {                                                                      \
        j->w.camera = n;                                                                            \
        publish_selected_notification_ID_duration_and_active_record_candidate(j->w.camera, 0xFFFF);                                                \
    }

/* Ends the forced room camera if it is still the puzzle's.
   File 2 only. */
#define STOP_WATCHING()                                                                             \
    if (gRoomCamerasCurrent[0] == j->w.camera) {                                                    \
        D_003AEF56[0] = 0;                                                                   \
        D_003AEF84[gRoomCamerasCurrent[0]].used = 0;                                            \
    }

/* Runs a room's counting puzzle: a digit shows how many are left, and when none are, a sound plays, the round's event
   flag goes up (0x2D, then 0x2E) and its lamps light, with the room camera on them. Scene flags 2 and 3 start a look
   at the digit; flags 4 and 5 of any player hold the first two lamps' switches.
   File 2 only. */
void Job_RunCountdownPuzzle(CountJob *j) {
    CountModels *models = &D_00470090;
    CountWork *w = &j->w;
    u16 k;
    s32 done;
    s16 left;

    j->stepBefore = j->step;
    switch (j->step) {
    case 0:
        j->step++;
        if (gGame.difficulty == DIFFICULTY_EASY) {
            w->wanted = 2;
        }
        if (gGame.difficulty == DIFFICULTY_NORMAL) {
            w->wanted = 2;
        }
        if (gGame.difficulty == DIFFICULTY_HARD) {
            w->wanted = 3;
        }
        if (gGame.difficulty == DIFFICULTY_VERY_HARD) {
            w->wanted = 3;
        }
        done = (s16)func_0058B600();
        left = w->wanted - (s16)done;
        SHOW_DIGIT(left);
        HIDE_MODEL(0x10);
        HIDE_MODEL(0x11);
        HIDE_MODEL(0x12);
        HIDE_MODEL(0x13);
        HIDE_MODEL(0x14);
        HIDE_MODEL(0x15);
        HIDE_MODEL(0x16);
        HIDE_MODEL(0x17);
        HIDE_MODEL(0x18);
        break;
    case 1:
        if (D_0048AC10.flags[1] & 4) {
            j->step = 2;
            w->wait = 60;
            PlayerFlag_Put(0x22, 0, j->player);
            request_bank2_sound_remapped(0, 0x21);
            WATCH(4);
        }
        if (D_0048AC10.flags[1] & 8) {
            j->step = 6;
            w->wait = 60;
            PlayerFlag_Put(0x23, 0, j->player);
            WATCH(4);
            display_indexed_task_message_without_extra_parameter_candidate(0x18, 60);
        }
        if ((D_0048AC10.flags[1] & 0x10) || (D_0048AC10.flags[0x11] & 0x10) || (D_0048AC10.flags[0x21] & 0x10)) {
            if (!(gEventFlags.w[1] & 0x8000) && w->firstHeld == 0) {
                w->firstHeld = 1;
                EvFlag_PutAsOurs(0x2F, 1);
                if (!(gEventFlags.w[3] & 0x1000000)) {
                    request_bank2_sound_remapped(0, 0x23);
                }
                if (!(gEventFlags.w[3] & 0x1000000) && (D_0048AC10.flags[2] & 0x40000000)) {
                    EvFlag_PutAsOurs(0x78, 1);
                }
            }
        } else if (w->firstHeld == 1) {
            w->firstHeld = 0;
            EvFlag_PutAsOurs(0x2F, 0);
        }
        if ((D_0048AC10.flags[1] & 0x20) || (D_0048AC10.flags[0x11] & 0x20) || (D_0048AC10.flags[0x21] & 0x20)) {
            if (!(gEventFlags.w[1] & 0x10000) && w->secondHeld == 0) {
                w->secondHeld = 1;
                EvFlag_PutAsOurs(0x30, 1);
                request_bank2_sound_remapped(0, 0x23);
            }
        } else if (w->secondHeld == 1) {
            w->secondHeld = 0;
            EvFlag_PutAsOurs(0x30, 0);
        }
        SHOW_LAMPS();
        COUNT_LEFT();
        left = w->wanted - (s16)done;
        if (left <= 0) {
            left = 0;
        }
        SHOW_DIGIT(left);
        COUNT_LEFT();
        left = w->wanted - (s16)done;
        if (left <= 0) {
            if (gEventFlags.w[1] & 0x2000) {
                if (!(gEventFlags.w[1] & 0x4000)) {
                    j->step = 4;
                    w->wait = 20;
                    EvFlag_PutAsOurs(0x2E, 1);
                    PlayerFlag_Put(0x2E, 1, j->player);
                    request_bank2_sound_remapped(0, 0x22);
                    WATCH(5);
                }
            } else {
                j->step = 3;
                w->wait = 20;
                if (!(gEventFlags.w[1] & 0x2000)) {
                    EvFlag_PutAsOurs(0x2D, 1);
                    PlayerFlag_Put(0x2D, 1, j->player);
                    request_bank2_sound_remapped(0, 0x22);
                }
                WATCH(7);
            }
        }
        break;
    case 2:
        if (--w->wait == 0) {
            COUNT_LEFT();
            left = w->wanted - (s16)done;
            if (left <= 0) {
                if (gEventFlags.w[1] & 0x2000) {
                    j->step = 4;
                    w->wait = 20;
                    if (!(gEventFlags.w[1] & 0x4000)) {
                        EvFlag_PutAsOurs(0x2E, 1);
                        PlayerFlag_Put(0x2E, 1, j->player);
                        request_bank2_sound_remapped(0, 0x22);
                    }
                    WATCH(5);
                } else {
                    j->step = 3;
                    w->wait = 20;
                    if (!(gEventFlags.w[1] & 0x2000)) {
                        EvFlag_PutAsOurs(0x2D, 1);
                        PlayerFlag_Put(0x2D, 1, j->player);
                        request_bank2_sound_remapped(0, 0x22);
                    }
                    WATCH(7);
                }
            } else {
                j->step = 1;
                STOP_WATCHING();
                if (!(D_0048AC10.flags[3] & 0x400)) {
                    Actor_QueueReaction(OUR_PLAYER, 0);
                }
            }
        }
        break;
    case 3:
        SHOW_DIGIT(0);
        if (--w->wait == 0) {
            j->step = 5;
            w->wait = 40;
            SHOW_MODEL(0x10);
            SHOW_MODEL(0x11);
            HIDE_MODEL(0x12);
            SHOW_MODEL(0x13);
            SHOW_MODEL(0x14);
            HIDE_MODEL(0x15);
        }
        break;
    case 4:
        SHOW_DIGIT(0);
        if (--w->wait == 0) {
            j->step = 5;
            w->wait = 40;
            SHOW_MODEL(0x16);
            SHOW_MODEL(0x17);
            HIDE_MODEL(0x18);
        }
        break;
    case 5:
        SHOW_LAMPS();
        if (--w->wait == 0) {
            j->step = 1;
            if (!(D_0048AC10.flags[3] & 0x400)) {
                STOP_WATCHING();
                Actor_QueueReaction(OUR_PLAYER, 0);
            } else {
                publish_selected_notification_ID_duration_and_active_record_candidate(9, 0xFFFF);
            }
        }
        break;
    case 6:
        SHOW_LAMPS();
    case 7:
        if (--w->wait == 0) {
            j->step = 1;
            if (!(D_0048AC10.flags[3] & 0x400)) {
                STOP_WATCHING();
                Actor_QueueReaction(OUR_PLAYER, 0);
            } else {
                publish_selected_notification_ID_duration_and_active_record_candidate(9, 0xFFFF);
            }
        }
        break;
    case 8:
        Job_Clear(j);
        break;
    }
}
