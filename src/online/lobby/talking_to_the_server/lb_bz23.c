/* BOTH GAMES | online > lobby > talking to the server > lb_bz23.c */
/* NETWK.BIN: the lobby servers already tried, and the restart of the lobby's screens.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/b/lb_bz23.c. */
#include "capcom/lobby_f.h"
#include "netwk_ver.h"


extern u8 D_0023C1E0;
extern char D_008B8F00[][0x14];
extern char D_008B8EE0[];
extern u8 gNetFront[];
extern u8 gLobbyScreen[];         /* the lobby's screen (0 to 9) */

void LobbyConnect_Reset(void);
void clear_overlay_callback_pool(void);
void FrontEnd_ClearFade(void);

/* Notes the server of this connection as tried, so it is not chosen again; at most 10 are kept.
   Both games. */
// src: MH1 0x005B5D70
void cnLbc_Set_NgServerId(void) {
    if (D_0023C1E0 < 0xA) {
        memcpy(D_008B8F00[D_0023C1E0], D_008B8EE0, 0x14);
        D_0023C1E0++;
    }
}

/* Starts the lobby over: clears the lobby's work and goes to lobby screen 3, the screen that connects to the lobby
   server again (func_005400D0 in File 1, menu_state3_step in File 2). The mail screens, the results and rankings
   screens and File 1's func_005BCE30 call it.
   Both games. */
#ifdef VERSION_F1_US
void clear_frame_callbacks(void);
void register_unique_render_callback_up(void (*)(void));
void draw_overlay_pool_and_avatars(void);
#endif
void Lobby_StartOver(void) {
    LobbyConnect_Reset();
    clear_overlay_callback_pool();
#ifdef VERSION_F1_US
    memset(gNetFront, 0, 0x6130);
    gLobbyScreen[0] = 0;
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
#else
    memset(gNetFront, 0, BY_GAME(0xB8B4, 0x79F4));
    gLobbyScreen[0] = 3;
#endif
    FrontEnd_ClearFade();
}
