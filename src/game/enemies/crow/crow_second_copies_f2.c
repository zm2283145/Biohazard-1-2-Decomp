/* FILE 2 ONLY | game > enemies > crow > crow_second_copies_f2.c */
#include "common.h"
/* File 2 keeps a second copy of the crow's steps for another enemy type, built from the same source but calling its
   own copies of the motion, action and vector routines. These are that copy's descend-and-land, dive-and-land and
   wait-for-release steps; the originals are in perch_and_landing.c. */

#include "crow_actions.h"

/* The second copy's own routines. */
void func_006F7500(Thing *t, s32 motion, f32 start);
void func_006F76E0(Vec3 *v, f32 x, f32 y, f32 z);
void Enemy_EnterActionStep(Thing *t, s32 act, s32 step);
#define Crow_SetMotion func_006F7500
#define SetVector func_006F76E0
#define Crow_StartAction Enemy_EnterActionStep

/* match: the AND through a helper keeps the original's operand order.
   File 2 only. */
static inline u32 CrowFlagBit(u32 word, u32 mask) {
    return word & mask;
}

/* The second copy of Crow_DescendAndLand.
   File 2 only. */
void Crow_DescendAndLand2(Thing *t) {
    u8 kind;
    f32 floorY;

    if (t->rot[2] > 0) {
        if ((t->rot[2] -= 0x400) <= 0) {
            t->rot[2] = 0;
        }
    } else {
        if ((t->rot[2] += 0x400) >= 0) {
            t->rot[2] = 0;
        }
    }
    t->rot[0] = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        SetVector((Vec3 *)t->accel, 0.0f, -4.5f, 0.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, t->accel);
        if (22.5f + Coll_GetFloorHeight(t->pos, &kind, 0xFF) >= t->pos[1]) {
            t->act[2]++;
            Crow_SetMotion(t, 8, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        func_003404F0(t->pos, t->pos, t->accel);
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (floorY >= t->pos[1]) {
            t->pos[1] = floorY;
            t->noFloor = 0;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            Crow_StartAction(t, 1, 0);
        }
        break;
    }
}

/* The second copy of Crow_DiveAndLand.
   File 2 only. */
void Crow_DiveAndLand2(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    f32 groundY;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 0x19, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(t->motionTracks[0].frame < 16.0f)) {
            t->act[2]++;
            SetVector((Vec3 *)&cw->speedX, 0.0f, -8.0f, 0.0f);
            SetVector((Vec3 *)t->accel, 0.0f, D_00239E48, 0.0f);
            t->timer1 = 30 / gFrameStep;
        }
        break;
    case 2:
        func_003404F0(t->pos, t->pos, &cw->speedX);
        func_003404F0(&cw->speedX, &cw->speedX, t->accel);
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(cw->groundY + 17.0f < t->pos[1])) {
            t->act[2]++;
            Crow_SetMotion(t, 0x14, 0.0f);
        } else if (--t->timer1 <= 0) {
            Crow_StartAction(t, 1, 0xB);
        }
        break;
    case 3:
        func_003404F0(t->pos, t->pos, &cw->speedX);
        func_003404F0(&cw->speedX, &cw->speedX, t->accel);
        groundY = cw->groundY;
        if (groundY > t->pos[1]) {
            t->pos[1] = groundY;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            t->noFloor = 0;
            t->pos[1] = groundY;
            Crow_SetMotion(t, 0x16, 0.0f);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            Crow_SetMotion(t, 7, 20.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

/* The second copy of Crow_WaitReleaseTakeOff.
   File 2 only. */
void Crow_WaitReleaseTakeOff2(Thing *t) {
    u8 flag;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        Crow_SetMotion(t, 0, 0.0f);
        break;
    case 1:
        t->unkC82 = 1;
#ifdef VERSION_F2
        t->visible = 0;
#endif
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            t->visible = 1;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 2:
        t->unkC82 = 1;
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->timer1 = 10;
            flag = t->params[5];
            if (!CrowFlagBit(gEventFlags[flag >> 5], 1 << (flag & 0x1F))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            Crow_SetMotion(t, 7, 20.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            t->unkC2B = 0;
            Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}
