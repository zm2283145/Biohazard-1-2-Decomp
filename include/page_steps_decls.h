/* BOTH GAMES | include > page_steps_decls.h */
#ifndef PAGE_STEPS_DECLS_H
#define PAGE_STEPS_DECLS_H

#include "common.h"

void reset_pointer_and_dialog(void);
extern char gDefaultPassword[];
s32 Browser_PostLogin(void);
extern char *gBrowserAccount;
extern char gBrowserStartUrl[];
int strcmp(const char *, const char *);
extern char gDefaultLoginId[];
extern u8 gBrowserKeepAccount;
void Url_ClearBase(void);
extern char gUrlDiscIndex[], gUrlLocalIndex[], gUrlLocalIndexHtml[];
#ifdef VERSION_F2
extern u8 gBrowserAwaitingAnswer;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif
#ifdef VERSION_F2
extern char gUrlLocalIndexF2[];      /* a route only File 2 asks about */
#endif

#endif
