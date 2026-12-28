// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > giant moth > moth_die_in_air_f1.c */
/* GAME.BIN: the giant moth (enemy type 9, model E09).
 *
 * It clings to a wall or flies. t->unkBA3 says which: 0 on the wall, 1 in the air. t->act[0] is its action, t->act[1]
 * the step of that action and t->act[2] where in the step it is:
 *
 *   action 0  Moth_Init
 *   action 1  Moth_Move    step 0 Moth_Idle, 1 Moth_LeaveWall, 2 Moth_FlyAndPerch, 3 Moth_SwoopAcrossPit, 4 Moth_GlideToSentPose
 *   action 2  Moth_Attack  step 0 Moth_DiveAttack
 *   action 3  Moth_Hurt    steps 0 to 2 hit on the wall, 3 to 5 hit in the air, 6 Moth_DieInAir, 7 Moth_DieOnWall
 *   action 4  Moth_Gone
 *
 * The functions are in the game's order. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "giant_moth.h"

/* A thing as the moth uses it: its own fields start at 0xCD8. */
typedef struct {
    u8 thing[ENM(0xCD8)];
    u8 slots[0x10];    /* 0xCD8 */
    s8 unkCE8;         /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;         /* 0xCFC */
    u8 padCFD[3];
    f32 wallNormal[3]; /* 0xD00 */
    f32 wallPoint[3];  /* 0xD0C */
    f32 fallVel[3];    /* 0xD18 */
    Vec3 lastPos;      /* 0xD24 */
    u8 flyFlags;       /* 0xD30 */
    s8 effectTimer;    /* 0xD31 */
} Moth;

MothPoint2D D_006D8BA0[12] = {
    { 1950.0f, 2030.0f }, { 1950.0f, 2240.0f }, { 1578.0f, 3050.0f }, { 1708.0f, 2935.0f },
    { 2008.0f, 3528.0f }, { 2121.0f, 3415.0f }, { 2541.0f, 3581.0f }, { 2417.0f, 3457.0f },
    { 3084.0f, 3086.0f }, { 2947.0f, 2952.0f }, { 2650.0f, 2030.0f }, { 2650.0f, 2240.0f },
};

u8 D_006D8C00[12][2] = {
    { 10, 11 }, { 10, 11 }, { 4, 5 }, { 4, 5 },
    {  2,  3 }, {  2,  3 }, { 8, 9 }, { 8, 9 },
    {  6,  7 }, {  6,  7 }, { 0, 1 }, { 0, 1 },
};

/* Action 1, step 2. Flies, bobbing in height and turning until it perches on a wall or picks its next action.
   File 1 only. */
