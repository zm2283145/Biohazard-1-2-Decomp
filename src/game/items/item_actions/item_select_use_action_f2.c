// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > item actions > item_select_use_action_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Which action File 2 starts when the item in the hand is used. */

#include "common.h"
#include "item_select_use_action_f2.h"

/* Starts the action that goes with the item in the hand: a shot, a throw, a blow, loading, or something special to the
   character.
   File 2 only. */
s32 Item_SelectUseAction(HandItemUser *o) {
    u8 item = o->inHand;

    if (gWeapons[o->weaponKind].flags & 2) {
        Player_UpdateGunElevation(o, 1);
    } else {
        Player_UpdateGunElevation(o, 0);
    }
    if (!o->weaponKind || (gWeapons[o->weaponKind].flags & 0x80000)) {
        if (o->character == 6) {
            if ((o->act[0] == 2 && o->act[1] == 0x32) || !(o->buttons & 2) || (o->buttons & 0x800)) {
                o->act[0] = 2;
                o->act[1] = 0x13;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        }
        o->act[0] = 2;
        o->act[1] = 3;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->act[1] == 0x32 && (gWeapons[o->weaponKind].flags & 0x200000)) {
        o->act[0] = 2;
        o->act[1] = 0x32;
        o->act[2] = 0x14;
        o->act[3] = 0;
        Char_SaveStart(o);
        if (gRoomItemCount[o->inHand].v == 0) {
            return 1;
        }
        Char_SendUpdate(o, 1);
        return 1;
    }
    if (gRoomItemCount[o->inHand].v == 0) {
        switch (o->type) {
        case 1:
            if (Char_CanLoadWeapon(o) != 0) {
                o->act[0] = 1;
                o->act[1] = 0x3F;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            break;
        }
        if (gWeapons[o->weaponKind].flags & 0x10) {
            o->act[0] = 2;
            o->act[1] = 2;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        return 1;
    }
    if (o->character == 4 && (gWeapons[o->weaponKind].flags & 0x400)) {
        o->act[0] = 2;
        o->act[1] = 0xD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->character == 2 && (D_006E5945[o->weaponKind].v == 4 || D_006E5945[o->weaponKind].v == 5)
        && flAbs(o->aim) <= 0x1555) {
        o->act[0] = 2;
        o->act[1] = 0x15;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (D_006E5945[o->weaponKind].v == 6) {
        o->act[0] = 2;
        o->act[1] = 0xB;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (D_006E5945[o->weaponKind].v == 9) {
        o->act[0] = 2;
        o->act[1] = 0x12;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (gWeapons[o->weaponKind].flags & 0x40000) {
        o->act[0] = 2;
        o->act[1] = 0xC;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (gWeapons[o->weaponKind].flags & 0x10) {
        o->act[0] = 2;
        o->act[1] = 2;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (ItemSlot_GetInfo(item)->flags & 0x1000000) {
        o->act[0] = 2;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->character == 1 && (gWeapons[o->weaponKind].flags & 0x10000) && (o->state & 0x800)) {
        o->act[0] = 2;
        o->act[1] = 0xE;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    o->act[0] = 2;
    o->act[1] = 3;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    return 1;
}
