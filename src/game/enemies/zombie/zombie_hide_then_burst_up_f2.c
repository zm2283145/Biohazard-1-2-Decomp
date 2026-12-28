// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > zombie_hide_then_burst_up_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How a zombie of File 2 comes up out of the floor. */

#include "common.h"
#include "zombie_hide_then_burst_up_f2.h"

/* Rotate this offset by the zombie's heading before spawning the effect. */
Vec3 D_00726C78 = {0.0f, 175.0f, 30.0f};

/* Whether the target is near, by two distances that are kept apart.
   File 2 only. */
static inline s32 near_target(ActorF2 *o, f32 a, f32 b) {
    f32 dx;
    f32 dz;

    if (a < b) {
        a = b;
    }
    dx = ((ActorF2 *)o->target)->pos[0] - o->pos[0];
    dz = ((ActorF2 *)o->target)->pos[2] - o->pos[2];
    return Math_SafeSqrt(dx * dx + dz * dz) <= a;
}

/* match: the original kept two distances that the compiler would otherwise work out ahead. */
#pragma push
#pragma opt_propagation off
/* Hides under the floor with a glint now and then, and bursts up when a target is near.
   File 2 only. */
void Zombie_StepHideThenBurstUp(ActorF2 *o) {
    u8 floor;
    Vec3 spot;

    o->moveFlags = 5;
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x209;
    o->noFloor = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        Zombie_SetMotion(o, 0xE, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 0.0f);
        o->act[2]++;
        o->timer1 = (s16)gEnemySetsStartDelay[o->set].v * 60 / D_0024B1D0;
        o->timer2 = o->timer0 = random_number(1) & 0xFF;
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 0.0f);
        if (--o->timer1 <= 0) {
            o->act[2]++;
        }
        break;
    case 3: {
        Vec3 up = D_00726C78;

        if (--o->timer2 <= 0) {
            Vec3 at;

            o->timer2 = o->timer0 & 0xFFF;
            at = up;
            flvecRotY(&at, 6.2831855f * (f32)(s32)(u16)o->rot[1] / 65536.0f);
            Vec3_Add((f32 *)&at, o->pos, (f32 *)&at);
            Effect_SpawnGlint(&at, &o->timer0);
        }
        o->enemyFlags |= 0x40;
        if (o->unkBB4 != 1) {
            Enemy_UpdatePlayerInterest((Thing *)o, o->unkBE4, o->unkCA8, o->unkBE8, o->unkD6D);
        }
        Enemy_PickTarget(o, 0xFA0);
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 0.0f);
        if ((o->enemyFlags & 0x800) && near_target(o, 100.0f, 150.0f)) {
            o->act[2]++;
            Enemy_ClearAndSendEvent(o, 0);
            o->unkD0 = 36.0f;
            *(f32 *)&o->unkCC = -3.8f;
            request_spatial_actor_sound_bank12(o, 8, 0);
            spot = *(Vec3 *)o->pos;
            spot.y += 200.0f;
            spot.y = Coll_GetFloorHeight(&spot, &floor, 0xFF);
            Effect_StartThreeAroundPoint(&spot);
        }
        break;
    }
    case 4:
        o->pos[1] += o->unkD0;
        o->unkD0 += *(f32 *)&o->unkCC;
        if (o->unkD0 <= 0.0f && !(o->floorY < o->pos[1])) {
            o->pos[1] = o->floorY;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) > 0) {
            o->pos[1] = o->floorY;
            o->noFloor = 0;
            Enemy_EnterAction(o, 4, 0xC);
        }
        break;
    }
}
#pragma pop
