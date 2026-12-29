/* BOTH GAMES | online > lobby > rooms and floors > ported_joined_room.c */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "netwk_message_boxes.h"
#include "online_game_session_decls.h"
#include "online_lobby_chat_decls.h"
#include "joined_room_screens_decls.h"
#ifndef VERSION_F2
#include "lobby_rooms_and_floors_f1_decls.h"
#include "online_game_session_decls.h"
#endif
#include "netwk_ext_decls.h"

typedef struct {
    s16 color;
    char name[0x7E];
} NetNameRow;

char *get_alternate_character_name(s32);

char *get_scenario_name(s32);

#ifdef VERSION_F2
char f2_D_005F9070[16] = "%2d/%2d%s";

char f2_D_005F90A0[16] = " ";
#else
char D_005FA5E0[16] = "%2d/%2d%s";

char D_005FA5F0[16] = {
    -126, 119, 37, 48, 50, 100, 0, 0, 37, 115, 0, 0, 0, 0, 0, 0,
};

char D_005FA600[16] = "   %2d%s";

char D_005FA610[16] = {
    37, 115, 37, 115, 0, 0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 0,
};

char D_005FA620[16] = "    %2d%s";

char D_005FA630[16] = "%s:";
#endif

#ifdef VERSION_F2
extern u8 D_005F1028[];
extern u8 D_005F1038[];
extern u8 f2_D_005EF690[];
#endif

#ifdef VERSION_F2
u32 D_005F1030[4] = {
    0x0000443AU, 0x00000000U, 0x0000453AU, 0x00000000U,
};

u32 f2_D_005F1020[4] = {
    0x0000423AU, 0x00000000U, 0x0000433AU, 0x00000000U,
};

char *D_005DE358[8] = {
    (char *)f2_D_005EF690, (char *)f2_D_005F1020, (char *)D_005F1028, (char *)D_005F1030, (char *)D_005F1038, NULL,
    NULL, NULL,
};

char f2_D_005F9080[32] =
    "%s\0\0\0\0\0\0"
    "   %2d%s\0\0\0\0\0\0\0\0"
    "%s%s";
#else
char **D_005DE260[4] = {
    (char **)0x23b4c0, (char **)0x23b4c4, (char **)0x23b4c8, (char **)0x23b4cc,
};
#endif

#ifdef VERSION_F2
/* File 2's room menu (File 1's is RoomListMenu_Run): a row of entries with two more beside the last (six in all when
   the room list has a fourth entry, else five). The cursor walks the row with left and right and the side entries
   with up and down; joining checks the room has a free place, "turn" swaps the member and detail views, the two side
   entries open the mailbox and the player list, and the cancel button jumps to the back entry.
   File 2 only. */
