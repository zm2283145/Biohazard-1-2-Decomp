/* FILE 2 ONLY | game > player > char_send_update_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 tells the others what our own character does. */

#include "common.h"
#include "char_send_update_f2.h"
#include "enums/actor_type.h"

/* Tells the others what our character does (kind 1), what it did with items (7), or what lies on the object it stands

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x16]; GridRow40 v[1]; } f_D_396E26;
} gRoomObjects;
#undef D_396E26
#define D_396E26 (gRoomObjects.f_D_396E26.v)
   on (9).
   File 2 only. */
void Char_SendOwnUpdate(DrawObjFull *o, u8 kind) {
    struct {
        u8 kind;
        u8 len;
        u8 unk2;
        u8 unk3;
        u8 data[60];
    } m;
    s32 pri = 4;

    if (!is_session_submode_1_or_2()) {
        return;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->kind != gGame.playerNo) {
            return;
        }
        break;
    default:
        return;
    }
    m.unk3 = 0;
    m.unk2 = 0;
    switch (kind) {
    case 0:
        return;
    case 1:
        pri = 4;
        o->status &= ~0x60000;
        if (get_session_mode_byte() == 1) {
            o->f2_unkBD3[0] = roll_eight_chances((ActorD *)o, (u16)o->weaponKind, D_00726F9C[(u16)o->weaponKind][0]);
        }
        m.kind = kind;
        m.len = 0x2C;
        m.data[0] = o->act[0];
        m.data[1] = o->act[1];
        m.data[2] = o->act[2];
        m.data[3] = o->act[3];
        *(s16 *)&m.data[4] = o->pos[0];
        *(f32 *)&m.data[8] = o->pos[1];
        *(s16 *)&m.data[6] = o->pos[2];
        *(s16 *)&m.data[0xC] = o->rot[1];
        *(s16 *)&m.data[0xE] = o->hp;
        *(s32 *)&m.data[0x10] = o->status;
        m.data[0x14] = o->room;
        m.data[0x15] = Player_GetVirusBandLocal();
        m.data[0x16] = o->handItem;
        m.data[0x17] = o->useItem;
        m.data[0x18] = o->unk_C80;
        m.data[0x19] = o->unkCB0;
        *(s16 *)&m.data[0x1A] = o->aimPitch;
        m.data[0x1C] = o->unkCDC;
        m.data[0x1E] = o->unk_CAA;
        m.data[0x1F] = o->unkCAB;
        m.data[0x21] = o->f2_unkBD3[0];
        if (o->flags & 0x20000000) {
            m.data[0x20] = 1;
        } else {
            m.data[0x20] = 0;
        }
        break;
    case 7:
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        *(u16 *)&m.data[0] = o->itemEvents;
        m.data[2] = o->itemA;
        m.data[3] = o->itemB;
        m.data[4] = o->itemHolder;
        m.data[5] = o->unkDA5;
        m.data[6] = o->useItem;
        break;
    case 9:
        m.kind = kind;
        m.len = 8;
        m.data[0] = o->unkCB0;
        m.data[1] = D_396E26[o->unkCB0].unk0;
        m.data[2] = D_396E26[o->unkCB0].unk1;
        m.data[3] = D_396E26[o->unkCB0].unk5;
        break;
    }
    Session_SendMessage(o->kind + 1, (u8 *)&m, 0, pri);
}
