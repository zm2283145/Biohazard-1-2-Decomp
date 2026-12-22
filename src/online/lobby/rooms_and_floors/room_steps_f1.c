/* FILE 1 ONLY | online > lobby > rooms and floors > room_steps_f1.c */
/* NETWK.BIN, File 1: steps of the room screens (File 2 has the same steps in its room_steps_f2.c, with other data). */
#include "common.h"
#include "capcom/types_4.h"

extern s32 D_0062EB84[], D_0062EB88[], D_0062EB80[];
extern u8 D_0062EB7D[], D_0062EB7F[];
extern s8 D_0062E680[];
void handle_room_member_slots_answer();
void func_005D3210();
void func_005D32A0();
void handle_room_count_answer();
void func_005D3380();
void Lb_mix_init_member(void);
void NetFront_ResetBackground(u8 *);
extern s8 gNetFront[], gNetFrontStep[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern u8 gLobbyFloor[];
void cnLBS_Read_RoomMemberList(u8, void (*)());
extern u16 D_0062E682[], D_0062E684[];
void func_005B3DB0();
void handle_room_user_count_answer();
void handle_match_entry_answer();
void handle_room_join_info_answer();
void Lobby_AskRoomTimeLeft(u16, void (*)());
void LobbyReq_Level2Name(u16, void (*)());
void cnLBS_Read_MatchEntryJoinUser(u16, void (*)());
void cnLBS_Read_RoomJoinInfo(u16, void (*)());

/* Enters the room screen (screen 4) and asks the server for the chosen room's members, its name and three more
   lists.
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
    D_0062EB80[0] = 0;
    D_0062EB7F[0] = 0;
    id = gLobbyFloor[0];
    cnLBS_Read_RoomMemberList(id, handle_room_member_slots_answer);
    LobbyReq_Level2Name(id, handle_room_user_count_answer);
    Lobby_AskRoomTimeLeft(id, func_005B3DB0);
    cnLBS_Read_MatchEntryJoinUser(id, handle_match_entry_answer);
    cnLBS_Read_RoomJoinInfo(id, handle_room_join_info_answer);
}

/* Moves to screen part 2 and asks for the room's lists: members, name and two more.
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
    D_0062EB7D[0] = 1;
    D_0062EB84[0] = 0x3C;
    D_0062EB88[0] = 0x14;
    D_0062E680[0] = 1;
    D_0062EB80[0] = 0;
    D_0062EB7F[0] = 0;
    id = gLobbyFloor[0];
    cnLBS_Read_RoomMemberList(id, func_005D3210);
    LobbyReq_Level2Name(id, func_005D32A0);
    Lobby_AskRoomTimeLeft(id, handle_room_count_answer);
    cnLBS_Read_MatchEntryJoinUser(id, func_005D3380);
}

typedef struct RoomSlot {
    u16 id;
    u16 count;
    u8 pad4[10];
    u8 state;
    u8 padf[5];
    u32 flags;
    u8 pad18[0x15C - 0x18];
} RoomSlot;

typedef struct RoomStepWork {
    u8 pad0[0xC];
    s16 wanted;
    u8 padE;
    s8 step;
    s8 sub;
    s8 sub2;
    u8 pad12[0x456 - 0x12];
    s8 searching;
    u8 pad457[0x970 - 0x457];
    s32 retries;
} RoomStepWork;

extern RoomSlot PlazaInfo[];
extern u16 D_0062DCC2[];
extern s32 D_0062EAFC[];
extern u8 D_00306645[];
extern u8 D_003065A1[];

/* Picks the first open room that suits the player and moves to the next step; with none, counts down the retries.
   File 1 only. */
void QuickEntry_PickRoom(RoomStepWork *w);
#ifdef NON_MATCHING   /* same instructions and control flow; 13 of 112 words differ, only registers (the original keeps the record count in s0 and the record pointer in t9) */
void QuickEntry_PickRoom(RoomStepWork *w) {
    s32 i;
    s32 j;
    s32 found;
    u32 bits;
    RoomSlot *r;

    D_0062EAFC[0] = 0;
    w->searching = 1;
    for (i = 0; i < D_0062DCC2[0]; i++) {
        r = &PlazaInfo[i];
        if (r->state != 3) continue;
        if (D_00306645[0] != ((r->flags & 0xF00000) >> 20)) continue;
        if (r->flags & 0x20000) {
            if (D_003065A1[0] != 2) continue;
        } else if ((r->flags & 0x10000) && D_003065A1[0] == 2) {
            continue;
        }
        bits = r->flags & 0xFFF;
        for (j = 0, found = 0; j < r->count; j++) {
            if ((bits & 0xF) == w->wanted) {
                found = 1;
                break;
            }
            bits >>= 4;
        }
        if (found) continue;
        gLobbyFloor[0] = r->id;
        w->step = 2;
        w->sub = 0;
        w->searching = 0;
        return;
    }
    for (i = 0; i < D_0062DCC2[0]; i++) {
        r = &PlazaInfo[i];
        if (r->state == 1) {
            gLobbyFloor[0] = r->id;
            w->step = 3;
            w->sub = 0;
            w->searching = 0;
            return;
        }
    }
    if (--w->retries < 0) {
        w->step = 4;
        w->sub = 0;
        w->sub2 = 0;
        w->searching = 0;
    }
}
#endif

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

typedef struct {
    char id[8];
    char name[0x10];
    u8 unk18[0x18];
} SavedMember;

extern SavedMember tmp_friend_data[];
extern SavedMember D_005FF530;
void *memset(void *, s32, u32);
void *memcpy(void *, const void *, u32);
void *strncpy(void *dst, const void *src, u32 n);
void create_modal_with_payload(s32, u8 *, SavedMember *);
void create_predefined_modal_text_callback(s32);
void request_modal_close_by_id_or_all_marker(s32);
void request_bank12_sound_by_event(s32);
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
void func_00543610(u8 *, s32, s32);
void copy_temp_friends_to_cnfile();
void restore_friends_from_temp();
void FriendData_CopyToTemp();
s32 save_net_settings_lobby_screen();
void MatchEntry_Reset();
s32 MatchEntry_Cancel(u8 *, SavedMemberMenu *);
s32 MatchEntry_Enter(u8 *, SavedMemberMenu *);
void SavedMembers_StepDelete(u8 *w, SavedMemberMenu *m);
#ifdef NON_MATCHING   /* 1 word: the sum of top and cursor adds in the other order */
/* The delete question of the friend list: asks, removes the friend, saves, and moves the cursor back.
   File 1 only. */
void SavedMembers_StepDelete(u8 *w, SavedMemberMenu *m) {
    s32 r;
    s32 pos;

    switch (m->sub) {
    case 0:
        m->sub++;
        w[0x43C] = 1;
        m->wait = 0x10;
        create_modal_with_payload(0x3C, w + 0x43C, &tmp_friend_data[m->top + m->cursor]);
        memset(w + 0xE6C, 0, 0x9D);
        strncpy((char *)w + 0xE6D, tmp_friend_data[m->top + m->cursor].id, 8);
        strncpy((char *)w + 0xE75, tmp_friend_data[m->top + m->cursor].name, 0x10);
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
            func_00543610(w + 0x43C, 1, 3);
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
        memcpy(&tmp_friend_data[m->top + m->cursor], &tmp_friend_data[m->top + m->cursor + 1],
               (0x32 - (m->cursor + m->top + 1)) * 0x30);
        memset(&D_005FF530, 0, 0x30);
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
            if ((r = save_net_settings_lobby_screen()) != 0) {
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
#endif
