/* BOTH GAMES | include > joined_room_screens_decls.h */
#ifndef JOINED_ROOM_SCREENS_DECLS_H
#define JOINED_ROOM_SCREENS_DECLS_H

#include "common.h"
#include "netwk_front.h"

void handle_room_name_answer();
void handle_room_join_info_answer();
void handle_room_member_slots_answer();
void handle_room_user_count_answer();
void handle_match_entry_answer();
void handle_room_property_answer();
void Room_TakeRulesAnswer();
s32 run_chat_line(void);
s32 open_chat_line_on_key(void);
void PlayRecord_FillPage();
void RoomPropertyOff_OnResult();
void Room_TakeLeaveAnswer();
void handle_timing_value_answer();
int cnLBS_MatchStart(void);
s32 Room_GetRestTime(u16, u16 *);
void reset_screen_object_and_close_keyboard();
void RoomDetail_DrawText(); /* each game has its own (joined_room_screens_f1.c, menu_screens_f2.c) */
#ifdef VERSION_F2
extern u8 D_0062EB7E[];
#endif
#ifdef VERSION_F2
void ChatWindow_DrawRowsF2(s32);
#endif
#ifdef VERSION_F2
void RoomListMenu_RunF2(NetFrontWork *);
s32 MemberList_ShiftShown();
#endif
#ifdef VERSION_F2
extern s32 D_0086BDEC[];
void PlazaList_Open();
/* File 2's menu has no room picture, and adds the chat lines. */
void RoomIcon_SetLabel();
#endif

void advance_screen_sub_step(void);
#ifdef VERSION_F2
int LobbyReq_ChatData(void *to, void *data, int n, void (*done)());
void advance_lobby_sub_step(void);
#endif

u8 *emit_display_list_line(u8 *o, s16 kind, char *s);

#ifdef VERSION_F2
extern NetListLine *D_005DC70C[];
extern char **D_005DCE7C[], **f2_D_005DCD60[], *D_005DE358[];
extern char f2_D_005F9070[], f2_D_005F9080[], f2_D_005F9088[], f2_D_005F9098[], f2_D_005F90A0[], D_00631CF4[],
    D_00631B04[];
extern s8 D_0062E793[];
/* PlayRecord_FillPage's headings, labels and formats */
extern char **D_005DCE10[], **D_005DCE14[], **D_005DCE18[], **D_005DCE1C[], **D_005DCE24[], **D_005DCE28[],
    **D_005DCE2C[], **D_005DCE30[], **D_005DCE34[], **D_005DCE38[], **D_005DCE3C[], **D_005DCE40[], **D_005DCE58[],
    **D_005DCE60[], **D_005DCE64[], **D_005DCE68[], **D_005DCE6C[], **D_005DCEA0[], **D_005DCEA4[], **D_005DCEA8[],
    **D_005DCEC0[], **D_005DCEC4[];
extern char *f2_D_005DCEF0[];
extern char f2_D_005F90B0[], f2_D_005F90C8[], f2_D_005F90D8[], f2_D_005F90E8[], f2_D_005F90F8[], f2_D_005F9100[],
    f2_D_005F9110[], f2_D_005F9118[], f2_D_005F9128[], f2_D_005F9130[], f2_D_005F9140[], f2_D_005F9150[];
/* match: defined as returning 0 with no parameters; this caller passes the label's number as File 1 does */
char *unused_return_zero();
extern u8 D_00311D54[];                /* the system save's byte 0x24: how many scenarios the lists run to */
#else
/* match: const (only so RoomDetail_DrawText keeps the line pointer and the text's length in the original's
   registers) */
extern NetListLine *const D_005DDFCC[];
extern char **D_005DE2DC[], **D_005DE1C0[], *D_005DE358[];
extern char D_005FA5E0[], D_005FA5F0[], D_005FA5F8[], D_005FA600[], D_005FA610[], D_005FA618[], D_00631CF4[],
    D_00631CFC[];
extern s8 D_0062EBAB[];
/* PlayRecord_FillPage's headings, labels and formats */
extern char **D_005DE270[], **D_005DE274[], **D_005DE278[], **D_005DE27C[], **D_005DE284[], **D_005DE288[],
    **D_005DE28C[], **D_005DE290[], **D_005DE294[], **D_005DE298[], **D_005DE29C[], **D_005DE2A0[], **D_005DE2B8[],
    **D_005DE2C0[], **D_005DE2C4[], **D_005DE2C8[], **D_005DE2CC[], **D_005DE300[], **D_005DE304[], **D_005DE308[],
    **D_005DE320[], **D_005DE324[];
extern char *D_005DE330[];
extern char D_005FA640[], D_005FA658[], D_005FA668[], D_005FA678[], D_005FA688[], D_005FA690[], D_005FA6A0[],
    D_005FA6A8[], D_005FA6B8[], D_005FA6C0[], D_005FA6D0[], D_005FA6E0[];
u8 *resolve_profile_label_record(s8 i);
#endif
extern s16 D_0023B7E0[4];           /* in main's small data (File 2: 0x0024AA08) */
void draw_scrolling_name_list(void);

#endif
