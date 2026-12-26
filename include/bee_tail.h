/* BOTH GAMES | include > bee_tail.h */
#ifndef BEE_TAIL_H
#define BEE_TAIL_H

/* The giant bee's own state (BeeTail), in a header of its own so that both enemy_ai.h and giant_bee.h can give it.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"

/* The giant bee's own state past what Enemy names, from 0xCD8 (File 2: 0xCF0; the offsets below are File 1's). It
   clings to floors, walls and ceilings: refVec is the normal (the direction the surface faces) of the surface it holds
   on to and contact where it touches it. The giant spider keeps the same first members (SpiderTail). */
typedef struct {
    u8 pad0[VER(0xCD8, 0xCF0)];
    u8 knocks[16];          /* 0xCD8: its two knockbacks (Enemy_RunKnockbacks, Knockback_StartRandomPair) */
    u8 unkCE8;              /* 0xCE8: set to 0 when it is placed */
    u8 padCE9[0x13];
    u8 unkCFC;              /* 0xCFC: set to 0 when it is placed */
    u8 padCFD[3];
    Vec3 refVec;            /* 0xD00: the normal of the surface it clings to */
    Vec3 contact;           /* 0xD0C: where it touches that surface */
    f32 alignQuat[4];       /* 0xD18: its line-up with the surface, as a quaternion (four numbers that hold a turn) */
    f32 lowerHeight;        /* 0xD28: the lowest point it may go to (the floor) */
    f32 upperHeight;        /* 0xD2C: the highest point it may go to (the ceiling) */
    Vec3 swoop;             /* 0xD30: its move a frame, along its heading, while it swoops, glides or dives */
    f32 bobSpeed;           /* 0xD3C: its speed up and down while it bobs */
    f32 bobAccel;           /* 0xD40: how that speed changes a frame; it turns round when bobTimer runs out */
    s16 bobTimer;           /* 0xD44 */
    u16 savedMotion;        /* 0xD46: the motion to go back to after it moves onto another surface */
    f32 waterHeight;        /* 0xD48: File 2: the water height below a falling bee (GiantBee_NoteWaterBelow) */
    u8 padD4C[0xC];
    s16 swoopTimer;         /* 0xD58: frames of a swing in its dive (40); 0 starts the chase's wobble afresh */
    u8 unkD5A;              /* 0xD5A: set to 1 when it is placed */
} BeeTail;

#endif
