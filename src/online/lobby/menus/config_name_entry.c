/* BOTH GAMES | online > lobby > menus > config_name_entry.c */
/* NETWK.BIN: choosing a saved network configuration and editing its name with the
   soft keyboard. */
#include "common.h"
#include "netwk_ver.h"
#include "menu_ver.h"

/* The widget that runs the name editor. */
typedef struct NameEditor {
    s8 unk0;                    /* 0x00 */
    s8 step;                    /* 0x01: of the screen that owns it */
    s8 part;                    /* 0x02: of that step */
    s8 state;                   /* 0x03: the editor's own */
#ifdef VERSION_F2
    u8 pad4[3];
    s8 slot;                    /* 0x07: which saved configuration */
#else
    u8 pad4[2];
    s8 slot;                    /* 0x06: which saved configuration */
    u8 pad7;
#endif
    u8 pad8[0x18 - 8];
    s32 wait;                   /* 0x18: frames left before it reports done */
} NameEditor;

/* The saved configurations, as far as their names. */
typedef struct ConfigList {
    u8 used;                    /* 0x00: nonzero once a configuration is saved */
    u8 pad1[JP_US(F2_WEST(0x24, 0x44), 0x44) - 1];
    char names[1][0x14];        /* 0x24, US File 1 0x44 */
} ConfigList;

extern ConfigList gLoginUsers;
extern s32 gNetPad[], gNetPadPressed[], gNetPadRepeat[];
void clear_overlay_callback_pool(void);
void create_overlay_layout_lists(s32);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);
void SoftKeyboard_pos_set(f32 x, s16 y);
void SoftKeyboard_set(s32, u8, u16, char *);
s32 SoftKeyboard_move(char *, s32, s32);
void Text_CensorEntry(char *, s32);
void SoftKeyboard_exit(void);

/* The screen under the name editor. */
typedef struct NameScreen {
    u8 pad0[0x43C];
    s8 choice;                  /* 0x43C: 0 the name can be edited */
    u8 pad43D[0x443 - 0x43D];
    s8 unk443;                  /* 0x443 */
} NameScreen;

