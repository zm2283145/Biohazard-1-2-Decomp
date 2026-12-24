/* BOTH GAMES | include > browser_memory_decls.h */
#ifndef BROWSER_MEMORY_DECLS_H
#define BROWSER_MEMORY_DECLS_H

#include "common.h"

/* the browser's string tables */
extern char *gErrorPageHtml[];
extern char *gBrowserMenuLabels[];
extern char *gLoginDialogTexts[];
extern char *gConnectionErrorTexts[];
extern char *gRegisterDialogTexts[];
extern char *gStatusBarLabels[2];
extern u8 *gBrowserAccount;
extern u8 gAccountTexts[];
#ifdef VERSION_F2
extern char *gNetErrorDialogTexts[];     /* File 2: too big for small data */
#else
extern char *gNetErrorDialogTexts[2];
#endif

#endif
