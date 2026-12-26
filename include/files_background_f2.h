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
