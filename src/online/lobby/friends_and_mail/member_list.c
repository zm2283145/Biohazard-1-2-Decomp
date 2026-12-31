/* BOTH GAMES | online > lobby > friends and mail > member_list.c */
/* NETWK.BIN: the chat member list: the people who have spoken in the chat window, each marked as friend or not. */
#include "common.h"
#include "menu_ver.h"
#include "netwk_ver.h"
#include "collection_f2.h"
#include "netwk_f2_screens.h"
#include "sce.h"
#include "member_list_decls.h"

/* The chat window's lines (NetChatLog in netwk_front.h), as this file reads them: the header has the marks signed,
   and the original reads them unsigned. One shape waits for the types job. */
typedef struct {
    char from[50][0x10];            /* 0x000: each line's sender id */
    char name[50][0x11];            /* 0x320: each line's sender name */
    u8 unk672[BY_GAME(0xE80, F2_REG(0xE80, 0x1010, 0x1364)) - 0x672];
    u8 marks[50];                   /* 0xE80 / 0x1010 / 0x1364: the line's mark, 0 for none (drawn by list_line.c) */
} ChatLogSenders;

/* A listed member (0x30 bytes). */

/* The member page's part of the screen's work (File 1 at 0x8D0, File 2 at 0x8F8; File 2 has one byte more before
   the cursor). */
typedef struct {
    s8 step;                        /* 0x00 */
    s8 sub;                         /* 0x01 */
    u8 unk2[3];
    s8 count;                       /* 0x05: the members listed */
#ifdef VERSION_F2
    u8 unk6F2;
#endif
    s8 cursor;                      /* 0x06: the row the cursor is on, of the seven shown */
    s8 top;                         /* 0x07: the first row shown */
    s8 choice;                      /* 0x08: the chosen member's state: 0 not a friend, 1 to add */
    u8 unk9[2];
    s8 unkB;
    u8 unkC[BY_GAME(8, 7)];
    s16 freeFriendRows;             /* 0x14: free rows in the friend list, 0 when it is full */
    u8 unk16[2];
    s32 wait;                       /* 0x18: frames */
} NetMemberPage;

s32 find_first_name_row(void *list, u8 count, char *name);
s32 find_empty_name_slot(void *list, u8 count);
void spawn_friend_list_widgets(u8 *screen);

#pragma push
#pragma optimization_level 4 /* match: the loop only comes out this way at level 4 */
/* Fills the member list with everyone who has a line in the chat window, once each, leaving the player out, then
   draws its rows.
   File 1 JP/US + File 2 only.
   Both games. */
