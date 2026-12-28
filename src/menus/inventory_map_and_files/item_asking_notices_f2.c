// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > item_asking_notices_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's lines on the item screen when one player asks another for an item. */

#include "common.h"
#include "item_asking_notices_f2.h"

u8 D_007550A0[16] = {
    0x0A, 0x25, 0x73, 0x25, 0x73, 0x25, 0x73, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_00755090[16] =
    "%s%s%s\0\0"
    "<P>";

/* Shows help line 0x13 (mode 0) or 0x16 with the character's name in it, in the middle of the screen.

extern union {

extern union {

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x3EA]; PlayerHalf v[1]; } f_D_47CDDA;
    struct { u8 _pad[0x3EC]; PlayerByte v[1]; } f_D_47CDDC;
    struct { u8 _pad[0x3F4]; PlayerHalf v[1]; } f_D_47CDE4;
    struct { u8 _pad[0x3F6]; PlayerByte v[1]; } f_D_47CDE6;
} D_47C9F0;
#undef D_47CDDA
#define D_47CDDA (D_47C9F0.f_D_47CDDA.v)
#undef D_47CDDC
#define D_47CDDC (D_47C9F0.f_D_47CDDC.v)
#undef D_47CDE4
#define D_47CDE4 (D_47C9F0.f_D_47CDE4.v)
#undef D_47CDE6
#define D_47CDE6 (D_47C9F0.f_D_47CDE6.v)
    u8 _non_gp[16];
    struct { u8 _pad[0x4]; PlayerByte v[1]; } f_D_47C8E4;
} D_47C8E0;
#undef D_47C8E4
#define D_47C8E4 (D_47C8E0.f_D_47C8E4.v)
    u8 _non_gp[16];
    struct { u8 _pad[0x100]; u8 v[1]; } f_D_00720890;
} D_00720790;
#undef D_00720890
#define D_00720890 (D_00720790.f_D_00720890.v)
   File 2 only. */
void ItemNotice_ShowCharacterLine(DrawObjFull *o, u8 mode) {
    char name[32];
    char text[128];
    char tail[32];
    s32 n;

    if (o->npcModel == 0) {
        strcpy(name, get_default_character_name_unchecked(o->character));
    } else {
        n = find_npc_model_name_index(o->npcModel - 1);
        if (n >= 0) {
            strcpy(name, get_alternate_character_name(n));
        } else {
            name[0] = 0;
        }
    }
    if (mode == 0) {
        strcpy(text, get_inventory_action_help_text_unchecked(0x13));
    } else {
        strcpy(text, get_inventory_action_help_text_unchecked(0x16));
    }
    split_text_at_tag(text, tail, D_00755098);
    sprintf(D_00720890, D_007550A0, text, name, tail);
    n = measure_text_width(D_00720890);
    create_text_message_unless_suppressed(7, (640 - n * 10) / 2, 0x17C, 0x5A, 0x14, D_00720890);
}

/* Tells another player about an item: with a message online, on this machine's own screen otherwise.
   File 2 only. */
void ItemNotice_SendOrShow(s32 from, s32 to, s32 item, s32 count, s32 guest) {
    ItemNoticeMsg msg;

    if (is_session_submode_1_or_2() == 0) {
        show_item_notice_lines((u16)item, from, guest);
        return;
    }
    if (from == gGame.playerNo) {
        msg.kind = 0xD;
        msg.size = 8;
        msg.item = item;
        msg.unk2 = 0;
        msg.to = to;
        msg.guest = guest;
        func_001AF000(from + 1, &msg, 0, 4);
        if (is_session_offline() == 1 && D_47C8E4[to].v != 0 && D_47BF12[from].v == D_47BF12[to].v) {
            if (guest == 0) {
                D_47CDDA[to].v = 0x96;
                D_47CDDC[to].v = count;
            } else {
                D_47CDE4[to].v = 0x96;
                D_47CDE6[to].v = count;
            }
        }
    }
}
