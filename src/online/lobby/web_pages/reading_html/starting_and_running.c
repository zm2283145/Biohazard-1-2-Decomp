/* BOTH GAMES | online > lobby > web pages > reading html > starting_and_running.c */
/* NETWK.BIN: starts the reading of a page's HTML and runs a little of it each frame.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z41.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define ParseRet D_0023C07C
#define ParseArg D_0023C080

#include "capcom/common_9.h"

extern s32 ParseRet;
extern char *ParseArg;              /* the page's HTML */
extern u8 ParseReq;                 /* 1 while a page is being read */
void restart_html_parse(void);
#define T0_COUNT (*(volatile u32 *)0x10000000) /* EE timer 0 */
extern s16 ParseCk_ret;
s32 Html_Parse(u8 *page, u16 maxTags, u8 inFrame);

/* BsParseStart: lobby web browser, parse start.
   Starts reading a page's HTML, unless one is being read.
   Both games. */
// src: MH1 0x005D93C0
void BsParseStart(char *page) {
    if (ParseReq == 0) {
        restart_html_parse();
        ParseArg = page;
        ParseReq = 1;
        ParseRet = 0;
    }
}

/* Runs the HTML parser on the page being loaded for up to 0x40 ticks of EE timer 0, then reports the load's state: 0 or
   1 while it goes on, 2 when done; NULL when no page is being parsed. (The case for 3 is never reached: Html_Parse does
   not return it.) MH1's BsParseCheck is the same code.
   Both games. */
// src: MH1 0x005D9410
s16 *run_html_parser_slice(u8 inFrame) {
    s32 result;
    u32 start;

    switch (ParseReq) {
    case 1:
        start = T0_COUNT;
        do {
            result = Html_Parse((u8 *)ParseArg, 1, inFrame) & 0xFFFF;
            /* match: <= 0x40 rather than < 0x41 keeps the compare in $at */
        } while ((result == 0 || result == 1) && T0_COUNT >= start && T0_COUNT - start <= 0x40);
        switch (result) {
        case 0:
            ParseCk_ret = 0;
            return &ParseCk_ret;
        case 1:
            ParseCk_ret = 1;
            return &ParseCk_ret;
        case 2:
            ParseCk_ret = 2;
            ParseReq = 0;
            return &ParseCk_ret;
        case 3:
            ParseCk_ret = 3;
            ParseReq = 0;
            return &ParseCk_ret;
        }
        break;
    case 0:
        break;
    }
    return NULL;
}
