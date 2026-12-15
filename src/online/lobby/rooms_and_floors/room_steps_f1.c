/* FILE 1 ONLY | online > lobby > rooms and floors > room_steps_f1.c */
/* NETWK.BIN, File 1: steps of the room screens (File 2 has the same steps in its room_steps_f2.c, with other data). */
#include "common.h"
#include "capcom/types_4.h"

extern s32 D_0062EB84[], D_0062EB88[], D_0062EB80[];
extern u8 D_0062EB7D[], D_0062EB7F[];
extern s8 D_0062E680[];
void func_005B3C00();
void func_005D3210();
void func_005D32A0();
void func_005D3320();
void func_005D3380();
void Lb_mix_init_member(void);
void func_00542840(u8 *);
extern s8 D_0062E230[], D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern u8 D_0062DCC0[];
void cnLBS_Read_RoomMemberList(u8, void (*)());
extern u16 D_0062E682[], D_0062E684[];
void func_005B3DB0();
void func_005B3D30();
void func_005B3E10();
void func_005B3F00();
void func_0055C6A0(u16, void (*)());
void LobbyReq_Level2Name(u16, void (*)());
void func_0055F0E0(u16, void (*)());
void func_0055AB90(u16, void (*)());

/* Enters the room screen (screen 4) and asks the server for the chosen room's members, its name and three more
   lists. */
void Room_EnterScreen(void) {
    s32 id;

    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 4;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    Lb_mix_init_member();
    func_00542840((u8 *)D_0062E230);
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
    D_0062EB7D[0] = 1;
    D_0062EB84[0] = 0x3C;
    D_0062EB88[0] = 0x14;
    D_0062E680[0] = 1;
    D_0062EB80[0] = 0;
    D_0062EB7F[0] = 0;
    id = D_0062DCC0[0];
    cnLBS_Read_RoomMemberList(id, func_005B3C00);
    LobbyReq_Level2Name(id, func_005B3D30);
    func_0055C6A0(id, func_005B3DB0);
    func_0055F0E0(id, func_005B3E10);
    func_0055AB90(id, func_005B3F00);
}

/* Moves to screen part 2 and asks for the room's lists: members, name and two more. */
void Room_RequestLists(void) {
    s32 id;

    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E23E[0] = 2;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
    D_0062EB7D[0] = 1;
    D_0062EB84[0] = 0x3C;
    D_0062EB88[0] = 0x14;
    D_0062E680[0] = 1;
    D_0062EB80[0] = 0;
    D_0062EB7F[0] = 0;
    id = D_0062DCC0[0];
    cnLBS_Read_RoomMemberList(id, func_005D3210);
    LobbyReq_Level2Name(id, func_005D32A0);
    func_0055C6A0(id, func_005D3320);
    func_0055F0E0(id, func_005D3380);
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

/* Picks the first open room that suits the player and moves to the next step; with none, counts down the retries. */
void QuickEntry_PickRoom(RoomStepWork *w);
#ifdef NON_MATCHING   /* same instructions and control flow; 15 of 112 words differ, only registers (the loop pointer, flags, bit mask and counters sit in other registers) */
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
        found = 0;
        for (j = 0; j < r->count; j++) {
            if ((bits & 0xF) == w->wanted) {
                found = 1;
                break;
            }
            bits >>= 4;
        }
        if (found) continue;
        D_0062DCC0[0] = r->id;
        w->step = 2;
        w->sub = 0;
        w->searching = 0;
        return;
    }
    for (i = 0; i < D_0062DCC2[0]; i++) {
        r = &PlazaInfo[i];
        if (r->state == 1) {
            D_0062DCC0[0] = r->id;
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
char *strncpy(char *, const char *, u32);
void create_modal_with_payload(s32, u8 *, SavedMember *);
void create_predefined_modal_text_callback(s32);
void request_modal_close_by_id_or_all_marker(s32);
void request_bank12_sound_by_event(s32);
s32 input_pressed_L(void);
s32 input_pressed_R(void);
void func_00543610(u8 *, s32, s32);
void func_00542E30();
void func_00542E50();
void func_00542E70();
s32 func_00595450();
void func_005B9490();
s32 func_005B94A0(u8 *, SavedMemberMenu *);
s32 func_005B9550(u8 *, SavedMemberMenu *);
void SavedMembers_StepDelete(u8 *w, SavedMemberMenu *m);
#ifdef NON_MATCHING   /* 1 word: the sum of top and cursor adds in the other order */
/* The delete question of the friend list: asks, removes the friend, saves, and moves the cursor back. */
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
        if (input_pressed_R() != 0) {
            request_bank12_sound_by_event(2);
            w[0x456] = 1;
            m->step = 1;
            m->sub = 0;
            m->wait = 6;
            request_modal_close_by_id_or_all_marker(0x3C);
        } else if (input_pressed_L() != 0) {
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
        func_00542E30();
        break;
    case 5:
        switch (m->part) {
        case 0:
            m->part++;
            func_005B9490(w, m);
        case 1: {
            r = func_005B94A0(w, m);
            if (r != 0) {
                if (r < 0) {
                    func_00542E70();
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
            if ((r = func_00595450()) != 0) {
                func_005B9490(w, m);
                if (r < 0) {
                    m->part = 10;
                    func_00542E70();
                } else {
                    m->part = 3;
                    func_00542E50();
                }
            }
            break;
        }
        case 3:
        case 10:
            if (func_005B9550(w, m) != 0) {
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
