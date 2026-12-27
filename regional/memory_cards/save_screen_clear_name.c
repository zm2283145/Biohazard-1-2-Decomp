/* US AND PAL FILE 2 | engine > memory cards > save_screen_clear_name.c */
/* The save screen that clears the name in the save on the card, and emptying a save that was read. */
#include "common.h"
#include "sce.h"
#include "mcjob.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "src/engine/memory_cards/save_work.h"

/* Where a card's save keeps a player's name, and the name's size. */
#define SAVE_NAME 0xAF0
#define SAVE_NAME_LENGTH 0x14

s32 check_save_name_settings(s32 save);
s32 count_save_name_bytes(u8 *save);

/* Empties the save read from the card: its first part and the block at 0x8390. */
void clear_loaded_save(void) {
    u8 *save = (u8 *)gSaveScreenWorkF2->buf2;

    memset(save + 0x10, 0, 0x7800);
    memset(save + 0x8390, 0, 0x140);
}

/* Clears the name in the save on the card: reads the save, says so when it holds no name, asks, and writes the save
   back without it. */
s32 save_screen_clear_name(SaveScreenWork *w) {
    s32 r;
    u8 *save;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        w->msg = 8;
        McActSave0Set(w->port, w->buf2, 1);
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0x31;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
            w->msg = 9;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = 9;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case 0:
            if (check_save_name_settings(w->buf2) == -1) {
                w->msg = 0x4A;
                w->step = SAVE_STEP_ERROR;
                w->error = 1;
            } else if (count_save_name_bytes((u8 *)w->buf2) == 0) {
                w->msg = 0x4E;
                w->step = SAVE_STEP_ERROR;
                w->error = 1;
            } else {
                w->msg = 0x46;
                w->step = 2;
                w->yesNo = 1;
                w->cursor = 1;
                w->wait = 5;
                McActCheckSet();
                w->cardRemoved = 0;
            }
            break;
        case MC_BUSY:
            break;
        default:
        fail:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = 0x4B;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = 0x31;
                break;
            }
            break;
        }
        break;
    case 2:
        if (McActConChk(0) == 0) {
            w->yesNo = 0;
            w->cardRemoved = 1;
            w->msg = 0x4C;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
        } else if (decide_button_pressed(w)) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 0) {
                save = (u8 *)w->buf1;
                memcpy(save, (u8 *)w->buf2, 0x1D7C);
                memset(save + SAVE_NAME, 0, SAVE_NAME_LENGTH);
                w->step = 3;
                w->msg = 0x3C;
                McActSaveSet(w->port, w->buf1);
            } else {
                w->msg = 0x4D;
                w->step = SAVE_STEP_ERROR;
                w->error = 1;
            }
        } else if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    case 3:
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x3D;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
        case MC_UNFORMATTED:
            w->msg = 0x3E;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}

/* Returns -1 when one of the 16 settings beside the save's name is out of range (0 to 2), otherwise 0. */
s32 check_save_name_settings(s32 save) {
    s32 i;

    for (i = 0; i < 16; i++) {
        s32 n = ((s8 *)(save + i))[0xE0D];

        if (n < 0 || n > 2) {
            return -1;
        }
    }
    return 0;
}

/* Counts the bytes in use in the save's name. */
s32 count_save_name_bytes(u8 *save) {
    s32 n;
    s32 i;

    save += SAVE_NAME;
    n = 0;
    for (i = 0; i < SAVE_NAME_LENGTH; i++) {
        if (*save != 0) {
            n++;
        }
        save++;
    }
    return n;
}
