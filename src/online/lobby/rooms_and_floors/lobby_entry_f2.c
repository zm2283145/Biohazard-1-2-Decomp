/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_entry_f2.c */
/* NETWK.BIN, File 2: the steps of the first lobby screens: floor entry, notices and the file download. */
#include "common.h"
#include "netwk_ver.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_f2.h"
#include "options.h"

/* a downloaded file as cnLBS_Get_FileDownloadInfo lists it */
typedef struct {
    u32 size;                       /* 0x0 */
    u32 unk4;
    u8 *data;                       /* 0x8 */
} F2DownloadFile;

extern u8 gLobbyArea[];
extern NetF2Work gNetFront;
extern u8 ClassInfo_by39[];
extern char **D_005DCD94[];
extern F2DownloadFile f2_D_005FF660[];

void start_request_timeout(void);
s32 wait_request_or_leave(void);
void Lbs_RefreshLobbyList(s32, s32, void *);
void LobbyList_TakeAnswerTexts();
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_LobbyEntry(u16, void *);
void handle_lobby_enter_answer();
void create_modal_for_tagged_text(s32, char *);
void request_modal_close_by_id_or_all_marker(s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void SoftKeyboard_exit(void);
void ui_draw_set_color(s32);
void ui_draw_set_size(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
int sprintf(char *, const char *, ...);
/* Declared without a parameter list, as in lbnet_proto.h: net_party.c defines it with no parameters, but this call
   passes 1 (the original loads it), which only an unprototyped declaration allows. */
void cnLBS_AnswerAdminMessage();
void async_request_begin(u32, void *);
void advance_download_sub_step();
s32 PlazaTable_IsEntryChanged(s32);
void cnLBS_Get_FileDownloadInfo(u8 *, F2DownloadFile **);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void Download_KeepFiles(NetF2Work *);

char f2_D_005EC130[32] = {
    37,   50,  100, 0, 0, 0, 0, 0, -125, 84,   -127, 91, -125, 111, -127, 91,
    -106, -68, 0,   0, 0, 0, 0, 0, -125, -126, -127, 91, -125, 104, 0,    0,
};

/* Screen step: asks the server for the plaza, enters the lobby the floor order names, shows the server's message
   and waits for the confirm or cancel button.
   File 2 only. */
void Lobby_StepEnter(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        start_request_timeout();
        w->request = 7;
        Lbs_RefreshLobbyList(0, 0xB, LobbyList_TakeAnswerTexts);
        w->step2++;
        w->unk98A = 0;
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        gLobbyArea[0] = 1;
        start_request_timeout();
        w->request = 5;
        cnLBS_LobbyEntry(cnLbc_CheckInFloorOrder(1), handle_lobby_enter_answer);
        w->step2++;
        break;
    case 3:
        wait_request_or_leave();
        break;
    case 4:
        create_modal_for_tagged_text(0x14, w->message);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 5:
        if (w->countdown != 0) {
            w->countdown--;
        } else if (input_pressed((PAD_OK | PAD_BACK)) != 0) {
            request_bank12_sound_by_event(1);
            w->step = 1;
            w->step2 = 2;
        }
        break;
    }
}

/* Notice step: shows message 1, then counts down 300 frames (ten seconds) printing the seconds left, then moves on.
   File 2 only. */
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
        draw_lobby_text(0x1F2, 0x4C, 2, buf);
        break;
    }
}

/* Notice step: waits for the confirm button, then sends cnLBS_AnswerAdminMessage(1) and moves on.
   File 2 only. */
void Notice_StepConfirm(NetF2Work *w) {
    switch (w->unk79CF) {
    case 0:
        if (input_pressed(PAD_OK) != 0) {
            w->unk79CF++;
            request_bank12_sound_by_event(1);
            w->unk79D4 = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
#ifdef VERSION_F2_PAL
        {
            s32 len = measure_text_width(PalLobby_GetText8(0xD));

            draw_lobby_text(0x140 - len * 10 / 2, 0x160, 2, PalLobby_GetText8(0xD));
        }
#else
        draw_lobby_text(F2_US(0xD2, 0xA0), 0x160, 2, *D_005DCD94[0]);
#endif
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

/* Download step: asks for the files (Download_KeepFiles unpacks them); goes on when the player may read them.
   File 2 only. */
void Download_StepFiles(NetF2Work *w) {
    s32 n;

    switch (w->unk76B2) {
    case 0:
        w->unk76B2++;
        break;
    case 1:
        w->unk76B2++;
        start_request_timeout();
        async_request_begin((u32)gOptions.script + F2_WEST(0x2100, 0x8000), advance_download_sub_step);
        break;
    case 2:
        wait_request_or_leave();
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

/* Notice step: shows message 0x14 and waits for the confirm button.
   File 2 only. */
void Notice_StepMessage(NetF2Work *w) {
    switch (w->unk76B2) {
    case 0:
        create_modal_for_tagged_text(0x14, w->message);
        w->unk76B2++;
        break;
    case 1:
        if (input_pressed(PAD_OK) != 0) {
            w->unk76B2++;
            request_bank12_sound_by_event(1);
            w->unk76B4 = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
#ifdef VERSION_F2_PAL
        {
            s32 len = measure_text_width(PalLobby_GetText8(0xD));

            draw_lobby_text(0x140 - len * 10 / 2, 0x160, 2, PalLobby_GetText8(0xD));
        }
#else
        draw_lobby_text(F2_US(0xD2, 0xA0), 0x160, 2, *D_005DCD94[0]);
#endif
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
   keeps where each one is.
   File 2 only. */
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
    memset(gOptions.script, 0, 0x2100);
    p = gOptions.script;
    for (i = 0; i < n; i++) {
        memcpy(p, f2_D_005FF660[i].data, f2_D_005FF660[i].size);
        gNetFront.file[i] = p;
        p = (u8 *)(((s32)p + f2_D_005FF660[i].size + 0x3F) & ~0x3F);
    }
}
