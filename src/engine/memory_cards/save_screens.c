// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > memory cards > save_screens.c */
/* The save screens: the card check at boot, loading, saving and automatic saving. Each screen is a step function run
   once a frame; it starts card jobs (card_jobs.c) and shows a card message (CARD_MSG_* in mcjob.h, with each text in
   English). Many screens end in the shared steps SAVE_STEP_DONE, SAVE_STEP_FAILED and SAVE_STEP_ERROR (save_work.h);
   others end in their own steps. Start with func_001C0C20, File 1's screen runner (File 2's is func_001C2E20, still
   unfinished); func_001C0940 (File 2: func_001C2A50) opens a screen. Only screens 1 and 3 (the card check and
   loading) are built for both games. The other screens are File 1's, except save_screen_checked_save, File 2's
   screen 5. */
#include "common.h"
#include "menu_ver.h"
#include "options.h"
#include "cri.h"
#include "sce.h"
#include "mcjob.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "src/engine/memory_cards/save_work.h"

/* Text colours (red, green, blue, alpha; 0x80 is full). */
#define TEXT_WHITE 0x80808080
#define TEXT_RED 0x80000080

#ifdef VERSION_F2   /* each game's check of a loaded save before it is taken in */
#define restore_loaded_save verify_and_restore_save_sections
#else
#define restore_loaded_save unscramble_and_read_save_image
#endif

/* What a load says when the save is gone from the card: US File 1 v2.00 says that the load failed. */
#ifdef VERSION_F1_US_200
#define LOAD_LOST_SAVE_MSG CARD_MSG_LOAD_FAILED
#define AUTOLOAD_LOST_SAVE_MSG CARD_MSG_LOAD_FAILED_3
#else
#define LOAD_LOST_SAVE_MSG CARD_MSG_NO_SAVE
#define AUTOLOAD_LOST_SAVE_MSG CARD_MSG_NO_SAVE
#endif

#ifdef VERSION_F1_US
extern u8 gSuspendedGameUnk1B[];    /* saved with the suspended game: a scenario's number, counted from 1 */
s32 func_0037B8D0(s32 n);
#endif

#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
/* Where a card's save keeps a player's name, and the name's size. */
#define SAVE_NAME 0xAF0
#define SAVE_NAME_LENGTH 0x14
#ifdef VERSION_F2_PAL
#define CARD_TEXT_NO_SHADOW 0
#else
#define CARD_TEXT_NO_SHADOW 1
#endif
s32 check_save_name_settings(s32 save);
s32 count_save_name_bytes(u8 *save);
void set_text_no_shadow(s32 on);
#endif

#ifdef VERSION_F2
char gSaveIconPackName[] = "CNICON.BIN";
#else
char gSaveIconPackName[] = "CNICON.BIN";
#endif

#ifdef VERSION_F2

/* Where the text starts on the screens that carry the update patch over. */
#ifdef VERSION_F2_PAL
#define PATCH_TEXT_X 0x3A
#define PATCH_TEXT_Y 0x28
#else
#define PATCH_TEXT_X 0x50
#define PATCH_TEXT_Y 0x8C
#endif

/* Clears the card work area in the load buffer, lays out its sub-buffers and places the screen's text.
   File 2 only. */
void func_001C2A50(s32 mode, s32 kind) {
    if (gOptions.inGame) {
        gSaveScreenWorkF2 = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0x1C0000);
    } else {
        gSaveScreenWorkF2 = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0x2BF000);
    }
    memset(gSaveScreenWorkF2, 0, sizeof(SaveScreenWork));
    gSaveScreenWorkF2->buf0 = (s32)gSaveScreenWorkF2;
    gSaveScreenWorkF2->buf1 = gSaveScreenWorkF2->buf0 + 0x100;
    gSaveScreenWorkF2->buf2 = gSaveScreenWorkF2->buf1 + 0x40000;
    gSaveScreenWorkF2->buf3 = gSaveScreenWorkF2->buf2 + 0x40000;
    gSaveScreenWorkF2->mode = mode;
    gSaveScreenWorkF2->kind = kind;
    gSaveScreenWorkF2->writeBack = 0;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    switch (gSaveScreenWorkF2->mode) {
    case 5:
        McActInit(2);
        break;
    case 6:
        McActInit(1);
        break;
    default:
        McActInit(0);
        break;
    }
#else
    if (gSaveScreenWorkF2->mode != 5) {
        McActInit(0);
    } else {
        McActInit(2);
    }
#endif
    switch (gSaveScreenWorkF2->mode) {
    case 0:
        switch (gSaveScreenWorkF2->kind) {
        case 0:
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        case 1:
        case 2:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        case 3:
        case 4:
            break;
        }
        break;
    case 1:
        switch (gSaveScreenWorkF2->kind) {
        case 0:
        case 4:
            break;
        case 3:
        case 1:
        case 2:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        }
        break;
    case 2:
        switch (gSaveScreenWorkF2->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
        case 2:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        case 5:
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        }
        break;
    case 3:
        gSaveScreenWorkF2->writeBack = 1;
        switch (gSaveScreenWorkF2->kind) {
        case 0:
        case 3:
            break;
        case 1:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x5C;
            break;
        case 2:
        case 4:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x60;
            break;
        }
        break;
    case 4:
        gSaveScreenWorkF2->writeBack = 2;
        switch (gSaveScreenWorkF2->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
            gSaveScreenWorkF2->wide = 1;
            gSaveScreenWorkF2->x = PATCH_TEXT_X;
            gSaveScreenWorkF2->y = PATCH_TEXT_Y;
            break;
        case 2:
            gSaveScreenWorkF2->x = PATCH_TEXT_X;
            gSaveScreenWorkF2->y = PATCH_TEXT_Y;
            gCurrentUpdatePatch[0] = 0;
            gCurrentUpdatePatchWork[0] = 0;
            gCurrentUpdatePatchInfo[0] = 0;
            break;
        }
        break;
    case 5:
        gSaveScreenWorkF2->writeBack = 0;
        switch (gSaveScreenWorkF2->kind) {
        case 2:
        case 1:
            gSaveScreenWorkF2->x = 0x50;
            gSaveScreenWorkF2->y = 0x8C;
            break;
        }
        break;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    case 6:
        gSaveScreenWorkF2->writeBack = 0;
        gSaveScreenWorkF2->x = 0x50;
        gSaveScreenWorkF2->y = 0x8C;
        break;
#endif
    }
}