void RoomListMenu_RunF2(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    s32 last;
    s32 mid;
    s32 n;

    if (w->unk94E != 0) {
        last = 5;
        mid = 3;
    } else {
        last = 4;
        mid = 2;
    }
    if (w->step4 != 0) {
        cursor_nav_byte(&l->choice, (u8)mid, 3);
    } else if (l->choice >= 0 && l->choice < mid) {
        if (input_pressed(0x40004) != 0) {
            if (l->choice <= 0) {
                l->choice = 0;
            } else {
                l->choice--;
                request_bank12_sound_by_event(0);
            }
        } else if (input_pressed(0x80008) != 0) {
            l->choice++;
            request_bank12_sound_by_event(0);
        }
    } else if (l->choice >= mid + 1 && l->choice <= last) {
        if (input_pressed(0x10001) != 0) {
            if (l->choice >= last) {
                l->choice = last;
            } else {
                l->choice++;
                request_bank12_sound_by_event(0);
            }
        } else if (input_pressed(0x20002) != 0) {
            l->choice--;
            request_bank12_sound_by_event(0);
        }
    } else {
        if (input_pressed(0x40004) != 0) {
            l->choice--;
            request_bank12_sound_by_event(0);
        } else if (input_pressed(0x80008) != 0) {
            l->choice = mid;
        } else if (input_pressed(0x10001) != 0) {
            l->choice++;
            request_bank12_sound_by_event(0);
        } else if (input_pressed(0x20002) != 0) {
            l->choice = mid;
        }
    }
    if (w->unk94E != 0) {
        if (input_pressed(0x20) != 0) {
            switch (l->choice) {
            case 0:
                n = cnLbc_CheckInFloorOrder(2) - 1;
                if (w->unk452 < D_0062960A[n].v) {
                    request_bank12_sound_by_event(5);
                    return;
                }
                w->step3 = 4;
                w->unk962 = 0;
                w->unk450 = 0;
                w->unk962 = 0;
                w->unk443 = 1;
                break;
            case 2:
                w->step3++;
                w->unk450 = 0;
                w->unk962 = 0;
                break;
            case 1:
                return;
            case 3:
                w->step3 = 0;
                w->step4 ^= 1;
                l->unk8D8 = l->choice;
                w->unk962 = 0;
                if (l->rec[l->cur].name[0] == 0) {
                    l->unk448 = 0;
                }
                break;
            case 4:
                l->unk8D8 = l->choice;
                Mailbox_Open(w);
                break;
            case 5:
                l->unk8D8 = l->choice;
                PlayerList_Reset(w);
                break;
            }
            request_bank12_sound_by_event(1);
            w->countdown = 1;
        } else if (input_pressed(0x10) != 0 && l->choice != 2) {
            request_bank12_sound_by_event(2);
            l->choice = 2;
            w->unk962 = 0;
        }
    } else {
        if (input_pressed(0x20) != 0) {
            switch (l->choice) {
            case 0:
                request_bank12_sound_by_event(5);
                break;
            case 1:
                w->step3++;
                w->unk450 = 0;
                request_bank12_sound_by_event(1);
                w->countdown = 1;
                w->unk962 = 0;
                break;
            case 2:
                w->step3 = 0;
                w->step4 ^= 1;
                l->unk8D8 = l->choice;
                if (l->rec[l->cur].name[0] == 0) {
                    l->unk448 = 0;
                }
                request_bank12_sound_by_event(1);
                break;
            case 3:
                l->unk8D8 = l->choice;
                Mailbox_Open(w);
                request_bank12_sound_by_event(1);
                break;
            case 4:
                l->unk8D8 = l->choice;
                PlayerList_Reset(w);
                request_bank12_sound_by_event(1);
                break;
            }
        } else if (input_pressed(0x10) != 0 && l->choice != 1) {
            request_bank12_sound_by_event(2);
            l->choice = 1;
            w->unk962 = 0;
        }
    }
}
#endif

#pragma push
#pragma optimization_level 4 /* match: at level 3 the counters and the list pointer take other saved registers */
/* Writes the current page (the front work's 0x97B) of the shown member's play record into the scrolling name list,
   headings in colour 0x15. Page 0: play time, a count, nine percentages, a figure with three decimals and more
   percentages; page 1: counts; page 2: two counts for each scenario; page 3: three lists by scenario, the last
   with a time. On pages 2 and 3 a scenario is named only if our own record has played it; when the shown member is
   ourselves (the picked room's name is our own) the figures come from our own record.
   likely: File 1 caps the last list's times by the record's whole play time, where File 2 tests each scenario's.
   File 1 JP/US + File 2 only.
   Both games. */
