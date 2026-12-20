#ifndef ZONE_INTERACTION_H
#define ZONE_INTERACTION_H

#include "common.h"
#include "job.h"

/* A kind 4 zone starts the interaction job with this command in args[1].
   When mode2 is 2, id2 is the player flag to clear at the end. */
typedef struct {
    u8 pad0[0x34 - 0x0];
    void *actor;            /* 0x34 */
    u8 pad38[0x44 - 0x38];
    s32 matrix;             /* 0x44 */
    s32 yaw;                /* 0x48 */
    s32 kind;               /* 0x4C */
    s32 mode1;              /* 0x50 */
    s32 id1;                /* 0x54 */
    s32 mode2;              /* 0x58 */
    s32 id2;                /* 0x5C */
    u8 pad60[0x78 - 0x60];
    s32 pose;               /* 0x78 */
} ProxyCmd;

extern void (*gZoneInteractionJob[])(Job *j);

#endif
