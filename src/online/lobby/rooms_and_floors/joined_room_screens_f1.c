/* FILE 1 ONLY | online > lobby > rooms and floors > joined_room_screens_f1.c */
/* NETWK.BIN, File 1: the joined room's hand-over screens, its summary and its detail page. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

/* The room list's menu (4 entries when the room list has a fourth, else 3): joining checks the room has a free place,
   "turn" swaps the member and detail views and the cancel button jumps to the back entry.
   File 1 only. */
void RoomListMenu_Run(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    s32 n;

    if (w->unk94E != 0) {
        cursor_nav_byte(&l->choice, 3, 3);
        if (input_pressed(PAD_OK) != 0) {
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
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(US_F1(0xDD740, 0xDD6C0), 0xC9180)), l->rec[l->cur].info, F1_US(0xD0, 0xD4));
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                break;
            }
            request_bank12_sound_by_event(1);
            w->countdown = 1;
        } else if (input_pressed(PAD_BACK) != 0 && l->choice != 2) {
            request_bank12_sound_by_event(2);
            l->choice = 2;
            w->unk962 = 0;
        }
    } else {
        cursor_nav_byte(&l->choice, 2, 3);
        if (input_pressed(PAD_OK) != 0) {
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
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(US_F1(0xDD740, 0xDD6C0), 0xC9180)), l->rec[l->cur].info, F1_US(0xD0, 0xD4));
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                break;
            }
        } else if (input_pressed(PAD_BACK) != 0 && l->choice != 1) {
            request_bank12_sound_by_event(2);
            l->choice = 1;
            w->unk962 = 0;
        }
    }
}

/* Starts front end screen 4: clears its steps, resets the member list and the cursors.
   File 1 only. */
void init_joined_room_frontend_plain(void) {
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFront[0] = 4;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    Lb_mix_init_member();
    NetFront_ResetBackground((u8 *)gNetFront);
    D_0062E682[0] = 0;
    D_0062E680[0] = 1;
    D_0062E684[0] = 0;
    D_0062EB7D[0] = 0;
    D_0062EB7E[0] = 0;
}

void dispatch_handoff_phases(u8 *);
void Room_SendMatchData(NetFrontWork *);

/* Runs the hand-over screen the front end's second byte names: 0 its phases, 1 the member page, 2 the user search; then
   Room_SendMatchData when its timer is set. Does nothing while FrontEnd_HandleRequests says so.
   File 1 only. */
void dispatch_handoff_frontend(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            dispatch_handoff_phases(w);
            break;
        case 1:
            run_member_page(w);
            break;
        case 2:
            service_member_lookup_modal(w);
            break;
        }
        if (*(s16 *)(w + 0x43A) != 0) {
            Room_SendMatchData((NetFrontWork *)w);
        }
    }
}

void func_005B2B70();
void func_005B31B0();
void func_005B3B30();

/* Runs the hand-over phase the front end's step byte names: 0 Room_RequestTiming, 1 func_005B2B70, 2 Room_FillOwnRecord,
   3 func_005B31B0, 4 func_005B3B30.
   File 1 only. */
void dispatch_handoff_phases(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        Room_RequestTiming(o);
        break;
    case 1:
        func_005B2B70(o);
        break;
    case 2:
        Room_FillOwnRecord(o);
        break;
    case 3:
        func_005B31B0(o);
        break;
    case 4:
        func_005B3B30(o);
        break;
    }
}

void handle_room_member_names_answer();
void Annex_RequestMemberList(void (*)());
void Annex_RequestPlayerCount(void (*)());

/* Asks the server for two lists (Annex_RequestMemberList and Annex_RequestPlayerCount), waits for the answers and moves on.
   File 1 only. */
void func_005B2B70(s8 *w) {
    switch (w[0xF]) {
    case 0:
        start_request_timeout();
        Annex_RequestMemberList(handle_room_member_names_answer);
        Annex_RequestPlayerCount(AnnexCount_OnResult);
        w[0xF]++;
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        w[0xE]++;
        w[0xF] = 0;
        break;
    }
}

s32 RoomSlot_FindNextListed(s32 i, s32 dir);

/* The text of a listed room that the member view goes by: US File 1 reads the one after the 0x10-byte id. */
#ifdef VERSION_F1_US
#define SHOWN_NAME unk288
#else
#define SHOWN_NAME name
#endif

