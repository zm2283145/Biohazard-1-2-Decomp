/* FILE 2 ONLY | menus > inventory map and files > files_and_map_24_f2.c */
/* The file, map, message and inventory screens. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "savedtarget.h"
#include "gamedecl.h"

extern u8 *D_24B22C;
extern u8 D_00720BE4[];
extern u8 D_00720BE0[];
extern u8 D_00723F9E[];

extern u8 D_00720BE5[];
extern u8 D_00720790[];
extern u8 D_00755090[];
extern u8 D_00755088[];
u8 *resolve_and_decode_item_name_for_obtained_notification_candidate(s32 item);
u8 *get_inventory_action_help_text_unchecked(s32 id);
u8 *strcpy(u8 *dst, u8 *src);
s32 sprintf(u8 *buf, u8 *fmt, ...);
void func_006BC7B0(u8 *label, u8 *fit, u8 *fmt);
s32 func_1B6350(u8 *s);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);

/* Returns the byte at 0x3077 of the menu state (in the high half) and the page being read (0x307F) while a file is
   open, otherwise -1. */
s32 func_006BBD10(void) {
    s32 r = -1;

    if (D_24B22C != NULL && func_006AC490() != 0) {
        if (D_00720BE4[0] == 1) {
            if (D_00723F9E[0] == 2 && D_00720BE0[0] == 3) {
                r = (D_24B22C[0x3077] << 16) | D_24B22C[0x307F];
            }
        }
    }
    return r;
}

/* Shows the "obtained <item>" line, centred, when the item went to the local player. */
void show_local_player_obtained_item_text(s32 item, u8 slot) {
    u8 labelBuf[0x40];
    u8 fitBuf[0x40];
    u8 *name;
    s32 x;
    s32 len;

    if (slot == D_0048BF7D[0] && D_00720BE5[0] != 0x10) {
        D_00720790[0] = 0;
        name = resolve_and_decode_item_name_for_obtained_notification_candidate(item);
        strcpy(labelBuf, get_inventory_action_help_text_unchecked(0x1B));
        func_006BC7B0(labelBuf, fitBuf, D_00755088);
        sprintf(D_00720790, D_00755090, labelBuf, name, fitBuf);
        len = func_1B6350(D_00720790);
        x = (0x280 - len * 10) / 2;
        create_text_message_unless_suppressed(7, x, 0x17C, 0x5A, 0x14, D_00720790);
    }
}