void PlayRecord_FillPage(NetFrontWork *w) {
    char buf[96];
    NetMiniData *st;
    NetMiniData *own;
    NetNameRow *row;
    NetNameRow *next;
    s32 i;
    s32 j;
    s32 n;
    s32 m;
    s32 k;
    char *name;

    st = (NetMiniData *)(gScreenWorkMem[0] + F1_US(NET_MEM_SHOWN_INFO, 0xDD740));
    own = (NetMiniData *)((u8 *)w + NET_FRONT_MINI_DATA);
    w->unk97A = 0;
    row = (NetNameRow *)(gScreenWorkMem[0] + BY_GAME(0xDC688, 0xC7148));
    switch ((s8)w->unk97B) {
    case 0:
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE270, D_005DCE10)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        if (st->time >= 0x405F7DE2) {
            m = 0x3B;
            n = 0x270F;
            k = m;
        } else {
            k = st->time / 30;
            m = k / 60;
            n = m / 60;
            m = m % 60;
            k = k % 60;
        }
        sprintf(next->name, BY_GAME(D_005FA640, f2_D_005F90B0), n, m, k);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE274, D_005DCE14)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        n = st->unk4;
        if (n > 9999999) {
            n = 9999999;
        }
        sprintf(next->name, BY_GAME(D_005FA658, f2_D_005F90C8), n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE278, D_005DCE18)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        for (i = 0; i < 3; i++) {
            memset(next->name, 0, 0x80);
            for (j = 0; j < 3; j++) {
                sprintf(buf, BY_GAME(D_005FA668, f2_D_005F90D8), BY_GAME(D_005DE330, f2_D_005DCEF0)[j + i * 3],
                        st->unkB8[i][j]);
                strcat(next->name, buf);
            }
            next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        }
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE27C, D_005DCE1C)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        m = st->unk8 / 100;
        n = m / 1000;
        m = m % 1000;
        if (n > 9999999) {
            n = 9999999;
        }
        sprintf(next->name, BY_GAME(D_005FA678, f2_D_005F90E8), n, m);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE308, D_005DCEA8)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        memset(next->name, 0, 0x80);
        sprintf(next->name, BY_GAME(D_005FA688, f2_D_005F90F8), st->unkC2);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE320, D_005DCEC0)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        for (i = 0; i < 5; i++) {
            memset(next->name, 0, 0x80);
            sprintf(next->name, BY_GAME(D_005FA690, f2_D_005F9100), BY_GAME(D_005DE1C0, f2_D_005DCD60)[i + 0x53][0],
                    st->unkC[i]);
            next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        }
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE324, D_005DCEC4)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        memset(next->name, 0, 0x80);
        sprintf(next->name, BY_GAME(D_005FA688, f2_D_005F90F8), st->unkC3);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        break;
    case 2:
        if (read_profile_signed_mode_byte() != 0) {
            name = (char *)BY_GAME(resolve_profile_label_record, unused_return_zero)((s8)D_00306645[0]);
            sprintf(row->name, BY_GAME(D_005FA6A0, f2_D_005F9110), BY_GAME(D_005DE300, D_005DCEA0)[0][0], name,
                    BY_GAME(D_005DE304, D_005DCEA4)[0][0]);
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        }
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2B8, D_005DCE58)[0][0]);
        row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        for (i = BY_GAME(0, 1); i < BY_GAME(((u8 *)&gSystemSave)[D_00306645[0] + 0x20], D_00311D54[0]); i++) {
            s32 first;

            if (strcmp(((NetListedView *)w)->picked.name, ((NetListedView *)w)->own) != 0) {
                first = st->unk3C[i];
                if (first > 9999) {
                    first = 9999;
                }
                k = st->unk1C[i];
                if (k > 9999) {
                    k = 9999;
                }
                if (own->unk1C[i] == 0) {
                    sprintf(row->name, BY_GAME(D_005FA6A8, f2_D_005F9118),
                            pad_name_to_36((s8 *)BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]), first, k);
                } else {
                    name = resolve_profile_record_name((s8)i);
                    if (name == NULL) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    }
                    sprintf(row->name, BY_GAME(D_005FA6A8, f2_D_005F9118), pad_name_to_36((s8 *)name), first, k);
                }
            } else {
                first = own->unk3C[i];
                if (first > 9999) {
                    first = 9999;
                }
                k = own->unk1C[i];
                if (k > 9999) {
                    k = 9999;
                }
                if (!own->unk1C[i]) {
                    sprintf(row->name, BY_GAME(D_005FA6A8, f2_D_005F9118),
                            pad_name_to_36((s8 *)BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]), first, k);
                } else {
                    name = resolve_profile_record_name((s8)i);
                    if (name == NULL) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    }
                    sprintf(row->name, BY_GAME(D_005FA6A8, f2_D_005F9118), pad_name_to_36((s8 *)name), first, k);
                }
            }
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0, row->name);
        }
        break;
    case 1:
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE284, D_005DCE24)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        n = st->unkB6;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6B8, f2_D_005F9128), n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE288, D_005DCE28)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        for (i = 0; i < 4; i++) {
            sprintf(next->name, BY_GAME(D_005FA6C0, f2_D_005F9130), BY_GAME(D_005DE1C0, f2_D_005DCD60)[i + 0x39][0],
                    st->unkC4[i]);
            next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        }
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE28C, D_005DCE2C)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        n = st->unkAC;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6B8, f2_D_005F9128), n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE290, D_005DCE30)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        n = st->unkAE;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6B8, f2_D_005F9128), n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE294, D_005DCE34)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        n = st->unkB0;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6D0, f2_D_005F9140), BY_GAME(D_005DE298, D_005DCE38)[0][0], n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        n = st->unkB2;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6D0, f2_D_005F9140), BY_GAME(D_005DE29C, D_005DCE3C)[0][0], n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        sprintf(next->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2A0, D_005DCE40)[0][0]);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0x15, next->name);
        n = st->unkB4;
        if (n > 9999) {
            n = 9999;
        }
        sprintf(next->name, BY_GAME(D_005FA6B8, f2_D_005F9128), n);
        next = (NetNameRow *)emit_display_list_line((u8 *)next, 0, next->name);
        break;
    case 3:
        if (read_profile_signed_mode_byte() != 0) {
            name = (char *)BY_GAME(resolve_profile_label_record, unused_return_zero)((s8)D_00306645[0]);
            sprintf(row->name, BY_GAME(D_005FA6A0, f2_D_005F9110), BY_GAME(D_005DE300, D_005DCEA0)[0][0], name,
                    BY_GAME(D_005DE304, D_005DCEA4)[0][0]);
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        }
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2C0, D_005DCE60)[0][0]);
        row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        for (i = BY_GAME(0, 1); i < BY_GAME(((u8 *)&gSystemSave)[D_00306645[0] + 0x20], D_00311D54[0]); i++) {
            if (strcmp(((NetListedView *)w)->picked.name, ((NetListedView *)w)->own) != 0) {
                if (own->unk1C[i] == 0) {
                    sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]);
                } else {
                    if (!(st->unk9C[i] & 0xF)) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    } else {
                        name = resolve_profile_record_name((s8)i);
                        if (name == NULL) {
                            name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                        }
                    }
                    sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), name);
                }
            } else if (own->unk1C[i] == 0) {
                sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]);
            } else {
                if (!(own->unk9C[i] & 0xF)) {
                    name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                } else {
                    name = resolve_profile_record_name((s8)i);
                    if (name == NULL) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    }
                }
                sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), name);
            }
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0, row->name);
        }
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2C4, D_005DCE64)[0][0]);
        row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        for (i = BY_GAME(0, 1); i < BY_GAME(((u8 *)&gSystemSave)[D_00306645[0] + 0x20], D_00311D54[0]); i++) {
            if (strcmp(((NetListedView *)w)->picked.name, ((NetListedView *)w)->own) != 0) {
                if (own->unk1C[i] == 0) {
                    sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]);
                } else {
                    if (!(st->unk9C[i] & 0xF0)) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    } else {
                        name = resolve_profile_record_name((s8)i);
                        if (name == NULL) {
                            name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                        }
                    }
                    sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), name);
                }
            } else if (st->unk1C[i] == 0) {
                sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]);
            } else {
                if (!(own->unk9C[i] & 0xF0)) {
                    name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                } else {
                    name = resolve_profile_record_name((s8)i);
                    if (name == NULL) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    }
                }
                sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), name);
            }
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0, row->name);
        }
        sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_005DE2C8, D_005DCE68)[0][0]);
        row = (NetNameRow *)emit_display_list_line((u8 *)row, 0x15, row->name);
        for (i = BY_GAME(0, 1); i < BY_GAME(((u8 *)&gSystemSave)[D_00306645[0] + 0x20], D_00311D54[0]); i++) {
            s32 hours;
            s32 mins;
            s32 secs;

            if (strcmp(((NetListedView *)w)->picked.name, ((NetListedView *)w)->own) != 0) {
                if (own->unk1C[i] == 0) {
                    sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080),
                            pad_name_to_36((s8 *)BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]));
                } else {
                    if (BY_GAME(st->time, st->unk5C[i]) >= 0xA4CB62) {
                        mins = 0x3B;
                        hours = 99;
                        secs = mins;
                    } else {
                        secs = st->unk5C[i] / 30;
                        mins = secs / 60;
                        hours = mins / 60;
                        mins = mins % 60;
                        secs = secs % 60;
                    }
                    name = resolve_profile_record_name((s8)i);
                    if (name == NULL) {
                        name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                    }
#ifdef VERSION_F2
if (st->unk3C[i] != 0) {
                        sprintf(row->name, f2_D_005F9150, pad_name_to_36((s8 *)name), hours, mins, secs);
                    } else {
                        sprintf(row->name, f2_D_005F9080, pad_name_to_36((s8 *)D_005DCE6C[0][0]));
                    }
#else
        sprintf(row->name, D_005FA6E0, pad_name_to_36((s8 *)name), hours, mins, secs);
#endif
                }
            } else if (st->unk1C[i] == 0) {
                sprintf(row->name, BY_GAME(D_005FA5F8, f2_D_005F9080),
                        pad_name_to_36((s8 *)BY_GAME(D_005DE2CC, D_005DCE6C)[0][0]));
            } else {
                if (BY_GAME(own->time, own->unk5C[i]) >= 0xA4CB62) {
                    mins = 0x3B;
                    hours = 99;
                    secs = mins;
                } else {
                    secs = own->unk5C[i] / 30;
                    mins = secs / 60;
                    hours = mins / 60;
                    mins = mins % 60;
                    secs = secs % 60;
                }
                name = resolve_profile_record_name((s8)i);
                if (name == NULL) {
                    name = BY_GAME(D_005DE2CC, D_005DCE6C)[0][0];
                }
#ifdef VERSION_F2
if (st->unk3C[i] == 0) {
                    sprintf(row->name, f2_D_005F9080, pad_name_to_36((s8 *)D_005DCE6C[0][0]));
                } else {
                    sprintf(row->name, f2_D_005F9150, pad_name_to_36((s8 *)name), hours, mins, secs);
                }
#else
        sprintf(row->name, D_005FA6E0, pad_name_to_36((s8 *)name), hours, mins, secs);
#endif
            }
            row = (NetNameRow *)emit_display_list_line((u8 *)row, 0, row->name);
        }
        break;
    }
}
#pragma pop

