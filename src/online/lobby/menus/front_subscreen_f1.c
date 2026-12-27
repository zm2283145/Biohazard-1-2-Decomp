// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | online > lobby > menus > front_subscreen_f1.c */
/* NETWK.BIN: a step of the front end that runs the sub-screen at unk8D0 (the mail list, func_005A9A20) and leaves it
   when it asks to go back. */
#include "common.h"
#include "netwk_front.h"
#include "netwk_ver.h"

/* What a list of names is searched by for a mail's sender: the id; in US File 1 the field after its 0x10-byte id. */
#define MAIL_KEY(l) F1_US((l).id, (l).name)
#include "collection_f2.h"
#include "member_list_decls.h"
#include "online_lobby_menus_f1_decls.h"
#include "netwk_ext_decls.h"

/* Runs the sub-screen at unk8D0: clears its work and starts it, then steps it; when it returns -2 the front end goes
   back to step 0 (from mode 4, to sub-step 6).
   File 1 JP/US only.
   File 1 only. */
/* match: this unit's switch indexes with addi, which mwcc 3.0.3-020716 emits and the default 3.0b52 does not. */
void func_005A9930(NetFrontWork *w) {
    switch (w->step) {
    case 0:
        w->step = 1;
        memset(w->unk8D0, 0, 0x20);
        func_005A9A20(w, w->unk8D0);
        break;
    case 1:
        switch (func_005A9A20(w, w->unk8D0)) {
        case -2:
            w->unk456 = 1;
            w->unk1 = 0;
            if (w->unk0 == 4) {
                w->step = 0;
                w->step2 = 6;
                w->step3 = 0;
                w->step4 = 0;
            } else {
                w->step = 0;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
            }
            break;
        case -1:
        case 0:
        case 1:
        case 2:
        case 3:
            break;
        }
        break;
    case 2:
        break;
    }
}

/* The mail sub-screen, a step a frame; returns -2 when the player leaves it, else -1. Step 1 is the list of mails,
   step 3 the opened mail's menu (reply, add the sender to the friends, block the sender), step 5 the reply (the
   soft keyboard, the question before sending, the sending and its answer), step 6 adding the sender to the block
   list, step 7 adding the sender to the friends and saving the network file. Steps 2 and 4 wait for a choice to
   be confirmed.
   File 1 JP/US only.
   File 1 only. */
/* match: MatchEntry_Cancel and MatchEntry_Enter are called with the front work and this screen's work, as
   member_list.c calls them */
