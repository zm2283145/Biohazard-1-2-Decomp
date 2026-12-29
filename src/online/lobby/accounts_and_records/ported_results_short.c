/* BOTH GAMES | online > lobby > accounts and records > ported_results_short.c */
#include "netwk_arealist.h"
/* BOTH GAMES | online > lobby > accounts and records > ported_results_short.c */
#include "common.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "netwk_widget.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "netwk_message_boxes.h"
#include "online_lobby_chat_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_types.h"
#include "cri/string_2.h"
#include "results_and_rankings_short_decls.h"
#include "netwk_ext_decls.h"

void func_005AF970(NetResult);

#ifdef VERSION_F2
#define MEMBER_VIEW_STEP MemberList_ShiftShown /* File 2's function for the same step */
#else
#define MEMBER_VIEW_STEP MemberView_Step
#endif
void func_005AF970();
void Lobby_ReadRoomName(u16, u8 *);

/* Reads the chosen plaza's room rules from the server, then copies the rooms found into the room list and fills the
   scenario pick list.
   File 1 JP/US + File 2 only.
   Both games. */
void RoomEntry_ReadRules(NetFrontWork *w) {
    s32 id = cnLbc_CheckInFloorOrder(2);
    s32 i;
    s32 k;
    NetSnapRoom *s;
    NetAreaList *r;
    u8 *n;
    s32 j;
    NetSnapList list;

    switch (w->step3) {
    case 0:
        w->step3++;
        w->countdown = 0x10;
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0xA, 0xB);
            cnLBS_Read_RoomRuleAllocation(id, func_005AF970);
        }
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        w->step2++;
        w->step3 = 0;
        ((NetListedView *)w)->cur = 0;
        w->unk94C = 1;
        snapshot_area_data_block(id, &list);
        memset(gNetAreaList, 0, 0x29555);
        *(u8 *)gNetAreaList = list.data[0];
        D_005FFF41[0] = list.data[1];
        D_005FFF94[0] = list.data[2];
#if defined(VERSION_F2) || defined(VERSION_F1_US)
        if (*(u8 *)gNetAreaList == 0) {
            Lobby_ReadRoomName((u16)id, PlazaInfo[id - 1].name);
        }
#endif
        for (i = 0; i < D_005FFF94[0]; i++) {
            s = (NetSnapRoom *)&list.data[i * NET_SNAP_ROOM_SIZE];
            r = &gNetAreaList[i];
            strcpy(r->name, s->name);
            r->enabled = s->unk45;
            r->count = s->count;
            r->unk99 = r->cur = s->unk47;
            for (n = &r->count, k = 0; k < *n; k++) {
                strcpy(r->member[k], s->member[k]);
            }
            for (k = 0; k < 32; k++) {
                r->linkCount[k] = s->unk888[k];
                for (j = 0; j < 32; j++) {
                    r->link[k][j].row = s->grid[k][j][0];
                    r->link[k][j].lo = s->grid[k][j][1];
                    r->link[k][j].hi = s->grid[k][j][2];
                }
            }
        }
        clear_overlay_callback_pool();
        spawn_room_entry_widgets(2);
#ifdef VERSION_F2
        ScenarioPick_Fill(w);
#else
        memset(w->pick, -1, sizeof(w->pick));
        w->picks = 0;
        for (i = 0; i <= 4; i++) {
            if (gSystemSave.file[0].unk1CC8[i >> 5] & (1 << (i % 32))) {
                w->pick[w->picks] = i;
                w->picks++;
            }
        }
        w->picked = 0;
        w->unk6 = w->pick[0];
        w->unk4 = 0;
#endif
        break;
    }
}

/* The text of a listed room that this screen goes by: US File 1 reads the one after the 0x10-byte id. */
#ifdef VERSION_F1_US
#define SHOWN_NAME unk288
#else
#define SHOWN_NAME name
#endif

/* The hand-over screen's member page: builds the room's detail or the match details, shows the picked member's
   record (copied from the four members' records whenever the member shown changes), and runs the menu under it: its
   second entry goes on to the next phase, its third swaps the two views, cancel jumps to the second. The record's
   text scrolls when it is longer than five lines; in the other view the shoulder buttons turn the page.
   File 1 JP/US + File 2 only.
   Both games. */