/* The member list's texts: the plaza's counts, how many members are marked and the room's name (or, on screen 0xE
   (File 2: a widget of kind 1), the room header); with the details shown, the member's two names and the scenario
   or character picked, then the current page's title and the scrolling name list; without them, the chat window.
   File 1 JP/US + File 2 only.
   Both games. */
void MemberList_DrawTexts(NetWidget *o) {
    char buf[128];
    NetListLine *line;
    NetMiniData *info;
    s32 plaza;
    s32 length;
    s32 i;
    s32 marked;
    char *name;

    switch (o->step) {
    case 0:
        o->step++;
        /* fallthrough */
    case 1:
        line = BY_GAME(D_005DDFCC, D_005DC70C)[0];
        if (BY_GAME(gNetFront[0] != 0xE, o->unk3 == 0)) {
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            plaza = (s8)(cnLbc_CheckInFloorOrder(2) - 1);
            sprintf(buf, BY_GAME(D_005FA5E0, f2_D_005F9070), PlazaInfo[plaza].joined, PlazaInfo[plaza].ri[0],
                    line[0].text);
            draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
#ifndef VERSION_F2
            ui_draw_set_size(line[1].size);
            ui_draw_set_color((s8)line[1].unk2);
            for (i = 0, marked = 0; i < D_0062EBB0[0]; i++) {
                if (((u8 *)gNetFront)[i * 0x9D + 0x984] != 0) {
                    marked++;
                }
            }
            sprintf(buf, D_005FA5F0, marked, i);
            draw_lobby_text(line[1].x, line[1].y, line[1].align, buf);
#endif
            line += BY_GAME(2, 1);
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            sprintf(buf, BY_GAME(D_005FA5F8, f2_D_005F9080), PlazaInfo[plaza].name);
            draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
        } else {
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            sprintf(buf, BY_GAME(D_005FA600, f2_D_005F9088), (u16)gAnnexPlayerCount[0], line[0].text);
            draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
            line += BY_GAME(2, 1);
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            draw_lobby_text(line[0].x, line[0].y, line[0].align, *BY_GAME(D_005DE2DC, D_005DCE7C)[0]);
        }
        if (o->channel == 0) {
            BY_GAME(ChatWindow_DrawRows(0), ChatWindow_DrawRowsF2(2));
            break;
        }
        info = (NetMiniData *)(gScreenWorkMem[0] + BY_GAME(0xDD6C0, 0xC9180));
        ui_draw_set_size(line[1].size);
        ui_draw_set_color((s8)line[1].unk2);
        draw_lobby_text(line[1].x, line[1].y, line[1].align, line[1].text);
        ui_draw_set_color(0x10);
        length = strlen(line[1].text);
        sprintf(buf, BY_GAME(D_005FA5F8, f2_D_005F9080), D_00631CF4);
        draw_lobby_text(line[1].x + line[1].size / 2 * length, line[1].y, line[1].align, buf);
        ui_draw_set_size(line[F1_US(2, 1)].size);
        ui_draw_set_color((s8)line[F1_US(2, 1)].unk2);
        draw_lobby_text(line[F1_US(2, 1)].x, line[F1_US(2, 1)].y, line[F1_US(2, 1)].align, line[2].text);
        ui_draw_set_color(0x11);
        length = strlen(line[2].text);
        sprintf(buf, BY_GAME(D_005FA5F8, f2_D_005F9080), BY_GAME(D_00631CFC, D_00631B04));
        draw_lobby_text(line[F1_US(2, 1)].x + line[F1_US(2, 1)].size / 2 * length, line[F1_US(2, 1)].y, line[F1_US(2, 1)].align, buf);
        ui_draw_set_size(line[3].size);
        ui_draw_set_color((s8)line[3].unk2);
        draw_lobby_text(line[3].x, line[3].y, line[3].align, line[3].text);
        ui_draw_set_color(0x15);
        length = strlen(line[3].text);
        if (info->kind == 0) {
            sprintf(buf, BY_GAME(D_005FA610, f2_D_005F9098), get_scenario_name(info->id), D_005DE358[info->sub]);
        } else {
            i = lookup_id_to_index(info->id);
            if (i >= 0) {
                name = get_alternate_character_name(i);
                if (name != NULL) {
                    sprintf(buf, BY_GAME(D_005FA5F8, f2_D_005F9080), name);
                } else {
                    sprintf(buf, BY_GAME(D_005FA618, f2_D_005F90A0));
                }
            } else {
                sprintf(buf, BY_GAME(D_005FA618, f2_D_005F90A0));
            }
        }
        draw_lobby_text(line[3].x + line[3].size / 2 * length, line[3].y, line[3].align, buf);
        ui_draw_set_size(0x12);
        ui_draw_set_color(4);
        i = D_0023B7E0[BY_GAME(D_0062EBAB, D_0062E793)[0]];
        draw_lobby_text(0x34, 0x7E, 0, *BY_GAME(D_005DE1C0, f2_D_005DCD60)[i]);
        draw_scrolling_name_list();
        break;
    case 2:
        release_overlay_callback_record(o);
        break;
    }
}

