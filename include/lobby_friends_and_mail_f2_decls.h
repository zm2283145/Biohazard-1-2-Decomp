/* BOTH GAMES | include > lobby_friends_and_mail_f2_decls.h */
#ifndef LOBBY_FRIENDS_AND_MAIL_F2_DECLS_H
#define LOBBY_FRIENDS_AND_MAIL_F2_DECLS_H

#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"

void create_modal_with_choice_cursor(s32, void *);
void copy_temp_friends_to_cnfile(void);
void restore_friends_from_temp(void);
extern u8 *D_005DC3A4[];
extern s16 D_005EBAE0[];
extern u8 D_006AE410[];
extern s8 f2_D_0062E23F[];
void List_BuildSearchRows(NetF2Dialog *, s32);
void UserSearch_TakeResults();
s32 FriendPage_BuildRows(NetF2Work *, NetF2Dialog *);
s32 MsgTarget_StepFriendPicker(NetF2Work *, NetF2Dialog *);
s32 FriendPage_StepDelete(NetF2Work *, NetF2Dialog *);
s32 MsgTarget_TakeFriend(NetF2Work *, NetF2Dialog *);
s32 UserSearch_RunInDialog(NetF2Work *, NetF2Dialog *);
s32 WriteMail_RunThenRestart();
void UserSearch_TakeAnswer();
extern NetListLine *D_005DB930[];
void MsgLine_SetColour(s32 kind);
extern NetF2Target gMsgTarget;
extern s16 f2_D_005EBF00[];
s32 Recipient_Pick(NetF2Work *, NetF2Target *);
void List_BuildOwnedRows(NetF2Dialog *, s32);
void FriendCheck_SetNext(void *, s32);
void FriendCheck_Run(void);
extern NetListLine *D_005DC728[];
extern char f2_D_005F8C90[];
extern WidgetDef *D_0024AB00[2];
extern s16 D_005E8138[];
extern NetListLine *D_005DC724[];
extern char D_0062FC0C[];
void FriendTimers_Fill(void);

#endif
