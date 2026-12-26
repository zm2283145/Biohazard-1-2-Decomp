#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > asking_for_a_page_decls.h */
#ifndef ASKING_FOR_A_PAGE_DECLS_H
#define ASKING_FOR_A_PAGE_DECLS_H

#include "common.h"
#include "capcom/browser.h"

extern char gUserIdField[]; /* "user-id" */
extern char gConnectionIdField[]; /* "connection-id" */
extern char *D_0023C098; /* the account: its user ID, and at 0x11 its connection ID */
s32 BrowserForm_Add(char *name, char *value);
extern char gSignInUrl[]; /* MmbbData.sessionUrl */
#ifdef VERSION_F2
extern u8 gBrowserAwaitingAnswer;        /* cleared when a browser request answers, set while idle */
#endif

#endif

#else
/* BOTH GAMES | include > asking_for_a_page_decls.h */
#ifndef ASKING_FOR_A_PAGE_DECLS_H
#define ASKING_FOR_A_PAGE_DECLS_H

#include "common.h"
#include "capcom/browser.h"

extern char gUserIdField[]; /* "user-id" */
extern char gConnectionIdField[]; /* "connection-id" */
extern char *gBrowserAccount; /* the account: its user ID, and at 0x11 its connection ID */
s32 BrowserForm_Add(char *name, char *value);
extern char D_008B5BCC[]; /* MmbbData.sessionUrl */
#ifdef VERSION_F2
extern u8 gBrowserAwaitingAnswer;        /* cleared when a browser request answers, set while idle */
#endif

#endif

#endif
