// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_thrown_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's hunter is thrown by a hit. */

#include "common.h"
#include "alpha_hunter_thrown_f2.h"

Row4 D_0071CF40 = {
    {38.0f, 52.0f, 44.0f, 60.0f},
};

/* Is thrown to the front or the back by a hit, lands, and gets up or stays down.
   File 2 only. */
void AlphaHunter_StepThrown(ActorF2 *o) {
    ActorF2 *who = (ActorF2 *)o->unk11C;
    s16 yaw;
    s32 motion;
    f32 floorY;
    u8 kind;

    o->enemyFlags |= 0x201;
    switch (o->act[2]) {
    case 0:
        *(Row4 *)o->unkC8C = *gHunterPoseSources[0]->pose;
        *(Row4 *)o->sphere = *(Row4 *)o->unkC8C;
        *(Row4 *)o->prevSphere = *(Row4 *)o->sphere;
        o->act[2]++;
        yaw = Enemy_BearingFromTarget(o, who);
        if (o->unkB37 != 0) {
            o->rot[1] = yaw ^ 0x8000;
            *(f32 *)&o->unkD4 = 5.0f;
            motion = 0xD;
            o->timer1 = 42;
            o->timer2 = 1;
            o->unkBBB = 1;
        } else {
            o->rot[1] = yaw;
            *(f32 *)&o->unkD4 = -5.0f;
            motion = 0xC;
            o->timer1 = 36;
            o->timer2 = 0;
            o->unkBBB = 2;
        }
        o->unkD0 = 0.0f;
        *(f32 *)&o->unkCC = 0.0f;
        flvecRotY(&o->unkCC, 6.2831855f * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        o->unkD0 = 12.0f;
        AlphaHunter_ChangeMotionF2(o, motion);
        break;
    case 1:
        *(Row4 *)o->unkC8C = *gHunterPoseSources[0]->pose;
        *(Row4 *)o->sphere = *(Row4 *)o->unkC8C;
        *(Row4 *)o->prevSphere = *(Row4 *)o->sphere;
        if (o->motionTracks < o->timer1) {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        }
        Vec3_Add(o->pos, o->pos, (f32 *)&o->unkCC);
        o->unkD0 += -3.2f;
        floorY = Coll_GetFloorHeight(o->pos, &kind, 0xFF);
        if (!(floorY < o->pos[1])) {
            o->act[2]++;
            o->noFloor = 0;
            o->pos[1] = floorY;
        }
        break;
    case 2: {
        f32 before = o->motionTracks;

        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) > 0) {
            if (o->hp > 0) {
                if (o->timer2 != 0) {
                    AlphaHunter_ChangeAction(o, 4, 3);
                } else {
                    AlphaHunter_ChangeAction(o, 4, 1);
                }
            } else {
                o->act[2]++;
                if (o->timer2 != 0) {
                    AlphaHunter_ChangeMotionF2(o, 0x22);
                } else {
                    AlphaHunter_ChangeMotionF2(o, 0x21);
                }
            }
        } else {
            Row4 frames = D_0071CF40;
            u16 row;
            u16 count;
            u16 i;

            if (o->timer2 != 0) {
                row = 1;
                count = 1;
            } else {
                row = 0;
                count = 2;
            }
            row = row * 2;
            for (i = 0; i < count; i++) {
                f32 at = frames.v[i + row];

                if (at > before && at <= o->motionTracks) {
                    Effect_Spawn41AtBone((Actor *)o, 3, 5.0f);
                }
            }
            if (o->floorKind == 1 && o->motionTracks > 30.0f) {
                AlphaHunter_LeanWithFloor(o, (s8)(o->timer2 & 1), 0);
            }
        }
        break;
    }
    case 3:
        o->moveFlags = 4;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) > 0) {
            if (D_0071A074[o->set].v == 1) {
                AlphaHunter_ChangeAction(o, 4, 4);
            } else if (o->unkBBB == 1) {
                AlphaHunter_ChangeAction(o, 4, 2);
            } else {
                AlphaHunter_ChangeAction(o, 4, 0);
            }
        }
        break;
    }
}
