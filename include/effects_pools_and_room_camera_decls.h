/* BOTH GAMES | include > effects_pools_and_room_camera_decls.h */
#ifndef EFFECTS_POOLS_AND_ROOM_CAMERA_DECLS_H
#define EFFECTS_POOLS_AND_ROOM_CAMERA_DECLS_H

#include "common.h"
#include "effect.h"

extern Obj250L *gRenderWorkHead[2];
extern u8 D_003AEF77[];
extern s16 D_003AEF7C[];
extern s16 D_003AEF7E[];
extern f32 D_003AEF80[];
void Effect_UpdateRoomMotionTrack(DrawObjFull *o);
extern u8 D_0023A7D0;
extern u8 D_0023A7D8;
void push_shape_contacts_outside_sliding_model_xz_rectangle_candidate(Thing *t);
void spawn_fade_effect51(s32 id, s16 flag);
extern f32 D_006D7AC0[3]; /* (kind 1) what it looks at: up from the player's model */
extern f32 D_006D7ACC[3]; /* the eye from there (D_006D7AD8 in danger) */
extern f32 D_006D7AD8[3];
extern f32 D_006D7A60[][3]; /* (kind 2) the eye, per view, in the door's frame (File 2: four more, in danger) */
extern f32 D_006D7A90[][3]; /* what it looks at */
extern u16 D_0023A918; /* the field of view */

extern u8 D_006D54D0[];

extern u8 D_006D54E0[];

extern u8 D_006D54F0[];

/* The task of a flickering light: its light record (0x28) and the colour it fades out from (0x80). */
typedef struct {
    u8 pad0[4];
    f32 color[4];       /* 0x04 */
} FlickerLight;

typedef struct {
    u8 pad0[8];
    u8 state;           /* 0x08 */
    u8 pad9[3];
    s16 flickerTime;    /* 0x0C */
    s16 phase;          /* 0x0E */
    s16 fadeLeft;       /* 0x10 */
    s16 fadeTime;       /* 0x12 */
    u8 pad14[0x28 - 0x14];
    FlickerLight *light; /* 0x28 */
    u8 pad2C[0x80 - 0x2C];
    f32 from[2];        /* 0x80 */
} FlickerTask;

extern f32 D_00239CF4;

extern f32 D_00239CF8;

/* match: Task_FlickerThenFadeLight's calls need the angle as a signed byte, as its original callers were compiled
   against; the definition (geom.c) takes a u8. */
f32 Angle_SinEighthTurns(s8 a);

s32 func_00680CA0();

s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);

#endif