#ifndef VERSION_F2
/* File 1 room detail page text drawer.
   File 1 only. */
void RoomDetail_DrawText(NetWidget *o) {
    char buf[128];
    NetListLine *line;
    NetMiniData *info;
    s32 length;
    s32 i;
    NetPlayerRec *rec;
    char *name;
    s32 k;

    switch (o->step) {
    case 0:
        o->step++;
        o->drawn = 0;
    case 1:
        line = D_005DDFCC[0];
        ui_draw_set_size(line[0].size);
        ui_draw_set_color((s8)line[0].unk2);
        sprintf(buf, D_005FA620, (u16)gAnnexPlayerCount[0], line[0].text);
        draw_lobby_text(line[0].x, line[0].y, line[0].align, buf);
        ui_draw_set_size(line[F1_US(2, 1)].size);
        ui_draw_set_color((s8)line[F1_US(2, 1)].unk2);
        draw_lobby_text(line[F1_US(2, 1)].x, line[F1_US(2, 1)].y + 1, line[F1_US(2, 1)].align, *D_005DE2DC[0]);
#ifdef VERSION_F1_US
        ui_draw_set_color(0);
        draw_lobby_text(0x4C, 0xC8, 0, *D_005DE248[0]);
        ui_draw_set_color(0x11);
        draw_lobby_text(0xBA, 0xC8, 0, D_00631CFC);
#else
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        draw_lobby_text(0x50, 0xC8, 0, *D_005DE248[0]);
        ui_draw_set_color(0x10);
        draw_lobby_text(0x78, 0xC8, 0, D_00631CF4);
        ui_draw_set_color(0);
        draw_lobby_text(0xC4, 0xC8, 0, *D_005DE24C[0]);
        ui_draw_set_color(0x11);
        draw_lobby_text(0xEC, 0xC8, 0, D_00631CFC);
#endif
        info = (NetMiniData *)(gScreenWorkMem[0] + F1_US(NET_MEM_SHOWN_INFO, 0xDD740));
        ui_draw_set_color(0);
        sprintf(buf, D_005FA630, *D_005DE260[0]);
        draw_lobby_text(line[F1_US(5, 3)].x, 0xC8, 0, buf);
        ui_draw_set_color(0x15);
        length = strlen(buf);
        if (info->kind == 0) {
            sprintf(buf, D_005FA610, get_scenario_name(info->id), D_005DE358[info->sub]);
            draw_lobby_text(line[F1_US(5, 3)].x + line[F1_US(5, 3)].size / 2 * length, 0xC8, 0, buf);
        } else {
            if ((k = lookup_id_to_index(info->id)) >= 0) {
                if ((name = get_alternate_character_name(k)) != NULL) {
                    draw_lobby_text(line[F1_US(5, 3)].x + line[F1_US(5, 3)].size / 2 * length, 0xC8, 0, name);
                }
            }
        }
        ui_draw_set_size(0x10);
        rec = (NetPlayerRec *)(gScreenWorkMem[0] + F1_US(NET_MEM_SHOWN_REC, 0xDA648));
        if (rec->unk3 != 0) {
            for (i = 0; i < 5; i++) {
                get_result_text_line((AQRESULT *)rec->unk20, D_0023C1C8 + i, buf);
                if (buf[0] != 0) {
                    draw_lobby_text(0xE8, i * 20 + 0xE8, 0, buf);
                }
            }
        }
        ChatWindow_DrawRows(1);
        break;
    case 2:
        release_overlay_callback_record(o);
        break;
    }
}
#endif

