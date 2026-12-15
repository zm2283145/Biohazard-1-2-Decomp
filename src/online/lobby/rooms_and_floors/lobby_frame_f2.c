/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_frame_f2.c */
/* NETWK.BIN, File 2: the lobby's frame (File 1's Lobby_RunFrame in the shared online_front_end_short.c has two
   screens fewer and another keyboard call). */
#include "common.h"
#include "capcom/types_4.h"

extern s32 D_003064D0[];
extern s32 D_003064D8[];
extern s32 D_003064E8[];
extern s32 D_0062DCD0[];
extern s32 D_0062DCD8[];
extern s32 D_0062DCE0[];
extern s8 D_0062E64A[];
extern s8 f2_D_0062E23E[];
void UsbKbd_Poll(void);
void FrontEnd_ClearFlags(void);
void LobbyPage_Reload(void);
void func_005BC370(void);
void func_005BC1E0(void);
s32 func_005BBB90(void);
void FrontEnd_OpenGameStart(void);
void Lobby_RunFrontEnd(void);
void FrontEnd_LoadAssets(void);
void menu_state3_step(void);
void roomlist_screen_tick(void);
void func_005BDD20(void);

/* The lobby's frame: takes the pad words, then runs the current lobby screen (0 to 10, or 23). Only screen 5
   passes its result on. */
s32 Lobby_RunFrame(void) {
    UsbKbd_Poll();
    f2_D_0062E23E[0] = 0;
    D_0062DCD8[0] = D_003064D0[0];
    D_0062DCD0[0] = D_003064D8[0];
    D_0062DCE0[0] = D_003064E8[0];
    switch (D_0062E64A[0]) {
    case 6:
        func_005BDD20();
        break;
    case 7:
        roomlist_screen_tick();
        break;
    case 3:
        menu_state3_step();
        break;
    case 0:
        FrontEnd_LoadAssets();
        break;
    case 1:
        Lobby_RunFrontEnd();
        break;
    case 4:
        FrontEnd_OpenGameStart();
        break;
    case 5:
        return func_005BBB90();
    case 8:
        func_005BC1E0();
        break;
    case 9:
        func_005BC370();
        break;
    case 10:
        LobbyPage_Reload();
        break;
    case 0x17:
        FrontEnd_ClearFlags();
        break;
    }
    return 0;
}