s32 func_001C4810(SaveScreenWork *w);
s32 func_001C50A0(void *w);
void unregister_render_callback(void (*fn)(void));
void register_unique_render_callback_up(void (*fn)(void));
s32 save_screen_checked_save(SaveScreenWork *w);
s32 save_screen_load_take_over(SaveScreenWork *w);
s32 save_screen_overwrite(SaveScreenWork *w);
s32 card_confirm_msg37(SaveScreenWork *w);
s32 card_confirm_msg38(SaveScreenWork *w);
s32 save_screen_rewrite(SaveScreenWork *w);
s32 save_screen_load_flags(SaveScreenWork *w);
s32 card_confirm_msg37_twin(SaveScreenWork *w);
s32 card_confirm_msg38_twin(SaveScreenWork *w);
s32 card_confirm_msg47_with_list(SaveScreenWork *w);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
s32 save_screen_clear_name(SaveScreenWork *w);
void clear_loaded_save(void);
#endif
void draw_card_screen_message(void);
void draw_save_yes_no_choice(void);
s32 func_001C2E20(void) {
    SaveScreenWork *w = gSaveScreenWorkF2;
    char *name;

    w->held = D_003063E8[0];
    w->pressed = gMenuPad[0];
    w->trigger = D_003063F8[0] | w->pressed;
    switch (w->state) {
    case 0:
        switch (w->mode) {
        case 0:
            switch (w->kind) {
            case 0:
                w->state = 1;
                break;
            default:
                return 0;
            }
            break;
        case 1:
            switch (w->kind) {
            case 1:
                w->state = 2;
                break;
            case 2:
                w->state = 3;
                break;
            case 3:   /* match: named, though it does what the others do */
            default:
                return 0;
            }
            break;
        case 2:
            switch (w->kind) {
            case 1:
                w->state = 2;
                break;
            case 2:
                w->state = 3;
                break;
            case 5:
                w->state = 14;
                break;
            default:
                return 0;
            }
            break;
        case 3:
            switch (w->kind) {
            case 1:
                w->state = 7;
                break;
            case 2:
                w->state = 6;
                break;
            default:
                return 0;
            }
            break;
        case 4:
            switch (w->kind) {
            case 1:
                w->state = 5;
                break;
            case 2:
                w->state = 4;
                break;
            default:
                return 0;
            }
            break;
        case 5:
            switch (w->kind) {
            case 1:
                w->state = 10;
                break;
            case 2:
                w->state = 11;
                break;
            default:
                return 0;
            }
            break;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        case 6:
            w->state = 15;
            break;
#endif
        }
        w->wait = 0;
        w->lastPoll = 0;
        w->port = 0;
        if (w->state != 14) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
            switch (w->mode) {
            case 5:
                name = "MCICON1.BIN";
                break;
            case 6:
                name = "CNICON.BIN";
                break;
            default:
                name = "MCICON2.BIN";
                break;
            }
#else
            if (w->mode == 5) {
                name = "MCICON1.BIN";
            } else {
                name = "MCICON2.BIN";
            }
#endif
            read_card_icon_asset(w, w->buf3, name);
        }
        register_unique_render_callback_up(draw_card_screen_message);
        register_unique_render_callback_up(draw_save_yes_no_choice);
        break;
    case 1:
        if (save_screen_check_memory_card(w) == 0) {
            goto end;
        }
        break;
    case 2:
        if (func_001C4810(w) == 0) {
            if (w->wide == 0) {
                goto end;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                goto end;
            }
            w->state = 8;
            w->step = 0;
        }
        break;
    case 3:
        if (save_screen_loading(w) == 0) {
            if (w->wide == 0) {
                goto end;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                goto end;
            }
            w->state = 9;
            w->step = 0;
        }
        break;
    case 4:
        if (func_001C50A0(w) == 0) {
            goto end;
        }
        break;
    case 5:
        if (save_screen_checked_save(w) == 0) {
            goto end;
        }
        break;
    case 6:
        if (save_screen_load_take_over(w) == 0) {
            goto end;
        }
        break;
    case 7:
        if (save_screen_overwrite(w) == 0) {
            goto end;
        }
        break;
    case 8:
        if (card_confirm_msg37(w) == 0) {
            goto end;
        }
        break;
    case 9:
        if (card_confirm_msg38(w) == 0) {
            goto end;
        }
        break;
    case 10:
        if (save_screen_rewrite(w) == 0) {
            if (w->wide == 0) {
                goto end;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                goto end;
            }
            w->state = 12;
            w->step = 0;
        }
        break;
    case 11:
        if (save_screen_load_flags(w) == 0) {
            if (w->wide == 0) {
                goto end;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                goto end;
            }
            w->state = 13;
            w->step = 0;
        }
        break;
    case 12:
        if (card_confirm_msg37_twin(w) == 0) {
            goto end;
        }
        break;
    case 13:
        if (card_confirm_msg38_twin(w) == 0) {
            goto end;
        }
        break;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    case 15:
        if (save_screen_clear_name(w) == 0) {
            goto end;
        }
        break;
#endif
    case 14:
        if (card_confirm_msg47_with_list(w) == 0) {
            goto end;
        }
        return 1;
    }
    McActMain();
    return 1;
end:
    unregister_render_callback(draw_card_screen_message);
    unregister_render_callback(draw_save_yes_no_choice);
    return 0;
}
#else
/* Where the screens' text starts. */
#ifdef VERSION_F1_US
#define SAVE_TEXT_X 0x50
#define SAVE_TEXT_BOTTOM_Y 0x108
#else
#define SAVE_TEXT_X 0x68
#define SAVE_TEXT_BOTTOM_Y 0x120
#endif

/* Clears the card work area in the load buffer and lays out its sub-buffers.
   File 1 only. */
