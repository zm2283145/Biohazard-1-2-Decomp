/* FILE 1 ONLY | online > lobby > menus > mail_wait_f1.c */
/* NETWK.BIN, File 1: state 3 of the lobby's account (mail) screen, which run_account_screens_frame in
   accounts_and_records/mail_account_screens.c dispatches. Not matching yet. */
#include "capcom/types_4.h"

extern s32 D_0023C1E4;
extern s32 gNetPad[];
extern u8 D_0062DCE8[];
extern s8 gLobbySelection[];
extern s8 D_006A7CD1[];
extern char D_0068BA70[];
extern char D_008B8EE0[];
extern char D_008B90AC[];
s32 CpInetGetStatus(void);
void set_substate5_with_val(u8 *o, s32 v);
s32 run_account_menu_step(s8 *);
void func_005BC990(void);
void fade_screen_out(s32, s32);
void *memcpy(void *, const void *, u32);

#define ACCOUNT_IDLE_FRAMES 18000   /* 10 minutes at 30 a second; any pad input starts the count again */
#define ACCOUNT_ENTRY_SIZE 260      /* one entry of the list at D_0068BA70 */
#define ACCOUNT_NAME_SIZE 20        /* the entry's name, copied to D_008B8EE0 */
#define ACCOUNT_TEXT_SIZE 64        /* the entry's text, which starts 13 bytes in, copied to D_008B90AC */

/* State 3 of the account screen. Sends the screen to state 5 with value 0 when the network reports a problem and with
   value 1 when the idle count runs out. Otherwise it runs the account menu (run_account_menu_step): a pick (result 0)
   copies that entry's name and text out, starts the lobby over (func_005BC990) and plays a sound; result -2 goes on
   to state 4; -1 does nothing. File 2's twin has the same name and the same code. */
void func_005BCE30(s8 *state);
/* 11 words differ: the countdown and the two flag tests use $v0 where the original uses $v1; the rest is the same.
   File 1 only. */
#ifdef NON_MATCHING
void func_005BCE30(s8 *state) {
    s32 r;
    char *e;

    if (CpInetGetStatus() != 0) {
        set_substate5_with_val((u8 *)state, 0);
        return;
    }
    if (gNetPad[0] != 0 || D_0062DCE8[0] != 0) {
        D_0023C1E4 = ACCOUNT_IDLE_FRAMES;
    }
    if (--D_0023C1E4 < 0) {
        set_substate5_with_val((u8 *)state, 1);
        return;
    }
    r = run_account_menu_step(gLobbySelection);
    switch (r) {
    case 0:
        e = D_0068BA70 + D_006A7CD1[gLobbySelection[6] * 2] * ACCOUNT_ENTRY_SIZE;
        memcpy(D_008B8EE0, e, ACCOUNT_NAME_SIZE);
        memcpy(D_008B90AC, e + 13, ACCOUNT_TEXT_SIZE);
        func_005BC990();
        fade_screen_out(0, 1);
        break;
    case -1:
        break;
    case -2:
        state[0]++;
        state[1] = 0;
        fade_screen_out(0, 10);
        break;
    }
}
#endif