/* Steps the shown member with the page buttons through the listed members; returns 1 when the member shown changed or
   is not the one picked.
   File 1 only. */
s32 MemberView_Step(NetListedView *w) {
    s32 moved = 0;
    s8 cur;
    s32 i;

    if (input_pressed(0x800) != 0) {
        cur = w->cur;
        i = (u8)RoomSlot_FindNextListed(cur, 0);
        if ((u8)cur != i) {
            w->cur = i;
            moved = 1;
            request_bank12_sound_by_event(0);
        } else if (w->rec[w->cur].SHOWN_NAME[0] == 0) {
            w->cur = RoomSlot_FindNextListed(w->cur, 0);
            moved = 1;
        } else if (strcmp(w->picked.SHOWN_NAME, w->rec[w->cur].SHOWN_NAME) != 0) {
            moved = 1;
        }
    } else if (input_pressed(0x400) != 0) {
        cur = w->cur;
        i = (u8)RoomSlot_FindNextListed(cur, 1);
        if ((u8)cur != i) {
            w->cur = i;
            moved = 1;
            request_bank12_sound_by_event(0);
        } else if (w->rec[w->cur].SHOWN_NAME[0] == 0) {
            w->cur = RoomSlot_FindNextListed(w->cur, 1);
            moved = 1;
        } else if (strcmp(w->picked.SHOWN_NAME, w->rec[w->cur].SHOWN_NAME) != 0) {
            moved = 1;
        }
    }
    if (w->picked.SHOWN_NAME[0] == 0) {
        w->cur = RoomSlot_FindNextListed(w->cur, 0);
    }
    w->unk448 = w->cur;
    return moved;
}

void func_005B4890();

/* The room menu (member view): its text, the 4 or 3 entry menu and the cursors.
   File 1 only. */
void build_joined_room_summary(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x33;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)func_005B4890;
    func_005AB360();
    if ((menu = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
        return;
    }
    menu->inUse = 1;
    menu->drawn = 1;
    if (w->unk94E != 0) {
        menu->pic = 0x51;
        Caption_Spawn(9, 2, &l->choice);
    } else {
        menu->pic = 0x52;
        Caption_Spawn(0xA, 2, &l->choice);
    }
    menu->unk30 = 1;
    if (w->unk94E != 0) {
        l->choice = 1;
        spawn_menu_widgets_from_table(0xE, 0, (u8 *)&l->choice, 4);
    } else {
        l->choice = 0;
        spawn_menu_widgets_from_table(0xD, 0, (u8 *)&l->choice, 3);
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x35;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)Widget_PickPicture;
    o->unk3 = 0;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->task = (void *)draw_room_time_or_short_time_warning;
    alloc_chat_row_marker_cbs(0);
    enable_special_black_overlay_pass();
}

void func_005B6540();

/* The room menu (detail view): as build_joined_room_summary with the two detail pages.
   File 1 only. */
