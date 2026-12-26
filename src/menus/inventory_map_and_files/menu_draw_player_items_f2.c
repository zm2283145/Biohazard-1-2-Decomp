// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > menu_draw_player_items_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 draws the item page of a player. */

#include "common.h"
#include "menu_draw_player_items_f2.h"

/* Draws the items of one player: the frame, the name, the state of health and the picture of each item.
   File 2 only. */
void Menu_DrawPlayerItems(s32 player, s32 slot) {
    ItemPageSprite s;
    ItemPageSprite *p;
    ItemPageSprite *q;
    s32 i;
    u32 color;
    ItemPageOwner *pl;
    ItemPicture *icon;

    pl = &gPlayers[player];
    for (i = 0, p = D_0073F970; p->id >= 0; i++) {
        s = *p++;
        s.x += D_0073F940[slot].x;
        s.y += D_0073F940[slot].y;
        switch (i) {
        case 0:
            color = D_0073F950[D_00720B80.state[player]];
            break;
        case 1:
            color = -1;
            break;
        case 2:
            if (pl->npcModel != 0) {
                continue;
            }
            color = -1;
            s.id += pl->character;
            icon = &gMenuIcons[s.id];
            s.w = icon->w;
            s.h = icon->h;
            break;
        case 3:
            s.id += D_00720B80.health[player];
            color = -1;
            if (s.id > 0x78) {
                s.id = 0x78;
            }
            break;
        case 4:
            color = -1;
            s.id += D_00720B80.state[player];
            icon = &gMenuIcons[s.id];
            s.w = icon->w;
            s.h = icon->h;
            break;
        }
        draw_ui_sprites(&s, 1, color);
    }
    if (player != D_4912BD[0] && gPlayerItemsHidden[player] == 1) {
        p = D_0073FA10;
        q = D_0073FAF0;
    } else if (pl->character == 6 && player != D_4912BD[0]) {
        p = D_0073FA10;
        q = D_0073FAF0;
    } else {
        p = D_0073F9D0;
        q = D_0073FAB0;
    }
    for (i = 0; p->id >= 0; i++, q++) {
        s = *p++;
        s.x += D_0073F9C0[slot].x;
        s.y += D_0073F9C0[slot].y;
        draw_ui_sprites(&s, 1, -1);
        if (gItemPagePart[0] != 1 && gBoxPickEnded[0] != 0 && player == gUiScreen->sel && i == gItemRequestRow[0]) {
            s = *q;
            s.x += D_0073F9C0[slot].x;
            s.y += D_0073F9C0[slot].y;
            draw_ui_sprites(&s, 1, -1);
        }
        if (gItemMessageShown[0] != 0 && player == gUiScreen->sel && i == gBoxTargetRow[0]) {
            s = *q;
            s.x += D_0073F9C0[slot].x;
            s.y += D_0073F9C0[slot].y;
            draw_ui_sprites(&s, 1, 0xFFFF0000);
        }
    }
    if (player == D_4912BD[0] && gItemPagePart[0] != 1) {
        if (gBoxPickEnded[0] != 0 && player == gUiScreen->sel && i == gItemRequestRow[0]) {
            draw_ui_sprites(D_0073FA8C, 1, -1);
        }
        if (gItemMessageShown[0] != 0 && player == gUiScreen->sel && i == gBoxTargetRow[0]) {
            draw_ui_sprites(D_0073FA8C, 1, 0xFFFF0000);
        }
    }
    ItemScreen_DrawPlayerItems(player, slot);
    if (player == D_4912BD[0] && gItemSelecting[0] != 1) {
        draw_ui_sprites(D_0073FA80, 1, -1);
        if (gItemPagePart[0] == 1) {
            draw_ui_sprites(D_0073FA8C, 1, -1);
        }
    }
}
