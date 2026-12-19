/* BOTH GAMES | online > lobby > web pages > reading html > clearing_and_stopping.c */
/* NETWK.BIN: clears what the HTML parser was asked to do and what it found, and stops it.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ar.c. */
#include "capcom/lobby_f.h"
#include "netwk_ver.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"

extern u8 ParseCk_ret[4];
extern s8 ParseReq;
extern s8 ParseReq;

/* BsParseInitialize: lobby web browser, parse initialize.
   Clears the parser's request and results.
   Both games. */
// src: MH1 0x005D93A0
void BsParseInitialize(void) {
    ParseReq = 0;
    memset(ParseCk_ret, 0, 4);
}

/* BsParseCancel: lobby web browser, parse cancel.
   Stops the reading of the page.
   Both games. */
void BsParseCancel(void) {
    ParseReq = 0;
}
