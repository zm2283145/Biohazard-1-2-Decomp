// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_step_fall_to_death_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's characters fall to their death. */

#include "common.h"
#include "char_step_fall_to_death_f2.h"

/* Moves a place by a speed.

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x8]; u8 v[1]; } f_D_007179B8;
} D_006D59B0;
#undef D_007179B8
#define D_007179B8 (D_006D59B0.f_D_007179B8.v)
   match: the first number of the speed is read as a plain float.
   File 2 only. */
static inline void add_speed(Vec3 *at, Vec3 *speed) {
    at->x += ((f32 *)speed)[0];
    at->y += speed->y;
    at->z += speed->z;
}

/* Plays the motion of losing one's hold, then sinks the body faster and faster for two seconds, then is dead: drops
   what it carries and tells the others.
   File 2 only. */
void Char_StepFallToDeath(struct ActorF2 *o) {
    FallRoot *root;
    f32 *speed;

    o->moveFlags |= 0x1F;
    o->unkBB8 |= 0x2000;
    ((ActorAltF2 *)o)->unkBBC |= 0x40;
    o->noHitTimer = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD14 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef((DrawObjFull *)o, 0.0f, 20.0f, (MotRef *)D_007179B8);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) == 1) {
            o->act[2]++;
            o->timer0 = gOptions.halfRate ? 60 : 120;
            speed = ((ActorAltF2 *)o)->accel;
            speed[0] = 0.0f;
            speed[1] = -8.0f / (f32)(gOptions.halfRate ? 1 : 2);
            speed[2] = 0.0f;
            root = ((FallModel *)o->model)->root;
            add_speed(&root->at, (Vec3 *)((ActorAltF2 *)o)->accel);
            ((ActorAltF2 *)o)->accel[1] += -2.0f / (f32)(gOptions.halfRate ? 1 : 2);
        }
        break;
    case 3:
        if (--o->timer0 != 0) {
            root = ((FallModel *)o->model)->root;
            add_speed(&root->at, (Vec3 *)((ActorAltF2 *)o)->accel);
            ((ActorAltF2 *)o)->accel[1] += -2.0f / (f32)(gOptions.halfRate ? 1 : 2);
        } else {
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            func_00590380(o);
            o->unkBB8 |= 0x140;
            o->hp = 0;
            Char_DropHeldItems((DrawObjFull *)o, 0);
            o->motionKind = 0xA0;
            o->act[0] = 4;
            o->act[1] = 5;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->unkBB8 |= 0x400000;
            Char_SendUpdate(o, 1);
        }
        break;
    }
}
