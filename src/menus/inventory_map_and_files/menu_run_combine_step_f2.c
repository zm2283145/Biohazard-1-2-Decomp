// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > menu_run_combine_step_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 combines two items from the menu. */

#include "common.h"
#include "menu_run_combine_step_f2.h"

/* Combines the item with the one under the cursor: finds what the two make, lets the character do it, and puts the
   result back in its place. Returns 1 when it is over.
   File 2 only. */
s32 Menu_RunCombineStep(ItemMixer *o, u8 *item) {
    s32 act;
    s32 kind;
    u8 other;

    switch (D_00389745[0]) {
    case 0:
        if (!(o->pressed & 0x20)) {
            break;
        }
        if (o->flags & 0x20) {
            request_bank_zero_sound_event_three();
            return 1;
        }
        if (D_00389742[0] < 4) {
            kind = (s16)(s32)Item_GetCombineKind(*item, o->held[D_00389742[0]]);
            if (kind == 0) {
                request_bank_zero_sound_event_three();
                return 1;
            }
        } else {
            if (!(o->character < 6)) {
                return 1;
            }
            kind = (s16)(u8)(s16)(s32)Item_GetCombineKind(*item, o->held[4]);
            if (kind == 0) {
                request_bank_zero_sound_event_three();
                return 1;
            }
        }
        o->first = *item;
        if (D_00389742[0] < 4) {
            o->second = o->held[D_00389742[0]];
        } else {
            o->second = o->held[4];
        }
        act = (u8)Item_FindPairAction(o, &o->first, &o->second);
        switch ((s16)kind) {
        case 7:
        case 8:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
            act = 0;
            break;
        }
        if ((u8)act == 0xFF) {
            request_bank_zero_sound_event_three();
            return 1;
        }
        if (act != 0) {
            o->asked = o->first;
            o->motionKind = 0x1C;
            o->act[0] = 1;
            o->act[1] = 0x40;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->act[3] = act;
            Char_SendUpdate(o, 1);
            D_00389745[0] = 1;
            o->pressed &= ~0x20;
            request_bank_zero_sound_event_zero();
            return 0;
        }
        switch ((s16)kind) {
        case 7:
        case 8:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
            break;
        default:
            if (o->first == o->inHand || o->second == o->inHand) {
                ItemSlot_PutAway(o->inHand);
                o->inHand = 0;
                o->weaponKind = 0;
            }
            break;
        case 0x1A:
            func_005C8220(o, &o->held[(u8)Char_GetItemPlace(o, o->first)]);
            return 1;
        case 0x1B:
            func_005C8220(o, &o->held[(u8)Char_GetItemPlace(o, o->second)]);
            return 1;
        }
        o->lastFirst = *item;
        if (D_00389742[0] < 4) {
            o->lastSecond = o->held[D_00389742[0]];
        } else {
            o->lastSecond = o->held[4];
        }
        if (((ItemPageCursor *)D_00389742)->row < 4) {
            other = o->held[((ItemPageCursor *)D_00389742)->row];
        } else {
            other = o->held[4];
        }
        switch ((s8)Item_Combine(*item, other)) {
        case 0:
            request_bank_zero_sound_event_three();
            break;
        case 1:
            play_bank_sound_default(5, 0);
            mark_own_items_changed(o);
            request_bank_zero_sound_event_zero();
            break;
        case 2:
            play_bank_sound_default(5, 0);
            if (*item == o->inHand) {
                ItemSlot_PutAway(*item);
                o->inHand = 0;
                o->weaponKind = 0;
            }
            *item = 0;
            Char_TidyItems(o);
            mark_own_items_changed(o);
            request_bank_zero_sound_event_zero();
            break;
        case 3:
            play_bank_sound_default(5, 0);
            if (D_00389742[0] < 4) {
                if (o->held[D_00389742[0]] == o->inHand) {
                    ItemSlot_PutAway(o->inHand);
                    o->inHand = 0;
                    o->weaponKind = 0;
                }
                o->held[D_00389742[0]] = 0;
            } else {
                if (o->held[4] == o->inHand) {
                    ItemSlot_PutAway(o->inHand);
                    o->inHand = 0;
                    o->weaponKind = 0;
                }
                o->held[4] = 0;
            }
            Char_TidyItems(o);
            mark_own_items_changed(o);
            request_bank_zero_sound_event_zero();
            break;
        }
        o->weaponKind = Char_GetHeldWeaponKind(o);
        break;
    case 1:
        if (o->motionKind == 0x1C || o->motionKind == 0x17) {
            break;
        }
        return 1;
        break;
    default:
        break;
    }
    return 0;
}
