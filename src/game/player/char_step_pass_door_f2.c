// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_step_pass_door_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's characters pass a door in one motion. */

#include "common.h"
#include "char_step_pass_door_f2.h"

/* Returns its argument.
   File 2 only. */
static inline f32 Id(f32 x) {
    return x;
}

/* Steps to the door's spot, then plays the motion that takes it through, with the body moved by the motion. At the end
   it stands again or takes its partner through.
   File 2 only. */
void Char_StepPassDoor(DrawObjFull *o) {
    Vec3 d;
    f32 *dy;
    f32 *dz;
    ObjModel *m;
    o->moveFlags |= 0xF;
    o->status |= 0x2000;
    o->noHitTimer = 0xFF;
    o->castsShadow = 0;
    o->flags |= 0x10000;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->moveStart[0] = o->pos[0];
        o->moveStart[2] = o->pos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->rot[1] = o->standHeading;
        if (o->atDoor != 0 && o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        o->status |= 0x2000000;
        o->motionPassed = 0;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (void *)D_0071DF30);
        dy = &((f32 *)&d)[1];
        dz = &((f32 *)&d)[2];
        m = o->model;
        o->moveSum[0] = 0;
        o->moveSum[1] = 0;
        o->moveSum[2] = 0;
        o->moveSum[0] = Id(o->moveSum[0]) + o->rootMove[0];
        o->moveSum[1] = (f32)o->moveSum[1] + o->rootMove[1];
        o->moveSum[2] = (f32)o->moveSum[2] + o->rootMove[2];
        d.x = o->moveSum[0] * (1.0f / o->scale[1]);
        d.y = o->moveSum[1] * (1.0f / o->scale[1]);
        d.z = o->moveSum[2] * (1.0f / o->scale[1]);
        ((f32 *)m->unk828)[284 / 4] += ((f32 *)&d)[0];
        ((f32 *)m->unk828)[288 / 4] += *dy;
        ((f32 *)m->unk828)[292 / 4] += *dz;
        ((f32 *)m->unk828)[112 / 4] += ((f32 *)&d)[0];
        ((f32 *)m->unk828)[116 / 4] += *dy;
        ((f32 *)m->unk828)[120 / 4] += *dz;
        stop_root(o);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
            if (o->type == ACTOR_TYPE_PLAYER && o->atDoor != 0) {
                Char_SetStopStatus(o);
            }
        }
        m = o->model;
        o->moveSum[0] = Id(o->moveSum[0]) + o->rootMove[0];
        o->moveSum[1] = (f32)o->moveSum[1] + o->rootMove[1];
        o->moveSum[2] = (f32)o->moveSum[2] + o->rootMove[2];
        d.x = o->moveSum[0] * (1.0f / o->scale[1]);
        d.y = o->moveSum[1] * (1.0f / o->scale[1]);
        d.z = o->moveSum[2] * (1.0f / o->scale[1]);
        ((f32 *)m->unk828)[284 / 4] += ((f32 *)&d)[0];
        ((f32 *)m->unk828)[288 / 4] += ((f32 *)&d)[1];
        ((f32 *)m->unk828)[292 / 4] += ((f32 *)&d)[2];
        ((f32 *)m->unk828)[112 / 4] += ((f32 *)&d)[0];
        ((f32 *)m->unk828)[116 / 4] += ((f32 *)&d)[1];
        ((f32 *)m->unk828)[120 / 4] += ((f32 *)&d)[2];
        stop_root(o);
        break;
    case 0xFF:
        if (o->type == ACTOR_TYPE_NPC) {
            stand_again(o, 10.0f);
        } else {
            Npc_TakePartnerThroughDoor(o);
        }
        break;
    }
}
