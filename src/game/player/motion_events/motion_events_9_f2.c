/* FILE 2 ONLY | game > player > motion events > motion_events_9_f2.c */
/* Sounds, attacks and effects that go with each character motion. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_f2.h"

void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c);
void MotEvent_Sound(s32 id, Thing *t, s32 a, s32 b, f32 speed);
void Actor_SoundAtFrame(s32 frame, Thing *t, s32 id, s32 arg, f32 speed);

/* In motions 3 and 0x35, starts effect 0x14 when the motion crosses frame 0x1A.
   File 2 only. */
void func_00576470(DrawObjFull *o) {
    switch (o->unk212) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1);
        break;
    }
}

/* Plays sound 0x19 at frames 0x32 and 0x5A of motion 3 or 0x35.
   File 2 only. */
void func_00576B20(Thing *t, f32 speed) {
    switch ((u16)t->layers[1].motion) {
    case 3:
    case 0x35:
        MotEvent_Sound(0x32, t, 0, 0x19, speed);
        MotEvent_Sound(0x5A, t, 0, 0x19, speed);
        break;
    }
}

/* In motions 3 and 0x35, starts effect 0x14 when the motion crosses frame 0x1A.
   File 2 only. */
void func_00576F70(DrawObjFull *o) {
    switch (o->unk212) {
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0x14, 1);
        break;
    }
}

/* Plays a footstep in motion 1 or 0x33 at frame 0x24, and in motion 2 or 0x34 at frame 0x28.
   File 2 only. */
void func_005772D0(Thing *t, f32 speed) {
    switch ((u16)t->layers[1].motion) {
    case 1:
    case 0x33:
        Actor_SoundAtFrame(0x24, t, 2, 0, speed);
        break;
    case 2:
    case 0x34:
        Actor_SoundAtFrame(0x28, t, 2, 0, speed);
        break;
    }
}

/* Plays a sound at frame 0x3C of motion 2 or 0x34.
   File 2 only. */
void func_00577AE0(Thing *t, f32 speed) {
    switch ((u16)t->layers[1].motion) {
    case 1:
    case 0x33:
        break;
    case 2:
    case 0x34:
        MotEvent_Sound(0x3C, t, 2, 3, speed);
        break;
    }
}