void MemberList_FillFromChat(u8 *screen) {
    s32 i;
    ChatLogSenders *log;
    NetMemberPage *list;
    s32 found;

    clear_overlay_callback_pool();
    memset(screen + BY_GAME(NFU(0x8D0), NF2(0x8F8)), 0, 0x20);
    memset(D_006A72F0, 0, sizeof(D_006A72F0));
    memset(D_006A7330, 0, sizeof(D_006A7330));
    list = (NetMemberPage *)(screen + BY_GAME(NFU(0x8D0), NF2(0x8F8)));
    log = (ChatLogSenders *)(gScreenWorkMem[0] + BY_GAME(0xD7640, F2_WEST(0xC2100, 0xC8000)));
    list->count = 0;
    for (i = 0; i < 50; i++) {
        /* US File 1 and Western File 2 know a friend by the handle, not the id. */
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
#define CHAT_KEY(i) log->name[i]
        if (log->name[i][0] != 0 && FriendList_IsNewName(log->name[i]) != 0) {
#else
#define CHAT_KEY(i) log->from[i]
        if (log->from[i][0] != 0 && log->name[i][0] != 0 && FriendList_IsNewName(log->from[i]) != 0) {
#endif
            strcpy(D_006A7330[list->count].id, log->from[i]);
            strncpy(D_006A7330[list->count].handle, log->name[i], 0x10);
            found = find_first_name_row(tmp_friend_data, 0x32, CHAT_KEY(i));
            if (found == -1) {
                D_006A7330[list->count].state = 0;
            } else if (strncmp((char *)tmp_friend_data + found * NET_FRIEND_SIZE + NET_ID_LEN, log->name[i], 0x10) == 0) {
                D_006A7330[list->count].state = 2;
            } else {
                D_006A7330[list->count].state = 3;
            }
            D_006A72F0[list->count] = log->marks[i];
            list->count++;
        }
    }
    found = find_empty_name_slot(tmp_friend_data, 0x32);
    if (found == -1) {
        list->freeFriendRows = 0;
    } else {
        list->freeFriendRows = 0x32 - found;
    }
    spawn_friend_list_widgets(screen);
}
#pragma pop

/* The member page's steps: the player marks listed members to add as friends (left and right on a row; a full friend
   list refuses), cancel asks whether to add the marked ones, yes puts them into the friend list (a friend met again
   has the meeting counted on one screen), saves the settings file and shows that it is done. Returns 0 when the page
   is over, else -1. File 1 leaves and re-enters the match entry around the save; File 2 updates the friend marks.
   File 1 JP/US + File 2 only.
   Both games. */
s32 MemberPage_AddFriends(u8 *w) {
    s32 i;
    s32 added;
    NetMemberPage *p = (NetMemberPage *)(w + BY_GAME(NFU(0x8D0), NF2(0x8F8)));
    NetMember *m;
    s32 r;

    switch (p->step) {
    case 0:
        switch (p->sub) {
        case 0:
            p->sub++;
            p->cursor = 0;
            p->top = 0;
            p->choice = 0;
            p->unkB = 0;
            break;
        case 1:
            if (p->count != 0) {
                Menu_MoveListCursor(&p->top, &p->cursor, (u8)p->count, 7, BY_GAME(0, 2));
                p->choice = D_006A7330[p->cursor + p->top].state;
                if ((p->choice == 0 || p->choice == 1) && cursor_nav_byte(&p->choice, 1, 1) != 0) {
                    if (p->choice == 0) {
                        D_006A7330[p->cursor + p->top].state = 0;
                        p->freeFriendRows++;
                        request_bank12_sound_by_event(0);
                    } else if ((s8)p->freeFriendRows > 0) {
                        p->freeFriendRows--;
                        D_006A7330[p->cursor + p->top].state = 1;
                        request_bank12_sound_by_event(0);
                    } else {
                        request_bank12_sound_by_event(5);
                    }
                }
            }
            if (input_pressed(BY_GAME(NET_PAD_BACK, F2_WEST(NET_PAD_BACK, PAD_BACK))) != 0) {
                p->step++;
                p->sub = 0;
                request_bank12_sound_by_event(2);
            }
            break;
        }
        break;
    case 1:
        switch (p->sub) {
        case 0:
            switch (classify_pending_names()) {
            case 0:
                p->step = 5;
                p->sub = 0;
                break;
            case 1:
                p->sub++;
                w[0x43C] = 1;
                p->wait = 0x10;
                create_modal_with_choice_cursor(3, &w[0x43C], 1);
                break;
            case 2:
                p->step = 2;
                p->sub = 0;
                break;
            }
            break;
        case 1:
            p->wait--;
            if (p->wait < 0) {
                p->sub++;
            }
            break;
        case 2:
            cursor_nav_byte(&w[0x43C], 1, 3);
            if (input_pressed(BY_GAME(NET_PAD_OK, F2_WEST(NET_PAD_OK, PAD_OK))) != 0) {
                p->sub++;
                w[0x43F] = 1;
                p->wait = 8;
                request_bank12_sound_by_event(1);
            } else if (input_pressed(BY_GAME(NET_PAD_BACK, F2_WEST(NET_PAD_BACK, PAD_BACK))) != 0) {
                request_bank12_sound_by_event(2);
                p->step = 0;
                p->sub = 0;
                request_modal_close_by_id_or_all_marker(3);
            }
            break;
        case 3:
            p->wait--;
            if (p->wait < 0) {
                p->sub++;
                w[0x43F] = 0;
                p->wait = 6;
                request_modal_close_by_id_or_all_marker(3);
            }
            break;
        case 4:
            p->wait--;
            if (p->wait < 0) {
                if ((s8)w[0x43C] == 0) {
                    p->step++;
                    p->sub = 0;
                } else {
                    p->step = 0;
                    p->sub = 0;
                }
            }
            break;
        }
        break;
    case 2:
        added = 0;
        for (i = 0; i < p->count; i++) {
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
            char *handle;

            m = &D_006A7330[i];
            if (m->state != 0 && FriendList_PutName(tmp_friend_data, m->id, handle = m->handle) != -1) {
                added = 1;
                if ((s8)w[0] == BY_GAME(0xE, 0xC)) {
                    FriendList_CountName(tmp_friend_data, handle);
                }
            }
#else
            m = &D_006A7330[i];
            if (m->state != 0 && FriendList_PutName(tmp_friend_data, m->id, m->handle) != -1) {
                added = 1;
                if ((s8)w[0] == BY_GAME(0xE, 0xC)) {
                    FriendList_CountName(tmp_friend_data, m->id);
                }
            }
#endif
        }
        if (added != 0) {
            p->step = 3;
            p->sub = 0;
            w[BY_GAME(0x456, 0x45A)] = 0;
            copy_temp_friends_to_cnfile();
        } else {
            p->step = 5;
        }
        break;
    case 3:
        switch (p->sub) {
#ifdef VERSION_F2
        case 0:
            p->sub++;
        case 1:
            p->sub++;
            break;
#else
        case 0:
            MatchEntry_Reset(w, p);
            p->sub++;
        case 1:
            r = MatchEntry_Cancel(w, p);
            if (r != 0) {
                if (r < 0) {
                    FriendData_CopyToTemp();
                    p->step = 5;
                    p->sub = 0;
                    w[0x456] = 1;
                } else {
                    p->sub++;
                }
            }
            break;
#endif
        case 2:
            if ((r = SaveNetFile_ForLobby()) != 0) {
                p->sub++;
#ifndef VERSION_F2
                MatchEntry_Reset(w, p);
#endif
                if (r < 0) {
                    FriendData_CopyToTemp();
                } else {
                    restore_friends_from_temp();
                }
            }
            break;
        case 3:
#ifdef VERSION_F2
            p->step = 5;
            p->sub = 0;
            w[0x45A] = 1;
            FriendMarks_Update(tmp_friend_data);
#else
            if (MatchEntry_Enter(w, p) != 0) {
                p->step = 5;
                p->sub = 0;
                w[0x456] = 1;
            }
#endif
            break;
        }
        break;
    case 4:
        switch (p->sub) {
        case 0:
            p->sub++;
            p->wait = 0x4C;
            create_predefined_modal_text_callback(0x75);
            break;
        case 1:
            p->wait--;
            if (p->wait < 0) {
                p->sub++;
                p->wait = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            break;
        case 2:
            p->wait--;
            if (p->wait < 0) {
                p->step = 5;
                p->sub = 0;
            }
            break;
        }
        break;
    case 5:
        w[BY_GAME(0x456, 0x45A)] = 1;
        return 0;
    }
    return -1;
}
