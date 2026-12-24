/* BOTH GAMES | include > links_and_forms_decls.h */
#ifndef LINKS_AND_FORMS_DECLS_H
#define LINKS_AND_FORMS_DECLS_H

#include "common.h"

extern char *gBrowserAccount;                 /* the MMBB data (MmbbData) */
extern char gUserIdField[], gConnectionIdField[]; /* the post's two field names: "user-id" and "connection-id" */
/* The texts of the portal's own links (Link_Follow) and of a form's address (Form_Submit); the data files of the
   lobby's menus hold them. */
extern char gLinkExit[];         /* "mmbb://EXIT;" */
extern char gLinkArgSeparator[]; /* ";" */
extern char gLinkTerms[];        /* "mmbb://BB_DOD_KIYAKU" */
extern char gTermsPageUrl[];     /* "file://DATA/KIYAKUBB.HTM" */
extern char gLinkRegistCheck[];  /* "mmbb://REGIST_CHECK?" */
extern char gLinkNewReguOk[];    /* "mmbb://NEW_REGU_OK" */
extern char gLinkNewReguNg[];    /* "mmbb://NEW_REGU_NG" */
extern char gLinkGameMenu[];     /* "mmbb://GAME_MENU_" */
extern char gLinkButtonOk[];     /* "mmbb://BUTTON_OK" */
extern char gLinkBackToMenu[];   /* "mmbb://BACK_TO_MENU" */
extern char gAnchorMark[];       /* "#" */
extern char gQueryMark[];        /* "?" */
extern char gQueryEquals[];      /* "=" */
extern char gQueryAnd[];         /* "&" */
extern char gSchemeFile[];       /* "file://" */
extern char gSchemeHttp[];       /* "http://" */
extern char gSchemeHttps[];      /* "https://" */
extern char gUrlFieldName[];     /* "URL" */
char *strstr(const char *, const char *);
s32 BrowserForm_Add(char *name, char *value);
void clear_form_query(void);
void play_confirm_sound(void);
void BsUrlSet();
void Browser_ClearKeepAccount(void);
void Browser_ClearMode(void);

#endif
