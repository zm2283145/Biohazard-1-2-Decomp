#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > shared_decls.h */
#ifndef SHARED_DECLS_H
#define SHARED_DECLS_H

#include "common.h"

extern s32 D_0021C954[];
extern f32 D_00239CDC;
extern f32 D_00239CF0;
extern s8 D_0023BD84;
extern s8 D_0023BD85;
extern u8 gRoomAssetBank;
extern s32 D_0024B544;
extern s32 D_00281DC0[];
extern u8 D_002F88B6[];
extern u8 gHardDiskState[]; /* not 0: a hard disk is there (the title menu adds its install entry); 2: the game
                               runs installed on it */
extern s8 gOptionsUseArchives[];
extern u8 D_00306659[];
extern u8 D_00308075[];
extern u8 D_00308076[];
extern u8 D_00311D55[];
extern u8 D_00361810[];
extern u8 D_00389695[];
extern u8 D_00389696[];
extern u8 D_0048AE10[];
extern u8 D_0048AEA3[];
extern u8 D_0048AEA5[];
extern u8 D_0048B9C0[];
extern u16 gShownMapLevels[];
extern u8 D_0048BF89[];
extern u8 D_0048BFC2[];
extern u8 D_0048C015[];
extern u8 gRuleBits[];
extern u16 D_00491190[];
extern u8 D_00491291[];
extern u8 D_0071A00B[];
extern u8 D_00760607[];
extern u8 D_00760610[];
extern u8 D_00760611[];
extern u8 D_00760612[];
extern u8 D_00760613[];
extern u8 D_00760614[];
extern u8 D_00760615[];
extern u8 D_00760616[];
extern u8 D_00760617[];
extern u8 D_00760618[];
extern u8 D_00760619[];
extern s8 D_008B90A3[];
extern s8 MyEtherInitMode;
extern u8 gFilesFromHddOption[];
extern u8 gGamePlayerNo[];
extern u8 gRoomVariant[];
extern s32 gScriptIfDepth[];
extern s16 gUsbKbReady;
extern f32 kTwoPi;

#endif
#else
/* BOTH GAMES | include > shared_decls.h */
#ifndef SHARED_DECLS_H
#define SHARED_DECLS_H

#include "common.h"

extern s32 D_0021C954[];
extern f32 D_00239CDC;
extern f32 D_00239CF0;
extern s8 D_0023BD84;
extern s8 D_0023BD85;
extern u8 D_0023BE2C;
extern s32 D_0024B544;
extern s32 D_00281DC0[];
extern u8 D_002F88B6[];
extern u8 D_003065A1[]; /* not 0: a hard disk is there (the title menu adds its install entry); 2: the game
                               runs installed on it */
extern s8 D_003065A7[];
extern u8 D_00306659[];
extern u8 D_00308075[];
extern u8 D_00308076[];
extern u8 D_00311D55[];
extern u8 D_00361810[];
extern u8 D_00389695[];
extern u8 D_00389696[];
extern u8 D_0048AE10[];
extern u8 D_0048AEA3[];
extern u8 D_0048AEA5[];
extern u8 D_0048B9C0[];
extern u16 D_0048BDE0[];
extern u8 D_0048BF89[];
extern u8 D_0048BFC2[];
extern u8 D_0048C015[];
extern u8 D_0048C026[];
extern u16 D_00491190[];
extern u8 D_00491291[];
extern u8 D_0071A00B[];
extern u8 D_00760607[];
extern u8 D_00760610[];
extern u8 D_00760611[];
extern u8 D_00760612[];
extern u8 D_00760613[];
extern u8 D_00760614[];
extern u8 D_00760615[];
extern u8 D_00760616[];
extern u8 D_00760617[];
extern u8 D_00760618[];
extern u8 D_00760619[];
extern s8 D_008B90A3[];
extern s8 MyEtherInitMode;
extern u8 gFilesFromHddOption[];
extern u8 gGamePlayerNo[];
extern u8 gRoomVariant[];
extern s32 gScriptIfDepth[];
extern s16 gUsbKbReady;
extern f32 kTwoPi;

#endif
#endif
