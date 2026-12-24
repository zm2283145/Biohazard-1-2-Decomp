/* BOTH GAMES | include > netwk_f2_mail.h */
#ifndef NETWK_F2_MAIL_H
#define NETWK_F2_MAIL_H
/* NETWK.BIN, File 2 only: what write mail (write_mail_f2.c) and the user search (user_search_f2.c) share. */

#include "netwk_f2.h"
#include "netwk_widget.h"

extern WidgetDef *D_0024AB08[2], *D_0024AB0C[2];    /* the two screens' widget tables */
extern NetMenuPos D_005EBEF0[], f2_D_005EBF80[];    /* and where their widgets go */

void UserSearch_Open(void);
s32 MsgTarget_AnySet(NetF2Work *work);
void MsgTarget_Reset();                             /* match: its callers pass the work, which it ignores */

#endif /* NETWK_F2_MAIL_H */
