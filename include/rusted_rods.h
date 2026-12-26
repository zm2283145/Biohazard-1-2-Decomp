#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > rusted_rods.h */
#ifndef RUSTED_RODS_H
#define RUSTED_RODS_H

#include "common.h"
#include "enemy_hit.h"
#include "motionm.h"
#include "object.h"
#include "thing.h"

typedef struct LandingFx LandingFx;

typedef struct {
    u8 pad0[1];
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 act[4];          /* 0x008 */
    u8 padC[0x38 - 0xC];
    f32 pos[3];         /* 0x038 */
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u8 pad44[0xCFC - 0x44];
#else
    u8 pad44[0xCE4 - 0x44];
#endif
    s16 timer;          /* 0xCE4 / 0xCFC */
    u8 variantA;        /* 0xCE6 / 0xCFE */
    u8 variantB;        /* 0xCE7 / 0xCFF */
    s8 step;            /* 0xCE8 / 0xD00 */
    u8 padCE9[0xCF3 - 0xCE9];
    u8 step3Phase;      /* 0xCF3 / 0xD0B */
} RodsCluster;

typedef struct {
    f32 speed;
    u8 pad4[8];
} RodsSpeed;

extern s32 D_0023A7F4[];
extern void (*gRustedRodsFollowSteps[1])(DrawObjFull *o);
extern void (*gRustedRodsFallSteps[1])(DrawObjFull *o);
extern DrawObjFull *D_0023BE58;
extern u8 gFrameStep;
extern DrawObjFull *D_0023BF98;
extern void (*D_006D5B70[])(Thing *t);
extern u8 D_006D5B90[][8];
extern RodsSpeed gEnemySpeeds[];

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(DrawObjFull *o, s32 bank,
                                                                                         s32 slot, f32 start);
void activate_actor_animation_track_banks(DrawObjFull *o);
void RustedRods_SpawnLandingEffect(LandingFx *t);
void RustedRods_SendActionOnline(Thing *t);
s32 func_0055F500(DrawObjFull *o);
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void spawn_surface_effect89(const f32 *at);

void RustedRods_SyncMotion(DrawObjFull *o);
void RustedRods_FallAndStrike(DrawObjFull *o);
void RustedRods_StartDropAhead(RodsCluster *o);

#endif

#else
#ifndef RUSTED_RODS_H
#define RUSTED_RODS_H

#include "common.h"
#include "ver.h"
#include "enemy_hit.h"
#include "motionm.h"
#include "object.h"
#include "thing.h"

typedef struct LandingFx LandingFx;

typedef struct {
    u8 pad0[1];
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 act[4];          /* 0x008 */
    u8 padC[0x38 - 0xC];
    f32 pos[3];         /* 0x038 */
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u8 pad44[VER(0xCFC, 0xCFC) - VER(0x44, 0x44)];
#else
    u8 pad44[VER(0xCE4, 0xCE4) - VER(0x44, 0x44)];
#endif
    s16 timer;          /* 0xCE4 / 0xCFC */
    u8 variantA;        /* 0xCE6 / 0xCFE */
    u8 variantB;        /* 0xCE7 / 0xCFF */
    s8 step;            /* 0xCE8 / 0xD00 */
    u8 padCE9[0xCF3 - 0xCE9];
    u8 step3Phase;      /* 0xCF3 / 0xD0B */
} RodsCluster;

typedef struct {
    f32 speed;
    u8 pad4[8];
} RodsSpeed;

extern s32 D_0023A7F4[];
extern void (*D_0023A808[1])(DrawObjFull *o);
extern void (*D_0023A80C[1])(DrawObjFull *o);
extern DrawObjFull *D_0023BE58;
extern u8 gFrameStep;
extern DrawObjFull *D_0023BF98;
extern void (*D_006D5B70[])(Thing *t);
extern u8 D_006D5B90[][8];
extern RodsSpeed gEnemySpeeds[];

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(DrawObjFull *o, s32 bank,
                                                                                         s32 slot, f32 start);
void activate_actor_animation_track_banks(DrawObjFull *o);
void RustedRods_SpawnLandingEffect(LandingFx *t);
void RustedRods_SendActionOnline(Thing *t);
s32 func_0055F500(DrawObjFull *o);
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void spawn_surface_effect89(const f32 *at);

void RustedRods_SyncMotion(DrawObjFull *o);
void RustedRods_FallAndStrike(DrawObjFull *o);
void RustedRods_StartDropAhead(RodsCluster *o);

#endif

#endif
