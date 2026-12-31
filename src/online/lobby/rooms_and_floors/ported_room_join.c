/* BOTH GAMES | online > lobby > rooms and floors > ported_room_join.c */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "netwk_ext_decls.h"
#include "netwk_yn.h"
#include "mcjob.h"
#include "room_join_and_create_steps_decls.h"



/* Joining step 2: when the chosen room's flag byte is set, the player types up to 8 letters on the soft keyboard (into
   D_005FFF42) and answers a two-choice question; the first choice, or a room without the flag, goes on to entering the
   room, the second back to the scenario list. Cancelling the keyboard only closes it in File 1; File 2 goes on as if
   the letters were confirmed.
   File 1 JP/US + File 2 only.
   Both games. */
void RoomJoin_EnterText(NetFrontWork *w) {
    s32 row;

    if (guard_selected_room_status() != 0) {
        w->step2 = 4;
        w->step3 = 0;
        return;
    }
    switch (w->step3) {
    case 0:
        row = cnLbc_CheckInFloorOrder(2) - 1;
        if (D_0062960F[row].unk0 == 0) {
            w->step3 = 9;
            break;
        }
        w->step3++;
        w->countdown = 0x10;
        create_overlay_layout_lists(5);
        return;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            memset(D_005FFF42, 0, 0x10);
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(1, 0, 8, (char *)D_005FFF42);
        }
        break;
    case 2:
#ifdef VERSION_F2_PAL
        switch ((s8)SoftKeyboard_move(D_005FFF42, *(volatile s32 *)&gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
#else
        switch ((s8)SoftKeyboard_move(D_005FFF42, gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
#endif
        case 0:
            break;
        case 1:
#if defined(VERSION_F2) || defined(VERSION_F1_US)   /* US File 1 goes on after a cancel too, as File 2 does */
        case -1:
#endif
            w->step3++;
            w->countdown = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
#if defined(VERSION_F1) && !defined(VERSION_F1_US)
        case -1:
#endif
            SoftKeyboard_exit();
            break;
        }
        break;
    case 3:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->countdown = 0x10;
            create_overlay_layout_lists(8);
        }
        break;
    case 4:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk43C = 0;
            spawn_menu_widgets_from_table(0x19, 0, &w->unk43C, 0);
        }
        break;
    case 5:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
        }
        break;
    case 6:
        if (cursor_nav_byte(&w->unk43C, 1, 3) == 0) {
            if (input_pressed(PAD_OK) != 0) {
                w->step3++;
                request_bank12_sound_by_event(1);
                w->countdown = 8;
            } else if (input_pressed(PAD_BACK) != 0 && w->unk43C == 0) {
                request_bank12_sound_by_event(2);
                w->unk43C = 1;
            }
        }
        break;
    case 7:
        w->countdown--;
        if (w->countdown < 0) {
            w->unk443 = 1;
            request_modal_close_by_id_or_all_marker(0x4C);
            switch (w->unk43C) {
            case 0:
                w->step3 = 9;
                break;
            case 1:
                w->step3++;
                break;
            }
        }
        break;
    case 8:
        w->step2 = 1;
        w->step3 = 0;
        break;
    case 9:
        w->step2 = 3;
        w->step3 = 0;
        break;
    }
}

/* Polls the memory card in slot 1 for the network settings screens.
   Both games. */
s32 yn_mc_device_check_all(YnCardCheck *c) {
    s32 result;

    switch (c->state) {
    case 0:
        c->state++;
        c->slot0Done = 0;
        c->okSlots = 0;
        c->slots3 = 0;
        McActInit(1);
        McActSave0Set(0, gOptionsWorkMemory[0] + 0x2FF000, 1);
        break;
    case 1:
        McActMain();
        result = McActResult();
        switch (result) {
        case MC_BAD_SAVE:
        case MC_NO_SAVE:
        case 0:
            McActCheckSet();
            c->okSlots |= 2;
            c->state = 2;
            return c->slots3 | c->okSlots;
        case MC_UNFORMATTED:
            McActCheckSet();
            c->okSlots |= 2;
            c->slots3 |= 2;
            c->state = 2;
            return c->slots3 | c->okSlots;
        case MC_BROKEN:
            McActCheckSet();
            c->state = 2;
            return c->slots3 | c->okSlots;
        case MC_BUSY:
            break;
        default:
            switch ((u8)result) {
            case 1:
                break;
            case 2:
                c->okSlots |= 2;
                c->slots3 |= 2;
                break;
            case 3:
            case 4:
                c->okSlots |= 2;
                break;
            }
            McActCheckSet();
            c->state = 2;
            return c->slots3 | c->okSlots;
        }
        break;
    case 2:
        McActMain();
        result = McActConChk(0);
        if (c->okSlots == 0) {
            if (result != 0) {
                c->state = 0;
                break;
            }
            return c->slots3 | c->okSlots;
        }
        if (result == 0) {
            c->state = 0;
            break;
        }
        return c->slots3 | c->okSlots;
    }
    return -1;
}