extern u8 D_005F10A0[];
extern u8 D_005F2558[];
extern u8 D_005F27B8[];
extern u8 D_005F27C8[];
extern u8 D_005F27D8[];
#ifndef VERSION_F2
extern u8 D_005F27E8[];

extern u8 D_005F27F8[];
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
char **f2_D_005DCD60[8] = {
    (char **)0x24a640, (char **)0x24a644, (char **)0x24a648, (char **)0x24a64c, (char **)0x24a650, (char **)0x24a654,
    (char **)0x24a658, (char **)0x24a65c,
};

char **D_005DCE10[8] = {
    (char **)0x24a6f0, (char **)0x24a6f4, (char **)0x24a6f8, (char **)0x24a6fc, (char **)0x24a700, (char **)0x24a704,
    (char **)0x24a708, (char **)0x24a70c,
};

char **D_005DCE30[4] = {
    (char **)0x24a710, (char **)0x24a714, (char **)0x24a718, (char **)0x24a71c,
};

char **D_005DCE40[8] = {
    (char **)0x24a720, (char **)0x24a724, (char **)0x24a728, (char **)0x24a72c, (char **)0x24a730, (char **)0x24a734,
    (char **)0x24a738, (char **)0x24a73c,
};

char **D_005DCE60[4] = {
    (char **)0x24a740, (char **)0x24a744, (char **)0x24a748, (char **)0x24a74c,
};

