/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_list_f2.c */
/* NETWK.BIN, File 2: the plaza list screen: its steps and widgets. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"

typedef struct { u16 pos[10][2]; } F2FloorPos;

extern F2FloorPos D_005D4130, D_005D4160, D_005D4190;
extern char f2_D_005EC1E0[];          /* "%4d人" ("%4d people") */
u8 *PlazaTable_GetName(u16 i);
void PlazaList_ReadPlayerCounts(u8, u16 *);
int sprintf(char *, const char *, ...);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
extern u8 gLobbyArea[], gLobbyFloor[];
extern u8 gLobbyRecords[];
extern u16 D_0062D87A[];
void *memset(void *, int, unsigned int);
void start_request_timeout(void);
s32 wait_request_or_leave(void);
void Lbs_StartPlazaBurst(s32, s32, void *);
void PlazaList_TakeAnswer(NetResult res);
s32 cnLbc_CheckInFloorOrder(s32);
s32 PlazaList_CheckEntry(NetF2Work *, s32);
void cnLBS_PlazaEntry(u16, void *);
void PlazaList_TakeEntryAnswer();
void create_modal_for_tagged_text(s32, char *);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
NetWidget *allocate_first_free_overlay_callback(void);
void func_00547640(NetWidget *);
void PlazaList_DrawBar();
void PlazaList_DrawCursorLine();
void widget_cb_row_highlight(NetWidget *);
void PlazaExplain_Draw();
void PlazaList_DrawRow();
void func_00546CA0(NetWidget *);
void TextLine_Draw();
void spawn_clock_widget(void);

F2FloorPos D_005D4130 = {
    {
        { 32, 64 },
        { 32, 120 },
        { 32, 176 },
        { 32, 232 },
        { 32, 288 },
        { 472, 64 },
        { 472, 120 },
        { 472, 176 },
        { 472, 232 },
        { 472, 288 },
    },
};

F2FloorPos D_005D4160 = {
    {
        { 37, 67 },
        { 37, 123 },
        { 37, 179 },
        { 37, 235 },
        { 37, 291 },
        { 477, 67 },
        { 477, 123 },
        { 477, 179 },
        { 477, 235 },
        { 477, 291 },
    },
};

F2FloorPos D_005D4190 = {
    {
        { 37, 101 },
        { 37, 158 },
        { 37, 214 },
        { 37, 270 },
        { 37, 326 },
        { 562, 101 },
        { 562, 158 },
        { 562, 214 },
        { 562, 270 },
        { 562, 326 },
    },
};

char f2_D_005EC1E0[32] = {
    37, 52, 100, -112, 108, 0, 0, 0, -126, 96, -126, 113, -126, 100, -126, 96, -111, 73, -111, -16, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};

/* Screen step: reads the floor list from the server, enters the chosen floor and shows the server's message.
   File 2 only. */
void PlazaList_StepEnterChosen(NetF2Work *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        gLobbyArea[0] = 0;
        gLobbyFloor[0] = 0;
        memset(gPlazaInfo, 0, sizeof(gPlazaInfo));
        memset(gLobbyRecords, 0, F2_WEST(0x1464, 0x828));
#ifdef VERSION_F2_PAL
        for (i = 0; i < 10; i++) {
#else
        for (i = 9; i >= 0; i--) {
#endif
            gPlazaInfo[i].unkE = 0;
        }
        start_request_timeout();
        w->request = 3;
        Lbs_StartPlazaBurst(0, 0xF, PlazaList_TakeAnswer);
        w->step2++;
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        w->unk98A = 0;
        switch (PlazaList_CheckEntry(w, cnLbc_CheckInFloorOrder(0) - 1)) {
        case 0:
            break;
        case 1:
            w->step2++;
            w->step3 = 0;
            w->step4 = 0;
            break;
        case -1:
            w->step = 0;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            break;
        }
        break;
    case 3:
    case 4:
        start_request_timeout();
        w->request = 1;
        cnLBS_PlazaEntry(cnLbc_CheckInFloorOrder(0), PlazaList_TakeEntryAnswer);
        w->step2++;
        w->step2++;
        break;
    case 5:
        wait_request_or_leave();
        break;
    case 6:
        create_modal_for_tagged_text(0x14, w->message);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 7:
        if (w->countdown != 0) {
            w->countdown--;
        } else if (input_pressed(PAD_OK | PAD_BACK) != 0) {
            request_bank12_sound_by_event(1);
            w->step = 0;
            w->step2 = 0;
            w->step3 = 0;
        }
        break;
    }
}

/* Builds the floor list screen's widgets.
   File 2 only. */
void PlazaList_Build(void) {
    s32 i;
    NetWidget *t;

    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->task = func_00547640;
    t->unk30 = 1;
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->task = PlazaList_DrawBar;
    t->unk30 = 1;
    for (i = 0; i < 2; i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->drawn = 1;
        t->task = PlazaList_DrawCursorLine;
        t->unk3 = i;
    }
    for (i = 0; i < D_0062D87A[0]; i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->drawn = 1;
        t->task = widget_cb_row_highlight;
        t->unk3 = i;
        t->pic = 0x135;
    }
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->task = PlazaExplain_Draw;
    for (i = 0; i < D_0062D87A[0]; i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->inUse = 1;
        t->drawn = 1;
        t->task = PlazaList_DrawRow;
        t->unk3 = i;
        t->unk38 = 0;
        if (i < 5) {
            t->pic = 0x131;
        } else {
            t->pic = 0x132;
        }
    }
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->task = func_00546CA0;
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->unk3 = 1;
    t->task = func_00546CA0;
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->inUse = 1;
    t->drawn = 1;
    t->pic = 0x25;
    t->task = TextLine_Draw;
    spawn_clock_widget();
}

/* Widget task of one floor row: its name, rank text and how many players are in it (greyed unless open).
   File 2 only. */
void PlazaList_DrawRow(NetWidget *w) {
    F2FloorPos at = D_005D4130;
    F2FloorPos names = D_005D4160;
    F2FloorPos counts = D_005D4190;
    char buf[0x20];
    u16 n[2];
    s32 total;

    switch (w->step) {
    case 0:
        w->x = at.pos[w->unk3][0];
        w->y = at.pos[w->unk3][1];
        w->step++;
    case 1:
        if (gPlazaInfo[w->unk3].unkE != 3) {
            ui_draw_set_color(0xB);
        } else {
            ui_draw_set_color(0);
        }
        ui_draw_set_size(0xE);
        draw_lobby_text(names.pos[w->unk3][0], names.pos[w->unk3][1], 0,
                      (char *)gPlazaInfo[w->unk3].unk18);
        draw_lobby_text(names.pos[w->unk3][0], names.pos[w->unk3][1] + 0xE, 0, PlazaTable_GetName(w->unk3));
        ui_draw_set_size(0xE);
        PlazaList_ReadPlayerCounts(w->unk3 + 1, n);
        total = n[0] + n[1];
        if (total > 9999) {
            total = 9999;
        }
        sprintf(buf, f2_D_005EC1E0, total);
        draw_lobby_text(counts.pos[w->unk3][0], counts.pos[w->unk3][1], 0, buf);
        ui_draw_set_color(0);
        break;
    }
}