void Moth_FlyAndPerch(Thing *t) {
    Moth *moth = (Moth *)t;
    f32 zero[3] = { 0.0f, 0.0f, 0.0f };
    u8 kind;
    f32 floorY;
    f32 scale;
    u8 bit;
    u8 choice;
    u8 turnBit;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 5);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->timer3 = 0;
        t->timer2 = 0;
        t->timer1 = 60 / (s32)gFrameStep;
        moth->flyFlags = 0;
        /* fallthrough */
    case 1:
        if (--t->timer3 <= 0) {
            if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            moth->flyFlags &= ~0xC;
            if (t->pos[1] <= floorY + 220.0f) {
                bit = 4;
            } else if (t->pos[1] >= floorY + 300.0f) {
                bit = 8;
            } else {
                bit = 1 << ((random_number(1) & 1) + 2);
            }
            t->timer3 = (random_number(1) & 7) + 4;
            moth->flyFlags |= bit;
        }
        if (((u8)(moth->flyFlags & 0xC)) & 4) {
            t->pos[1] += 8.0f;
            scale = t->moveScale + D_00239D14;
            t->moveScale = scale;
            if (scale >= D_00239E50) {
                t->moveScale = D_00239E50;
            }
        } else {
            t->pos[1] -= 8.0f;
            scale = t->moveScale - D_00239D14;
            t->moveScale = scale;
            if (scale <= 1.0f) {
                t->moveScale = 1.0f;
            }
        }
        if (--t->timer2 <= 0) {
            moth->flyFlags &= ~3;
            choice = D_23A960[random_number(1) & 7];
            switch (choice) {
            case 0:
            case 1:
                turnBit = 1 << choice;
                break;
            case 2:
                if (t->target == NULL) {
                    turnBit = 1 << (random_number(1) & 1);
                } else if (t->targetAngle > 0x38E || t->targetAngle < -0x38E) {
                    if (t->targetAngle > 0) {
                        turnBit = 1;
                    } else {
                        turnBit = 2;
                    }
                } else {
                    turnBit = 0;
                }
                break;
            default:
                turnBit = 0;
                break;
            }
            t->timer2 = 2;
            moth->flyFlags |= turnBit;
        }
        if (moth->flyFlags & 1) {
            t->rot[1] += 0x600;
        } else if (moth->flyFlags & 2) {
            t->rot[1] -= 0x600;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (Moth_ProbeWall(t, moth->wallNormal, moth->wallPoint, 0, 100.0f) != 0) {
            if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            if (t->pos[1] >= floorY + 250.0f) {
                t->act[2]++;
                t->moveFlags |= 1;
                func_003404F0(t->pos, moth->wallPoint, moth->wallNormal);
                t->posture = 0;
                t->rot[1] = func_00346C50(moth->wallNormal, zero);
                t->moveScale = 1.0f;
                Moth_SetMotion(t, 4);
                activate_actor_animation_track_banks((DrawObjFull *)t);
                t->hitShape = D_0023AB5C[0];
            }
        } else if (--t->timer1 < 0) {
            Moth_ChooseAction(t);
        }
        break;
    case 2:
        t->hitShape = D_0023AB5C[0];
        t->unkC70 = *D_006F4CA4[0]->unk4;
        *(Vec4f *)t->sphere = t->unkC70;
        *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->moveFlags |= 1;
            Moth_SetAction(t, 1, 0);
        }
        break;
    }
}

/* Action 1, step 3. Picks an open route across the pit and swoops down and back up to the exit point.
   File 1 only. */