char **D_005DCEA0[8] = {
    (char **)0x24a780, (char **)0x24a784, (char **)0x24a788, (char **)0x24a78c, (char **)0x24a790, (char **)0x24a794,
    (char **)0x24a798, (char **)0x24a79c,
};

char **D_005DCEC0[4] = {
    (char **)0x24a7a0, (char **)0x24a7a4, (char **)0x24a7a8, (char **)0x24a7ac,
};
#else
char **D_005DE1C0[8] = {
    (char **)0x23b420, (char **)0x23b424, (char **)0x23b428, (char **)0x23b42c, (char **)0x23b430, (char **)0x23b434,
    (char **)0x23b438, (char **)0x23b43c,
};

char **D_005DE270[8] = {
    (char **)0x23b4d0, (char **)0x23b4d4, (char **)0x23b4d8, (char **)0x23b4dc, (char **)0x23b4e0, (char **)0x23b4e4,
    (char **)0x23b4e8, (char **)0x23b4ec,
};

char **D_005DE290[4] = {
    (char **)0x23b4f0, (char **)0x23b4f4, (char **)0x23b4f8, (char **)0x23b4fc,
};

char **D_005DE2A0[8] = {
    (char **)0x23b500, (char **)0x23b504, (char **)0x23b508, (char **)0x23b50c, (char **)0x23b510, (char **)0x23b514,
    (char **)0x23b518, (char **)0x23b51c,
};

