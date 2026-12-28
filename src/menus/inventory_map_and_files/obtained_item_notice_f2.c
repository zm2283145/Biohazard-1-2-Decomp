/* FILE 2 ONLY | menus > inventory map and files > obtained_item_notice_f2.c */
/* The "obtained item" notice (File 2): show_local_player_obtained_item_text, and get_open_file_page which a script
   condition reads. */

#include "common.h"
#include "menu_ver.h"
#include "inventory_screens_f2.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "savedtarget.h"
#include "gamedecl.h"

extern u8 *D_24B22C;
extern u8 gOpenMenuPage[];
extern u8 D_00720BE0[];
extern u8 D_00723F9E[];

extern u8 D_00720BE5[];
extern u8 D_00720790[];
extern u8 D_00755090[];
extern u8 D_00755088[];
u8 *get_item_name_text(s32 item);
u8 *get_inventory_action_help_text_unchecked(s32 id);
u8 *strcpy(u8 *dst, u8 *src);
s32 sprintf(u8 *buf, u8 *fmt, ...);
void split_text_at_tag(u8 *label, u8 *fit, u8 *fmt);
s32 count_text_cells_by_encoding(u8 *s);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);

/* While a file is open on the item screen's page 2, returns the file's number (the screen state's byte 0x3077, in the
   high half) and the page being read (low half); otherwise -1.
   File 2 only. */
s32 get_open_file_page(void) {
    s32 r = -1;

    if (D_24B22C != NULL && func_006AC490() != 0) {
        if (gOpenMenuPage[0] == 1) {
            if (D_00723F9E[0] == 2 && D_00720BE0[0] == 3) {
                r = (D_24B22C[MENU_AT(0x3077)] << 16) | D_24B22C[MENU_AT(0x307F)];
            }
        }
    }
    return r;
}

/* Shows the "obtained <item>" line, centred, when the item went to the local player.
   File 2 only. */
void show_local_player_obtained_item_text(s32 item, u8 slot) {
    u8 labelBuf[0x40];
    u8 fitBuf[0x40];
    u8 *name;
    s32 x;
    s32 len;

    if (slot == gGamePlayerNo[0] && D_00720BE5[0] != 0x10) {
        D_00720790[0] = 0;
        name = get_item_name_text(item);
        strcpy(labelBuf, get_inventory_action_help_text_unchecked(0x1B));
        split_text_at_tag(labelBuf, fitBuf, D_00755088);
        sprintf(D_00720790, D_00755090, labelBuf, name, fitBuf);
        len = count_text_cells_by_encoding(D_00720790);
        x = (0x280 - len * 10) / 2;
        create_text_message_unless_suppressed(7, x, 0x17C, 0x5A, 0x14, D_00720790);
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u8 D_00755088[4] = {
    0x3C, 0x49, 0x3E, 0,
};
