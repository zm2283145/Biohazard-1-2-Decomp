/* BOTH GAMES | online > lobby > web pages > dialogs > signin_error.c */
/* NETWK.BIN: the error page for a sign-in the portal turns down.

   The portal answers a request with an error code such as "102-0002". The function looks the code up in a list of 15
   codes, picks one of 7 messages from the browser's string table (kind 6) and whether the page gets a back button,
   builds the error page's HTML and makes it the next page. It does this only for server-list and result pages; for the
   sign-in replies themselves (session and account pages) it does nothing and returns 0. The 15 codes are the strings
   D_005F3290 to D_005F3370, in steps of 16 bytes; their text is not read out yet (unknowns.tsv).

   Portal_ShowErrorPage is not in a step table: lay_out_arrived_page calls it. */
#define gBrowserState D_0023C090

#include "common.h"
#include "libc/string_3.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"

extern u8 *D_0023C098;              /* the account pages' texts */
extern char D_005F3290[];
extern char D_005F32A0[];
extern char D_005F32B0[];
extern char D_005F32C0[];
extern char D_005F32D0[];
extern char D_005F32E0[];
extern char D_005F32F0[];
extern char D_005F3300[];
extern char D_005F3310[];
extern char D_005F3320[];
extern char D_005F3330[];
extern char D_005F3340[];
extern char D_005F3350[];
extern char D_005F3360[];
extern char D_005F3370[];
extern char D_005F3380[];

int sprintf(char *, const char *, ...);

/* The sign-in error code the server sent ("102-0002" and so on). */
#define ERROR_CODE_OFFSET 0x21E      /* in the account pages' texts: the code, such as "102-0002" */
#define MESSAGE_OFFSET 0x2421        /* in the same block: where the chosen message is copied to */
#define PAGE_TEXT_OFFSET 0x4DB5C     /* in the browser work (unk00000): the page's text buffer pointer */
#define ERROR_CODE ((char *)(D_0023C098 + ERROR_CODE_OFFSET))
#define MESSAGE ((char *)(D_0023C098 + MESSAGE_OFFSET))

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Turns the sign-in error code into an error page and makes it the next page: returns 1 when it did, 0 when the page is
   a session or account data page (it leaves those alone), -1 when there is no code (under 8 characters) or the page is
   not a result or server-list data page. File 2 has this function too (0x0056DD90) but its bytes differ, so the copy
   here is not matched for it yet (it is on netwk.shared_skip.txt).
   File 1 only. */
s32 Portal_ShowErrorPage(void) {
    char url[0x100];
    s32 message;     /* which of the 7 error messages (string table kind 6) */
    u8 back;         /* 1: the error page gets a back button */

    if (strlen(ERROR_CODE) < 8) {
        return -1;
    }
    switch (gBrowserState->pageMode) {
    case CSV_KIND_SESSION:
    case CSV_KIND_ACCOUNT:
        return 0;
    case CSV_KIND_SERVERS:
    case CSV_KIND_RESULT:
        if (strcmp(ERROR_CODE, D_005F3290) == 0 || strcmp(ERROR_CODE, D_005F32A0) == 0) {
            message = 0;
            back = 1;
        } else if (strcmp(ERROR_CODE, D_005F32B0) == 0 || strcmp(ERROR_CODE, D_005F32C0) == 0) {
            message = 0;
            back = 0;
        } else if (strcmp(ERROR_CODE, D_005F32D0) == 0 || strcmp(ERROR_CODE, D_005F32E0) == 0) {
            message = 0;
            back = 1;
        } else if (strcmp(ERROR_CODE, D_005F32F0) == 0 || strcmp(ERROR_CODE, D_005F3300) == 0) {
            message = 1;
            back = 1;
        } else if (strcmp(ERROR_CODE, D_005F3310) == 0 || strcmp(ERROR_CODE, D_005F3320) == 0) {
            message = 0;
            back = 1;
        } else if (strcmp(ERROR_CODE, D_005F3330) == 0 || strcmp(ERROR_CODE, D_005F3340) == 0) {
            message = 2;
            back = 1;
        } else if (strcmp(ERROR_CODE, D_005F3350) == 0) {
            message = 3;
            back = 0;
        } else if (strcmp(ERROR_CODE, D_005F3360) == 0) {
            message = 4;
            back = 0;
        } else if (strcmp(ERROR_CODE, D_005F3370) == 0) {
            message = 5;
            back = 1;
        } else {
            message = 6;
            back = 1;
        }
        strcpy(MESSAGE, BsStrtblGet(6, (s8)message));
        BsMakeErrorHtml(*(char **)(D_0023C08C->unk00000 + PAGE_TEXT_OFFSET), MESSAGE, ERROR_CODE, back);
        sprintf(url, D_005F3380, 0);
        SetNextURL(url);
        Browser_ResetToModeOne();
        return 1;
    }
    return -1;
}
