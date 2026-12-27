/* FILE 2 ONLY | game > enemies > crow > crow_drop_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2's crows fall from a hit. */

#include "common.h"
#include "enums/floor_kind.h"
#include "crow_drop_f2.h"

/* Falls from the air after a hit, to the floor or far below it, and goes to action 4 there.
   Runs as entry 7 of the table that Crow_RunHurtAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Crow_DropToFloorF2(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    CrowFallView *dv = (CrowFallView *)t;
    f32 to[3];
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 0x13, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(t->motionTracks[0].frame < 16.0f)) {
            t->act[2]++;
            SetVector((Vec3 *)&cw->speedX, 0.0f, D_00239E48, 0.0f);
            SetVector((Vec3 *)t->accel, 0.0f, -8.0f, 0.0f);
            if (t->floorKind != FLOOR_KIND_NONE) {
                dv->dropY = cw->groundY;
                t->timer1 = 1;
                *(Vec3 *)to = *(Vec3 *)t->pos;
                to[1] += 500.0f;
                t->unkD28 = Coll_GetFloorHeight(to, &kind, 0x81);
                if (kind == 0x81) {
                    t->timer0 = 1;
                }
            } else {
                dv->dropY = cw->groundY - 2000.0f;
                t->timer1 = 0;
            }
        }
        break;
    case 2:
        func_003404F0(t->pos, t->pos, t->accel);
        func_003404F0(t->accel, t->accel, &cw->speedX);
        if (!(dv->dropY + 17.0f < t->pos[1])) {
            t->act[2]++;
            Crow_SetMotion(t, 0x14, 0.0f);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        Crow_LandWhenOnFloor(t);
        break;
    case 3:
        func_003404F0(t->pos, t->pos, t->accel);
        func_003404F0(t->accel, t->accel, &cw->speedX);
        if (!(dv->dropY <= t->pos[1])) {
            t->pos[1] = dv->dropY;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            t->noFloor = 0;
            t->pos[1] = dv->dropY;
            Crow_SetMotion(t, 0x17, 0.0f);
        }
        Crow_LandWhenOnFloor(t);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (gEnemySets[t->set].respawn == 1) {
                Crow_StartActionF2(t, 4, 1);
            } else {
                Crow_StartActionF2(t, 4, 0);
            }
        }
        break;
    }
}

/* As Crow_DropToFloorF2, for the second kind of crow.
   Runs as entry 7 of the table that func_006F5A10 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
extern f32 D_002492B4;
void Crow_DropToFloorCopyF2(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    CrowFallView *dv = (CrowFallView *)t;
    f32 to[3];
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Enemy_SetMotion(t, 0x13, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(t->motionTracks[0].frame < 16.0f)) {
            t->act[2]++;
            Vec3_Set(&cw->speedX, 0.0f, D_002492B4, 0.0f);
            Vec3_Set(t->accel, 0.0f, -8.0f, 0.0f);
            t->timer0 = 0;
            if (t->floorKind != FLOOR_KIND_NONE) {
                dv->dropY = cw->groundY;
                t->timer1 = 1;
                *(Vec3 *)to = *(Vec3 *)t->pos;
                to[1] += 500.0f;
                t->unkD28 = Coll_GetFloorHeight(to, &kind, 0x81);
                if (kind == 0x81) {
                    t->timer0 = 1;
                }
            } else {
                dv->dropY = cw->groundY - 2000.0f;
                t->timer1 = 0;
            }
        }
        break;
    case 2:
        func_003404F0(t->pos, t->pos, t->accel);
        func_003404F0(t->accel, t->accel, &cw->speedX);
        if (!(dv->dropY + 17.0f < t->pos[1])) {
            t->act[2]++;
            Enemy_SetMotion(t, 0x14, 0.0f);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_006F64C0(t);
        break;
    case 3:
        func_003404F0(t->pos, t->pos, t->accel);
        func_003404F0(t->accel, t->accel, &cw->speedX);
        if (!(dv->dropY <= t->pos[1])) {
            t->pos[1] = dv->dropY;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            t->noFloor = 0;
            t->pos[1] = dv->dropY;
            Enemy_SetMotion(t, 0x17, 0.0f);
        }
        func_006F64C0(t);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (gEnemySets[t->set].respawn == 1) {
                Enemy_EnterActionStep(t, 4, 1);
            } else {
                Enemy_EnterActionStep(t, 4, 0);
            }
        }
        break;
    }
}
