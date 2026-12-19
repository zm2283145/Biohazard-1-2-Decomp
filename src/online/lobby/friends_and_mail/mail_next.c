/* BOTH GAMES | online > lobby > friends and mail > mail_next.c */
/* NETWK.BIN: the mail screen moving on to the next stored account. */
#include "common.h"

extern u8 D_008B90A4[], D_008B90A5[];
extern u8 D_0023C0C0, D_0023C290;
extern u8 gLobbySelection[];
extern u8 D_0062EB04[];

s32 AccountList_ChooseCurrent(void);
void func_005BC990(void);
void arm_screen_state1_mode7(void);
void set_substate5_with_val(s8 *o, s32 v);
void clear_overlay_callback_pool(void);
void *memset(void *dst, s32 c, u32 n);
s32 run_account_menu_step(s8 *);
void func_0034AA60();
void fade_screen_in(s32, s32);

#ifdef NON_MATCHING   /* the account number and the account count take other registers */
/* Moves the mail screen on to the next stored account, by why the screen opened: tries the next account, opens the
   account menu when there is a choice, or ends the screen when none is left.
   Both games. */
void MailScreen_NextAccount(s8 *state) {
    u8 why = D_008B90A5[0];

    if (why == 0) {
        D_008B90A4[0]++;
        if (D_008B90A4[0] < D_0023C0C0) {
            if (AccountList_ChooseCurrent() == 0) {
                arm_screen_state1_mode7();
                return;
            }
            func_005BC990();
        } else {
            set_substate5_with_val(state, 2);
        }
    } else if (why == 1 || why == 2) {
        if (D_0023C0C0 == 1) {
            set_substate5_with_val(state, 2);
        } else {
            state[0]++;
            clear_overlay_callback_pool();
            memset(gLobbySelection, 0, 0x20);
            D_0062EB04[0] = 1;
            run_account_menu_step((s8 *)gLobbySelection);
            func_0034AA60();
            fade_screen_in(0, 0xA);
        }
    } else if (why == 3) {
        if (D_0023C290 == 1 || D_0023C290 == 2) {
            D_0023C290 = 0;
        } else {
            D_008B90A4[0]++;
        }
        if (D_008B90A4[0] < D_0023C0C0) {
            if (AccountList_ChooseCurrent() == 0) {
                arm_screen_state1_mode7();
                return;
            }
            func_005BC990();
        } else {
            set_substate5_with_val(state, 2);
        }
    }
}
#endif
