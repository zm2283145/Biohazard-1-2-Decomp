/* FILE 2 ONLY | menus > inventory map and files > status_menu_open_f2.c */
/* GAME.BIN, File 2: opening the status menu, File 2's copy of func_006AE420 (files_and_map_13_f1.c). */

#include "common.h"
#include "menu_ver.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "ver.h"
#include "item.h"
#include "uiscreen.h"

/* D_00720BE0 as func_006AE420 sees it: the menu page, the status menu's mode and the screen state D_0023BFBC points
   at (0x10 on). */
typedef struct {
    u8 page[4];
    u8 mode;                /* 0x4: 0 closed, 1 the items, 2 the map, 3 the files list, 4 and 5 the files */
    u8 pad5[0x10 - 5];
    u8 screen[MENU_AT(0x32BC) - 0x10]; /* 0x10: the UiScreen */
    f32 scale;              /* 0x32BC */
} StatusMenuView;

extern s16 D_0023BB98;
extern f32 D_00239D4C;
extern u8 D_00720BE0[];
extern u8 D_00720BE1[];
extern u8 D_00720BE2[];
extern u8 D_00767253[];             /* File 1's D_00720BE3 */
extern u8 D_00720BA4[];
extern u8 D_00723F9E[];
extern s32 D_00723EC4[];
extern u8 D_00389740[];
extern u8 D_0048BF7E[];
extern u8 D_491301[];               /* File 1's D_0048BFC1 */
extern s16 D_0048BDE0[];
extern u8 D_0048C019[];
extern u8 D_49135C[];               /* File 1's D_0048C01C */
extern u8 D_0048C01D[];
extern u8 D_491367[];               /* File 1's D_0048C027 */
extern s8 D_3137AF[];               /* File 1's D_0030659F */
extern u8 gGamePlayerNo[];
extern u16 gOptionsScenario[];
extern u8 *gMapDefinition;
extern DrawObjFull gPlayers[];
void close_status_menu(void);
void clear_timed_messages(void);
void hide_virus_meter(void);
void show_virus_meter(void);
void reset_item_screen_marks(s32 reset);
void func_1B7FF0(void);             /* File 1's request_bank_zero_sound_event_four */
void reset_files_background_tint(void);
void register_menu_draw(void);
u8 count_found_files(void);
s32 func_006C66A0(s32 n);           /* File 1's open_file_by_number */
void func_006BDE30(u8 *o);          /* File 1's func_006AE3D0 */
void load_item_message_files(s32 which);
s32 disabled_feature_query_zero(s32 id);
s32 scenario_silences_map_close(void);

/* As File 1's: opens the status menu in `mode` (the low half of a; the high half is the file to show in mode 3) for
   `player`. File 2 also clears D_0048BF7E when the menu is closed for good, sets 0x3F in D_0048BDE0 instead of 0x1F,
   and asks scenario_silences_map_close whether the map can be shown.
   File 2 only. */
void func_006AE420(s32 a, u8 player) {
    StatusMenuView *m;
    s32 file;
    DrawObjFull *o;
    s32 mode;
    s32 i;

    if (D_0023BB98 == 1) {
        return;
    }
    mode = a & 0xFFFF;
    file = (u32)(a & 0xFFFF0000) >> 16;
    o = &gPlayers[gGamePlayerNo[0]];
    m = (StatusMenuView *)D_00720BE0;
    if (mode != 4) {
        if (m->mode == 2 && mode == 0) {
            close_status_menu();
        }
        if (D_49135C[0] == 0) {
            D_0048BF7E[0] = 0;
            return;
        }
        if ((D_0048C019[0] & 1) || D_0048C01D[0] != 0) {
            return;
        }
        if (m->mode != 0) {
            return;
        }
        clear_timed_messages();
        D_00723EC4[0] = gOptionsScenario[0] * 100 + 10000;
        hide_virus_meter();
    }
    switch (mode) {
    case 0:
        if (FIELD(o, u8, 0x54B) == 9) {
            for (i = 0; i < 4; i++) {
                if (FIELD((u8 *)o + i, u8, 0xC94) == 0) {
                    D_00389740[0] = i;
                    break;
                }
            }
            if (i == 4) {
                D_00389740[0] = 0;
            }
        }
        load_item_message_files(mode);
        D_00767253[0] = 0;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        D_00720BE0[0] = 0;
        D_00723F9E[0] = 0;
        D_0023BFBC->unk0[0] = 0;
        D_0023BFBC->sel = player;
        D_0023BFBC->unk3073 = 0;
        Menu_LoadPlayerItems((UiScreen *)m->screen, D_0023BFBC->sel, 1);
        reset_item_screen_marks(0);
        m->mode = 1;
        show_virus_meter();
        func_1B7FF0();
        reset_files_background_tint();
        break;
    case 1:
        if (disabled_feature_query_zero(0x5A)) {
            D_491301[0] = 1;
            D_0048BDE0[0] = 0x3F;
        }
        D_0023BFBC->sel = player;
        func_006BDE30(gMapDefinition);
        load_item_message_files(mode);
        m->mode = 2;
        FIELD(gMapDefinition, f32, 0x6C) = 1.0f;
        if (scenario_silences_map_close()) {
            close_status_menu();
            return;
        }
        func_1B7FF0();
        break;
    case 2:
        load_item_message_files(0);
        m->mode = 3;
        FIELD(D_0023BFBC, s16, 8) = 0x96;
        register_menu_draw();
        break;
    case 3:
        load_item_message_files(mode);
        D_00767253[0] = 0;
        D_00720BE0[0] = 3;
        D_00723F9E[0] = 2;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        D_0023BFBC->unk0[0] = 0;
        D_0023BFBC->sel = player;
        D_0023BFBC->unk3073 = 0;
        m->mode = 1;
        reset_files_background_tint();
        D_00720BA4[0] = 1;
        D_0023BFBC->unk3074[0] = 0;
        D_0023BFBC->unk3074[1] = 0;
        D_0023BFBC->unk3074[2] = 0;
        FIELD(D_0023BFBC, s16, MENU_AT(0x307A)) = count_found_files();
        FIELD(D_0023BFBC, s16, MENU_AT(0x307C)) = 0;
        FIELD(D_0023BFBC, u8, MENU_AT(0x307F)) = 0;
        if (func_006C66A0(file) == 0) {
            close_status_menu();
            return;
        }
        func_1B7FF0();
        register_menu_draw();
        D_0048BF7E[0] = 1;
        break;
    case 4:
        if (m->mode == 5 || m->mode == 4) {
            return;
        }
        clear_timed_messages();
        load_item_message_files(0);
        D_00767253[0] = 0;
        D_0048BF7E[0] = 1;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        D_00720BE0[0] = 0;
        if (D_491367[0] == 1) {
            m->mode = 5;
        } else {
            m->mode = 4;
        }
        func_1B7FF0();
        break;
    case 5:
        load_item_message_files(0);
        D_00767253[0] = 0;
        D_00720BE2[0] = 0;
        D_00720BE1[0] = 0;
        D_00720BE0[0] = 0;
        m->mode = 5;
        register_menu_draw();
        break;
    }
    if (D_3137AF[0] == 0) {
        m->scale = 1.0f;
    } else {
        m->scale = D_00239D4C;
    }
}