s32 func_005A9A20(NetFrontWork *w, u8 *sub) {
    MailSubStep *m = (MailSubStep *)sub;
    NetMailView *v = (NetMailView *)w;
    u8 n;
    s32 row;
    s32 res;
    s32 saved;

    switch (m->step) {
    case 0:
        m->step++;
        m->cur7 = 0;
        m->cur8 = 0;
        m->unkB = 0;
        m->unkC = 0;
        m->unkD = 0;
        FriendData_CopyToTemp();
        Screen_BuildKindWidgets(0);
        alloc_message_browser_text_cb(0);
        break;
    case 1:
        n = v->count;
        if (n) {
            cursor_nav_byte(&m->pick, (u8)(n - 1), 2);
            if (input_pressed(NET_PAD_OK) != 0) {
                if (v->count == m->pick) {
                    request_bank12_sound_by_event(1);
                    return -2;
                }
                m->step++;
                m->unkB = 1;
                m->timer = 8;
                request_bank12_sound_by_event(1);
                v->open = v->line[m->pick];
                v->line[m->pick].unread = 0;
                break;
            }
        } else if (input_pressed(NET_PAD_OK) != 0) {
            request_bank12_sound_by_event(2);
            return -2;
        }
        if (input_pressed(NET_PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            return -2;
        }
        break;
    case 2:
        m->timer--;
        if (m->timer < 0) {
            m->step++;
            m->unkB = 0;
            Screen_BuildKindWidgets(1);
            alloc_message_browser_text_cb(1);
            m->cur7 = 1;
            spawn_menu_widgets_from_table(9, 1, &m->cur7, 3);
        }
        break;
    case 3:
        Cursor_NavRepeatKeyboard(&m->cur7, 2, 3);
        if (input_confirm_pressed() != 0) {
            m->step++;
            m->unkB = 1;
            m->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            request_bank12_sound_by_event(2);
            m->step = 0;
            m->sub1 = 0;
        }
        break;
    case 4:
        m->timer--;
        if (m->timer < 0) {
            m->unkB = 0;
            switch (m->cur7) {
            case 1:
                memset(&v->sent, 0, sizeof(NetMailLine));
                strcpy(v->sent.id, v->open.id);
                strcpy(v->sent.name, v->open.name);
                m->step = 5;
                m->sub1 = 0;
                break;
            case 2:
                m->step = 6;
                m->sub1 = 0;
                break;
            case 0:
                m->step = 7;
                m->sub1 = 0;
                break;
            }
        }
        break;
    case 5:
        switch (m->sub1) {
        case 0:
            m->sub1++;
            m->cur8 = 1;
            Screen_BuildKindWidgets(1);
            alloc_message_browser_text_cb(2);
            spawn_menu_widgets_from_table(0xF, 1, &m->cur8, 3);
            break;
        case 1:
            Cursor_NavRepeatKeyboard(&m->cur8, 2, 3);
            if (input_pressed(NET_PAD_OK) != 0) {
                m->sub1 = 3;
                m->unkB = 1;
                m->timer = 8;
                request_bank12_sound_by_event(1);
            } else if ((input_cancel_pressed() != 0) && (m->cur8 != 2)) {
                request_bank12_sound_by_event(2);
                m->cur8 = 2;
            }
            break;
        case 2:
            switch ((s8)SoftKeyboard_move(v->sent.text, D_0062DCD0[0], gNetPadPressed[0] | gNetPadRepeat[0])) {
            case 0:
                break;
            case 1:
            case -1:
                m->sub1 = 1;
                SoftKeyboard_exit();
                request_bank12_sound_by_event(1);
                break;
            }
            break;
        case 3:
            m->timer--;
            if (m->timer < 0) {
                m->unkB = 0;
                switch (m->cur8) {
                case 0:
                    m->sub1 = 9;
                    m->sub2 = 0;
                    break;
                case 1:
                    m->sub1 = 2;
                    SoftKeyboard_pos_set(76.0f, 0x118);
                    SoftKeyboard_set(0, 0, 0x60, v->sent.text);
                    break;
                case 2:
                    m->step = 0;
                    m->sub1 = 0;
                    break;
                }
            }
            break;
        case 4:
            m->timer--;
            if (m->timer < 0) {
                m->sub1++;
            }
            break;
        case 5:
            switch (w->unkFA7) {
            case 0:
                break;
            case 1:
                m->sub1 = 6;
                m->timer = 6;
                request_modal_close_by_id_or_all_marker(0x5C);
                break;
            case 2:
                m->sub1 = 7;
                m->timer = 6;
                request_modal_close_by_id_or_all_marker(0x5C);
                break;
            }
            break;
        case 6:
            m->timer--;
            if (m->timer < 0) {
                m->sub1 = 8;
                m->timer = 0x88;
                create_modal_for_tagged_text(0x14, w->unk5C8);
            }
            break;
        case 7:
            m->timer--;
            if (m->timer < 0) {
                m->sub1++;
                m->timer = 0x88;
                create_predefined_modal_text_callback(0x73);
            }
            break;
        case 8:
            m->timer--;
            if (m->timer < 0) {
                m->step = 0;
                m->sub1 = 0;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            break;
        case 9:
            switch (m->sub2) {
            case 0:
                m->sub2++;
                w->unk43C = 1;
                w->unk43F = 0;
                m->timer = 0x10;
                create_modal_with_choice_cursor(-0x7A, &w->unk43C);
                break;
            case 1:
                m->timer--;
                if (m->timer < 0) {
                    m->sub2++;
                }
                break;
            case 2:
                if (input_pressed(0x40004) != 0 || gNetUsbKey[0] == 0x50 ||
                    (gNetUsbKey[0] == 0x2B && (gNetUsbMods[0] & 0x22))) {
                    if (w->unk43C != 0) {
                        request_bank12_sound_by_event(0);
                    }
                    w->unk43C = 0;
                } else if (input_pressed(0x80008) != 0 || gNetUsbKey[0] == 0x4F || gNetUsbKey[0] == 0x2B) {
                    if (w->unk43C == 0) {
                        request_bank12_sound_by_event(0);
                    }
                    w->unk43C = 1;
                } else if (input_confirm_pressed() != 0) {
                    m->sub2++;
                    w->unk43F = 1;
                    m->timer = 8;
                    request_bank12_sound_by_event(1);
                } else if (input_cancel_pressed() != 0) {
                    m->sub1 = 1;
                    m->sub2 = 0;
                    request_bank12_sound_by_event(2);
                    request_modal_close_by_id_or_all_marker(0x4C);
                }
                break;
            case 3:
                m->timer--;
                if (m->timer < 0) {
                    m->sub2++;
                    w->unk43F = 0;
                    m->timer = 6;
                    request_modal_close_by_id_or_all_marker(0x4C);
                }
                break;
            case 4:
                m->timer--;
                if (m->timer < 0) {
                    if (w->unk43C != 0) {
                        m->sub1 = 1;
                        m->sub2 = 0;
                    } else {
                        m->sub2++;
                        m->timer = 0x4C;
                        create_predefined_modal_text_callback(0x5C);
                    }
                }
                break;
            case 5:
                m->timer--;
                if (m->timer <= 0) {
                    m->sub2++;
                    UserSearch_SendMessage(w);
                }
                break;
            case 6:
                switch ((s8)MemberRequest_GetResult(0)) {
                case 0:
                    break;
                case 1:
                    m->sub2 = 7;
                    m->timer = 6;
                    request_modal_close_by_id_or_all_marker(0x4C);
                    break;
                case 2:
                    m->sub2 = 8;
                    m->timer = 6;
                    request_modal_close_by_id_or_all_marker(0x4C);
                    break;
                }
                break;
            case 7:
                m->timer--;
                if (m->timer <= 0) {
                    m->sub2 = 9;
                    m->timer = 0x4C;
                    create_modal_for_tagged_text(0x14, w->unk5C8);
                }
                break;
            case 8:
                m->timer--;
                if (m->timer <= 0) {
                    m->sub2++;
                    m->timer = 0x4C;
                    create_predefined_modal_text_callback(0x73);
                }
                break;
            case 9:
                m->timer--;
                if (m->timer <= 0) {
                    m->sub2++;
                    m->timer = 6;
                    request_modal_close_by_id_or_all_marker(0x4C);
                }
                break;
            case 10:
                m->timer--;
                if (m->timer <= 0) {
                    m->sub1 = 1;
                    m->sub2 = 0;
                }
                break;
            }
            break;
        }
        break;
    case 6:
        switch (m->sub1) {
        case 0:
            m->sub1++;
            if (find_first_name_row((NetListName *)D_8B5440, 0x1E, MAIL_KEY(v->open)) != -1) {
                m->sub1 = 7;
                m->timer = 0x13C;
                create_predefined_modal_text_callback(5);
            }
            break;
        case 1:
            m->sub1++;
            m->curA = 1;
            m->timer = 0x10;
            create_modal_with_choice_cursor(0x5D, &m->curA);
            break;
        case 2:
            m->timer--;
            if (m->timer < 0) {
                m->sub1++;
            }
            break;
        case 3:
            Cursor_NavRepeat(&m->curA, 1, 3);
            if (input_confirm_pressed() != 0) {
                w->unk43F = 1;
                m->sub1++;
                m->timer = 8;
                request_bank12_sound_by_event(1);
            } else if (input_cancel_pressed() != 0) {
                request_bank12_sound_by_event(2);
                m->step = 3;
                m->sub1 = 0;
                request_modal_close_by_id_or_all_marker(0x5D);
            }
            break;
        case 4:
            m->timer--;
            if (m->timer < 0) {
                if (m->curA == 0) {
                    m->sub1 = 5;
                    m->timer = 6;
                    request_modal_close_by_id_or_all_marker(0x5D);
                    if (add_name_to_first_free_slot((char (*)[NET_FRIEND_SIZE])D_8B5440, v->open.id) != 0) {
                        m->sub1 = 6;
                    }
                } else {
                    m->step = 3;
                    m->sub1 = 0;
                    request_modal_close_by_id_or_all_marker(0x5D);
                }
            }
            break;
        case 5:
            m->timer--;
            if (m->timer == 0) {
                m->sub1 = 7;
                m->timer = 0x13C;
                create_predefined_modal_text_callback(0x5E);
            }
            break;
        case 6:
            m->timer--;
            if (m->timer == 0) {
                m->sub1++;
                m->timer = 0x13C;
                create_predefined_modal_text_callback(0x63);
            }
            break;
        case 7:
            m->timer--;
            if ((m->timer < 0) || ((m->timer < 0xB4) && (input_pressed(0x30) != 0))) {
                m->step = 3;
                m->sub1 = 0;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            break;
        }
        break;
    case 7:
        switch (m->sub1) {
        case 0:
            m->sub1++;
            row = find_first_name_row((NetListName *)tmp_friend_data, 0x32, MAIL_KEY(v->open));
            if ((row != -1) && (strncmp((char *)tmp_friend_data + row * NET_FRIEND_SIZE + NET_ID_LEN, v->open.name, 0x10) == 0)) {
                m->sub1 = 9;
                m->timer = 0x88;
                create_predefined_modal_text_callback(5);
            }
            break;
        case 1:
            m->sub1++;
            w->unk43C = 1;
            m->timer = 0x10;
            create_modal_with_choice_cursor(0x20, &w->unk43C);
            break;
        case 2:
            m->timer--;
            if (m->timer == 0) {
                m->sub1++;
            }
            break;
        case 3:
            Cursor_NavRepeat(&w->unk43C, 1, 3);
            if (input_confirm_pressed() != 0) {
                m->sub1++;
                w->unk43F = 1;
                m->timer = 8;
                request_bank12_sound_by_event(1);
            } else if (input_cancel_pressed() != 0) {
                m->step = 3;
                m->sub1 = 0;
                request_bank12_sound_by_event(2);
                request_modal_close_by_id_or_all_marker(0x20);
            }
            break;
        case 4:
            m->timer--;
            if (m->timer < 0) {
                request_modal_close_by_id_or_all_marker(0x20);
                if (w->unk43C == 0) {
                    m->sub1++;
                    m->timer = 0x10;
                } else {
                    m->step = 3;
                    m->sub1 = 0;
                }
            }
            break;
        case 5:
                        if (--m->timer <= 0) {
                m->sub1++;
                if (FriendList_PutName(tmp_friend_data, v->open.id, v->open.name) == -1) {
                    m->sub1 = 9;
                    m->timer = 0x88;
                    create_predefined_modal_text_callback(0x16);
                }
            }
            break;
        case 6:
            m->sub1++;
            m->sub2 = 0;
            copy_temp_friends_to_cnfile();
            MatchEntry_Reset(w, sub);
            break;
        case 7:
            switch (m->sub2) {
            case 0:
                res = MatchEntry_Cancel(w, sub);
                if (res != 0) {
                    if (res < 0) {
                        FriendData_CopyToTemp();
                        m->step = 3;
                        m->sub1 = 0;
                        m->sub2 = 0;
                        w->unk456 = 1;
                    } else {
                        m->sub2++;
                    }
                }
                break;
            case 1:
                if ((saved = SaveNetFile_ForLobby()) != 0) {
                    MatchEntry_Reset(w, sub);
                    if (saved < 0) {
                        FriendData_CopyToTemp();
                        m->sub2 = 0xA;
                    } else {
                        restore_friends_from_temp();
                        m->sub2 = 2;
                    }
                }
                break;
            case 2:
            case 10:
                if (MatchEntry_Enter(w, sub) != 0) {
                    m->sub2++;
                }
                break;
            case 3:
                m->sub1 = 8;
                m->sub2 = 0;
                w->unk456 = 1;
                break;
            case 11:
                m->step = 3;
                m->sub1 = 0;
                m->sub2 = 0;
                w->unk456 = 1;
                break;
            }
            break;
        case 8:
            m->sub1++;
            m->timer = 0x88;
            create_predefined_modal_text_callback(0x15);
            break;
        case 9:
                        if (--m->timer <= 0) {
                m->sub1++;
                m->sub2 = 0;
                m->timer = 0x10;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            break;
        case 10:
                        if (--m->timer <= 0) {
                m->step = 3;
                m->sub1 = 0;
                m->sub2 = 0;
                w->unk456 = 1;
                break;
            }
            break;
        }
        break;
    }
    return -1;
}
