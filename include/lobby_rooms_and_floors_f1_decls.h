/* BOTH GAMES | include > lobby_rooms_and_floors_f1_decls.h */
#ifndef LOBBY_ROOMS_AND_FLOORS_F1_DECLS_H
#define LOBBY_ROOMS_AND_FLOORS_F1_DECLS_H

#include "common.h"
#include "ctrl.h"

void SavedMembers_StepDelete();
s32 wrap_index_mod(u8 *o, s32 i);
s32 lookup_id_to_byte(s32 id);
extern u8 D_005ECF38[];
extern s32 gMenuPadHeld[];
void Movie_StartSelectLoop(void);
extern f32 D_00239EB8; /* 0.001f, in the game's small data */
void Room_SendMatchData(struct NetFrontWork *w);
void Handoff_RunMemberScreen();
void func_005B3B30();
void handle_room_member_names_answer();
s32 RoomSlot_FindNextListed(s32 i, s32 dir);
void MemberList_DrawTexts();
extern s8 D_0023B814[4]; /* rows shown per page kind */
s32 test_requested_held_menu_input_mask(s32);
extern s8 D_0062E680[];
extern s32 D_0062EAFC[];
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
s32 SaveNetFile_ForLobby();
extern char D_005FA620[], D_005FA630[]; /* RoomDetail_DrawText's formats */
extern char **D_005DE248[], **D_005DE24C[], **D_005DE260[];
/* Avatar_UpdateHangingBones: the four bones the pairs hang from, then the four that hang (the second list is for
   the zombie form), where on a bone each of a pair hangs, and how far the first and the second hang. The lists and
   the two distances are in the main program's small data. */
extern s8 D_0023B408[8], D_0023B410[8];
extern f32 D_005D61E0[2][3];
extern f32 D_00239E98, D_00239E9C;

#endif
