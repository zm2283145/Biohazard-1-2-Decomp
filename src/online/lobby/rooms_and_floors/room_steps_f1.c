/* FILE 1 ONLY | online > lobby > rooms and floors > room_steps_f1.c */
/* NETWK.BIN, File 1: steps of the room screens (File 2 has the same steps in its room_steps_f2.c, with other data). */
#include "common.h"
#include "capcom/types_4.h"
#include "collection_f2.h"
#include "keyboard_functions.h"
#include "netwk_f2_screens.h"
#include "netwk_message_boxes.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_menus_decls.h"
#include "netwk_ext_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "netwk_ext_decls.h"
#include "lobby_rooms_and_floors_f1_decls.h"
#include "options.h"
#ifdef VERSION_F1_US
#define SavedMember SavedMember_Jp
#define tmp_friend_data tmp_friend_data_Jp
#define D_005FF530 D_005FF530_Jp
#endif
#include "room_steps_f1_decls.h"
#ifdef VERSION_F1_US
#undef SavedMember
#undef tmp_friend_data
#undef D_005FF530
typedef struct { char id[NET_ID_LEN]; char name[0x10]; u8 unk18[0x18]; } SavedMember;
extern SavedMember tmp_friend_data[];
extern SavedMember D_005FF530;
extern u8 gRoomMembers[];
#endif

void cnLBS_Read_RoomMemberList(u8, void (*)());
void Lobby_AskRoomTimeLeft(u16, void (*)());
void LobbyReq_Level2Name(u16, void (*)());
void cnLBS_Read_MatchEntryJoinUser(u16, void (*)());
void cnLBS_Read_RoomJoinInfo(u16, void (*)());

/* Enters the room screen (screen 4) and asks the server for the chosen room's members, its name and three more
   lists.
   File 1 JP/US only.
   File 1 only. */
void Room_EnterScreen(void) {
    s32 id;

    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = 4;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    Lb_mix_init_member();
    NetFront_ResetBackground((u8 *)gNetFront);
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
    D_0062EB7D[0] = 1;
    D_0062EB84[0] = 0x3C;
    D_0062EB88[0] = 0x14;
    D_0062E680[0] = 1;
    gRoomRestTime[0] = 0;
    D_0062EB7F[0] = 0;
    id = gLobbyFloor[0];
    cnLBS_Read_RoomMemberList(id, handle_room_member_slots_answer);
    LobbyReq_Level2Name(id, handle_room_user_count_answer);
    Lobby_AskRoomTimeLeft(id, func_005B3DB0);
    cnLBS_Read_MatchEntryJoinUser(id, handle_match_entry_answer);
    cnLBS_Read_RoomJoinInfo(id, handle_room_join_info_answer);
}

/* Moves to screen part 2 and asks for the room's lists: members, name and two more.
   File 1 JP/US only.
   File 1 only. */
void Room_RequestLists(void) {
    s32 id;

    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep[0] = 2;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
#ifdef VERSION_F1_US
    D_0062EB7D[0] = 1;
    D_0062E680[0] = 1;
    memset(gRoomMembers, 0, 4 * sizeof(NetRoomRec));
    gRoomRestTime[0] = 0;
    D_0062EB84[0] = 0x3C;
    D_0062EB88[0] = 0x14;
    D_0062EB7F[0] = 0;
    id = gLobbyFloor[0];
    Lobby_AskRoomTimeLeft(id, handle_room_count_answer);
    cnLBS_Read_MatchEntryJoinUser(id, MatchEntry_TakeJoinAnswer);
#else
    D_0062EB7D[0] = 1;
    D_0062EB84[0] = 0x3C;
    D_0062EB88[0] = 0x14;
    D_0062E680[0] = 1;
    gRoomRestTime[0] = 0;
    D_0062EB7F[0] = 0;
    id = gLobbyFloor[0];
    cnLBS_Read_RoomMemberList(id, RoomMembers_TakeAllRooms);
    LobbyReq_Level2Name(id, RoomMembers_TakeAnswer);
    Lobby_AskRoomTimeLeft(id, handle_room_count_answer);
    cnLBS_Read_MatchEntryJoinUser(id, MatchEntry_TakeJoinAnswer);
#endif
}

/* Picks the room to enter by itself: a waiting room (state 3) with the chosen scenario's bits whose mark (attribute
   bit 16 or 17) fits options byte 0x11, and where none of the members' 4-bit values in the attribute's low 12 bits
   equals the work's unkC; else an open room (state 1). After a set number of frames without either, gives up.
   File 1 JP/US only.
   File 1 only. */
void QuickEntry_PickRoom(NetFrontWork *w) {
    s32 i;
    s32 j;
    s32 found;
    u32 bits;
    NetPlazaInfo *r;

    D_0062EAFC[0] = 0;
    w->unk456 = 1;
    for (i = 0; i < D_0062DCC2[0]; i++) {
        r = &PlazaInfo[i];
        if (r->status != 3) {
            continue;
        }
        if (gOptions.unkB5 != ((u32)(r->prop & 0xF00000) >> 20)) {
            continue;
        }
        if (r->prop & 0x20000) {
            if (gOptions.unk10[1] != 2) {
                continue;
            }
        } else if ((r->prop & 0x10000) && gOptions.unk10[1] == 2) {
            continue;
        }
        bits = r->prop & 0xFFF;
        /* match: the test reads the count through the table, not through r; with r->joined the count and r swap
           registers */
        for (j = 0, found = 0; j < PlazaInfo[i].joined; j++) {
            if ((bits & 0xF) == w->unkC) {
                found = 1;
                break;
            }
            bits >>= 4;
        }
        if (found) {
            continue;
        }
        gLobbyFloor[0] = r->number;
        w->step2 = 2;
        w->step3 = 0;
        w->unk456 = 0;
        return;
    }
    for (i = 0; i < D_0062DCC2[0]; i++) {
        if (PlazaInfo[i].status == 1) {
            gLobbyFloor[0] = PlazaInfo[i].number;
            w->step2 = 3;
            w->step3 = 0;
            w->unk456 = 0;
            return;
        }
    }
    if (--w->unk970 < 0) {
        w->step2 = 4;
        w->step3 = 0;
        w->step4 = 0;
        w->unk456 = 0;
    }
}

