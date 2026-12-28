/* FILE 2 ONLY | online > lobby > rooms and floors > lobby_frame_f2.c */
/* NETWK.BIN, File 2: the lobby's frame (File 1's Lobby_RunFrame in the shared online_front_end_short.c has two
   screens fewer and another keyboard call). */
#include "common.h"
#include "capcom/types_4.h"

extern s32 gCtrl[];
extern s32 gCtrlCur[];
extern s32 gCtrlRepeat[];
extern s32 gNetPad[];
extern s32 gNetPadPressed[];
extern s32 gNetPadRepeat[];
extern s8 gLobbyScreen[];
extern s8 f2_D_0062E23E[];
void UsbKbd_Poll(void);
void FrontEnd_ClearFlags(void);
void LobbyPage_Reload(void);
void func_005BC370(void);
void InetDisconnect_Run(void);
s32 LobbyConnect_RunStep(void);
void FrontEnd_OpenGameStart(void);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
void Lobby_RunFrontEnd(void);
#else
s32 Lobby_RunFrontEnd(void);
#endif
void FrontEnd_LoadAssets(void);
void menu_state3_step(void);
void run_account_screens_frame(void);
void AccountPage_Run(void);

/* The lobby's frame: takes the pad words, then runs the current lobby screen (0 to 10, or 23). Only screen 5
   passes its result on.
   File 2 only. */
s32 Lobby_RunFrame(void) {
    UsbKbd_Poll();
    f2_D_0062E23E[0] = 0;
    gNetPadPressed[0] = gCtrl[0];
    gNetPad[0] = gCtrlCur[0];
    gNetPadRepeat[0] = gCtrlRepeat[0];
    switch (gLobbyScreen[0]) {
    case 6:
        AccountPage_Run();
        break;
    case 7:
        run_account_screens_frame();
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
        return LobbyConnect_RunStep();
    case 8:
        InetDisconnect_Run();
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
