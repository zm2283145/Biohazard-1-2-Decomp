#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > low_detail_zombie.h */
#ifndef LOW_DETAIL_ZOMBIE_H
#define LOW_DETAIL_ZOMBIE_H

#include "enemy.h"
#include "crowd_draw.h"
#include "gamedecl.h"
#include "model.h"
#include "sce.h"
#include "scene.h"
#include "vu0.h"

typedef union {
    u128 q;
    f32 color[4];
} LowZombieQuad;

/* One flat figure of the crowd. */
typedef struct {
    s8 type;                /* 0x00: its row of D_006E3F30 */
    u8 unk1;
    s8 phase;               /* 0x02: where in its sway it is, in frames */
    u8 unk3;
    f32 pos[3];             /* 0x04 */
    f32 sway;               /* 0x10: how far along x it has swayed */
} CrowdPart;

typedef struct {
    f32 v;
    f32 t;
} CurveKey;

typedef struct {
    CurveKey *rx;
    CurveKey *ry;
    CurveKey *rz;
    CurveKey *tx;
    CurveKey *ty;
    CurveKey *tz;
} NodeCurves;

typedef struct {
    Vec3 pos;
    s32 heading;
} LowZombiePlace;

typedef struct {
    s8 type;            /* 0x00 */
    s8 behavior;        /* 0x01 */
    s8 key[6];          /* 0x02 */
    s16 frame[6];       /* 0x08 */
    Vec3 homePos;       /* 0x14 */
    Vec3 pos;           /* 0x20 */
    Vec3 goalPos;       /* 0x2C */
    s32 heading;        /* 0x38 */
    s32 timer;          /* 0x3C */
} LowZombieRec;         /* 0x40 */

extern s8 D_0023AD24[8];
extern s8 D_0023BF3C;
extern LowZombieRec D_00386BD0[32];
extern CrowdPart D_003873D0[32];
extern Material gMaterials[];
extern LowZombiePlace D_006E3FF0[][12];
/* Keyframe tracks in game_table_data_f1.c and game_table_data_f2.c.
   Each pair of words gives one value and its frame. */
#ifdef VERSION_F2
extern u32 D_00725CC0[], D_00725D50[], D_00725DD0[];
extern u32 D_00725E50[], D_00725ED0[], D_00725F50[];
extern u32 D_00725FD0[], D_00726060[], D_007260E0[];
extern u32 D_00726160[], D_007261F0[], D_00726270[];
extern u32 D_007262F0[], D_00726380[], D_00726400[];
#else
extern u32 D_006E4170[], D_006E4200[], D_006E4280[];
extern u32 D_006E4300[], D_006E4380[], D_006E4400[];
extern u32 D_006E4480[], D_006E4510[], D_006E4590[];
extern u32 D_006E4610[], D_006E46A0[], D_006E4720[];
extern u32 D_006E47A0[], D_006E4830[], D_006E48B0[];
#endif

extern NodeCurves D_006E4930[6];
extern LowZombieQuad D_006E49C0;
extern Vec3 D_006E49D0;
extern s32 D_00710880[32];
extern Vec3 D_00710900[32];
extern Vec3 D_00710A80[32];

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 Model_GetSkinWorkArea(u8 n);
void Actor_PoseSkeleton(void *p);
#include "capcom/render_state.h" /* flSetRenderState */
void flSetSkinTransMatrixList(f32 *out, FlBone *b);
void flSetMatrixList(s16 *list, f32 *mats);
s32 flExecuteClay(u32 n, s32 unused);
void publish_base_lighting_block(void);


#ifdef VERSION_F1
s8 *Crowd_TakeRecord(s8 id);
void Crowd_PickRandomPointAhead(s32 heading, f32 *out, f32 radius);
void LowZombie_UpdateCrowd(Enemy *t);
void LowZombie_SwayAndWander(Enemy *t);
#endif

#endif

#else
#ifndef LOW_DETAIL_ZOMBIE_H
#define LOW_DETAIL_ZOMBIE_H

#include "enemy.h"
#include "crowd_draw.h"
#include "gamedecl.h"
#include "model.h"
#include "sce.h"
#include "scene.h"
#include "vu0.h"

typedef union {
    u128 q;
    f32 color[4];
} LowZombieQuad;

typedef struct {
    s8 type;
    u8 unk1;
    s8 phase;
    u8 unk3;
    f32 pos[3];
    f32 sway;
} CrowdPart;

typedef struct {
    f32 v;
    f32 t;
} CurveKey;

typedef struct {
    CurveKey *rx;
    CurveKey *ry;
    CurveKey *rz;
    CurveKey *tx;
    CurveKey *ty;
    CurveKey *tz;
} NodeCurves;

typedef struct {
    Vec3 pos;
    s32 heading;
} LowZombiePlace;

typedef struct {
    s8 type;            /* 0x00 */
    s8 behavior;        /* 0x01 */
    s8 key[6];          /* 0x02 */
    s16 frame[6];       /* 0x08 */
    Vec3 homePos;       /* 0x14 */
    Vec3 pos;           /* 0x20 */
    Vec3 goalPos;       /* 0x2C */
    s32 heading;        /* 0x38 */
    s32 timer;          /* 0x3C */
} LowZombieRec;         /* 0x40 */

extern s8 D_0023AD24[8];
extern s8 D_0023BF3C;
extern LowZombieRec D_00386BD0[32];
extern CrowdPart D_003873D0[32];
extern Material gMaterials[];
extern LowZombiePlace D_006E3FF0[][12];
/* Keyframe tracks in game_table_data_f1.c and game_table_data_f2.c.
   Each pair of words gives one value and its frame. */
#ifdef VERSION_F2
extern u32 D_00725CC0[], D_00725D50[], D_00725DD0[];
extern u32 D_00725E50[], D_00725ED0[], D_00725F50[];
extern u32 D_00725FD0[], D_00726060[], D_007260E0[];
extern u32 D_00726160[], D_007261F0[], D_00726270[];
extern u32 D_007262F0[], D_00726380[], D_00726400[];
#else
extern u32 D_006E4170[], D_006E4200[], D_006E4280[];
extern u32 D_006E4300[], D_006E4380[], D_006E4400[];
extern u32 D_006E4480[], D_006E4510[], D_006E4590[];
extern u32 D_006E4610[], D_006E46A0[], D_006E4720[];
extern u32 D_006E47A0[], D_006E4830[], D_006E48B0[];
#endif

extern NodeCurves D_006E4930[6];
extern LowZombieQuad D_006E49C0;
extern Vec3 D_006E49D0;
extern s32 D_00710880[32];
extern Vec3 D_00710900[32];
extern Vec3 D_00710A80[32];

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 Model_GetSkinWorkArea(u8 n);
void Actor_PoseSkeleton(void *p);
void flSetRenderState(s32 cmd, u32 arg);
void flSetSkinTransMatrixList(f32 *out, FlBone *b);
void flSetMatrixList(s16 *list, f32 *mats);
s32 flExecuteClay(u32 n, s32 unused);
void publish_base_lighting_block(void);


#ifdef VERSION_F1
s8 *Crowd_TakeRecord(s8 id);
void Crowd_PickRandomPointAhead(s32 heading, f32 *out, f32 radius);
void LowZombie_UpdateCrowd(Enemy *t);
void tick_six_node_curve_phases_and_random_heading_wander(Enemy *t);
#endif

#endif

#endif
