/* BOTH GAMES | online > lobby > web pages > dialogs > signin_error.c */
/* NETWK.BIN: the error page for a sign-in the portal turns down.

   The portal answers a request with an error code such as "102-0002". The function looks the code up in a list of 15
   codes, picks one of 7 messages from the browser's string table (kind 6) and whether the page gets a back button,
   builds the error page's HTML and makes it the next page. It does this only for server-list and result pages; for the
   sign-in replies themselves (session and account pages) it does nothing and returns 0. The 15 codes are the strings
   gSignInErr102_0002 and on. File 2 gives every error page a back button.

   Portal_ShowErrorPage is not in a step table: lay_out_arrived_page calls it. */

#include "common.h"
#include "libc/string_3.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "signin_error_decls.h"


/* The sign-in error code the server sent ("102-0002" and so on). */
#define ERROR_CODE_OFFSET 0x21E      /* in the account pages' texts: the code, such as "102-0002" */
#define MESSAGE_OFFSET 0x2421        /* in the same block: where the chosen message is copied to */
#define ERROR_CODE ((char *)(gBrowserAccount + ERROR_CODE_OFFSET))
#define MESSAGE ((char *)(gBrowserAccount + MESSAGE_OFFSET))

char gSignInErr102_0002[16] = "102-0002";

char gSignInErr103_0002[16] = "103-0002";

char gSignInErr102_4000[16] = "102-4000";

char gSignInErr103_4000[16] = "103-4000";

char gSignInErr102_4201[16] = "102-4201";

char gSignInErr103_4201[16] = "103-4201";

char gSignInErr102_4204[16] = "102-4204";

char gSignInErr103_4204[16] = "103-4204";

char gSignInErr102_4205[16] = "102-4205";

char gSignInErr103_4205[16] = "103-4205";

char gSignInErr102_4206[16] = "102-4206";

char gSignInErr103_4206[16] = "103-4206";

char gSignInErr102_4200[16] = "102-4200";

char gSignInErr102_4203[16] = "102-4203";

char gSignInErr102_8001[16] = "102-8001";

char gMemoryPageUrlFormat[16] = "memory://%03d";

/* Turns the sign-in error code into an error page and makes it the next page: returns 1 when it did, 0 when the page is
   a session or account data page (it leaves those alone), -1 when there is no code (under 8 characters) or the page is
   not a result or server-list data page.
   File 1 JP/US + File 2 only.
   Both games. */
s32 Portal_ShowErrorPage(void) {
    char url[256];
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
        if (strcmp(ERROR_CODE, gSignInErr102_0002) == 0 || strcmp(ERROR_CODE, gSignInErr103_0002) == 0) {
            message = 0;
            back = 1;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4000) == 0 || strcmp(ERROR_CODE, gSignInErr103_4000) == 0) {
            message = 0;
            back = 0;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4201) == 0 || strcmp(ERROR_CODE, gSignInErr103_4201) == 0) {
            message = 0;
            back = 1;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4204) == 0 || strcmp(ERROR_CODE, gSignInErr103_4204) == 0) {
            message = 1;
            back = 1;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4205) == 0 || strcmp(ERROR_CODE, gSignInErr103_4205) == 0) {
            message = 0;
            back = 1;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4206) == 0 || strcmp(ERROR_CODE, gSignInErr103_4206) == 0) {
            message = 2;
            back = 1;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4200) == 0) {
            message = 3;
            back = 0;
        } else if (strcmp(ERROR_CODE, gSignInErr102_4203) == 0) {
            message = 4;
            back = 0;
        } else if (strcmp(ERROR_CODE, gSignInErr102_8001) == 0) {
            message = 5;
            back = 1;
        } else {
            message = 6;
            back = 1;
        }
        strcpy(MESSAGE, BsStrtblGet(6, (s8)message));
#ifdef VERSION_F2
        back = 1;    /* File 2 gives every error page a back button */
#endif
        BsMakeErrorHtml((char *)gBrowserWork->memPage[0], MESSAGE, ERROR_CODE, back);
        sprintf(url, gMemoryPageUrlFormat, 0);
        SetNextURL(url);
        Browser_ResetToModeOne();
        return 1;
    }
    return -1;
}
