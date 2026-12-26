#ifdef UPSTREAM_F2_PORT
/* FILE 2 ONLY | include > player_head_look_f2.h */
#ifndef PLAYER_HEAD_LOOK_F2_H
#define PLAYER_HEAD_LOOK_F2_H

#include "common.h"
#include "object.h"
#include "model.h"

/* A character's model, as far as its skeleton. */
typedef struct {
    u8 unk0[0x820];
    FlBone *bones[0x20];    /* 0x820: by number */
} HeadModel;

extern f32 D_00477EE8[3];    /* the point of the room that mode 2 looks at, 170 above it */

void func_00635240(DrawObjFull *o);
void Char_TurnHead(DrawObjFull *o, s16 *ang);

/* A character's skeleton: its bones by number (0x14 the neck, 0x15 the head); none when [0] is.
   File 2 only. */
#define ACTOR_BONES(o) ((FlBone **)&((HeadModel *)(o)->model)->bones)

#endif

#else
/* FILE 2 ONLY | include > player_head_look_f2.h */
#ifndef PLAYER_HEAD_LOOK_F2_H
#define PLAYER_HEAD_LOOK_F2_H

#include "common.h"
#include "object.h"
#include "model.h"

/* A character's model, as far as its skeleton. */
typedef struct {
    u8 unk0[0x820];
    FlBone *bones[0x20];    /* 0x820: by number */
} HeadModel;

extern f32 D_00477EE8[3];    /* the point of the room that mode 2 looks at, 170 above it */

void func_00635240(DrawObjFull *o);
void func_00634F40(DrawObjFull *o, s16 *ang);

/* A character's skeleton: its bones by number (0x14 the neck, 0x15 the head); none when [0] is.
   File 2 only. */
#define ACTOR_BONES(o) ((FlBone **)&((HeadModel *)(o)->model)->bones)

#endif

#endif