void Handoff_RunMemberScreen(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetPlayerRec *shown;
    NetPlayerRec *p;
    s32 i;

    switch (w->step2) {
    case 0:
        /* match: both builders are called with w although they take nothing from it here: it is still in a0 */
        if (w->step3 == 0) {
            RoomDetail_Build(w);
        } else {
#ifdef VERSION_F2
            func_005B00C0(w);
#else
            MatchDetails_Build(w);
#endif
        }
        w->step2++;
        w->countdown = 0xA;
        w->unk456 = 1;
        *(s16 *)w->unk43A = 1;
        D_0023C1C8 = 0;
        w->unk97E = 0;
        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
        shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
        p += l->cur;
        memcpy(shown, p, sizeof(NetPlayerRec));
        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)), l->rec[l->cur].info, F1_US(0xD0, 0xD4));
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            w->step2++;
            w->unk450 = 1;
        }
        break;
    case 2:
        w->unk962 = 1;
        if (w->step3 == 0) {
            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
            if (shown->unk3 == 0) {
                for (i = 0; i < 4; i++, p++) {
                    if (p->name[0] != 0 && strcmp(shown->name, p->name) == 0 && p->unk3 != 0) {
                        memcpy(shown, p, sizeof(NetPlayerRec));
                        break;
                    }
                }
            }
            D_0023C1C4 = func_00822DD0(shown->unk20);
#ifdef VERSION_F2
            softkbd_try_open();
#endif
            if (run_chat_line() == 0) {
#ifndef VERSION_F2
                if (open_chat_line_on_key() != 0) {
                    break;
                }
#endif
                if (cursor_nav_byte(&l->choice, 2, 3) == 0) {
                    if (D_0023C1C4 > 5) {
                        cursor_nav_short(&D_0023C1C8, (u16)(D_0023C1C4 - 5), 2);
                    }
                    if (input_pressed(NET_PAD_OK) != 0) {
                        switch (l->choice) {
                        case 0:
                            break;
                        case 1:
                            w->step++;
                            w->step2 = 2;
                            w->step3 = 0;
                            w->unk962 = 0;
                            *(s16 *)w->unk43A = 0;
                            request_bank12_sound_by_event(1);
                            return;
                        case 2:
                            w->step2 = 0;
                            w->step3 ^= 1;
                            l->unk8D8 = l->choice;
#ifdef VERSION_F2
                            if (l->rec[l->cur].SHOWN_NAME[0] == 0) {
                                l->cur = 0;
                            }
                            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                            p += l->cur;
                            if (w->step3 == 0) {
                                shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                                memcpy(shown, p, sizeof(NetPlayerRec));
                                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)), l->rec[l->cur].info,
                                       F1_US(0xD0, 0xD4));
                                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                            }
#else
                            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                            p += l->cur;
                            memcpy(shown, p, sizeof(NetPlayerRec));
                            memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)), l->rec[l->cur].info, F1_US(0xD0, 0xD4));
                            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
#endif
                            request_bank12_sound_by_event(1);
                            break;
                        }
                        w->countdown = 1;
                    } else if (input_pressed(NET_PAD_BACK) != 0) {
                        if (l->choice != 1) {
                            request_bank12_sound_by_event(2);
                            l->choice = 1;
                        }
                    } else if (MEMBER_VIEW_STEP(w) != 0) {
                        D_0023C1C8 = 0;
                        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                        shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                        p += l->cur;
                        memcpy(shown, p, sizeof(NetPlayerRec));
                        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)), l->rec[l->cur].info, F1_US(0xD0, 0xD4));
                        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                    }
                }
            }
        } else {
            if (MEMBER_VIEW_STEP(w) != 0) {
                p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                p += l->cur;
                memcpy(shown, p, sizeof(NetPlayerRec));
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)), l->rec[l->cur].info, F1_US(0xD0, 0xD4));
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
            } else if (input_pressed(0x80) != 0) {
                (*(s8 *)&w->unk97B)++;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (input_pressed(0x40) != 0) {
                (*(s8 *)&w->unk97B)--;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (gMemberLineCount[0] <= 9
                       || cursor_nav_byte((s8 *)&w->unk97E, (u8)(gMemberLineCount[0] - 9), 2) == 0) {
                cursor_nav_byte(&l->choice, 2, 3);
                if (input_pressed(NET_PAD_OK) != 0) {
                    switch (l->choice) {
                    case 0:
                        break;
                    case 1:
                        w->step++;
                        w->step2 = 2;
                        w->step3 = 0;
                        w->unk962 = 0;
                        *(s16 *)w->unk43A = 0;
                        request_bank12_sound_by_event(1);
                        return;
                    case 2:
                        w->step2 = 0;
                        w->step3 ^= 1;
                        l->unk8D8 = l->choice;
#ifdef VERSION_F2
                        if (l->rec[l->cur].SHOWN_NAME[0] == 0) {
                            l->cur = 0;
                        }
                        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                        p += l->cur;
                        if (w->step3 != 0) {
                            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                            memcpy(shown, p, sizeof(NetPlayerRec));
                            memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)), l->rec[l->cur].info, F1_US(0xD0, 0xD4));
                            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                        }
#else
                        p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
                        shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
                        p += l->cur;
                        memcpy(shown, p, sizeof(NetPlayerRec));
                        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)), l->rec[l->cur].info, F1_US(0xD0, 0xD4));
                        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
#endif
                        request_bank12_sound_by_event(1);
                        break;
                    }
                    w->countdown = 1;
                } else if (input_pressed(NET_PAD_BACK) != 0 && l->choice != 1) {
                    request_bank12_sound_by_event(2);
                    l->choice = 1;
                }
            }
            PlayRecord_FillPage(w);
        }
        if (l->picked.SHOWN_NAME[0] == 0) {
            D_0023C1C8 = 0;
            p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048));
            shown = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), 0xC50C8));
            p += l->cur;
            memcpy(shown, p, sizeof(NetPlayerRec));
            memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), 0xC9180)), l->rec[l->cur].info, F1_US(0xD0, 0xD4));
            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        }
        break;
    }
}
