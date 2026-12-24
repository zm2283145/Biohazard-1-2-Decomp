/* BOTH GAMES | include > dialog_steps_decls.h */
#ifndef DIALOG_STEPS_DECLS_H
#define DIALOG_STEPS_DECLS_H

#include "common.h"
#include "netwk_browser.h"

extern StickSteps D_005E1A40; /* Dialog_ChoiceStep's */

extern s8 bs_end_type;
extern u8 gBrowserKeepAccount;
extern char gPageFocusBackKey[16]; /* "FOCUS_BACK_LINK": a page message that puts the pointer on the back button */
extern char gOwnPagePrefix[]; /* the prefix of the game's own pages */

#endif
