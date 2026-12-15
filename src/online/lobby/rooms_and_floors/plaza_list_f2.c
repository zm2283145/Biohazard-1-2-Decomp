/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_list_f2.c */
/* NETWK.BIN, File 2: the plaza list screen: its steps and widgets. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"

typedef struct { u16 pos[10][2]; } F2FloorPos;

extern F2FloorPos D_005D4130, D_005D4160, D_005D4190;
extern NetPlazaInfo f2_D_0062CAE0[10];
extern char f2_D_005EC1E0[];          /* "%4d人" ("%4d people") */
char *PlazaTable_GetName(s32);
void PlazaList_ReadPlayerCounts(u8, u16 *);
int sprintf(char *, const char *, ...);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void func_00542BF0(s32, s32, s32, char *);
extern u8 D_0062DCBC[], D_0062DCC0[];
extern u8 D_0062B670[];
extern u16 D_0062D87A[];
void *memset(void *, int, unsigned int);
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_005596D0(s32, s32, void *);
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

/* Screen step: reads the floor list from the server, enters the chosen floor and shows the server's message. */
void PlazaList_StepEnterChosen(NetF2Work *w) {
    s32 i;

    switch (w->unkF) {
    case 0:
        D_0062DCBC[0] = 0;
        D_0062DCC0[0] = 0;
        memset(f2_D_0062CAE0, 0, sizeof(f2_D_0062CAE0));
        memset(D_0062B670, 0, 0x1464);
        for (i = 9; i >= 0; i--) {
            f2_D_0062CAE0[i].unkE = 0;
        }
        timeout_counter_reset();
        w->unk42B = 3;
        func_005596D0(0, 0xF, PlazaList_TakeAnswer);
        w->unkF++;
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w->unk98A = 0;
        switch (PlazaList_CheckEntry(w, cnLbc_CheckInFloorOrder(0) - 1)) {
        case 0:
            break;
        case 1:
            w->unkF++;
            w->unk10 = 0;
            w->unk11 = 0;
            break;
        case -1:
            w->unkE = 0;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            break;
        }
        break;
    case 3:
    case 4:
        timeout_counter_reset();
        w->unk42B = 1;
        cnLBS_PlazaEntry(cnLbc_CheckInFloorOrder(0), PlazaList_TakeEntryAnswer);
        w->unkF++;
        w->unkF++;
        break;
    case 5:
        timeout_counter_tick();
        break;
    case 6:
        create_modal_for_tagged_text(0x14, w->message);
        w->unkF++;
        w->unk16 = 0x10;
        break;
    case 7:
        if (w->unk16 != 0) {
            w->unk16--;
        } else if (input_pressed(0x30) != 0) {
            request_bank12_sound_by_event(1);
            w->unkE = 0;
            w->unkF = 0;
            w->unk10 = 0;
        }
        break;
    }
}

/* Builds the floor list screen's widgets. */
void PlazaList_Build(void) {
    s32 i;
    NetWidget *t;

    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unkC = func_00547640;
    t->unk30 = 1;
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unkC = PlazaList_DrawBar;
    t->unk30 = 1;
    for (i = 0; i < 2; i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->unk0 = 1;
        t->unk1 = 1;
        t->unkC = PlazaList_DrawCursorLine;
        t->unk3 = i;
    }
    for (i = 0; i < D_0062D87A[0]; i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->unk0 = 1;
        t->unk1 = 1;
        t->unkC = widget_cb_row_highlight;
        t->unk3 = i;
        t->unk22 = 0x135;
    }
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unkC = PlazaExplain_Draw;
    for (i = 0; i < D_0062D87A[0]; i++) {
        t = allocate_first_free_overlay_callback();
        if (t == NULL) {
            return;
        }
        t->unk0 = 1;
        t->unk1 = 1;
        t->unkC = PlazaList_DrawRow;
        t->unk3 = i;
        t->unk38 = 0;
        if (i < 5) {
            t->unk22 = 0x131;
        } else {
            t->unk22 = 0x132;
        }
    }
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unkC = func_00546CA0;
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unk3 = 1;
    t->unkC = func_00546CA0;
    t = allocate_first_free_overlay_callback();
    if (t == NULL) {
        return;
    }
    t->unk0 = 1;
    t->unk1 = 1;
    t->unk22 = 0x25;
    t->unkC = TextLine_Draw;
    spawn_clock_widget();
}

/* Widget task of one floor row: its name, rank text and how many players are in it (greyed unless open). */
void PlazaList_DrawRow(NetWidget *w) {
    F2FloorPos at = D_005D4130;
    F2FloorPos names = D_005D4160;
    F2FloorPos counts = D_005D4190;
    char buf[0x20];
    u16 n[2];
    s32 total;

    switch (w->unk4) {
    case 0:
        w->unk26 = at.pos[w->unk3][0];
        w->unk28 = at.pos[w->unk3][1];
        w->unk4++;
    case 1:
        if (f2_D_0062CAE0[w->unk3].unkE != 3) {
            ui_draw_set_color(0xB);
        } else {
            ui_draw_set_color(0);
        }
        ui_draw_set_size(0xE);
        func_00542BF0(names.pos[w->unk3][0], names.pos[w->unk3][1], 0,
                      (char *)f2_D_0062CAE0[w->unk3].unk18);
        func_00542BF0(names.pos[w->unk3][0], names.pos[w->unk3][1] + 0xE, 0, PlazaTable_GetName(w->unk3));
        ui_draw_set_size(0xE);
        PlazaList_ReadPlayerCounts(w->unk3 + 1, n);
        total = n[0] + n[1];
        if (total > 9999) {
            total = 9999;
        }
        sprintf(buf, f2_D_005EC1E0, total);
        func_00542BF0(counts.pos[w->unk3][0], counts.pos[w->unk3][1], 0, buf);
        ui_draw_set_color(0);
        break;
    }
}
