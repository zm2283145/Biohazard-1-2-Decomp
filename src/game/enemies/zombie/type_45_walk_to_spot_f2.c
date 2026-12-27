// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > type_45_walk_to_spot_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's enemy type 45 walks to a door or a spot. */

#include "common.h"
#include "type_45_walk_to_spot_f2.h"

DoorSpot D_0071CD80[40] = {
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},    {0, 0x10}, {0, 0},    {0, 0}, {0, 0x10},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0x10}, {0, 0},    {0, 0x10}, {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},    {1, 0},    {0, 0},    {0, 0}, {0, 0},
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},    {0, 0},    {0, 0},    {0, 0}, {0, 0},
};

DoorSpotPose D_0071CDD0[1] = {
    {{7980.0f, 1600.0f, 5395.0f}, 16384},
};

/* Walks to the door or the spot of its room, round what is in the way, and starts the step that belongs to it.
   File 2 only. */
void Enemy45_StepWalkToSpot(ActorF2 *o) {
    Vec3 from;
    Vec3 to;
    Vec3 back;
    s32 which;
    s32 place;

    o->moveFlags = 0xE;
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x200;
    o->noFloor = 0;
    o->visible = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->timer0 = D_0071CD80[o->room].kind;
        place = D_0071CD80[o->room].which;
        switch (o->timer0) {
        case 0:
            o->doorId = place;
            if (Char_FindPosePlace(place, o, o->standPos, &o->standHeading, 0) == 0) {
                Enemy45_SetStep(o, 4, 5);
                return;
            }
            back = D_0071CD40;
            flvecRotY(&back, 6.2831855f * (f32)(s32)(u16)o->standHeading / 65536.0f);
            Vec3_Add(o->standPos, o->standPos, &back);
            break;
        case 1:
            *(Vec3 *)o->standPos = D_0071CDD0[(u8)place].pos;
            o->standHeading = D_0071CDD0[(u8)place].yaw;
            break;
        }
        Enemy45_GoOnWithMotion(o, 2, 0);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        o->skipRootMotion = 1;
    case 3:
        o->act[2]++;
        from = *(Vec3 *)o->pos;
        to = *(Vec3 *)o->standPos;
        from.y += 20.0f;
        to.y += 20.0f;
        if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &which) == 1) {
            o->unkCB7 = Nav_NextPoint(o->unkC60, o->standPos, o->pos);
            o->timer2 = 0;
        } else {
            *(Vec3 *)o->unkC60 = *(Vec3 *)o->standPos;
            o->timer2 = 1;
        }
        Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f);
        break;
    case 2:
        o->skipRootMotion = 1;
        Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f);
        if (Enemy_TurnTowardPoint((Thing *)o, o->unkC60, 0xA00)) {
            o->act[2] = 4;
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f);
        Enemy_TurnTowardPoint((Thing *)o, o->unkC60, 0x600);
        if (Enemy_IsPointWithinRange(o->unkC60, o->pos, 80.0f) != 0) {
            if (o->timer2 != 0) {
                switch (o->timer0) {
                case 0:
                    if (o->doorId >= 0x10) {
                        Enemy45_SetStep(o, 4, 2);
                        return;
                    }
                    Enemy45_SetStep(o, 4, 1);
                    break;
                case 1:
                    Enemy45_SetStep(o, 4, 3);
                    break;
                }
            } else {
                o->act[2] = 3;
            }
        }
        break;
    }
}
