/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_entry_f2.c */
/* NETWK.BIN, File 2: the steps of the first lobby screens: floor entry, notices and the file download. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2.h"
#include "options.h"

/* a downloaded file as cnLBS_Get_FileDownloadInfo lists it */
typedef struct {
    u32 size;                       /* 0x0 */
    u32 unk4;
    u8 *data;                       /* 0x8 */
} F2DownloadFile;

extern u8 D_0062DCBC[];
extern NetF2Work D_0062E230;
extern u8 ClassInfo_by39[];
extern char **D_005DCD94[];
extern char f2_D_005EC130[];
extern F2DownloadFile f2_D_005FF660[];

void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_00559DC0(s32, s32, void *);
void LobbyList_TakeAnswerTexts();
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_LobbyEntry(u16, void *);
void func_005AC030();
void create_modal_for_tagged_text(s32, char *);
void request_modal_close_by_id_or_all_marker(s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void SoftKeyboard_exit(void);
void ui_draw_set_color(s32);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s32, char *);
int sprintf(char *, const char *, ...);
/* Declared without a parameter list, as in lbnet_proto.h: net_party.c defines it with no parameters, but this call
   passes 1 (the original loads it), which only an unprototyped declaration allows. */
void cnLBS_AnswerAdminMessage();
void async_request_begin(u32, void *);
void func_00545B30();
s32 PlazaTable_IsEntryChanged(s32);
void cnLBS_Get_FileDownloadInfo(u8 *, F2DownloadFile **);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void Download_KeepFiles(NetF2Work *);

/* Screen step: asks the server for the plaza, enters the lobby the floor order names, shows the server's message
   and waits for the confirm or cancel button. */
void Lobby_StepEnter(NetF2Work *w) {
    switch (w->unkF) {
    case 0:
        timeout_counter_reset();
        w->unk42B = 7;
        func_00559DC0(0, 0xB, LobbyList_TakeAnswerTexts);
        w->unkF++;
        w->unk98A = 0;
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        D_0062DCBC[0] = 1;
        timeout_counter_reset();
        w->unk42B = 5;
        cnLBS_LobbyEntry(cnLbc_CheckInFloorOrder(1), func_005AC030);
        w->unkF++;
        break;
    case 3:
        timeout_counter_tick();
        break;
    case 4:
        create_modal_for_tagged_text(0x14, w->message);
        w->unkF++;
        w->unk16 = 0x10;
        break;
    case 5:
        if (w->unk16 != 0) {
            w->unk16--;
        } else if (input_pressed(0x30) != 0) {
            request_bank12_sound_by_event(1);
            w->unkE = 1;
            w->unkF = 2;
        }
        break;
    }
}

/* Notice step: shows message 1, then counts down 300 frames (ten seconds) printing the seconds left, then moves on. */
void Notice_StepCountdown(NetF2Work *w) {
    char buf[0x20];

    switch (w->unk79CF) {
    case 0:
        w->unk79CF++;
        request_modal_close_by_id_or_all_marker(0x4C);
        SoftKeyboard_exit();
        break;
    case 1:
        w->unk79CF++;
        w->unk76BC = 2;
        create_modal_for_tagged_text(1, w->unk76CE);
        break;
    case 2:
        if (w->unk79D7 != 0) {
            w->unk79CF++;
            w->unk79D4 = 0x12C;
        }
        break;
    case 3:
        w->unk79D4--;
        if (w->unk79D4 == 0) {
            w->unk79CE++;
            w->unk79CF = 0;
            w->unk79D4 = 0;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(0x14);
        sprintf(buf, f2_D_005EC130, w->unk79D4 / 30);
        func_00542BF0(0x1F2, 0x4C, 2, buf);
        break;
    }
}

/* Notice step: waits for the confirm button, then sends cnLBS_AnswerAdminMessage(1) and moves on. */
void Notice_StepConfirm(NetF2Work *w) {
    switch (w->unk79CF) {
    case 0:
        if (input_pressed(0x20) != 0) {
            w->unk79CF++;
            request_bank12_sound_by_event(1);
            w->unk79D4 = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
        func_00542BF0(0xD2, 0x160, 2, *D_005DCD94[0]);
        break;
    case 1:
        w->unk79D4--;
        if (w->unk79D4 < 0) {
            w->unk79D6 = 1;
            cnLBS_AnswerAdminMessage(1);
            w->unk79CE++;
            w->unk79CF = 0;
        }
        break;
    }
}

/* Download step: asks for the files (Download_KeepFiles unpacks them); goes on when the player may read them. */
void Download_StepFiles(NetF2Work *w) {
    s32 n;

    switch (w->unk76B2) {
    case 0:
        w->unk76B2++;
        break;
    case 1:
        w->unk76B2++;
        timeout_counter_reset();
        async_request_begin((u32)D_00306590.script + 0x2100, func_00545B30);
        break;
    case 2:
        timeout_counter_tick();
        break;
    case 3:
        Download_KeepFiles(w);
        n = ClassInfo_by39[0];
        if (n != 0) {
            if (PlazaTable_IsEntryChanged((u8)n - 1) != 0) {
                request_modal_close_by_id_or_all_marker(0x4C);
                SoftKeyboard_exit();
                w->unk76B1++;
                w->unk76B2 = 0;
                w->unk76B4 = 0;
            } else {
                w->unk76B0 = 0;
                w->unk76B1 = 0;
                w->unk76B2 = 0;
            }
        } else {
            w->unk76B0 = 0;
            w->unk76B1 = 0;
            w->unk76B2 = 0;
        }
        break;
    }
}

/* Notice step: shows message 0x14 and waits for the confirm button. */
void Notice_StepMessage(NetF2Work *w) {
    switch (w->unk76B2) {
    case 0:
        create_modal_for_tagged_text(0x14, w->message);
        w->unk76B2++;
        break;
    case 1:
        if (input_pressed(0x20) != 0) {
            w->unk76B2++;
            request_bank12_sound_by_event(1);
            w->unk76B4 = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
        func_00542BF0(0xD2, 0x160, 2, *D_005DCD94[0]);
        break;
    case 2:
        w->unk76B4--;
        if (w->unk76B4 < 0) {
            w->unk76B1++;
            w->unk76B2 = 0;
        }
        break;
    }
}

/* Copies the downloaded files into the first 8,448 bytes of the script buffer, each on a 64-byte boundary, and
   keeps where each one is. */
void Download_KeepFiles(NetF2Work *w) {
    u8 n;
    F2DownloadFile *list;
    u8 *p;
    s32 i;

    cnLBS_Get_FileDownloadInfo(&n, &list);
    for (i = 0; i < n; i++) {
        f2_D_005FF660[i] = *list;
        list++;
    }
    memset(D_00306590.script, 0, 0x2100);
    p = D_00306590.script;
    for (i = 0; i < n; i++) {
        memcpy(p, f2_D_005FF660[i].data, f2_D_005FF660[i].size);
        D_0062E230.file[i] = p;
        p = (u8 *)(((s32)p + f2_D_005FF660[i].size + 0x3F) & ~0x3F);
    }
}
