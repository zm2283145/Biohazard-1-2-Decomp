/* BOTH GAMES | online > lobby > web pages > browser steps > waiting_for_the_page.c */
/* NETWK.BIN: two of the browser's per-frame states while a page is loading. */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"

/* The page's <GAME-STYLE> has CANCEL: bit 5 of the style flags (PAGE_STYLE_CANCEL). */
#define PAGE_ALLOWS_CANCEL ((*(u16 *)(D_0023C090 + 0x18) & 0x20) >> 5)

extern char D_005F2F60[];           /* the prefix of the game's own pages */

void MoveAndTransSet(void);
s32 CheckHTMLSource();
void To_NetErrorDialog(s32);
void To_QuitMain_Init(s32);
void To_ReqCancelWait(s32);
void To_BodyMain_ActDsp(void);
char *BsRouteCurrent(void);
void SetNextURL(char *);
void func_0056D090(void);
u16 *func_00574890(s32);
void BsParseCancel(void);
int strlen(const char *);
int memcmp(const void *, const void *, u32);

#ifdef NON_MATCHING   /* the original leaves the delay slots of both switches' compares empty */
/* A frame of waiting for the page: acts on what CheckHTMLSource says about what has arrived. */
void func_00562340(void) {
    u16 flags;

    if ((s8)D_0023C090[0x36] != 0 && (s8)D_0023C090[0x3A] < 0) {
        MoveAndTransSet();
        return;
    }
    D_0023C08C->unk68E85 = 2;
    MoveAndTransSet();
    switch ((s8)CheckHTMLSource()) {
    case -2:
        D_0023C08C->unk60DCA = 2;
        To_NetErrorDialog(0);
        D_0023C094[2] = 1;
        D_0023C090[2]++;
        break;
    case -1:
        if (D_0023C08C->unk60DCB[0] != 0
            && memcmp(D_0023C090 + 0x3B, D_005F2F60, strlen(D_005F2F60)) == 0) {
            To_QuitMain_Init(0);
            break;
        }
        switch (D_0023C090[0x30]) {
        case 6:
        case 7:
            break;
        case 1:
        case 2:
            func_0056D090();
            return;
        }
        SetNextURL(BsRouteCurrent());
        To_BodyMain_ActDsp();
        break;
    case 0:
        if (PAGE_ALLOWS_CANCEL) {
            flags = D_0023C08C->unk4F8A4;
            if (((flags & 0x8000) || (flags & 0x10)) && D_0023C08C->unk60DCB[0] == 0 && D_0023C090[0x34] == 0) {
                D_0023C090[0x2E] = 2;
                To_ReqCancelWait(6);
            }
        }
        break;
    case 1:
        D_0023C090[2]++;
        D_0023C090[0x2E] = 3;
        break;
    case 2:
        break;
    }
}
#endif

/* A frame of parsing the page: runs a step of the HTML parser (func_00574890) and moves on by what it reports. */
void func_00562670(void) {
    u16 *reply;
    s32 kind;

    MoveAndTransSet();
    reply = func_00574890(0);
    if (reply == NULL) {
        return;
    }
    switch (*reply) {
    case 0:
        D_0023C090[0x2E] = 3;
        D_0023C08C->unk68E85 = 2;
        if (D_0023C090[0x37] != 0 && PAGE_ALLOWS_CANCEL
            && (D_0023C08C->unk4F8A4 & 0x8000) && D_0023C08C->unk60DCB[0] == 0 && D_0023C090[0x34] == 0) {
            D_0023C090[0x2E] = 4;
            BsParseCancel();
            D_0023C090[1] = 1;
            D_0023C090[2] = 6;
        }
        break;
    case 1:
        D_0023C090[0x2E] = 5;
        D_0023C08C->unk68E85 = 3;
        break;
    case 2:
        D_0023C090[0x2E] = 6;
        switch (D_0023C08C->unk68E85) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 12:
            D_0023C08C->unk68E85 = 2;
            break;
        }
        kind = D_0023C090[0x2F];
        if ((kind == 1 && D_0023C090[0x30] == 1) || (kind == 2 && D_0023C090[0x30] == 2)) {
            func_0056D090();
            return;
        }
        D_0023C08C->unk60DCB[1] = 0;
        D_0023C090[2]++;
        break;
    case 3:
        D_0023C090[0x2E] = 6;
        D_0023C08C->unk68E85 = 2;
        D_0023C090[2]++;
        break;
    }
}