char **D_005DE2C0[4] = {
    (char **)0x23b520, (char **)0x23b524, (char **)0x23b528, (char **)0x23b52c,
};

char **D_005DE300[8] = {
    (char **)0x23b560, (char **)0x23b564, (char **)0x23b568, (char **)0x23b56c, (char **)0x23b570, (char **)0x23b574,
    (char **)0x23b578, (char **)0x23b57c,
};

char **D_005DE320[4] = {
    (char **)0x23b580, (char **)0x23b584, NULL, NULL,
};
#endif

char D_005F27B0[16] =
    "KEVIN \0\0"
    "MARK  ";

#ifndef VERSION_F2
char D_005F27C0[16] =
    "JIM   \0\0"
    "GEORGE";
#endif

char D_005F27D0[16] =
    "DAVID \0\0"
    "ALYSSA";

char D_005F27E0[16] =
    "YOKO  \0\0"
    "CINDY ";

#ifdef VERSION_F2
char f2_D_005F0FF0[16] =
    "JIM   \0\0"
    "GEORGE";

char *f2_D_005DCEF0[12] = {
    (char *)D_005F27B0, (char *)D_005F2558, (char *)f2_D_005F0FF0, (char *)D_005F27B8, (char *)D_005F27D0,
    (char *)D_005F27C8, (char *)D_005F27E0, (char *)D_005F27D8, (char *)D_005F10A0, NULL, NULL, NULL,
};

char f2_D_005F90B0[24] = "%4d\216\236\212\324%2d\225\252%2d\225b";

char f2_D_005F90C8[] = "%10d\203|\203C\203\223\203g";

char f2_D_005F90D8[] = "%s=%3d\201\223  ";

char f2_D_005F90E8[] = "%7d.%03dkm";

char f2_D_005F90F8[] = "%3d\201\223";

char f2_D_005F9100[16] = "%s   %3d\201\223";

char f2_D_005F9110[32] = {
    37, 115, 37, 115, 37, 115, 0, 0, 37, 115, 37, 52, 100, -119, -15, 47, 37, 52, 100, -119, -15, 0, 0, 0, 37, 52,
    100, -119, -15, 0, 0, 0,
};

char f2_D_005F9130[16] = "%s  %3d\201\223";

char f2_D_005F9140[16] = "%s %4d\211\361";

char f2_D_005F9150[32] = {
    37, 115, 37, 50, 100, -114, -98, -118, -44, 37, 50, 100, -107, -86, 37, 50, 100, -107, 98, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
};
#else
u32 D_005F27F0[4] = {
    0x0000423AU, 0x00000000U, 0x0000433AU, 0x00000000U,
};

char *D_005DE330[24] = {
    (char *)D_005F27B0, (char *)D_005F27B8, (char *)D_005F27C0, (char *)D_005F27C8, (char *)D_005F27D0,
    (char *)D_005F27D8, (char *)D_005F27E0, (char *)D_005F27E8, (char *)D_005F2558, NULL, (char *)D_005F10A0,
    (char *)D_005F27F0, (char *)D_005F27F8, NULL, NULL, NULL, (char *)0xbf800000, NULL, (char *)0xffff, NULL, NULL,
    NULL, NULL, NULL,
};

char D_005FA640[24] = "%4d\216\236\212\324%2d\225\252%2d\225b";

char D_005FA658[] = "%10d\203|\203C\203\223\203g";

char D_005FA668[] = "%s=%3d\201\223  ";

char D_005FA678[] = "%7d.%03dkm";

char D_005FA688[] = "%3d\201\223";

char D_005FA690[16] = "%s   %3d\201\223";

char D_005FA6A0[32] = {
    37, 115, 37, 115, 37, 115, 0, 0, 37, 115, 37, 52, 100, -119, -15, 47, 37, 52, 100, -119, -15, 0, 0, 0, 37, 52,
    100, -119, -15, 0, 0, 0,
};

char D_005FA6C0[16] = "%s  %3d\201\223";

char D_005FA6D0[16] = "%s %4d\211\361";

char D_005FA6E0[32] = {
    37, 115, 37, 50, 100, -114, -98, -118, -44, 37, 50, 100, -107, -86, 37, 50, 100, -107, 98, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
};
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

