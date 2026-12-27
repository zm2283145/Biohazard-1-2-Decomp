// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | menus > inventory map and files > player_item_panel_f1.c */
/* File 1's inventory screen: draws one character's status card, item slot frames, cursor highlights and item icons. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "uiscreen.h"

typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UiSprite;

typedef struct {
    u8 pad[6];
    u8 w;
    u8 h;
} AtlasEntry;

extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern UiSprite D_006FEB60[];
extern s16 D_006FEB30[][2];
extern u32 D_006FEB40[];
extern AtlasEntry D_006FE570[];
extern u8 D_00720B80[];
extern u8 D_00720B81[];
extern u8 D_00720B8C[];
extern u8 D_00720B92[];
extern u8 D_00720B98[];
extern u8 D_00720BA2[];
extern u8 D_00720BA3[];
extern u8 D_00720BD5[];
extern UiSprite D_006FEBC0[];
extern UiSprite D_006FEC00[];
extern UiSprite D_006FECA0[];
extern UiSprite D_006FECE0[];
extern s16 D_006FEBB0[][2];
extern UiSprite D_006FEC70;
extern UiSprite D_006FEC7C;

void draw_ui_sprites(UiSprite *s, s32 n, u32 color);
void draw_player_item_grid(s32 player, s32 slot);

/* Draws one character's status card, item slot frames, cursor highlights, item icons and special slot on the item screen.
   File 1 only. */
void draw_player_item_panel(s32 player, s32 slot) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: the disc's code needs this order of the locals */
    s32 i;
    DrawObjFull *o;
    UiSprite *p;
    UiSprite *hl;
    s16 *px;
    s16 *py;
    AtlasEntry *e;
    UiSprite s;
    s32 j;
    u32 color;
#else
    UiSprite s;
    DrawObjFull *o;
    UiSprite *p;
    UiSprite *hl;
    s16 *px;
    s16 *py;
    AtlasEntry *e;
    s32 i;
    s32 j;
    u32 color;
#endif

    i = 0;
    p = D_006FEB60;
    px = &s.x;
    o = &gPlayers[player];
    py = &s.y;
    for (; p->id >= 0; i++) {
        s = *p++;
        *px += D_006FEB30[slot][0];
        *py += D_006FEB30[slot][1];
        switch (i) {
        case 0:
            color = D_006FEB40[D_00720B80[player + 0x49]];
            break;
        case 1:
            color = -1;
            break;
        case 2:
            if (o->npcModel != 0) {
                continue;
            }
            color = -1;
            s.id += o->character;
            e = &D_006FE570[s.id];
            s.w = e->w;
            s.h = e->h;
            break;
        case 3:
            s.id += D_00720B80[player + 0x51];
            color = -1;
            if (s.id > 0x78) {
                s.id = 0x78;
            }
            break;
        case 4:
            color = -1;
            s.id += D_00720B80[player + 0x49];
            e = &D_006FE570[s.id];
            s.w = e->w;
            s.h = e->h;
            break;
        default:
            goto draw_first;
        }
draw_first:
        draw_ui_sprites(&s, 1, color);
    }

    if (player != gGamePlayerNo[0] && D_00720BD5[player] == 1) {
        p = D_006FEC00;
        hl = D_006FECE0;
    } else if (o->character == 6 && player != gGamePlayerNo[0]) {
        p = D_006FEC00;
        hl = D_006FECE0;
    } else {
        p = D_006FEBC0;
        hl = D_006FECA0;
    }

    for (j = 0; p->id >= 0; j++, hl++) {
        s = *p++;
        *px += D_006FEBB0[slot][0];
        *py += D_006FEBB0[slot][1];
        draw_ui_sprites(&s, 1, -1);
        if (D_00720B98[0] != 1 && D_00720BA2[0] != 0 && player == D_0023BFBC->sel && j == D_00720B8C[0]) {
            s = *hl;
            *px += D_006FEBB0[slot][0];
            *py += D_006FEBB0[slot][1];
            draw_ui_sprites(&s, 1, -1);
        }
        if (D_00720BA3[0] != 0 && player == D_0023BFBC->sel && j == D_00720B92[0]) {
            s = *hl;
            *px += D_006FEBB0[slot][0];
            *py += D_006FEBB0[slot][1];
            draw_ui_sprites(&s, 1, 0xFFFF0000);
        }
    }

    if (player == gGamePlayerNo[0] && D_00720B98[0] != 1) {
        if (D_00720BA2[0] != 0 && player == D_0023BFBC->sel && j == D_00720B8C[0]) {
            draw_ui_sprites(&D_006FEC7C, 1, -1);
        }
        if (D_00720BA3[0] != 0 && player == D_0023BFBC->sel && j == D_00720B92[0]) {
            draw_ui_sprites(&D_006FEC7C, 1, 0xFFFF0000);
        }
    }

    draw_player_item_grid(player, slot);

    if (player == gGamePlayerNo[0] && D_00720B81[0] != 1) {
        draw_ui_sprites(&D_006FEC70, 1, -1);
        if (D_00720B98[0] == 1) {
            draw_ui_sprites(&D_006FEC7C, 1, -1);
        }
    }
}
