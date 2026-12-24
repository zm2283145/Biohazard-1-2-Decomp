/* BOTH GAMES | include > room_list_and_entry_widgets_decls.h */
#ifndef ROOM_LIST_AND_ENTRY_WIDGETS_DECLS_H
#define ROOM_LIST_AND_ENTRY_WIDGETS_DECLS_H

#include "common.h"
#include "netwk_widget.h"

void RoomList_DrawRow();
void create_progress_overlay(s32);
void progress_gauge_advance(void);
void progress_gauge_dismiss(void);
void RoomEntry_PulseArrows();
s8 read_profile_record_byte_one_when_valid(s8);
s32 Cnet_GetRoomCount(u16 *);
extern char **D_005DE258[], **D_005DE25C[], **D_005DE260[], **D_005DE1F8[];
extern char D_005FA4B8[];
/* The room entry dialog: the heights of its lines (the two buttons after the nine questions), and a count that the
   arrows of line 8 need above 1. */
extern s16 D_005E9AB0[];
extern s16 D_0062E74E[];
/* The area list's page of text lines, the rows' y positions, its format strings, the two attribute marks' texts and
   the views of two of a row's counts at their own addresses, each by game. */
/* match: `const` decides which saved registers the row's offset, state and page take */
extern NetListLine *const D_005DDFC8[], *const D_005DC708[];
extern s16 D_005E97E8[], D_005E8238[];
extern char D_005FA4A0[], D_005FA4A8[], D_005FA4B0[], D_005FA4C0[];
extern char f2_D_005F8F40[], f2_D_005F8F48[], f2_D_005F8F50[];
extern char **D_005DE2F0[], **D_005DE2F4[], **D_005DCE90[], **D_005DCE94[];
extern u8 D_00629602[], D_00628DA2[], D_00629604[];
char *resolve_profile_record_resource(s8 i);
void draw_tagged_text_sized(f32 x, f32 y, f32 unk8, f32 a, f32 b, u8 *text);
char **func_001C1A40(s32 n);    /* File 2, in the main program: a description's lines, ended by NULL */

#endif
