// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_48_flight_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 48: how it flies through the room. */

#include "common.h"
#include "enemy_type_48_flight_steps_f2.h"

/* Moves it a step ahead, the way it faces; `step` is that step.
   File 2 only. */
static inline void FlyAhead(ActorF2 *o, Vec3 *step) {
    *step = D_0074E958;
    flvecRotY(step, 6.2831855f * (s32)(u16)o->rot[1] / 65536.0f);
    o->pos[0] += step->x;
    o->pos[2] += step->z;
}

/* Turns it more each frame; at 45 degrees it turns only as far as its next point, and chooses its next step.
   File 2 only. */
static inline void TurnWider(ActorF2 *o) {
    s32 d;

    if ((o->unk9A += 0x80) >= 0x2000) {
        o->unk9A = 0x2000;
        d = func_00346C50(o->pos, o->unkC60) - o->rot[1];
        if (d < 0) {
            d += 0x10000;
        }
        if (d - 0x100 >= o->unk9A) {
            d = o->unk9A;
        } else if (d + 0x100 < o->unk9A) {
            d += random_number(0x200) - 0x100;
            Enemy_ChooseStepNearPoint(o);
        } else {
            d = o->unk9A;
            Enemy_ChooseStepNearPoint(o);
        }
        o->rot[1] += (s16)d;
    } else {
        o->rot[1] += o->unk9A;
    }
}

/* Flies to a spot of the room, along the nav points while something is in between, and turns wider and wider at each.
   Runs as entry 1 of the table that Enemy_UpdateTouchSounds reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy48_StepFlyToSpot(ActorF2 *o) {
    s32 hit;
    Vec3 from;
    Vec3 to;
    Vec3 step;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Nav_GetNodePos(&from, (u8)flGetHierarchySI(o->pos, -1));
        to = D_0074E948;
        to.y += 50.0f;
        if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
            o->unkCB7 = Nav_NextPoint(o->unkC60, &D_0074E948.x, o->pos);
            o->timer0 = 0;
        } else {
            *(Vec3 *)o->unkC60 = D_0074E948;
            o->timer0 = 1;
        }
        o->unkC60[1] += 50.0f;
        Enemy_PlayOrContinueMotion(o, 0);
        activate_actor_animation_track_banks(o);
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        Enemy_TurnTowardPoint(o, o->unkC60, 0x1000);
        FlyAhead(o, &step);
        if (o->pos[1] > o->unkC60[1] + 100.0f) {
            o->pos[1] -= 12.0f;
        } else if (o->pos[1] < o->unkC60[1]) {
            o->pos[1] += 12.0f;
        }
        if (o->pos[1] <= o->unkC60[1] + 100.0f && !(o->pos[1] < o->unkC60[1]) &&
            Enemy_IsPointWithinRange(o->unkC60, o->pos, 80.0f) != 0) {
            if (o->timer0 != 0) {
                Enemy_SwitchAction(o, 1, 0);
            } else {
                o->act[2]++;
                o->unk9A = 0x400;
            }
        }
        if (gEventFlags[2] & 0x200000) {
            Enemy_SwitchAction(o, 1, 2);
        }
        break;
    case 2:
        o->act[2]++;
        from = *(Vec3 *)o->unkC60;
        to = D_0074E948;
        to.y += 50.0f;
        if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
            o->unkCB7 = Nav_NextPoint(o->unkC60, &D_0074E948.x, &from.x);
            o->timer0 = 0;
        } else {
            *(Vec3 *)o->unkC60 = D_0074E948;
            o->timer0 = 1;
        }
        o->unkC60[1] += 50.0f;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        TurnWider(o);
        FlyAhead(o, &step);
        break;
    }
}

/* Flies from nav point to nav point, and turns wider and wider at each.
   Runs as entry 2 of the table that Enemy_UpdateTouchSounds reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy48_StepFlyRoute(ActorF2 *o) {
    Vec3 from;
    Vec3 step;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkCB7 = flGetHierarchySI(o->pos, -1);
        o->unkCB6 = o->unkCB7;
        o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, -1, o->rot[1]);
        o->unkC60[1] += 50.0f;
        Enemy_PlayOrContinueMotion(o, 0);
        activate_actor_animation_track_banks(o);
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        Enemy_TurnTowardPoint(o, o->unkC60, 0x1000);
        FlyAhead(o, &step);
        if (o->pos[1] > o->unkC60[1] + 100.0f) {
            o->pos[1] -= 12.0f;
        } else if (o->pos[1] < o->unkC60[1]) {
            o->pos[1] += 12.0f;
        }
        if (o->pos[1] <= o->unkC60[1] + 100.0f && !(o->pos[1] < o->unkC60[1]) &&
            Enemy_IsPointWithinRange(o->unkC60, o->pos, 80.0f) != 0) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        o->unkCB6 = o->unkCB7;
        from = *(Vec3 *)o->unkC60;
        o->unkCB7 = Nav_NeighbourToward(o->unkC60, &from.x, o->unkCB6, 0, -1, o->rot[1]);
        o->unkC60[1] += 50.0f;
        o->unk9A = 0x400;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        TurnWider(o);
        FlyAhead(o, &step);
        break;
    }
}
