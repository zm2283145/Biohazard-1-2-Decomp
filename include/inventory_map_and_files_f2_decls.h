/* BOTH GAMES | include > inventory_map_and_files_f2_decls.h */
#ifndef INVENTORY_MAP_AND_FILES_F2_DECLS_H
#define INVENTORY_MAP_AND_FILES_F2_DECLS_H

#include "common.h"
#include "inventory_ui_screen.h"

extern u8 D_00361811[];
extern u8 D_00361812[];
extern s32 D_0076A70C[];
extern s32 D_00740AD0[];
s32 start_object_stream();
extern u8 *D_0076A6E0[]; /* the loaded scenario data's entries */
extern s32 D_0076A6C0[];
extern s32 D_00491360[];
extern u8 D_0038AE32[];
extern u8 D_00755218[];
extern u8 *D_24B230;
extern u8 D_00755090[];
extern u8 D_00755098[];
extern u8 D_00755088[];
s32 Menu_GetOpenPageNumber(void);
void unregister_menu_draw(void);
s32 scenario_silences_map_close(void);
extern u8 *D_0076A6FC[];
extern u32 D_0076A6BC[];
extern s32 D_0023BFC8;
extern s32 D_0023BFCC;
extern s32 D_0076A6C4[];
extern s32 D_0076A704[];
extern u8 D_0049134C[];
extern u8 D_0049134D[];
extern u8 D_0049134E[];
extern char D_00755000[];
extern char D_00755030[];
extern u8 *D_0076A6F0[];
extern u8 *D_0076A6F4[];
extern u8 *D_0076A6F8[];
extern s32 D_0076A6A0[];
extern s32 D_0076A6B0[];
extern s32 D_0076A6B4[];
extern s32 D_0076A6B8[];
extern s32 D_0076A708[];
extern s32 D_0076A710[];
extern s32 D_0076A714[];
extern s32 D_0076A718[];
extern u8 *D_0023BFD0;
s32 Item_ReservePictureBuffers(void);
s32 open_map_view();
extern s32 D_0076A6EC[];

/* An entry of the item list: its in-use byte, the flag at 0x4D and the pointer at 0x94 to the icon record. */
typedef struct {
    u8 used; /* 0x00 */
    u8 pad01[0x4C];
    u8 alternate; /* 0x4D */
    u8 pad4E[0x94 - 0x4E];
    u8 *icon; /* 0x94 */
} IconEntry;

/* The cell the item screen's cursor is on, and the one picked before. */
typedef struct {
    s16 on;
    s16 who;            /* whose items */
    u8 unk4[4];
    InvCell *cell;
} PickedCell;

#endif
