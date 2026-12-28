/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_reload_f2.c */
/* NETWK.BIN, File 2: the member shown (moved with the page-up and page-down buttons) and the lobby page reload. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2.h"
#include "options.h"

typedef struct {
    u8 unk0[F2_WEST(0x2E6C, 0x30AC)];
    char id[8];                     /* 0x2E6C: the id; the US and PAL discs go by the name, at 0x30AC */
} F2RoomAt;
typedef struct {
    u8 unk0[0x44C];
    s8 unk44C;                      /* 0x44C: the room picked */
    u8 unk44D[F2_WEST(0x900, 0x908) - 0x44D];
    s8 unk900;                      /* 0x900: the room shown (US and PAL: 0x908) */
    u8 unk901[F2_WEST(0x3D0C - 0x901, 0x3F6C - 0x909)];
    char own[8];                    /* 0x3D0C: our room's name */
} F2ChoiceWork;

extern s8 D_00696DD0[];
extern u8 D_0062E237[];
extern u8 gBrowserStartUrl[];
extern u8 D_0024AEF8, gBrowserTopMode;
extern s8 D_0024B4A0;

s32 input_pressed(s32);
s32 RoomSlot_FindNextListed(s8, s32);
void request_bank12_sound_by_event(s32);
int strcmp(const char *, const char *);
void clear_overlay_callback_pool(void);
void FrontEnd_ClearFade(void);
void FlushCache(int);
void *memset(void *, int, unsigned int);
void Browser_SetWorkArea();
char *strcpy(char *, const char *);
void Browser_Start(u8 mode);
s32 Browser_RunFrame(void);
s32 Browser_IsDialogIdle(void);
void Screen_GfxReset(void);
void InetDisconnect_Start(void);
void register_lobby_texture_slots();
void FrontEnd_Restart(void);
s32 InetDisconnect_Poll(void);
void go_to_screen_9(void);

char D_005FA930[48] = "https://www01.kddi-mmbb.jp/00000010/CRS-top.jsp";

/* Shows the next or the previous member with the page-down and page-up buttons; returns 1 when another member is
   now shown.
   File 2 only. */
s32 MemberList_ShiftShown(F2ChoiceWork *w) {
    s32 r = 0;
    s8 old;
    s32 n;

    if (input_pressed(0x800) != 0) {
        old = w->unk900;
        n = (u8)RoomSlot_FindNextListed(old, 0);
        if ((u8)old != n) {
            w->unk900 = n;
            r = 1;
            request_bank12_sound_by_event(0);
        } else {
            /* match: the room offset first, then the work */
            s32 off = w->unk900 * F2_WEST(0x3A8, 0x3B0);
            F2RoomAt *room = (F2RoomAt *)(off + (s32)w);

            if (room->id[0] == 0) {
                w->unk900 = RoomSlot_FindNextListed(w->unk900, 0);
                r = 1;
            } else if (strcmp(w->own, room->id) != 0) {
                r = 1;
            }
            if (w->unk900 == (u8)old) {
                r = 0;
            }
        }
    } else if (input_pressed(0x400) != 0) {
        old = w->unk900;
        n = (u8)RoomSlot_FindNextListed(old, 1);
        if ((u8)old != n) {
            w->unk900 = n;
            r = 1;
            request_bank12_sound_by_event(0);
        } else {
            /* match: the room offset first, then the work */
            s32 off = w->unk900 * F2_WEST(0x3A8, 0x3B0);
            F2RoomAt *room = (F2RoomAt *)(off + (s32)w);

            if (room->id[0] == 0) {
                w->unk900 = RoomSlot_FindNextListed(w->unk900, 1);
                r = 1;
            } else if (strcmp(w->own, room->id) != 0) {
                r = 1;
            }
            if (w->unk900 == (u8)old) {
                r = 0;
            }
        }
    }
    if (w->own[0] == 0) {
        w->unk900 = RoomSlot_FindNextListed(w->unk900, 0);
    }
    w->unk44C = w->unk900;
    return r;
}

/* Loads the lobby's web page (the KDDI CRS top page) again and goes on when it has loaded.
   File 2 only. */
void LobbyPage_Reload(void) {
    s8 *step = D_00696DD0;

    switch (*step) {
    case 0:
        (*step)++;
        clear_overlay_callback_pool();
        FrontEnd_ClearFade();
        D_0062E237[0] = 0;
        break;
    case 1:
        (*step)++;
        FlushCache(0);
        memset(gBrowserStartUrl, 0, 0x100);
        Browser_SetWorkArea(gOptions.workMemory + 0x2FF000);
        D_0024AEF8 = 0;
        gBrowserTopMode = 0;
        strcpy((char *)gBrowserStartUrl, D_005FA930);
        Browser_Start(0);
        break;
    case 2:
        switch (Browser_RunFrame()) {
        case 0:
            break;
        case 1:
            if (Browser_IsDialogIdle() != 0) {
                Screen_GfxReset();
                *step = 4;
                D_0024AEF8 = 0;
            } else {
                (*step)++;
                D_0024AEF8 = 1;
            }
            break;
        case 2:
            break;
        case -1:
            Screen_GfxReset();
            D_0024AEF8 = 0;
            D_0024B4A0 = -0x7B;
            InetDisconnect_Start();
            break;
        case -100:
            Screen_GfxReset();
            *step = 1;
            break;
        }
        break;
    case 3:
        (*step)++;
        Screen_GfxReset();
        register_lobby_texture_slots(0);
        FrontEnd_Restart();
        break;
    case 4:
    default:
        if (InetDisconnect_Poll() != 0) {
            go_to_screen_9();
        }
        break;
    }
}
