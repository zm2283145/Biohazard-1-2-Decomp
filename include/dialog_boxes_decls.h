/* BOTH GAMES | include > dialog_boxes_decls.h */
#ifndef DIALOG_BOXES_DECLS_H
#define DIALOG_BOXES_DECLS_H

#include "common.h"

u32 strlen(const char *);
s32 strcmp(const char *, const char *);
void Font_SetHalfType();           /* an empty function (engine/text/font.c); this caller passes 1 */
void Font_DoNothing(void);       /* an empty function (engine/text/font.c) */
void Font_EndText(void);
/* match: this caller passes the message number as it holds it (s8); the function itself takes a wider type */
void draw_message_box_text(s8 msg);
void MsgText_DrawCentred(char **lines, s32 y); /* File 2 only */
void MsgPage_DrawShifted(s32 id, s32 dy);      /* File 2 only */
/* The question the message box asked last: 1 dialog kind 4's, 2 kind 6's (MH2 keeps it as BrowserWork.dlgQuestion) */
extern s32 gDlgQuestion;
extern char gUrlPortalTop[];    /* File 2 only: the portal's top page */

#endif