void Moth_SwoopAcrossPit(Thing *t) {
    Moth *moth = (Moth *)t;
    f32 from[3];
    f32 goal[3];
    f32 delta[3];
    f32 wallHit[3];
    f32 wallNormal[3];
    s16 yawOff;
    s16 i;
    s16 group;
    s16 best;
    s32 base;
    s32 idx;
    f32 bestDist;
    f32 dist;
    f32 scale;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        delta[0] = 0.0f;
        delta[2] = 0.0f;
        delta[1] = -3000.0f;
        func_003404F0(delta, delta, t->pos);
        if (Coll_IsLineBlocked(t->pos, delta, 0xFF, 0x81) == 1) {
            Moth_SetAction(t, 1, 2);
            return;
        }
        group = -1;
        for (i = 0; i < 3 && group < 0; i++) {
            from[0] = t->pos[0];
            from[1] = -1200.0f;
            from[2] = t->pos[2];
            goal[0] = D_006D8BA0[i * 4].x;
            goal[1] = -1200.0f;
            goal[2] = D_006D8BA0[i * 4].z;
            yawOff = (s16)func_00346C50(from, goal) - t->rot[1];
            Vec3_Sub(goal, goal, from);
            dist = Math_SafeSqrt(goal[0] * goal[0] + goal[2] * goal[2]);
            from[1] = t->pos[1];
            t->pos[1] = -1200.0f;
            if (Moth_ProbeWall(t, wallNormal, wallHit, yawOff, dist) == 0) {
                group = i * 4;
            }
            t->pos[1] = from[1];
        }
        base = group;
        best = -1;
        if (base < 0) {
            Moth_SetAction(t, 1, 2);
            return;
        }
        for (i = 0; i < 4; i++) {
            idx = base + i;
            goal[0] = D_006D8BA0[idx].x - t->pos[0];
            goal[2] = D_006D8BA0[idx].z - t->pos[2];
            dist = Math_SafeSqrt(goal[0] * goal[0] + goal[2] * goal[2]);
            if (best < 0 || bestDist >= dist) {
                best = idx;
                bestDist = dist;
            }
        }
        if (best < 0) {
            Moth_SetAction(t, 1, 2);
            return;
        }
        t->timer2 = best;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 1:
        if (t->pos[1] > -1050.0f) {
            t->pos[1] -= 5.0f;
        } else if (t->pos[1] < -1080.0f) {
            t->pos[1] += 5.0f;
        }
        goal[0] = D_006D8BA0[t->timer2].x;
        goal[1] = -1050.0f;
        goal[2] = D_006D8BA0[t->timer2].z;
        delta[0] = goal[0] - t->pos[0];
        delta[2] = goal[2] - t->pos[2];
        if (Math_SafeSqrt(delta[0] * delta[0] + delta[2] * delta[2]) <= 80.0f) {
            t->act[2]++;
            t->timer2 = D_006D8C00[t->timer2][random_number(1) & 1];
        }
        Actor_TurnTowardPoint((DrawObjFull *)t, goal, 0xC00);
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 2:
        t->unkC82 = 1;
        if (t->pos[1] > -1050.0f) {
            t->pos[1] -= 5.0f;
        } else if (t->pos[1] < -1080.0f) {
            t->pos[1] += 5.0f;
        }
        goal[0] = D_006D8BA0[t->timer2].x;
        goal[1] = -1200.0f;
        goal[2] = D_006D8BA0[t->timer2].z;
        if (Actor_TurnTowardPoint((DrawObjFull *)t, goal,
                                                                                      0xC00) != 0) {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 3:
        t->moveFlags = 5;
        t->noHitTimer = 0xFF;
        t->act[2]++;
        t->unkC82 = 1;
        goal[0] = D_006D8BA0[t->timer2].x;
        goal[1] = -1200.0f;
        goal[2] = D_006D8BA0[t->timer2].z;
        delta[0] = goal[0] - t->pos[0];
        delta[2] = goal[2] - t->pos[2];
        scale = 18.0f / Math_SafeSqrt(delta[0] * delta[0] + delta[2] * delta[2]);
        moth->wallNormal[0] = delta[0] * scale;
        moth->wallNormal[2] = delta[2] * scale;
        moth->wallNormal[1] = 0.0f;
        t->accel[1] = -9.0f;
        t->accel[0] = 0.0f;
        t->accel[2] = 0.0f;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        /* fallthrough */
    case 4:
        t->moveFlags = 5;
        t->noHitTimer = 0xFF;
        t->unkC82 = 1;
        func_003404F0(t->pos, t->pos, moth->wallNormal);
        func_003404F0(moth->wallNormal, moth->wallNormal, t->accel);
        if ((t->rot[0] += 0x400) >= 0x2000) {
            t->rot[0] = 0x2000;
        }
        if (t->pos[1] <= -1200.0f) {
            t->act[2]++;
            t->accel[1] = 5.0f;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 5:
        t->moveFlags = 5;
        t->noHitTimer = 0xFF;
        t->unkC82 = 1;
        func_003404F0(t->pos, t->pos, moth->wallNormal);
        func_003404F0(moth->wallNormal, moth->wallNormal, t->accel);
        if ((t->rot[0] -= 0x400) <= 0) {
            t->rot[0] = 0;
        }
        if (t->pos[1] >= -1100.0f) {
            t->rot[0] = 0;
            Moth_SetAction(t, 1, 2);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Action 2, step 0. Turns toward its target and dives straight at bone 11 with contact 0x13.
   File 1 only. */
void Moth_DiveAttack(Thing *t) {
    Enemy *target = t->target;
    u8 kind;
    Vec3 dir;
    s16 ang[3];
    f32 dist;
    f32 floorY;
    f32 minY;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 30 / (s32)gFrameStep;
        Moth_SetMotion(t, 6);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 < 0) {
            t->act[2]++;
            PointToPoint(&dir.x, ((Mat44 **)target->model->blockTable)[11]->m[3], t->pos);
            dist = Math_SafeSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            Vec3_Scale(t->accel, &dir.x, 40.0f / dist);
            t->timer1 = (s16)(dist / 40.0f) + 4;
            dir = *(Vec3 *)((Mat44 **)target->model->blockTable)[11]->m[3];
            Geom_PitchAndHeadingTo(ang, t->pos, &dir.x);
            t->rot[1] = ang[1];
            t->contactFlags &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x13, 1);
            Moth_SetMotion(t, 7);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        t->moveFlags |= 4;
        t->unkC82 = 1;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, t->accel);
        if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
            floorY = -1100.0f;
        } else {
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        }
        minY = floorY + 20.0f;
        if (t->pos[1] <= minY) {
            t->pos[1] = minY;
        }
        if (Enemy_HasTouchedCharacter(t) != 0) {
            t->contactFlags |= 1;
            request_spatial_actor_sound_bank12(t, 9, 0);
        }
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->contactFlags |= 1;
            Moth_SetMotion(t, 5);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 6. Turns away from walls until over open floor, then falls dead to the ground.
   File 1 only. */
void Moth_DieInAir(Thing *t) {
    Moth *moth = (Moth *)t;
    u8 kind;
    f32 wallHit[3];
    f32 wallNormal[3];
    f32 below[3];
    f32 away[3];
    f32 floorY;
    u8 bit;

    t->moveFlags |= 4;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 3;
        t->timer2 = 0;
        t->moveScale = D_00239D80;
        Moth_SetMotion(t, 5);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (Moth_ProbeWall(t, wallNormal, wallHit, 0, 300.0f) != 0) {
            Vec3_Scale(away, wallNormal, 300.0f);
            func_003404F0(away, away, wallHit);
            if ((s16)((s16)func_00346C50(t->pos, away) - t->rot[1]) >= 0) {
                t->spin[1] = (s32)gFrameStep * 0x200;
            } else {
                t->spin[1] = (s32)gFrameStep * -0x200;
            }
            t->timer2 = 4 / (s32)gFrameStep;
        }
        if (t->timer2 != 0) {
            if (--t->timer2 <= 0) {
                t->timer2 = 0;
            }
            t->rot[1] += t->spin[1];
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            if (--t->timer1 <= 0) {
                t->act[2]++;
                t->timer1 = 0;
            }
        }
        if (--t->timer3 <= 0) {
            if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            moth->flyFlags &= ~0xC;
            if (t->pos[1] <= floorY + 280.0f) {
                bit = 4;
            } else if (t->pos[1] >= floorY + 420.0f) {
                bit = 8;
            } else {
                bit = 1 << ((random_number(1) & 1) + 2);
            }
            t->timer3 = (random_number(1) & 7) + 4;
            moth->flyFlags |= bit;
        }
        if (((u8)(moth->flyFlags & 0xC)) & 4) {
            f32 scale;
            t->pos[1] += 8.0f;
            scale = t->moveScale + D_00239D14;
            t->moveScale = scale;
            if (scale >= D_00239E50) {
                t->moveScale = D_00239E50;
            }
        } else {
            f32 scale;
            t->pos[1] -= 8.0f;
            scale = t->moveScale - D_00239D14;
            t->moveScale = scale;
            if (scale <= 1.0f) {
                t->moveScale = 1.0f;
            }
        }
        break;
    case 2:
        if (Moth_ProbeWall(t, wallNormal, wallHit, 0, 300.0f) != 0) {
            Vec3_Scale(away, wallNormal, 300.0f);
            func_003404F0(away, away, wallHit);
            if ((s16)((s16)func_00346C50(t->pos, away) - t->rot[1]) >= 0) {
                t->spin[1] = (s32)gFrameStep * 0x200;
            } else {
                t->spin[1] = (s32)gFrameStep * -0x200;
            }
            t->timer2 = 4 / (s32)gFrameStep;
        }
        if (t->timer2 != 0) {
            if (--t->timer2 <= 0) {
                t->timer2 = 0;
            }
            t->rot[1] += t->spin[1];
        }
        if (--t->timer3 <= 0) {
            if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
                floorY = -1200.0f;
            } else {
                floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            }
            moth->flyFlags &= ~0xC;
            if (t->pos[1] <= floorY + 280.0f) {
                bit = 4;
            } else if (t->pos[1] >= floorY + 420.0f) {
                bit = 8;
            } else {
                bit = 1 << ((random_number(1) & 1) + 2);
            }
            t->timer3 = (random_number(1) & 7) + 4;
            moth->flyFlags |= bit;
        }
        if (((u8)(moth->flyFlags & 0xC)) & 4) {
            f32 scale;
            t->pos[1] += 8.0f;
            scale = t->moveScale + D_00239D14;
            t->moveScale = scale;
            if (scale >= D_00239E50) {
                t->moveScale = D_00239E50;
            }
        } else {
            f32 scale;
            t->pos[1] -= 8.0f;
            scale = t->moveScale - D_00239D14;
            t->moveScale = scale;
            if (scale <= 1.0f) {
                t->moveScale = 1.0f;
            }
        }
        below[0] = 0.0f;
        below[2] = 0.0f;
        below[1] = -3000.0f;
        func_003404F0(below, below, t->pos);
        if (Coll_IsLineBlocked(t->pos, below, 0xFF, 0x81) == 1) {
            t->timer1 = 0;
        } else if (++t->timer1 >= 5) {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 3:
        t->act[2]++;
        moth->fallVel[0] = 0.0f;
        moth->fallVel[1] = 3.0f;
        moth->fallVel[2] = 0.0f;
        t->accel[0] = 0.0f;
        t->accel[1] = D_00239D54;
        t->accel[2] = 0.0f;
        if (gOptionsScenario[0] == 0x23 && gOptionsScenario[1] == 0x18) {
            below[0] = 0.0f;
            below[2] = 0.0f;
            below[1] = -3000.0f;
            func_003404F0(below, below, t->pos);
            Coll_IsLineBlocked(t->pos, below, 0xFF, 0x81);
            moth->wallPoint[1] = -3200.0f;
        } else {
            moth->wallPoint[1] = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        }
        Moth_SetMotion(t, 0x1E);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, moth->fallVel);
        func_003404F0(moth->fallVel, moth->fallVel, t->accel);
        if (t->motionTracks[0].frame >= 60.0f) {
            t->act[2]++;
            t->accel[1] = D_00239E54;
        }
        break;
    case 5:
        floorY = moth->wallPoint[1];
        func_003404F0(t->pos, t->pos, moth->fallVel);
        func_003404F0(moth->fallVel, moth->fallVel, t->accel);
        if (moth->fallVel[1] <= -30.0f) {
            moth->fallVel[1] = -30.0f;
        }
        if (t->pos[1] <= floorY) {
            t->pos[1] = floorY;
            Moth_SetAction(t, 4, 0);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Answers a hit, starts the hurt or death step (or knockback slots), and raises event flag 0x4F on death.
   File 1 only. */
s32 Moth_TakeHit(Thing *t) {
    Moth *moth = (Moth *)t;
    Enemy *attacker;
    s32 res;

    attacker = Enemy_FindAttacker(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (attacker != NULL && (attacker->type == 0 || attacker->type == 1)) {
            attacker->grabAnswer = 6;
        }
    }
    if (return_cached_target_bearing_relative_to_source_yaw_minus4000_candidate((DrawObjFull *)t,
                                                                                (u8 *)attacker) > 0x8000) {
        t->hitWhere = 2;
    } else {
        t->hitWhere = 1;
    }
    if (attacker->pos[1] <= t->pos[1]) {
        t->hitWhere |= 8;
    } else {
        t->hitWhere |= 4;
    }
    gHitEffects[t->hitKind](t, 9);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)attacker);
    }
    res = (u8)Enemy_ApplyHitDamage(t, attacker, 100);
    if (res == 2) {
        res = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->shadowDef = D_0023AB50[0];
    Effect_Spawn82Cluster((DrawObjFull *)t, 2);
    if (t->act[0] == 2) {
        if (t->found != NULL) {
            ((Enemy *)t->found)->grabAnswer = 6;
        }
        Net_ReportHit((DrawObjFull *)t);
        t->contactFlags |= 1;
        if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            Moth_ChooseHurtStep(t);
        }
    } else if (t->act[0] == 3) {
        if (t->act[1] == 6 || t->act[1] == 7) {
            Knockback_StartRandomPair(D_23A958, (Knock *)moth->slots);
        } else if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            Knockback_StartRandomPair(D_23A958, (Knock *)moth->slots);
        }
    } else if (t->act[0] == 4) {
        if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            Knockback_StartRandomPair(D_23A958, (Knock *)moth->slots);
        }
    } else {
        if (res != 0) {
            Moth_ChooseDeathStep(t);
        } else {
            Moth_ChooseHurtStep(t);
        }
    }
    if ((u8)res == 1) {
        refresh_actor_control_and_store_explicit_substate_candidate((Thing *)t, 0);
        gEnemySets[t->set].dead = 1;
        EvFlag_PutAsOurs(0x4F, 1);
    }
    return 1;
}
