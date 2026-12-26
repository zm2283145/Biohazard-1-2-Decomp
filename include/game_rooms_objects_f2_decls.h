/* BOTH GAMES | include > game_rooms_objects_f2_decls.h */
#ifndef GAME_ROOMS_OBJECTS_F2_DECLS_H
#define GAME_ROOMS_OBJECTS_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "item.h"

extern s8 D_24B1AC;
extern u32 gRoomGridMask[][3];
extern s8 D_0024B19C;
extern s8 D_0024B1A0;
extern s8 D_0024B1AC;
extern char D_00753B38[];
extern char D_00753B50[];
extern u8 D_475080[];
ItemObj * Grid_CreateActor(s16 id, s32 kind, s32 model);
extern u32 D_007586C0[][3];
extern s8 D_24B19C;
extern u32 D_00395EB0[];
s32 Grid_CountStandingPlayers(RoomObjRec *r, s32 who);
void Grid_RebuildOccupancyF2(void);
extern f32 D_00397218[];
extern s16 D_0039721C[];
extern s16 D_0039721E[];

/* match: declared here with a whole result, as the original's caller saw it. */
s32 Grid_IsSideFree(s32 id, s32 sides);

#endif
