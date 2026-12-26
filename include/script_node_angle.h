#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > script_node_angle.h */
#ifndef SCRIPT_NODE_ANGLE_H
#define SCRIPT_NODE_ANGLE_H

/* Shared view, data declarations, and prototype for Scr_StepNodeAnglePair in scripts_room_script_load.c. */

#include "common.h"
#include "ver.h"
#include "object.h"

typedef struct {
    s16 rx;
    s16 ry;
    s16 rz;
    u8 pad6[2];
    s16 vx;
    s16 vy;
    u8 padC[4];
    u8 step;
    u8 bone;
    u8 timer;
    u8 pad13;
} NodeAngleSlot;

typedef struct {
    u8 pad0[VER(0xCD8, 0xCF0)];
    NodeAngleSlot slots[2];
} NodeAngleActor;

extern s16 D_0023B3E0;
extern s16 D_0023B3E2;
extern s16 D_0023B3E4;
extern u8 gFrameStep;

void apply_three_signed_angles_to_selected_model_node_matrix40(Actor *o, u8 node, s16 *ang);
void Scr_StepNodeAnglePair(DrawObjFull *actor);

#endif

#else
#ifndef SCRIPT_NODE_ANGLE_H
#define SCRIPT_NODE_ANGLE_H

/* Shared view, data declarations, and prototype for Scr_StepNodeAnglePair in scripts_4.c. */

#include "common.h"
#include "ver.h"
#include "object.h"

typedef struct {
    s16 rx;
    s16 ry;
    s16 rz;
    u8 pad6[2];
    s16 vx;
    s16 vy;
    u8 padC[4];
    u8 step;
    u8 bone;
    u8 timer;
    u8 pad13;
} NodeAngleSlot;

typedef struct {
    u8 pad0[VER(0xCD8, 0xCF0)];
    NodeAngleSlot slots[2];
} NodeAngleActor;

extern s16 D_0023B3E0;
extern s16 D_0023B3E2;
extern s16 D_0023B3E4;
extern u8 gFrameStep;

void apply_three_signed_angles_to_selected_model_node_matrix40(DrawObjFull *o, u8 node, s16 *ang);
void Scr_StepNodeAnglePair(DrawObjFull *actor);

#endif

#endif
