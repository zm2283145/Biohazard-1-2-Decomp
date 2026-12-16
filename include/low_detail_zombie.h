#ifndef LOW_DETAIL_ZOMBIE_H
#define LOW_DETAIL_ZOMBIE_H

#include "enemy.h"
#include "crowd_draw.h"
#include "gamedecl.h"
#include "model.h"
#include "sce.h"
#include "scene.h"
#include "vu0.h"

typedef struct {
    u128 q;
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
extern Material D_004BEEF0[];
extern LowZombiePlace D_006E3FF0[][12];
extern NodeCurves D_006E4930[6];
extern LowZombieQuad D_006E49C0;
extern Vec3 D_006E49D0;
extern s32 D_00710880[32];
extern Vec3 D_00710900[32];
extern Vec3 D_00710A80[32];

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 func_00344AB0(u8 n);
void func_00346B30(void *p);
void flSetRenderState(s32 cmd, u32 arg);
void flSetSkinTransMatrixList(f32 *out, FlBone *b);
void flSetMatrixList(s16 *list, f32 *mats);
s32 flExecuteClay(u32 n, s32 unused);
void publish_base_lighting_block(void);


#ifdef VERSION_F1
s8 *func_006632D0(s8 id);
void generate_random_radius_heading_offset_with_uninitialized_local_y(s32 heading, f32 *out, f32 radius);
void LowZombie_UpdateCrowd(Enemy *t);
void tick_six_node_curve_phases_and_random_heading_wander(Enemy *t);
#endif

#endif