typedef struct {
    s8 screen;                      /* 0x00 */
    s8 step;                        /* 0x01 */
    s8 sub;                         /* 0x02 */
    s8 part;                        /* 0x03 */
    s8 unk4;
    s8 count;                       /* 0x05 */
    s8 cursor;                      /* 0x06 */
    s8 top;                         /* 0x07 */
    u8 unk8[0x10];
    s32 wait;                       /* 0x18 */
} SavedMemberMenu;

/* The delete question of the friend list: asks, removes the friend, saves, and moves the cursor back.
   File 1 JP/US only.
   File 1 only. */
void SavedMembers_StepDelete(u8 *w, SavedMemberMenu *m) {
    s32 r;
    s32 pos;
    s32 next;

    switch (m->sub) {
    case 0:
        m->sub++;
        w[0x43C] = 1;
        m->wait = 0x10;
        create_modal_with_payload(0x3C, &w[0x43C], &tmp_friend_data[m->top + m->cursor]);
        memset(w + F1_US(0xE6C, 0xEB4), 0, sizeof(NetMailLine));
        strncpy((char *)w + F1_US(0xE6D, 0xEB5), tmp_friend_data[m->top + m->cursor].id, NET_ID_LEN);
        strncpy((char *)w + F1_US(0xE75, 0xEC5), tmp_friend_data[m->top + m->cursor].name, 0x10);
        break;
    case 1:
        if (--m->wait <= 0) {
            m->sub++;
        }
        break;
    case 2:
        if (input_cancel_pressed() != 0) {
            request_bank12_sound_by_event(2);
            w[0x456] = 1;
            m->step = 1;
            m->sub = 0;
            m->wait = 6;
            request_modal_close_by_id_or_all_marker(0x3C);
        } else if (input_confirm_pressed() != 0) {
            m->sub++;
            w[0x43F] = 1;
            m->wait = 8;
            request_bank12_sound_by_event(1);
        } else {
            Cursor_NavRepeat((s8 *)&w[0x43C], 1, 3);
        }
        break;
    case 3:
        m->wait--;
        if (m->wait < 0) {
            m->wait = 6;
            request_modal_close_by_id_or_all_marker(0x3C);
            if ((s8)w[0x43C] == 0) {
                m->sub = 4;
            } else {
                m->sub = 6;
                m->part = 2;
                w[0x456] = 1;
            }
        }
        break;
    case 4:
        /* match: the row and the one after it as two locals (in one expression the sum adds the other way) */
        pos = m->top + m->cursor;
        next = pos + 1;
        memcpy(&tmp_friend_data[pos], &tmp_friend_data[next], (0x32 - next) * NET_FRIEND_SIZE);
        memset(&D_005FF530, 0, NET_FRIEND_SIZE);
        m->sub++;
        w[0x456] = 0;
        copy_temp_friends_to_cnfile();
        break;
    case 5:
        switch (m->part) {
        case 0:
            m->part++;
            MatchEntry_Reset(w, m);
        case 1: {
            r = MatchEntry_Cancel(w, m);
            if (r != 0) {
                if (r < 0) {
                    FriendData_CopyToTemp();
                    m->step = 1;
                    m->sub = 0;
                    m->part = 0;
                    w[0x456] = 1;
                } else {
                    m->part++;
                }
            }
            break;
        }
        case 2: {
            if ((r = SaveNetFile_ForLobby()) != 0) {
                MatchEntry_Reset(w, m);
                if (r < 0) {
                    m->part = 10;
                    FriendData_CopyToTemp();
                } else {
                    m->part = 3;
                    restore_friends_from_temp();
                }
            }
            break;
        }
        case 3:
        case 10:
            if (MatchEntry_Enter(w, m) != 0) {
                m->part++;
            }
            break;
        case 4:
            m->sub = 6;
            m->part = 0;
            w[0x456] = 1;
            break;
        case 11:
            m->step = 1;
            m->sub = 0;
            m->part = 0;
            w[0x456] = 1;
            break;
        }
        break;
    case 6:
        switch (m->part) {
        case 0:
            m->part++;
            m->count--;
            if (m->count <= 0) {
                m->count = 0;
                m->top = 0;
                m->cursor = 0;
                w[0x443] = 1;
            } else {
                pos = m->cursor + m->top * 8;
                if (pos < 8) {
                    m->top = 0;
                    if (m->cursor >= m->count) {
                        m->cursor = m->count - 1;
                    }
                } else if (m->count - 8 < pos) {
                    m->top--;
                    if (m->top < 0) {
                        m->top = 0;
                    }
                }
            }
            m->wait = 0x4C;
            create_predefined_modal_text_callback(-0x7D);
            break;
        case 1:
            if (--m->wait <= 0) {
                m->part++;
                m->wait = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            break;
        case 2:
            if (--m->wait <= 0) {
                m->step = 1;
                m->sub = 0;
            }
            break;
        }
        break;
    }
}
