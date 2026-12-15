/* FILE 2 ONLY | online > lobby > rooms and floors > room_steps_f2.c */
/* NETWK.BIN, File 2: steps of the area, room list and room screens (screen parts of the front-end work). */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "options.h"

extern u16 D_005E81A0[][2], D_005E81A2[][2];
extern u16 D_0024AA00[2], D_0024AA04[2];
extern u8 D_0062E231[], f2_D_0062E239[], f2_D_0062E23C[], D_0062E680[], D_0062E674[];
void Lb_mix_init_member(void);
void func_0055AB90(u16, void *);
void func_005B3C00();
void func_005B3D30();
void func_005B3DB0();
void func_005B3E10();
void func_005B3F00();
extern s8 D_0062E230[], D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern u16 D_0062E682[], D_0062E684[];
extern u8 D_0062E765[], D_0062E767[];
extern s32 D_0062E76C[], D_0062E770[], D_0062EB80[];
extern u8 D_0062DCC0[];
extern u16 D_0062DCC2[];
extern s32 D_0062DCD0[], D_0062DCD8[], D_0062DCE0[];
extern NetPlazaInfo PlazaInfo[];
extern char tmp_friend_data[];
void func_00542840(void *);
void cnLBS_Read_RoomMemberList(s32, void *);
void LobbyReq_Level2Name(u16, void *);
void func_0055C6A0(u16, void *);
void func_0055F0E0(u16, void *);
void func_0055FA80(s32, void *);
void LobbyReq_EnterLevels(u16, s32, s32, void *);
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_MatchStart(void);
void func_005D2B90(void);
void RoomSlots_Build(void);
void func_005D3210();
void func_005D32A0();
void func_005D3320();
void func_005D3380();
void func_005D33E0();
void func_005D3530(NetResult res);
void func_005D35E0(NetResult res);
void Room_TakeEnterLevelsAnswer();
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void request_bank12_sound_by_event(s32);
void SoftKeyboard_exit(void);
void init_dir3_room_frontend(void);
void reset_to_frontend_mode_11(NetF2Work *);
void func_005AB530(void);
s32 input_pressed(s32);
s32 cursor_nav_byte(void *, s32, s32);
void room_ui_build_tasks(void *);
s32 SoftKeyboard_move(char *, s32, s32);
s32 find_first_name_row(void *, s32, char *);
void *memset(void *, int, unsigned int);
char *strncpy(char *, const char *, unsigned int);

/* Widget task: the cursor over the area list, hidden unless the first area is chosen. */
void LobbyList_DrawCursor(NetWidget *w) {
    s8 *area = D_0062EB00.b;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk0 = 1;
        w->unk1 = 1;
        w->unk8 = 0;
        w->unk9 = 0;
        w->unkA = 0;
        if (w->unk3 != 0) {
            w->unk24 |= 0x400;
            w->unk2C = 0x1EC86400;
            w->unk3A = 1;
        }
    case 1:
        w->unk26 = D_005E81A0[area[7]][0];
        w->unk28 = D_005E81A2[area[7]][0];
        if (area[7] < 6) {
            w->unk22 = D_0024AA00[w->unk3];
        } else {
            w->unk22 = D_0024AA04[w->unk3];
        }
        if (w->unk3 != 0) {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
        }
        if (D_0062DCC0[0] != 0) {
            w->unk1 = 0;
        } else {
            w->unk1 = 1;
        }
        break;
    }
}

