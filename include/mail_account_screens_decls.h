/* BOTH GAMES | include > mail_account_screens_decls.h */
#ifndef MAIL_ACCOUNT_SCREENS_DECLS_H
#define MAIL_ACCOUNT_SCREENS_DECLS_H

#include "common.h"

/* The account screens' own state (gAccountScreensState, 0xC bytes). */
typedef struct AccountScreensWork {
    s8 state;   /* 0x0: which state runs (run_account_screens_frame) */
    s8 step;    /* 0x1: the state's step */
    u8 unk_2[2];
    s16 wait;   /* 0x4: frames to wait before the next step */
    u8 unk_6[2];
    s32 reason; /* 0x8: why state 5 leaves (set_substate5_with_val) */
} AccountScreensWork;

void AccountScreens_Leave(AccountScreensWork *w);
extern char D_005FA8A0[], f2_D_005F9240[];
extern u8 D_0062DCE8[], D_0062EB04[];
extern s32 D_0062E348[];
extern u8 D_008B90AC[];
s32 atoi(const char *);
void FlushCache(s32);
void Browser_SetWorkArea();
#ifdef VERSION_F2
extern s32 D_0062E34C[];
#endif
#ifdef VERSION_F2
void Screen_GfxReset(void);
void LobbyPage_RequestReload(void);
extern u8 D_0062E237[];
#endif

#endif
