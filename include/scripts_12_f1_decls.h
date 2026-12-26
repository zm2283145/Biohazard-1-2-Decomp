/* BOTH GAMES | include > scripts_12_f1_decls.h */
#ifndef SCRIPTS_12_F1_DECLS_H
#define SCRIPTS_12_F1_DECLS_H

#include "common.h"
#include "motionm.h"
#include "thing.h"
#include "cri/adxb.h"

/* Its jumps: what its speed gains a frame (0xCC), its speed (0xD58), that it has landed (0xD6D) and its route step
   (0xD6F, as func_006D1FC0 keeps it). */
typedef struct {
    u8 pad0[0xCC];
    f32 accel[3];           /* 0xCC */
    u8 padD8[VER(0xD58, 0xD74) - 0xD8];
    f32 vel[3];             /* 0xD58 */
    u8 padD64[0xD6D - 0xD64];
    u8 landed;              /* 0xD6D */
    u8 padD6E;
    u8 step;                /* 0xD6F */
} LeapsView;

extern s8 D_0023B3B8[4];

extern void (*adxb_pl2_exec_func)(AdxbObj *obj, int v, short *src, short *dst);

extern s16 D_0070956A[];

extern f32 D_0023C020;

extern f32 D_0023C01C;

extern f32 D_0023C018;

/* The next point of its route. */
typedef struct {
    u8 pad0[VER(0xC44, 0xC60)];
    Vec3 goal;              /* 0xC44 / 0xC60 */
} RouteGoalView;

extern s16 D_00709522[];


void func_006D1FC0(Thing *t);

#endif