/* Enters the room list screen at page n (1 up; 5 and over are the fifth row's later pages). */
void RoomList_Enter(s32 n) {
    SoftKeyboard_exit();
    D_0062E231[0] = 0;
    D_0062E230[0] = 3;
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840(D_0062E230);
    D_0062DCC0[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
    if (n <= 0) {
        n = 1;
    }
    if (n > 4) {
        f2_D_0062E239[0] = 4;
        D_0062E674[0] = n - 5;
    } else {
        D_0062E674[0] = 0;
        f2_D_0062E239[0] = n - 1;
    }
}

/* Enters the room screen (screen 4) and asks the server for the chosen room's members, its name and three more
   lists. */
void Room_EnterScreen(void) {
    s32 n;

    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 4;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    f2_D_0062E23C[0] = 0;
    Lb_mix_init_member();
    func_00542840(D_0062E230);
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
    D_0062E765[0] = 1;
    D_0062E76C[0] = 0x3C;
    D_0062E770[0] = 0x14;
    D_0062E680[0] = 1;
    D_0062EB80[0] = 0;
    D_0062E767[0] = 0;
    n = D_0062DCC0[0];
    cnLBS_Read_RoomMemberList(n, func_005B3C00);
    LobbyReq_Level2Name(n, func_005B3D30);
    func_0055C6A0(n, func_005B3DB0);
    func_0055F0E0(n, func_005B3E10);
    func_0055AB90(n, func_005B3F00);
}

/* Handles the answer of the name entry for a message's target: on 1 fills in the name from the friend list and clears
   the three entries; returns 1 once the entry is over. */
s32 MsgTarget_StepNameEntry(NetF2Work *w, s32 unused, NetF2Target *t) {
    s32 i;

    switch ((s8)SoftKeyboard_move(t->id, D_0062DCD0[0], D_0062DCD8[0] | D_0062DCE0[0])) {
    case 0:
        break;
    case 1:
        memset(t->name, 0, sizeof(t->name));
        i = find_first_name_row(tmp_friend_data, 0x32, t->id);
        if (i != -1) {
            strncpy(t->name, ((NetF2Friend *)tmp_friend_data)[i].name, 0x10);
        } else if (t->id[0] == 0) {
            memset(t->id, 0, sizeof(t->id));
            memset(t->name, 0, sizeof(t->name));
        }
        memset(w->entry, 0, sizeof(w->entry));
    case -1:
        SoftKeyboard_exit();
        return 1;
    }
    return 0;
}

/* Screen step: picks an entry of the area list; the cancel button leaves. */
void LobbyList_StepChoose(NetF2Work *w) {
    switch (w->unkF) {
    case 0:
        w->unkF++;
        w->unk10 = 1;
        room_ui_build_tasks(&w->unk10);
    case 1:
        if (input_pressed(0x10) != 0) {
            func_005AB530();
        } else if (input_pressed(0x20) != 0) {
            w->unkE++;
            w->unkF = 0;
            w->unk10 = 0;
            {
                /* match: the id's address is taken first; e[w->unk4].id adds the operands in the other order */
                u8 *id = &((NetListView *)w)->e[0].id;

                w->unkC = id[w->unk4 * sizeof(NetListEntry)];
            }
            request_bank12_sound_by_event(1);
        } else {
            cursor_nav_byte(&w->unk4, (u8)(w->unkA - 1), 1);
        }
        break;
    }
}

/* Picks the room to enter by itself: a waiting room (state 3) the player's kind may join, else an open one (state 1);
   after a set number of frames without either, gives up. */
void QuickEntry_PickRoom(NetF2Work *w) {
    s32 i;
    u8 kind;

    w->unk45A = 1;
    kind = D_00306590.unk10[1];
    for (i = 0; i < D_0062DCC2[0]; i++) {
        if (PlazaInfo[i].unkE == 3 && w->unk9A4[i] == 0) {
            if (PlazaInfo[i].unk14 & 0x20000) {
                if (kind != 2) {
                    continue;
                }
            } else if (PlazaInfo[i].unk14 & 0x10000) {
                if (kind == 2) {
                    continue;
                }
            }
            D_0062DCC0[0] = PlazaInfo[i].unk0;
            w->unkF = 2;
            w->unk10 = 0;
            w->unk45A = 0;
            return;
        }
    }
    for (i = 0; i < D_0062DCC2[0]; i++) {
        if (PlazaInfo[i].unkE == 1) {
            D_0062DCC0[0] = PlazaInfo[i].unk0;
            w->unkF = 3;
            w->unk10 = 0;
            w->unk45A = 0;
            request_bank12_sound_by_event(0xB);
            return;
        }
    }
    if (--w->unk998 < 0) {
        w->unkF = 4;
        w->unk10 = 0;
        w->unk11 = 0;
        w->unk45A = 0;
    }
}

/* Screen step: reads the chosen room's member list and name, asks the server for one more list, then restarts the
   countdown for the next part. */
void Room_StepReadMembers(NetF2Work *w) {
    s32 n;

    switch (w->unk10) {
    case 0:
        n = D_0062DCC0[0];
        timeout_counter_reset();
        cnLBS_Read_RoomMemberList((u16)n, func_005D3530);
        w->unk4AF = 0;
        w->unk10++;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        n = D_0062DCC0[0];
        timeout_counter_reset();
        LobbyReq_Level2Name(n, func_005D35E0);
        w->unk10++;
        break;
    case 3:
        timeout_counter_tick();
        break;
    case 4:
        w->unk10++;
        break;
    case 5:
        timeout_counter_reset();
        w->unk42B = 0x17;
        w->unk10++;
        func_0055FA80(1, func_005D33E0);
        break;
    case 6:
        timeout_counter_tick();
        break;
    case 7:
        if (w->unk976 != 0) {
            w->unk984 = D_00306590.unkC != 0 ? 0x708 : 0xE10;
            w->unkF++;
        } else {
            w->unkF++;
        }
        w->unk10 = 0;
        w->unk45A = 1;
        w->unk13F4 = 0x708;
        w->unk13F6 = 0;
        w->unk13F7 = 1;
        break;
    }
}

/* Screen step: the room's yes/no choice (always yes from four members); yes goes to part 2, and start sends the
   match start. */
void Room_StepStartChoice(NetF2Work *w) {
    func_005D2B90();
    switch (w->unk10) {
    case 0:
        w->unk10++;
        RoomSlots_Build();
        w->unk445 = 0;
        w->unk444 = 0;
    case 1:
        if (w->unk456 >= 4) {
            w->unk444 = 1;
        } else {
            cursor_nav_byte(&w->unk444, 1, 2);
        }
        if (input_pressed(0x20) != 0) {
            if (w->unk444 != 0) {
                w->unkF = 2;
                w->unk10 = 0;
                w->unk445 = 1;
                w->unk45A = 0;
                request_bank12_sound_by_event(1);
            }
        } else if (input_pressed(0x10) != 0) {
            if (w->unk456 < 4) {
                if (w->unk444 == 0) {
                    request_bank12_sound_by_event(2);
                }
                w->unk444 = 1;
            } else {
                request_bank12_sound_by_event(5);
            }
        }
        break;
    case 2:
        cnLBS_MatchStart();
        w->unk10++;
        w->unk16 = 0;
        break;
    case 3:
        if (--w->unk16 < 0) {
            w->unk10 = 0;
        }
        break;
    }
}

/* Screen step: goes back from the room to the chosen plaza and follows the server's answer. */
void Room_StepReturnToPlaza(NetF2Work *w) {
    switch (w->unk10) {
    case 0:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 0x23;
        w->unk98F = 0;
        LobbyReq_EnterLevels(cnLbc_CheckInFloorOrder(0), 0, 0, Room_TakeEnterLevelsAnswer);
        SoftKeyboard_exit();
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w->unk13F7 = 0;
        request_bank12_sound_by_event(0xA);
        if (w->unk98F == 1) {
            init_dir3_room_frontend();
        } else if (w->unk98F == 2) {
            reset_to_frontend_mode_11(w);
        }
        break;
    }
}

/* Moves to screen part 3 and asks for the room's lists: members, name and two more. */
void Room_RequestLists(void) {
    s32 n;

    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E23E[0] = 3;
    D_0062E241[0] = 0;
    func_00542840(D_0062E230);
    D_0062E684[0] = 0;
    D_0062E765[0] = 1;
    D_0062E76C[0] = 0x3C;
    D_0062E770[0] = 0x14;
    D_0062E682[0] = 0;
    D_0062EB80[0] = 0;
    D_0062E767[0] = 0;
    n = D_0062DCC0[0];
    cnLBS_Read_RoomMemberList(n, func_005D3210);
    LobbyReq_Level2Name(n, func_005D32A0);
    func_0055C6A0(n, func_005D3320);
    func_0055F0E0(n, func_005D3380);
}
