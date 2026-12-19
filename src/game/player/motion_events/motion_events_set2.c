/* BOTH GAMES | game > player > motion events > motion_events_set2.c */
/* Motion events of the characters' motion set 2 (File 1 build; File 2 has its own in
   player/motion_events/motion_set2_events_f2.c): footsteps, sounds, attacks and effects at the frames of one motion,
   looked up by the motion number in unk212 (layer 1) and then unk1F2 (layer 0). */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "shot.h"
#include "savedtarget.h"
#include "motion.h"
#include "model.h"
#include "relation.h"
#include "room.h"

void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);

/* NOT USED BY FILE 2: its own is in game/player/motion_events/motion_set2_events_f2.c. */
/* Plays the footsteps, sounds, attacks and effects of the motions in layer 1 (unk212) and then layer 0 (unk1F2) of
   one character at their frames. File 2 skips this copy and uses its own
   of the same name in player/motion_events/motion_set2_events_f2.c.
   File 1 only. */
void MotionEvents_Set2(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x7C, o, 0, speed);
        MotEvent_Effect(0x1E, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x82, 0, speed);
        MotEvent_Effect(0x7C, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x76, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x76, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA2, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, o, 1, speed);
        MotEvent_Footstep(0x32, o, 1, speed);
        MotEvent_Sound(0x3A, o, 2, 8, speed);
        MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(0x8, o, 0, speed);
        MotEvent_Footstep(0x12, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    case 0x12D:
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Sound(0x10, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 0, 0x78, speed);
        MotEvent_Attack(0x16, o, 3, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    }
    switch (o->unk1F2) {
    case 0x17A:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep(0x8, o, 0, speed);
        break;
    }
}