s32 cursor_nav_byte(s8 *, s32, s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void spawn_menu_widgets_from_table(s32, s32, void *, s32);
void Caption_Spawn(s32, s32, void *);
void request_modal_close_by_id_or_all_marker(s32);
s32 show_notice_then_finish();
char *strcpy(char *, const char *);
extern char D_0062E124[];
s32 run_confirm_choice_box(NameScreen *, NameEditor *, u8, u8);

/* Runs the name editor for one configuration: builds its page, shows the keyboard, stores the accepted name after
   censoring it, and returns 1 two frames later.
   Both games. */
s32 run_configuration_name_editor_then_two_update_finish_delay(NameEditor *w, s32 page) {
    s8 answer;

    switch (w->state) {
    case 0:
        w->state++;
        clear_overlay_callback_pool();
        create_overlay_layout_lists((s8)page);
        spawn_room_header_widget(0x20);
        enable_special_black_overlay_pass();
        break;
    case 1:
        w->state++;
        SoftKeyboard_pos_set(76.0f, 0x118);
        SoftKeyboard_set(1, 0, 0x10, gLoginUsers.names[w->slot]);
        break;
    case 2:
        answer = SoftKeyboard_move(gLoginUsers.names[w->slot], gNetPad[0], gNetPadPressed[0] | gNetPadRepeat[0]);
        switch (answer) {
        case 0:
            break;
#if defined(VERSION_F2) || defined(VERSION_F1_US)
        /* File 2 and US File 1 keep a cancelled name too */
        case 1:
        case -1:
            Text_CensorEntry(gLoginUsers.names[w->slot], 0x14);
            w->state++;
            w->wait = 2;
            SoftKeyboard_exit();
            break;
#else
        case 1:
            Text_CensorEntry(gLoginUsers.names[w->slot], 0x14);
            w->state++;
            w->wait = 2;
        case -1:
            SoftKeyboard_exit();
            break;
#endif
        }
        break;
    case 3:
        if (--w->wait < 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Asks to confirm a configuration (yes or back), then opens its name editor when it can be renamed. Returns 1 when
   the configuration already has a name and is to be used as it is.
   Both games. */
s32 run_named_configuration_confirmation_and_name_edit_candidate(NameScreen *screen, NameEditor *w) {
    switch (w->step) {
    case 0:
        clear_overlay_callback_pool();
        create_overlay_layout_lists(1);
        spawn_room_header_widget(0x20);
        spawn_menu_widgets_from_table(0, 0, &screen->choice, 3);
        enable_special_black_overlay_pass();
        screen->choice = 0;
        w->step++;
        break;
    case 1:
        w->step++;
        break;
    case 2:
        if (cursor_nav_byte(&screen->choice, 1, 2) != 0) {
            break;
        }
        if (input_pressed(PAD_OK)) {
            request_bank12_sound_by_event(1);
            w->step++;
        } else if (input_pressed(PAD_BACK)) {
            request_bank12_sound_by_event(2);
            clear_overlay_callback_pool();
            create_overlay_layout_lists(9);
            spawn_room_header_widget(0x20);
            spawn_menu_widgets_from_table(0xB, 0, &w->slot, 3);
            enable_special_black_overlay_pass();
            Caption_Spawn(2, 1, 0);
            w->unk0 = 1;
            w->step = 0;
        }
        break;
    case 3:
        screen->unk443 = 1;
        request_modal_close_by_id_or_all_marker(0x4C);
        w->step++;
        break;
    case 4:
        w->step++;
        break;
    case 5:
        if (screen->choice == 0) {
            w->step = 6;
            w->part = 0;
            w->state = 0;
        } else {
            w->step = 7;
            w->part = 0;
            w->state = 0;
        }
        break;
    case 6:
        if (w->part == 0) {
            if (gLoginUsers.names[w->slot][0] == 0) {
                w->part++;
                w->state = 0;
            } else {
                return 1;
            }
        } else if (show_notice_then_finish(w)) {
            w->step = 0;
        }
        break;
    case 7:
        if (run_configuration_name_editor_then_two_update_finish_delay(w, 2)) {
            w->step++;
        }
        break;
    case 8:
        if (w->part == 0) {
            if (gLoginUsers.names[w->slot][0] == 0) {
                w->part++;
                w->state = 0;
                clear_overlay_callback_pool();
                enable_special_black_overlay_pass();
            } else {
                w->step = 0;
                w->part = 0;
            }
        } else if (show_notice_then_finish(w)) {
            w->step = 0;
            w->part = 0;
            strcpy(gLoginUsers.names[w->slot], D_0062E124);
        }
        break;
    }
    return 0;
}

/* Names a new configuration from scratch: name it, choose to keep or retype it, and on cancel ask what to do with the
   ones already saved. Returns 1 when the screen is done, else -1.
   Both games. */
s32 run_default_configuration_name_and_confirmation_candidate(NameScreen *screen, NameEditor *w) {
    switch (w->step) {
    case 0:
        w->step++;
        w->state = 0;
        w->part = 0;
        break;
    case 1:
        if (run_configuration_name_editor_then_two_update_finish_delay(w, 0xA)) {
            w->step++;
            w->state = 0;
            w->part = 0;
        }
        break;
    case 2:
        if (w->part == 0) {
            if (gLoginUsers.names[w->slot][0] == 0) {
                if (gLoginUsers.used == 0) {
                    w->part++;
                    w->state = 0;
                    clear_overlay_callback_pool();
                    enable_special_black_overlay_pass();
                    break;
                }
                w->unk0 = 0;
                w->step = 0;
                w->part = 0;
            } else {
                w->step++;
                w->part = 0;
                w->state = 0;
            }
        } else if (show_notice_then_finish(w)) {
            w->step = 0;
            w->part = 0;
        }
        break;
    case 3:
        switch (w->part) {
        case 0:
            w->part++;
            w->state = 0;
            screen->choice = 1;
            clear_overlay_callback_pool();
            create_overlay_layout_lists(3);
            spawn_room_header_widget(0x20);
            spawn_menu_widgets_from_table(0x17, 1, &screen->choice, 2);
            enable_special_black_overlay_pass();
            break;
        case 1:
            if (run_confirm_choice_box(screen, w, 2, gLoginUsers.used ? 0 : 2)) {
                w->part++;
            }
            break;
        case 2:
            switch (screen->choice) {
            case 0:
                w->step = 5;
                w->part = 0;
                strcpy(D_0062E124, gLoginUsers.names[w->slot]);
                break;
            case 1:
            case -1:
                if (gLoginUsers.used == 0) {
                    w->step = 0;
                    w->part = 0;
                } else {
                    w->unk0 = 0;
                    w->step = 0;
                    w->part = 0;
                }
                break;
            }
            break;
        }
        break;
    case 4:
        switch (w->part) {
        case 0:
            w->part++;
            w->state = 0;
            clear_overlay_callback_pool();
            create_overlay_layout_lists(3);
            spawn_room_header_widget(0x20);
            screen->choice = 1;
            spawn_menu_widgets_from_table(0x16, 1, &screen->choice, 2);
            enable_special_black_overlay_pass();
            break;
        case 1:
            if (run_confirm_choice_box(screen, w, 2, gLoginUsers.used ? 0 : 2)) {
                w->part++;
            }
            break;
        case 2:
            {
                /* match: the choice is held in a word and tested again as a signed byte, as the original does */
                s32 choice = screen->choice;

                if (choice == 0) {
                    w->step = 6;
                    w->part = 0;
                    w->state = 0;
                } else if ((s8)choice > 0) {
                    w->part = 3;
                    w->state = 0;
                } else {
                    w->unk0 = 0;
                    w->step = 0;
                }
            }
            break;
        case 3:
            if (run_configuration_name_editor_then_two_update_finish_delay(w, 0xA)) {
                w->part = 0;
                w->state = 0;
            }
            break;
        }
        break;
    case 5:
        if (w->part == 0) {
            if (gLoginUsers.names[w->slot][0] == 0) {
                w->part++;
                w->state = 0;
            } else {
                return 1;
            }
        } else if (show_notice_then_finish(w)) {
            w->step = 4;
            w->part = 0;
        }
        break;
    case 6:
        if (w->part == 0) {
            if (gLoginUsers.names[w->slot][0] == 0) {
                w->part++;
                w->state = 0;
            } else {
                return 1;
            }
        } else if (show_notice_then_finish(w)) {
            w->step = 4;
            w->part = 0;
        }
        break;
    }
    return -1;
}