void func_001C0940(s32 mode, s32 kind) {
    if (gOptions.inGame) {
        gSaveScreenWork = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0xA0000);
    } else {
        gSaveScreenWork = (SaveScreenWork *)(gOptionsWorkMemory[0] + 0x2BF000);
    }
    memset(gSaveScreenWork, 0, sizeof(SaveScreenWork));
    gSaveScreenWork->buf0 = (s32)gSaveScreenWork;
    gSaveScreenWork->buf1 = gSaveScreenWork->buf0 + 0x100;
    gSaveScreenWork->buf2 = gSaveScreenWork->buf1 + 0x40000;
    gSaveScreenWork->buf3 = gSaveScreenWork->buf2 + 0x40000;
    gSaveScreenWork->mode = mode;
    gSaveScreenWork->kind = kind;
    McActInit(0);
    switch (gSaveScreenWork->mode) {
    case 0:
        switch (gSaveScreenWork->kind) {
        case 0:
            gSaveScreenWork->x = 0x30;
            gSaveScreenWork->y = SAVE_TEXT_BOTTOM_Y;
            break;
        case 1:
        case 2:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x8C;
            break;
        case 3:
        case 4:
            break;
        }
        break;
    case 1:
        switch (gSaveScreenWork->kind) {
        case 0:
        case 4:
            break;
        case 3:
        case 1:
        case 2:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    case 2:
        switch (gSaveScreenWork->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
        case 2:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    case 3:
        switch (gSaveScreenWork->kind) {
        case 0:
        case 3:
            break;
        case 1:
#ifdef VERSION_F1_US
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x74;
            break;
#endif
        case 2:
        case 4:
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    case 4:
        switch (gSaveScreenWork->kind) {
        case 0:
        case 3:
        case 4:
            break;
        case 1:
        case 2:
            gSaveScreenWork->wide = 1;
            gSaveScreenWork->x = SAVE_TEXT_X;
            gSaveScreenWork->y = 0x8C;
            break;
        }
        break;
    }
}
#endif

#ifdef VERSION_F2

/* Saves over what is on the card: takes the card's extra sections over first, asks before writing or formatting.
   File 2 only. */
s32 save_screen_overwrite(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->writeBack = 1;
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        w->msg = 8;
        McActSave0Set(w->port, w->buf2, 1);
        start_save_of_file_n(1, 0);
        w->wait = 60;
        gSaveJustLoaded[0] = 0;
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->writeBack = 0;
            w->msg = 0xA;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_CREATE;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            w->writeBack = 0;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_UNFORMATTED:
            w->writeBack = 0;
            w->msg = 0xE;
            w->step = 2;
            w->subStep = 1;
            w->question = SAVE_ASK_FORMAT;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            w->writeBack = 0;
            McActCheckSet();
            w->cardRemoved = 0;
            break;
        case MC_BROKEN:
            w->msg = 9;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            goto write_new;
        case 0:
            McActNewClr();
            if (verify_save_block_84d0(w) == 0 && save_block_has_extra_text(w->buf2) != 0) {
                w->msg = 0x3A;
                w->step = 2;
                w->subStep = 1;
                w->question = SAVE_ASK_TAKE_OVER;
                w->yesNo = 1;
                w->cursor = 1;
                w->wait = 5;
                w->writeBack = 1;
                McActCheckSet();
                w->cardRemoved = 0;
                register_unique_render_callback_up(draw_save_summary_panel);
            } else {
            /* match: one copy, reached by goto as in the original; written out twice it grows (tried) */
            write_new:
                w->writeBack = 1;
                w->step = 7;
                w->msg = 0x3B;
                write_and_sign_save_part(w);
                McActSaveSet(w->port, get_card_job_save_block(w, w->writeBack));
                start_save_of_file_n(1, 0);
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
        w->lastPoll = ps2_v_counter;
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
                w->cardRemoved = 1;
                w->msg = 5;
                w->step = SAVE_STEP_FAILED;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (decide_button_pressed(w)) {
                request_card_confirm_sound();
                w->yesNo = 0;
                unregister_render_callback(draw_save_summary_panel);
                if (w->cursor == 0) {
                    switch (w->question) {
                    case SAVE_ASK_CREATE:
                        if (McActResult() == MC_UNFORMATTED) {
                            w->writeBack = 0;
                            w->msg = 0xE;
                            w->step = 2;
                            w->subStep = 1;
                            w->question = SAVE_ASK_FORMAT;
                            w->yesNo = 1;
                            w->cursor = 1;
                            w->wait = 5;
                            w->writeBack = 0;
                            McActCheckSet();
                            w->cardRemoved = 0;
                        } else {
                            w->step = 5;
                            w->msg = 0x14;
                            fill_and_sign_save_image(w);
                            McActSaveSet(w->port, w->buf1);
                        }
                        break;
                    case SAVE_ASK_FORMAT:
                        w->step = 4;
                        w->msg = 0xF;
                        McActFormatSet(w->port);
                        break;
                    case SAVE_ASK_TAKE_OVER:
                        w->writeBack = 1;
                        w->step = 7;
                        w->msg = 0x3B;
                        write_and_sign_save_part(w);
                        McActSaveSet(w->port, get_card_job_save_block(w, w->writeBack));
                        start_save_of_file_n(1, 0);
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
        break;
    case 4:
        switch (r = McActResult()) {
        case 0:
            w->step = 5;
            w->msg = 0x14;
            fill_and_sign_save_image(w);
            McActSaveSet(w->port, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = 0x10;
            w->step = SAVE_STEP_FAILED;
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
            w->writeBack = 1;
            w->step = 7;
            McActSaveSet(w->port, get_card_job_save_block(w, w->writeBack));
            start_save_of_file_n(1, 0);
            w->error = 0;
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = SAVE_STEP_FAILED;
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
        break;
    case 7:
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x3F;
            w->step = SAVE_STEP_DONE;
            w->error = 0;
            McActNewClr();
            gOptionsUnsaved[0] = 0;
            w->wait = 30;
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = SAVE_STEP_FAILED;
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
    case SAVE_STEP_DONE:
        if (--w->wait == 0) {
            return 0;
        }
        break;
    case SAVE_STEP_FAILED:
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
#endif

#ifdef VERSION_F2

/* Loads the save from the card and, after asking, takes its extra sections over.
   File 2 only. */
s32 save_screen_load_take_over(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step++;
        w->msg = 8;
        McActSave0Set(w->port, w->buf2, 1);
        start_save_of_file_n(1, 0);
        w->wait = 60;
        gSaveJustLoaded[0] = 0;
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0x40;
            goto failed;
        case MC_BROKEN:
            w->msg = 9;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = 0x34;
            goto failed;
        case 0:
            McActNewClr();
            if (verify_save_block_84d0(w) == 0) {
                if (save_block_has_extra_text(w->buf2) == 0) {
                    MemcardWork.result = MC_BROKEN;
                    w->msg = 0x40;
                    goto failed;
                } else {
                    w->msg = 0x18;
                    w->step = 0xA;
                    w->yesNo = 1;
                    w->cursor = 1;
                    w->wait = 5;
                    register_unique_render_callback_up(draw_save_summary_panel);
                }
            } else {
                MemcardWork.result = MC_BROKEN;
                w->msg = 0x34;
            /* match: one copy, reached by goto as in the original; written out twice it grows (tried) */
            failed:
                w->error = 1;
                w->step = SAVE_STEP_ERROR;
            }
            break;
        case MC_BUSY:
            break;
        default:
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = 5;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = 0x40;
                break;
            }
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 0xA:
        if (w->pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                unregister_render_callback(draw_save_summary_panel);
                return 0;
            }
            load_save_sections_from_block(w->buf2);
            gSaveJustLoaded[0] = 1;
            unregister_render_callback(draw_save_summary_panel);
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
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}
#endif

/* File 1's save screen runner, once a frame: first picks the screen for the work's mode (0 to 4) and kind, then runs
   it; returns 0 when the screen ends. When the work asks for it, a save or load that failed or lost its card goes
   on to screen 8 or 9, which ask whether to leave.
   File 1 only. */
s32 func_001C0C20(void) {
    SaveScreenWork *w = gSaveScreenWork;

    w->held = D_003063E8[0];
    w->pressed = gMenuPad[0];
    w->trigger = D_003063F8[0] | w->pressed;
    switch (w->state) {
    case 0:
        switch (w->mode) {
        case 0:
            switch (w->kind) {
            case 0:
                w->state = 1;
                break;
            default:
                return 0;
            }
            break;
        case 1:
            switch (w->kind) {
            case 1:
                if (gAutosaveOn[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            case 3:
                w->state = 5;
                break;
            default:
                return 0;
            }
            break;
        case 2:
            switch (w->kind) {
            case 1:
                if (gAutosaveOn[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            default:
                return 0;
            }
            break;
        case 3:
            switch (w->kind) {
            case 1:
                if (gAutosaveOn[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 6;
                break;
            case 4:
                w->state = 7;
                break;
            default:
                return 0;
            }
            break;
        case 4:
            switch (w->kind) {
            case 1:
                if (gAutosaveOn[0] == 0) {
                    w->state = 2;
                } else {
                    w->state = 4;
                }
                break;
            case 2:
                w->state = 3;
                break;
            default:
                return 0;
            }
            break;
        }
        {
            char *name = "MCICON.BIN";
            w->wait = 0;
            w->lastPoll = 0;
            w->port = 0;
            read_card_icon_asset(w, w->buf3, name);
        }
        break;
    case 1:
        if (save_screen_check_memory_card(w) == 0) {
            return 0;
        }
        break;
    case 2:
        if (save_screen_saving(w) == 0) {
        /* match: one copy, reached by goto as in the original; written out twice it grows (tried) */
        save_end:
            if (w->wide == 0) {
                return 0;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                return 0;
            }
            w->state = 8;
            w->step = 0;
        }
        break;
    case 3:
        if (save_screen_loading(w) == 0) {
            if (w->wide == 0) {
                return 0;
            }
            if (McActResult() == 0 && w->cardRemoved == 0) {
                return 0;
            }
            w->state = 9;
            w->step = 0;
        }
        break;
    case 4:
        if (save_screen_automatic_save(w) == 0) {
            goto save_end;
        }
        break;
    case 5:
        if (save_screen_confirmed_save(w) == 0) {
            return 0;
        }
        break;
    case 6:
        if (save_screen_load_from_select(w) == 0) {
            return 0;
        }
        break;
    case 7:
        if (save_screen_load_and_rewrite(w) == 0) {
            return 0;
        }
        break;
    case 8:
        if (save_screen_ask_quit_unsaved(w) == 0) {
            return 0;
        }
        break;
    case 9:
        if (save_screen_ask_quit_unloaded(w) == 0) {
            return 0;
        }
        break;
    }
    McActMain();
    return 1;
}

/* Save-data screen, mode 0 (boot): check the memory card in slot 1.
   Both games. */
s32 save_screen_check_memory_card(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step = 1;
        w->msg = CARD_MSG_CHECKING;
#ifdef VERSION_F2
        McActSave0Set(w->port, w->buf2, 1);
#else
        McActSave0Set(w->port, w->buf1, 0);
#endif
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0;
            w->step = 4;
            w->wait = 1;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED_START_ANYWAY;
            w->step = 3;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case 0:
#ifdef VERSION_F2
            if (verify_and_restore_save_sections(w) == 0) {
                w->writeBack = 2;
                start_card_job_two(w->port, w->buf2);
                start_save_of_file_n(2, 0);
                w->step = 6;
            } else {
                gAutosaveOn[0] = 0;
                w->msg = 0x39;
                w->step = 3;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
            }
#else
            McActLoadSet(w->port, w->buf2);
            w->step = 2;
            w->msg = CARD_MSG_LOADING;
#endif
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED_START_ANYWAY;
            w->step = 3;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 3;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case 0:
            if (restore_loaded_save(w) == 0) {
                w->msg = CARD_MSG_AUTOLOADED;
                McActNewClr();
                w->step = 4;
                w->error = 0;
                w->wait = 60;
            } else {
                gAutosaveOn[0] = 0;
                w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
                w->step = 3;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
            }
            break;
        case MC_BROKEN:
            w->step = 3;
            w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 3;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_UNFORMATTED:
#ifndef VERSION_F1_US_200
            case CARD_ERR_NO_SAVE:
#endif
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
                break;
#ifdef VERSION_F1_US_200
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_LOAD_FAILED_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
#endif
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM_START_ANYWAY;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 3:
        if (w->pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                w->step = 0;
            } else {
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
            }
        } else if (w->wait != 0) {
            w->wait--;
        } else if (((w->pressed & 8) && w->cursor == 0) || ((w->pressed & 4) && w->cursor == 1)) {
            PlComebackCameraRequest();
            w->cursor ^= 1;
            w->wait = 5;
        }
        break;
    case 4:
        if (--w->wait == 0) {
            return 0;
        }
        break;
    case 5:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
#ifdef VERSION_F2
    case 6:     /* the save just loaded is being written back */
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0;
            w->step = 4;
            w->wait = 1;
            break;
        case MC_BROKEN:
            w->step = 3;
            w->msg = 0x39;
            w->wait = 5;
            w->yesNo = 1;
            w->cursor = 1;
            break;
        case 0:
            verify_and_restore_update_patch_block(w);
        case MC_BAD_SAVE:
        /* match: one copy, reached by goto as in the original; written out twice it grows (tried) */
        written:
            w->writeBack = 0;
            w->msg = 0x1A;
            McActNewClr();
            w->step = 4;
            w->error = 0;
            w->wait = 60;
            break;
        default:
            w->step = 3;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = 0x1C;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = 0;
                w->step = 4;
                w->wait = 1;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = 0x1D;
                w->wait = 5;
                w->yesNo = 1;
                w->cursor = 1;
                break;
            case CARD_ERR_NO_SAVE:
                goto written;
            }
        case MC_BUSY:
            break;
        }
        break;
#endif
    }
#ifndef VERSION_F2   /* File 2 draws these elsewhere */
    draw_card_message(w);
    draw_yes_no_choice(w);
#endif
    return 1;
}

/* Screen 3: loading: reads the save, asks, loads it and takes it in.
   Both games. */
s32 save_screen_loading(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step = 1;
        w->msg = CARD_MSG_CHECKING;
#ifdef VERSION_F2
        McActSave0Set(w->port, w->buf2, 0);
#else
        McActSave0Set(w->port, w->buf1, 1);
#endif
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
            w->msg = CARD_MSG_NO_SAVE;
            w->step = 4;
            w->error = 1;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = 4;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_NO_SAVE;
            w->step = 4;
            w->error = 1;
            break;
        case 0:
            w->msg = CARD_MSG_ASK_LOAD;
            w->yesNo = 1;
            w->cursor = 1;
            w->wait = 5;
            w->step++;
            w->subStep = 0;
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = 4;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 4;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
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
                w->cardRemoved = 1;
                w->msg = CARD_MSG_NO_CARD;
                w->step = 4;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (w->pressed & PAD_OK) {
                request_card_confirm_sound();
                w->yesNo = 0;
                if (w->cursor == 0) {
#ifdef VERSION_F2
                    start_card_job_two(w->port, w->buf2);
#else
                    McActLoadSet(w->port, w->buf2);
#endif
                    w->step++;
                    w->msg = CARD_MSG_LOADING;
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
        case 0:
            if (restore_loaded_save(w) == 0) {
#ifdef VERSION_F2
                if (w->mode == 1) {
                    start_card_job_two(w->port, w->buf2);
                    start_save_of_file_n(2, 0);
                    w->step = 6;
                } else {
                    w->msg = 0x20;
                    McActNewClr();
                    w->error = 0;
                    w->step = 5;
                }
#else
                w->msg = CARD_MSG_LOADED;
                McActNewClr();
                w->error = 0;
                w->step = 5;
#endif
            } else {
                w->msg = CARD_MSG_LOAD_FAILED;
                w->error = 5;   /* match: a dead store the original has; without it File 2 is two instructions short */
                w->error = 1;
                w->cardRemoved = 1;
                w->step = 4;
            }
            break;
        case MC_BROKEN:
            w->step = 4;
            w->error = 1;
            w->msg = CARD_MSG_LOAD_FAILED;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = 4;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
                w->msg = CARD_MSG_UNFORMATTED;
                break;
            case CARD_ERR_NO_SAVE:
                w->msg = LOAD_LOST_SAVE_MSG;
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
        if (w->pressed & 0xFFF0) {
            gAutosaveOn[0] = 0;
            request_card_confirm_sound();
            return 0;
        }
        break;
    case 5:
        if (w->pressed & 0xFFF0) {
            request_card_confirm_sound();
            return 0;
        }
        break;
#ifdef VERSION_F2
    case 6:     /* the save just loaded is being written back */
        switch (McActResult()) {
        case 0:
            verify_and_restore_update_patch_block(w);
        default:
            w->msg = 0x20;
            McActNewClr();
            MemcardWork.result = 0;
            w->error = 0;
            w->step = 5;
        case MC_BUSY:
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
#endif
    }
#ifndef VERSION_F2   /* File 2 draws these elsewhere */
    draw_card_message(w);
    draw_yes_no_choice(w);
#endif
    return 1;
}

/* File 1's screen 7: checks the card and loads the save. When the save held a suspended game, it clears that game
   and writes the save back.
   File 1 only. */
s32 save_screen_load_and_rewrite(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step++;
        w->msg = CARD_MSG_CHECKING;
#ifndef VERSION_F1_US
        gLoadedSuspendedGame[0] = 0;
#endif
        McActSave0Set(w->port, w->buf1, 1);
        w->wait = 60;
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_NO_SAVE;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case 0:
            McActLoadSet(w->port, w->buf2);
            w->step++;
            w->msg = CARD_MSG_AUTOLOADING;
            McActNewClr();
            break;
        case MC_BUSY:
            break;
        default:
            w->error = r & 0xFF;
            w->step = SAVE_STEP_ERROR;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = CARD_MSG_NO_CARD;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = CARD_MSG_NO_SAVE;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case 0:
            if (unscramble_and_read_save_image(w) == 0) {
#ifdef VERSION_F1_US
                if (gHasSuspendedGame[0] == 0) {
#else
                if (gLoadedSuspendedGame[0] == 0) {
#endif
                    return 0;
                }
                w->msg = CARD_MSG_AUTOSAVING;
#ifdef VERSION_F1_US
                gSuspendedGameUnk1B[0] = 0;
#endif
                gHasSuspendedGame[0] = 0;
                build_save_image(w);
                McActSaveSet(w->port, w->buf1);
                w->error = 0;
                w->step++;
            } else {
                gAutosaveOn[0] = 0;
                w->msg = CARD_MSG_LOAD_FAILED_3;
                w->error = 5;   /* match: a dead store the original has; without it File 2 is two instructions short */
                w->error = 1;
                w->step = SAVE_STEP_ERROR;
            }
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_LOAD_FAILED_3;
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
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
                w->msg = LOAD_LOST_SAVE_MSG;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case 3:
        switch (r = McActResult()) {
        case 0:
            w->msg = CARD_MSG_AUTOSAVED;
            w->error = 0;
            return 0;
        case MC_BROKEN:
            w->msg = CARD_MSG_SAVE_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_UNFORMATTED;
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
            gAutosaveOn[0] = 0;
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}

/* File 1's screen 6: loads the save from the select screen.
   File 1 only. */
s32 save_screen_load_from_select(SaveScreenWork *w) {
    s32 r;
#ifdef VERSION_F1_US
    s32 scenario;
#endif

    switch (w->step) {
    case 0:
        w->step++;
        w->msg = CARD_MSG_CHECKING;
#ifndef VERSION_F1_US
        gLoadedSuspendedGame[0] = 0;
#endif
        McActSave0Set(w->port, w->buf1, 1);
        w->wait = 60;
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = CARD_MSG_NO_SAVE;
            return 0;
        case MC_BROKEN:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = CARD_MSG_CHECK_FAILED;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case 0:
            McActLoadSet(w->port, w->buf2);
            w->step++;
            w->msg = CARD_MSG_AUTOLOADING;
            McActNewClr();
            break;
        case MC_BUSY:
            break;
        default:
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                return 0;
            }
            break;
        }
        break;
    case 2:
        switch (r = McActResult()) {
        case 0:
            if (unscramble_and_read_save_image(w) == 0) {
                w->msg = CARD_MSG_AUTOLOADED;
#ifdef VERSION_F1_US
                scenario = func_0037B8D0(gSuspendedGameUnk1B[0] - 1);
                if (scenario > 0) {
                    gOptions.scenario = scenario;
                } else {
                    gOptions.scenario = 0;
                }
#endif
                return 0;
            }
            gAutosaveOn[0] = 0;
            w->msg = CARD_MSG_LOAD_FAILED_3;
            w->error = 5;   /* match: a dead store the original has; without it File 2 is two instructions short */
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
            break;
        case MC_BROKEN:
            w->msg = CARD_MSG_LOAD_FAILED_3;
            w->error = 1;
            w->step = SAVE_STEP_ERROR;
            break;
        case MC_BUSY:
            break;
        default:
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
                w->msg = AUTOLOAD_LOST_SAVE_MSG;
                break;
            case CARD_ERR_NO_ROOM:
                w->msg = CARD_MSG_NO_ROOM;
                break;
            }
            break;
        }
        w->lastPoll = ps2_v_counter;
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
            gAutosaveOn[0] = 0;
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}

/* 1 when the decide button (PAD_OK) is pressed: the menu buttons in mode 3, otherwise the work's own.
   Both games. */
s32 decide_button_pressed(SaveScreenWork *w) {
    switch (w->mode) {
    case 3:
        if (D_48C020[0] & 0x20) {
            return 1;
        }
        break;
    default:
        if (w->pressed & PAD_OK) {
            return 1;
        }
        break;
    }
    return 0;
}

#ifdef VERSION_F2
s32 get_session_mode_byte(void);
/* File 2's screen 2, saving (case 2 of SaveScreen_RunF2; File 1's is SaveScreen_Saving): checks the card, asks,
   formats as needed, writes and signs the save parts; 0 when it ends.
   File 2 only. */
s32 func_001C4810(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        w->msg = 8;
        if (w->mode == 2 && get_session_mode_byte() == 0) {
            McActSave0Set(w->port, w->buf2, 1);
            start_save_of_file_n(1, 0);
            w->step = 0xA;
        } else {
            McActSave0Set(w->port, w->buf1, 0);
            if (w->mode == 3) {
                w->writeBack = 1;
            } else {
                w->writeBack = 0;
            }
            write_and_sign_save_part(w);
        }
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
            if (w->mode == 3) {
                w->step = 5;
                w->msg = 0x14;
                McActSaveSet(w->port, w->buf1);
            } else {
                McActNewClr();
                w->msg = 0x13;
                if (w->mode == 2 && get_session_mode_byte() == 0 && save_block_has_extra_text(w->buf2) != 0) {
                    register_unique_render_callback_up(draw_save_summary_panel);
                    w->msg = 0x3A;
                }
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
            gOptionsUnsaved[0] = 0;
            if ((w->mode == 3 || w->mode == 2) && get_session_mode_byte() == 0) {
                w->step = 7;
                w->msg = 0x14;
                McActSaveSet(w->port, w->buf1);
                start_save_of_file_n(1, 0);
                w->writeBack = 1;
                write_and_sign_save_part(w);
            }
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
    case 7:
        switch (r = McActResult()) {
        case 0:
            w->msg = 0x15;
            w->step = 6;
            w->error = 0;
            McActNewClr();
            gOptionsUnsaved[0] = 0;
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = 6;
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
    case 0xA:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
        case MC_BROKEN:
        case MC_BAD_SAVE:
        default:
        /* match: one copy, which case 0 jumps back to (written as a fall-through from case 0 the step switch's
           branches all change) */
        write_again:
            w->step = 1;
            w->msg = 8;
            McActSave0Set(w->port, w->buf1, 0);
            w->writeBack = 0;
            write_and_sign_save_part(w);
            w->writeBack = 1;
            write_and_sign_save_part(w);
            w->writeBack = 0;
            break;
        case 0:
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
            if (verify_save_block_84d0(w) < 0) {
                clear_loaded_save();
            }
#else
            verify_save_block_84d0(w);
#endif
            goto write_again;
        case MC_BUSY:
            break;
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
#endif

#ifdef VERSION_F2

/* Loads the flag block from the card and takes its flag sets over.
   File 2 only. */
s32 save_screen_load_flags(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step = 1;
        w->msg = 0x27;
        McActSave0Set(w->port, w->buf2, 1);
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0x28;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
            w->msg = 9;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case 0:
            if (verify_and_restore_flag_block(w) == 0) {
#ifndef VERSION_F2_PAL
                restore_flag_sets_from_save(w);
#endif
                w->msg = 0x42;
            } else {
                w->msg = 0x2A;
                MemcardWork.result = MC_BROKEN;
            }
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = 9;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BUSY:
            break;
        default:
            w->step = SAVE_STEP_ERROR;
            w->error = r & 0xFF;
            switch (w->error) {
            case CARD_ERR_NO_CARD:
                w->msg = 0x29;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = 0x28;
                break;
            }
            break;
        }
        break;
    case SAVE_STEP_ERROR:
        if (w->pressed & 0xFFF0) {
            gAutosaveOn[0] = 0;
            request_card_confirm_sound();
            return 0;
        }
        break;
    }
    return 1;
}

/* Loads the save block from the card, asks, and writes it back.
   File 2 only. */
s32 save_screen_rewrite(SaveScreenWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = SAVE_STEP_ERROR;
            w->error = CARD_ERR_NOTHING_LOADED;
            break;
        }
        w->step = 1;
        w->writeBack = 0;
        w->msg = 8;
        McActSave0Set(w->port, w->buf2, 1);
    case 1:
        switch (r = McActResult()) {
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 0x28;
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
            if (verify_and_restore_save_block(w) == 0) {
                w->msg = 0x2C;
                w->step = 2;
                w->yesNo = 1;
                w->cursor = 1;
                w->wait = 5;
                McActCheckSet();
                w->cardRemoved = 0;
            } else {
                w->msg = 0x2A;
                w->step = SAVE_STEP_ERROR;
                w->error = 1;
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
                w->msg = 0x29;
                break;
            case CARD_ERR_UNFORMATTED:
            case CARD_ERR_NO_ROOM:
            case CARD_ERR_NO_SAVE:
                w->msg = 0x28;
                break;
            }
            break;
        }
        break;
    case 2:
        if (McActConChk(0) == 0) {
            w->yesNo = 0;
            w->cardRemoved = 1;
            w->msg = 0x44;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        }
        if (decide_button_pressed(w)) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 0) {
                w->step = 3;
                w->msg = 0x2B;
                McActSaveSet(w->port, w->buf1);
            } else {
                w->msg = 0x45;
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
            w->msg = 0x15;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        case MC_BROKEN:
        case MC_UNFORMATTED:
            w->msg = 0x16;
            w->step = SAVE_STEP_ERROR;
            w->error = 1;
            break;
        default:
            goto fail;
        case MC_BUSY:
            break;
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
#endif

#ifdef VERSION_F2

/* File 2's form of draw_card_message, for the card screen on show: it also takes the %t mark, and draws every line
   of the text that follows.
   File 2 only. */
void draw_card_screen_message(void) {
    char num[16];
    char *text;
#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)
    char *glyphEnd;
#endif
    s32 y;
    char out[80];
    s32 x;
#ifndef VERSION_F2_PAL
    char *end;
#endif
    char *q;
    s32 more;
    char **line;
    char *p;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    char *name;
#endif
    SaveScreenWork *w = gSaveScreenWorkF2;
    char src[80];
    Options *opt = &gOptions;

    if (w->msg == 0) {
        return;
    }
    line = get_save_screen_text(w->msg);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    set_text_no_shadow(CARD_TEXT_NO_SHADOW);
#endif
    set_font_square_size(0x14);
    set_active_font_packed_rgba(TEXT_WHITE);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    y = w->y;
    x = w->x;
    more = 0;
#else
    y = w->y;
    more = 0;
    x = w->x;
    glyphEnd = num + 2;
#endif
    while ((text = *line++) != NULL) {
        p = src;
        out[0] = 0;
        strcpy(p, text);
        for (;;) {
            if ((q = strstr(p, gCardTagSlot)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->unk3D == 0) {
                    strcpy(num, gCardFullWidthOne);
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
                    num[2] = 0;
#else
                    *glyphEnd = 0;
#endif
                } else {
                    num[0] = '1';
#ifdef VERSION_F2_PAL
                    num[1] = 0;
#else
                    end = num + 1;
                    *end = 0;
#endif
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagClusters)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->unk3D == 0) {
                    copy_three_digit_glyphs(num, w->saveClusters);
#ifdef VERSION_F2_PAL
                    num[6] = 0;
#else
                    end = num + 6;
                    *end = 0;
#endif
                } else {
                    sprintf(num, gCardDecimalFmt, w->saveClusters);
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagPressButton)) != NULL) {
                *q = 0;
                more = 1;
            } else if ((q = strstr(p, gTagTimeF2)) != NULL) {
                *q = 0;
                more = 2;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
            } else {
                /* the name in the save; its 20 bytes do not fit in num */
                name = (char *)w->buf2;
                if ((q = strstr(p, "%l")) == NULL) {
                    break;
                }
                *q = 0;
                strcat(out, p);
                strcat(out, "<C3>");
                p = q + 2;
                memset(num, 0, 12);
                memcpy(num, name + SAVE_NAME, SAVE_NAME_LENGTH);
                strcat(out, num);
                strcat(out, gCardColorWhite);
            }
#else
            } else {
                break;
            }
#endif
        }
        strcat(out, p);
        if (w->mode == 4) {
            draw_tagged_text_front(x, y, out, 0);
        } else {
            draw_color_tagged_text(x, y, out, 0);
        }
        y += 0x16;
    }
    if (more != 0) {
        if (more == 1) {
            line = get_save_screen_text(0x1F);
        } else {
            line = get_save_screen_text(0x49);
        }
        while ((text = *line++) != NULL) {
            if (w->mode == 4) {
                draw_tagged_text_front(x, y, text, 0);
            } else {
                draw_color_tagged_text(x, y, text, 0);
            }
            y += 0x16;
        }
    }
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    set_text_no_shadow(0);
#endif
}
#endif

#ifdef VERSION_F2
/* What the card screen shows about a save: the start of its image, after the 0x10-byte header. */
typedef struct {
    s32 frames;         /* play time, 30 to the second */
    u8 unk4;
    u8 chara;           /* 0x05: index into the character names */
    u8 unk6[4];
    u8 extras;          /* 0x0A: bits 0 and 3 add a line each */
} SaveSummary;

/* The save image as far as the panel reads it. */
typedef struct {
    u8 header[0x10];
    SaveSummary summary;
    u8 unk1C[0x8390 - 0x1C];
    char comment[3][0x80];
} SaveImage;

/* Draws the panel about the save being asked about: who, what it holds, three comment lines and the play time.
   File 2 only. */
void draw_save_summary_panel(void) {
    char time[16];
    s32 hours, minutes, seconds;
    SaveScreenWork *w = gSaveScreenWorkF2;
    char (*comment)[0x80] = ((SaveImage *)w->buf2)->comment;
    char **chara;
    s32 x, y;
    s32 n;
    s32 frames;
    char **extra;
    SaveSummary *s = &((SaveImage *)w->buf2)->summary;
    char **label;

    set_font_square_size(0x14);
    set_active_font_packed_rgba(TEXT_WHITE);
    y = w->y + 0x78;
    x = w->x + 0x28;
    label = get_save_screen_text(0x41);
    chara = get_difficulty_names();
    set_active_font_cursor_xy(x, y);
    draw_text_at_cursor(*label);
    draw_text_at_cursor(chara[s->chara]);
    label++;
    n = 0;
    extra = get_extra_rule_names();
    if (s->extras & 1) {
        y += 0x14;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*label);
        draw_text_at_cursor(extra[2]);
        label++;
        n++;
    }
    if (s->extras & 8) {
        y += 0x14;
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(*label);
        draw_text_at_cursor(extra[3]);
        label++;
        n++;
    }
    label += 2 - n;
    set_active_font_cursor_xy(x, y + 0x14);
    draw_text_at_cursor(*label);
    draw_text_at_cursor(comment[0]);
    label++;
    set_active_font_cursor_xy(x, y + 0x28);
    draw_text_at_cursor(*label);
    draw_text_at_cursor(comment[1]);
    label++;
    set_active_font_cursor_xy(x, y + 0x3C);
    draw_text_at_cursor(*label);
    draw_text_at_cursor(comment[2]);
    frames = s->frames;
    hours = frames / 108000;
    if (hours > 999) {
        minutes = 59;
        hours = 999;
        seconds = minutes;
    } else {
        frames -= hours * 108000;
        minutes = frames / 1800;
        frames -= minutes * 1800;
        seconds = frames / 30;
    }
    label++;
    set_active_font_cursor_xy(x, y + 0x50);
    draw_text_at_cursor(*label);
    sprintf(time, "%d:%02d:%02d", hours, minutes, seconds);
    draw_text_at_cursor(time);
}
#endif

/* File 1's screen 8: asks whether to leave without saving. No opens the save screen again
   (kind 1); Yes ends the screen.
   File 1 only. */
s32 save_screen_ask_quit_unsaved(SaveScreenWork *w) {
    switch (w->step) {
    case 0:
        if (gOptions.inGame == 0) {
            w->msg = CARD_MSG_ASK_QUIT_UNSAVED;
        } else {
            w->msg = CARD_MSG_ASK_QUIT_GAME_UNSAVED;
        }
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
    case 1:
        if (w->pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                func_001C0940(w->mode, 1);
                return 1;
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
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}

/* File 1's screen 9: asks whether to leave without loading. No opens the load screen again
   (kind 2); Yes ends the screen.
   File 1 only. */
s32 save_screen_ask_quit_unloaded(SaveScreenWork *w) {
    switch (w->step) {
    case 0:
        w->msg = CARD_MSG_ASK_QUIT_UNLOADED;
        w->yesNo = 1;
        w->cursor = 1;
        w->wait = 5;
        w->step++;
    case 1:
        if (w->pressed & PAD_OK) {
            request_card_confirm_sound();
            w->yesNo = 0;
            if (w->cursor == 1) {
                func_001C0940(w->mode, 2);
                return 1;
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
    draw_card_message(w);
    draw_yes_no_choice(w);
    return 1;
}

/* The option that chooses full-width digits: the US version looks at the language. */
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
#define CARD_TEXT_JAPANESE unk3D
#else
#define CARD_TEXT_JAPANESE unk3
#endif

/* Draws the current message. "%s" becomes slot 1, "%a" the save's size in clusters, and "%r"
   ends the line with a "press a button" line after the message.
   File 1 only. */
void draw_card_message(SaveScreenWork *w) {
    s32 y;
    char *text;
    s32 x;
    char num[16];
    char *glyphEnd;
    char **line;
    s32 more;
    char *end;
    char *q;
    char out[80];
    Options *opt = &gOptions;
    char src[80];
    char *p;

    if (w->msg == 0) {
        return;
    }
    line = get_card_message_group(w->msg);
    set_font_square_size(0x14);
    set_active_font_packed_rgba(TEXT_WHITE);
    y = w->y;
    more = 0;
    x = w->x;
    glyphEnd = num + 2;
    while ((text = *line++) != NULL) {
        p = src;
        out[0] = 0;
        strcpy(p, text);
        for (;;) {
            if ((q = strstr(p, gCardTagSlot)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->CARD_TEXT_JAPANESE == 0) {
                    strcpy(num, gCardFullWidthOne);
                    *glyphEnd = 0;
                } else {
                    num[0] = '1';
                    end = num + 1;
                    *end = 0;
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagClusters)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gCardColorRed);
                p = q + 2;
                if (opt->CARD_TEXT_JAPANESE == 0) {
                    copy_three_digit_glyphs(num, w->saveClusters);
                    end = num + 6;
                    *end = 0;
                } else {
                    sprintf(num, gCardDecimalFmt, w->saveClusters);
                }
                strcat(out, num);
                strcat(out, gCardColorWhite);
            } else if ((q = strstr(p, gCardTagPressButton)) != NULL) {
                *q = 0;
                more = 1;
            } else {
                break;
            }
        }
        strcat(out, p);
        if (w->mode == 4) {
            draw_tagged_text_front(x, y, out, 0);
        } else {
            draw_color_tagged_text(x, y, out, 0);
        }
        y += 0x16;
    }
    if (more) {
        line = get_card_message_group(CARD_MSG_PRESS_ANY_BUTTON);
        if (w->mode == 4) {
            draw_tagged_text_front(x, y, line[0], 0);
        } else {
            draw_color_tagged_text(x, y, line[0], 0);
        }
    }
}

/* Draws the yes/no choice, the chosen one in red.
   File 1 only. */
void draw_yes_no_choice(SaveScreenWork *w) {
    char **m;

    if (w->yesNo == 0) {
        return;
    }
    m = get_card_message_group(CARD_MSG_MENU_LABELS);
    set_font_square_size(0x14);
#ifdef VERSION_F1_US_200
    if (((u8 *)&gOptions)[3] == 2) {    /* UTF-8 text is on: two plain spaces */
        draw_text_at_cursor("  ");
    } else {
        draw_text_at_cursor("\x81\x40");
    }
#else
    draw_text_at_cursor("\x81\x40");    /* a full-width space */
#endif
    if (w->cursor == 0) {
        set_active_font_packed_rgba(TEXT_RED);
    } else {
        set_active_font_packed_rgba(TEXT_WHITE);
    }
    draw_text_at_cursor(m[4]);
    set_active_font_packed_rgba(TEXT_WHITE);
    draw_text_at_cursor(m[6]);
    if (w->cursor == 1) {
        set_active_font_packed_rgba(TEXT_RED);
    } else {
        set_active_font_packed_rgba(TEXT_WHITE);
    }
    draw_text_at_cursor(m[5]);
}

#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
/* Empties the save read from the card: its first part and the block at 0x8390. */
void clear_loaded_save(void) {
    u8 *save = (u8 *)gSaveScreenWorkF2->buf2;

    memset(save + 0x10, 0, 0x7800);
    memset(save + 0x8390, 0, 0x140);
}

/* Clears the name in the save on the card: reads the save, says so when it holds no name, asks, and writes the save
   back without it.
   US and PAL File 2 only. */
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
#endif

/* Reads the save pack (gSaveIconPackName) into buf, waiting for it, and takes the save's files from it.
   Both games. */
void load_network_card_icon_asset(void *buf) {
    char *name = gSaveIconPackName;
    ADXF adxf;

    while ((adxf = ADXF_Open(name, 0)) == 0) {
    }
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    compute_card_clusters_needed((s32 *)buf);
}

/* Loads file name into buf through ADXF, waiting for it, then takes the save's files from it.
   Both games. */
void read_card_icon_asset(SaveScreenWork *w, s32 buf, char *name) {
    ADXF adxf;

    while ((adxf = ADXF_Open(name, 0)) == 0) {
    }
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), (void *)buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    w->loaded = 1;
    w->saveClusters = compute_card_clusters_needed((s32 *)buf);
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
char gCardTagSlot[16] = {
    37, 115, 0, 0, 0, 0, 0, 0, 60, 67, 50, 62, 0, 0, 0, 0,
};

char gCardFullWidthOne[16] = {
    -126, 80, 0, 0, 0, 0, 0, 0, 60, 67, 55, 62, 0, 0, 0, 0,
};

char gCardTagClusters[16] = {
    37, 97, 0, 0, 0, 0, 0, 0, 37, 100, 0, 0, 0, 0, 0, 0,
};

char gCardTagPressButton[16] = {
    37, 114, 0, 0, 0, 0, 0, 0, 37, 116, 0, 0, 0, 0, 0, 0,
};
#else
char gCardTagSlot[] = "%s";

char gCardColorRed[16] = {
    60, 67, 50, 62, 0, 0, 0, 0, -126, 80, 0, 0, 0, 0, 0, 0,
};

char gCardColorWhite[16] = {
    60, 67, 55, 62, 0, 0, 0, 0, 37, 97, 0, 0, 0, 0, 0, 0,
};

char gCardDecimalFmt[16] = {
    37, 100, 0, 0, 0, 0, 0, 0, 37, 114, 0, 0, 0, 0, 0, 0,
};
#endif
