/* BOTH GAMES | engine > memory cards > save_screens_saving.c */
/* The saving screens: save, save after asking, and the automatic save. */
#include "common.h"
#include "menu_ver.h"
#include "options.h"
#include "cri.h"
#include "sce.h"
#include "mcjob.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "src/engine/memory_cards/save_work.h"

#ifdef VERSION_F2

/* File 2's screen 5 (its screen runner, func_001C2E20, is still unfinished): saving: checks the card, asks before
   writing or formatting, then writes the save.
   File 2 only. */
s32 save_screen_checked_save(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        McActSave0Set(w->port, w->buf1, 0);
        w->writeBack = 2;
        write_and_sign_save_part(w);
        break;
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            fill_and_sign_save_image(w);
            w->msg = 0xA;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_CREATE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BROKEN:
            w->msg = 9;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            fill_and_sign_save_image(w);
            w->msg = 0xE;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BAD_SAVE:
        case 0:
            w->step = 5;
            w->msg = 0x14;
            McActSaveSet(w->port, w->buf1);
            start_save_of_file_n(2, 0);
            break;
        case MC_BUSY:
            break;
        default:
        /* match: one copy, reached by goto as in the original; written out twice it grows (tried) */
        fail:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = 5;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = 6;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = 7;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = 0x17;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                unregister_render_callback(draw_save_summary_panel);
                MemcardWork.result = MC_BROKEN;
                w->cardRemoved = 1;
                w->msg = 5;
                w->step = 6;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (decide_button_pressed(w)) {
                unregister_render_callback(draw_save_summary_panel);
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    switch (w->question) {
                    case SAVE_ASK_CREATE:
                        w->step = 5;
                        w->msg = 0x14;
                        McActSaveSet(w->port, w->buf1);
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 4;
                        w->msg = 0xF;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_TAKE_OVER:
                        w->step = 5;
                        w->msg = 0x14;
                        McActSaveSet(w->port, w->buf1);
                        break;
                    }
                    w->wait = w->lastPoll = ps2_v_counter;
                    break;
                }
                MemcardWork.result = MC_BROKEN;
                return 0;
            }
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
                PlComebackCameraRequest();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 3:
        break;
    case 4:
        switch (r = McActResult()) {
        case 0:
            w->step = 5;
            w->msg = 0x14;
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = 0x10;
            w->step = 6;
            w->error = 1;
            break;
        default:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 5:
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x15;
            w->step = 6;
            w->error = 0;
            McActNewClr();
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step++;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = 0xE;
            w->step = 2;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        default:
            goto fail;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 6:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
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
#else
/* File 1's screen 2: saving: checks for a save to replace, asks, formats or deletes as needed, and writes.
   File 1 only. */
s32 save_screen_saving(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf1, 0);
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->msg = CARD_MSG_ASK_CREATE;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_CREATE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BAD_SAVE:
        case 0:
            if (w->mode == 3) {
                w->step = 5;
                w->msg = CARD_MSG_SAVING;
                build_save_image(w);
                McActSaveSet(w->port, w->buf1);
            } else {
                w->msg = CARD_MSG_ASK_OVERWRITE;
                w->step = 2;
                w->subStep = 1;
                w->question = SAVE_ASK_TAKE_OVER;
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
            goto fail;
        }
        break;
    case 2:
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                w->cardRemoved = 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = 6;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (decide_button_pressed(w)) {
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    switch (w->question) {
                    case SAVE_ASK_CREATE:
                        w->step = 5;
                        w->msg = CARD_MSG_SAVING;
                        clear_suspended_game_from_menus(w);
                        build_save_image(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 4;
                        w->msg = CARD_MSG_FORMATTING;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_TAKE_OVER:
                        w->step = 5;
                        w->msg = CARD_MSG_SAVING;
                        build_save_image(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    }
                    w->wait = w->lastPoll = ps2_v_counter;
                    break;
                }
                return 0;
            }
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
                PlComebackCameraRequest();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 3:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->step = 5;
            w->msg = CARD_MSG_SAVING;
            build_save_image(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case 0:
            if (w->mode == 3) {
                w->step = 5;
                w->msg = CARD_MSG_SAVING;
                build_save_image(w);
                McActSaveSet(w->port, w->buf1);
            } else {
                w->msg = CARD_MSG_ASK_OVERWRITE;
                w->step = 2;
                w->subStep = 1;
                w->question = SAVE_ASK_TAKE_OVER;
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
        /* match: one copy, reached by goto as in the original; written out twice it grows (tried) */
        fail:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 4:
        switch (r = McActResult()) {
        case 0:
            w->step = 5;
            w->msg = CARD_MSG_SAVING;
            clear_suspended_game_from_menus(w);
            build_save_image(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_FORMAT_FAILED;
            w->step = 6;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 5:
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_SAVED;
            w->step++;
            w->error = 0;
            McActNewClr();
            gUnsavedChanges[0] = 0;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step++;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 2;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 6:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}
#endif

/* File 1's screen 5: saving with the player's confirmation: checks the card, asks one of three questions, then formats
   and writes. A failure toggles the automatic save back.
   File 1 only. */
s32 save_screen_confirmed_save(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->question = SAVE_ASK_CREATE;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf1, 1);
        w->step = 2;
        break;
    case 1:
        switch (w->subStep) {
        case 0:
            McActCheckSet();
            w->cardRemoved = 0;
            w->subStep++;
            break;
        case 1:
            if (McActConChk(0) == 0) {
                w->cardRemoved = 1;
                gAutosaveOn[0] ^= 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = 5;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (w->pressed & PAD_OK) {
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
                    switch (w->question) {
                    case SAVE_ASK_CREATE:
                        w->step = 4;
                        w->msg = CARD_MSG_SAVING;
                        clear_suspended_game_from_menus(w);
                        build_save_image(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 3;
                        w->msg = CARD_MSG_FORMATTING;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_TAKE_OVER:
                        w->step = 4;
                        w->msg = CARD_MSG_SAVING;
                        build_save_image(w);
                        McActSaveSet(w->port, w->buf1);
                        break;
                    }
                    w->wait = w->lastPoll = ps2_v_counter;
                    break;
                }
                gAutosaveOn[0] ^= 1;
                return 0;
            }
            if (w->wait != 0) {
                w->wait--;
            } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
                PlComebackCameraRequest();
                w->cursor ^= 1;
                w->wait = 5;
            }
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->msg = CARD_MSG_ASK_CREATE;
            w->step = 1;
            w->subStep = 1;
            w->question = SAVE_ASK_CREATE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BROKEN:
            gAutosaveOn[0] ^= 1;
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = 5;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 1;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BAD_SAVE:
        case 0:
            w->msg = CARD_MSG_ASK_OVERWRITE;
            w->step = 1;
            w->subStep = 1;
            w->question = SAVE_ASK_TAKE_OVER;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BUSY:
            break;
        default:
        /* match: one copy, reached by goto as in the original; written out twice it grows (tried) */
        fail:
            gAutosaveOn[0] ^= 1;
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        break;
    case 3:
        switch (r = McActResult()) {
        case 0:
            w->step = 4;
            w->msg = CARD_MSG_SAVING;
            clear_suspended_game_from_menus(w);
            build_save_image(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            gAutosaveOn[0] ^= 1;
            w->msg = CARD_MSG_FORMAT_FAILED;
            w->step = 5;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 4:
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_SAVED;
            w->step++;
            w->error = 0;
            McActNewClr();
            gUnsavedChanges[0] = 0;
            break;
        case MC_BROKEN:
            gAutosaveOn[0] ^= 1;
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step++;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_ASK_FORMAT;
            w->step = 1;
            w->subStep = 0;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 5:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}

/* File 1's screen 4: the automatic save: reads the save first, then writes it back; failures turn it off.
   File 1 only. */
s32 save_screen_automatic_save(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (gAutosaveOn[0] == 0) {
            return 0;
        }
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->question = SAVE_ASK_CREATE;
        w->msg = CARD_MSG_CHECKING;
        McActSave0Set(w->port, w->buf1, 1);
        w->step++;
        break;
    case 1:
        switch (r = McActResult()) {
        case MC_BAD_SAVE:
        case 0:
            if (McActNewChk(0)) {
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                w->error = 0;
                w->cardRemoved = 1;
                gAutosaveOn[0] = 0;
                w->step = SAVE_STEP_ERROR;
                w->wait = 60;
            } else {
                w->msg = CARD_MSG_AUTOSAVING;
                w->error = 0;
                build_save_image(w);
                McActSaveSet(w->port, w->buf1);
                w->step++;
            }
            break;
        case MC_NO_SAVE:
            w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
            w->error = 0;
            goto fail;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED_AUTOSAVE_OFF;
            w->error = 0;
            goto fail;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
            w->error = 0;
            /* falls through */
        default:
        /* match: one copy, reached by goto as in the original; written out twice it grows (tried) */
        fail:
            gAutosaveOn[0] = 0;
            w->step = SAVE_STEP_ERROR;
            w->wait = 60;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD_AUTOSAVE_OFF;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF;
                break;
            }
            break;
        case MC_BUSY:
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_AUTOSAVED;
            w->error = 0;
            w->step = SAVE_STEP_FAILED;
            w->wait = 60;
            gUnsavedChanges[0] = 0;
            break;
        case MC_BROKEN:
            gAutosaveOn[0] = 0;
            w->msg = CARD_MSG_AUTOSAVE_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->wait = 60;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            gAutosaveOn[0] = 0;
            w->msg = CARD_MSG_UNFORMATTED_AUTOSAVE_OFF;
            w->step = SAVE_STEP_ERROR;
            w->wait = 60;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            goto fail;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_FAILED:
        if (--w->wait == 0) {
            return 0;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}
