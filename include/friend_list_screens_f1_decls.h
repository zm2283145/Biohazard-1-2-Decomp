/* BOTH GAMES | include > friend_list_screens_f1_decls.h */
#ifndef FRIEND_LIST_SCREENS_F1_DECLS_H
#define FRIEND_LIST_SCREENS_F1_DECLS_H

#include "common.h"

#include "netwk_widget.h"

void MailList_DrawTexts(NetWidget *o);
extern s16 D_0023B7D8[2][2];    /* main's small data: the x of a line's id and name, plain and chosen */
extern s16 D_005E9790[2][8];    /* each line's y, plain and chosen */
extern s16 D_005E9770[3][2];    /* the read page's places: sender id, sender name, body */
extern s16 D_005E9780[3][2];    /* the written page's */
extern char **D_005DE224[], **D_005DE2F8[], **D_005DE230[], **D_005DE238[];
extern char D_005FA340[];
extern void *D_005DDD18[];

#endif