void build_joined_room_detail_panels_and_menu(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x63;
    o->unk30 = 1;
    o->channel = 1;
    o->task = (void *)func_005B4890;
    func_005AB360();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x65;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)func_005B6540;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x66;
    o->unk30 = 1;
    o->channel = 1;
    o->task = (void *)func_005B6540;
    if ((menu = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
        return;
    }
    menu->inUse = 1;
    menu->drawn = 1;
    if (w->unk94E != 0) {
        menu->pic = 0x51;
        Caption_Spawn(7, 2, &l->choice);
    } else {
        menu->pic = 0x52;
        Caption_Spawn(8, 2, &l->choice);
    }
    menu->unk30 = 1;
    if (w->unk94E != 0) {
        l->choice = 1;
        spawn_menu_widgets_from_table(0x1E, 0, (u8 *)&l->choice, 4);
    } else {
        l->choice = 0;
        spawn_menu_widgets_from_table(0x1D, 0, (u8 *)&l->choice, 3);
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x64;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->task = (void *)draw_room_time_or_short_time_warning;
    enable_special_black_overlay_pass();
}

/* The match details page: its text, the two panels and the 3 entry menu.
   File 1 only. */
void MatchDetails_Build(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x63;
    o->unk30 = 1;
    o->channel = 1;
    o->task = (void *)func_005B4890;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x65;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)func_005B6540;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x66;
    o->unk30 = 1;
    o->channel = 1;
    o->task = (void *)func_005B6540;
    if ((menu = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
        return;
    }
    menu->inUse = 1;
    menu->drawn = 1;
    menu->pic = 0x52;
    Caption_Spawn(0xD, 2, &l->choice);
    menu->unk30 = 1;
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1C, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x64;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    enable_special_black_overlay_pass();
}

/* Shows the picture of the character the shown member picked, at a place that depends on the character, at the bottom
   of the room detail page.
   File 1 only. */
void select_preview_icon(s8 *w) {
    NetMiniData *info = (NetMiniData *)(gScreenWorkMem[0] + BY_GAME(US_F1(0xDD740, 0xDD6C0), 0xC9180));
    s32 kind;
    s32 side;
    s16 x;
    s16 width;

    switch (w[4]) {
    case 0:
        w[4]++;
        w[1] = 1;
        w[3] = 0;
    case 1:
        if (info->kind == 0) {
            kind = info->id;
            side = info->sub;
            width = D_005E9AD0[side + kind * 3];
            switch (kind) {
            case 0: case 1: case 4: case 5: case 6:
                *(s16 *)(w + 0x26) = 0x35;
                break;
            case 2:
                if (side != 0) {
                    *(s16 *)(w + 0x26) = 0x31;
                } else {
                    *(s16 *)(w + 0x26) = 0x3A;
                }
                break;
            case 3:
                if (side != 0) {
                    *(s16 *)(w + 0x26) = 0x44;
                } else {
                    *(s16 *)(w + 0x26) = 0x2A;
                }
                break;
            case 7:
                if (side != 0) {
                    *(s16 *)(w + 0x26) = 0x3A;
                } else {
                    *(s16 *)(w + 0x26) = 0x35;
                }
                break;
            }
        } else {
            *(s16 *)(w + 0x26) = 0x31;
            width = 0xB8;
        }
        *(s16 *)(w + 0x28) = 0xE5;
        *(s16 *)(w + 0x22) = width;
        break;
    }
}

/* Sets the front end's second byte to 2 and clears its four step bytes.
   File 1 only. */
void reset_frontend_phases_and_set_mode_two(u8 *o) {
    o[1] = 2;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Sets the front end's second byte to 1 and clears its four step bytes.
   File 1 only. */
void set_screen_page_1(u8 *o) {
    o[1] = 1;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Places a mark beside slot w[2], and for slot 1 sizes its scroll bar, nine entries to a page.
   File 1 only. */
void func_005B6540(u8 *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    *(s16 *)(w + 0x26) = D_0023B7E8[w[2]][0];
    *(s16 *)(w + 0x28) = D_0023B7E8[w[2]][1];
    if (w[2] != 0) {
        *(u16 *)(w + 0x24) |= 0x200;
        *(s16 *)(w + 0x3C) = D_0023B7F0;
        count = gMemberLineCount[0];
        length = (s32)(160.0f * (count < 10 ? 1.0f : 9.0f / count));
        over = count - 9;
        if (over <= 0) {
            step = 0.0f;
        } else {
            step = (160.0f - length) / over;
        }
        *(s16 *)(w + 0x28) = (s16)(step * D_0062EBAE[0]) + 0x90;
        *(s16 *)(w + 0x3E) = length;
        if (*(s16 *)(w + 0x3E) < 2) {
            *(s16 *)(w + 0x3E) = 2;
        }
    }
}

s16 D_005E9AD0[136] = {
    165, 166, 165, 167, 168, 167, 169, 170, 169, 171, 172, 171,
    173, 174, 173, 175, 176, 177, 178, 179, 180, 181, 182, 183,
    184, 184, 184, 0, 0, 0, 0, 0, 113, 0, 0, 0,
    -29232, 91, 126, 0, 0, 0, -27680, 91, 127, 0, 256, 0,
    -27680, 91, 128, 0, 512, 0, -27680, 91, -1, 0, 0, 0,
    0, 0, 0, 0, 118, 0, 0, 0, -28608, 91, 105, 0,
    0, 0, -28016, 91, 106, 0, 256, 0, -28016, 91, 104, 1,
    512, 0, -28016, 91, 104, 2, 768, 0, -28016, 91, 104, 3,
    1024, 0, -28016, 91, 104, 4, 1280, 0, -28016, 91, 104, 5,
    1536, 0, -28016, 91, 104, 6, 1792, 0, -28016, 91, 104, 7,
    2048, 0, -28016, 91, -1, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};
