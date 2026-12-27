#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > files_background_f2.h */
#ifndef FILES_BACKGROUND_F2_H
#define FILES_BACKGROUND_F2_H

/* What the drawing of File 2's menu background uses. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "files_background.h"
#include "item_msg_bg.h"
#include "inventory_screens_f2.h"
#include "uiscreen.h"

/* One of the three virus holds of each player (0x1100 bytes from one player to the next). */
typedef struct {
    u16 time;
    u8 unk2[0x10FE];
} PlayerHold;

/* Where something of the item page is drawn. */
typedef struct {
    s16 x;
    s16 y;
} PagePlace;

/* The item page's work, as far as whether each player's box is open. */
typedef struct {
    u8 unk0[0x55];
    u8 boxOpen[4];
} ItemPageBoxes;

extern FilesBackground *gFilesBackground;
extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern PlayerHold D_00477986[];
extern PlayerHold D_0047C8FC[];
extern PlayerHold D_0047C8FE[];
extern FileBgPart D_006FF7C0[];     /* the parts of the background's picture */
extern s32 D_00281DB4[];            /* 0: the picture is drawn at half height */
extern s32 D_00281DBC[];            /* the screen's width */
extern s32 D_00281DC0[];            /* and height */
extern FileBgSprite D_006FFAA4[];   /* a closed tab */
extern FileBgSprite D_006FFAC8[];   /* the open tab */
extern u8 D_00723F9E[];             /* which tab is open */
extern s16 D_0023B208[4];           /* where the tabs are */
extern FileBgSprite D_00740980[];   /* the four parts of the virus picture */
extern s32 D_00740A20[];            /* the colour of its middle part, by the virus level */
extern FileBgSprite D_00740700[];   /* the seven parts of the health's stripes */
extern FileBgSprite D_00740800;     /* the panel of a player */
extern FileBgSprite D_00740824[];   /* what is drawn while no item is chosen */
extern FileBgSprite D_00740848[];   /* the frame round a cell */
extern FileBgSprite D_0074086C[];   /* a row of the list of choices */
extern FileBgSprite D_00740890[];   /* the frame round a row */
extern FileBgSprite D_007408FC[];
extern FileBgSprite D_00740920[];
extern u32 D_00740660[];            /* the colour of the stripes, by the health */
extern s32 D_00740650[];            /* and of the parts round them */
extern PagePlace D_0073F9C0[];      /* where each player's panel is */
extern PagePlace D_0073FB60[];      /* where each row of the list is */
extern s16 D_0073FF60[][2];         /* the two columns of cells of each player */
extern s16 D_0024A218[4];           /* the rows of cells */
extern PagePlace D_0024A220;        /* where our own box is */
extern s8 gMenuPlayerHealth[];            /* the health each player's stripes show */
extern ItemPageBoxes D_00720B80;
extern u8 gItemSelecting[];
extern u8 gItemPagePart[];
extern u8 gItemMessageShown[];
extern u8 gBoxPickEnded[];
extern u8 gItemRequestRow[];
extern u8 gBoxTargetRow[];
extern u8 gItemPopupOpen[];
extern u8 gItemPopupKind[];
extern u8 gItemChoice[];
extern u8 *gItemActionLists[];
extern f32 D_00239CB0;              /* 2 pi */

u16 random_number(s32 n);
f32 flSin(f32 a);
f32 flCos(f32 a);

#endif
#else
/* FILE 2 ONLY | include > files_background_f2.h */
#ifndef FILES_BACKGROUND_F2_H
#define FILES_BACKGROUND_F2_H

/* What the drawing of File 2's menu background uses. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "files_background.h"
#include "item_msg_bg.h"

/* One of the three virus holds of each player (0x1100 bytes from one player to the next). */
typedef struct {
    u16 time;
    u8 unk2[0x10FE];
} PlayerHold;

extern FilesBackground *gFilesBackground;
extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern PlayerHold D_00477986[];
extern PlayerHold D_0047C8FC[];
extern PlayerHold D_0047C8FE[];
extern FileBgPart D_006FF7C0[];     /* the parts of the background's picture */
extern s32 D_00281DB4[];            /* 0: the picture is drawn at half height */
extern s32 D_00281DBC[];            /* the screen's width */
extern s32 D_00281DC0[];            /* and height */
extern FileBgSprite D_006FFAA4[];   /* a closed tab */
extern FileBgSprite D_006FFAC8[];   /* the open tab */
extern u8 D_00723F9E[];             /* which tab is open */
extern s16 D_0023B208[4];           /* where the tabs are */
extern FileBgSprite D_00740980[];   /* the four parts of the virus picture */
extern s32 D_00740A20[];            /* the colour of its middle part, by the virus level */
extern f32 D_00239CB0;              /* 2 pi */

u16 random_number(s32 n);
f32 flSin(f32 a);
f32 flCos(f32 a);

#endif
#endif
