/* FILE 1 ONLY | game > enemies > giant spider > giant_spider_f1.c */
/* Giant spider (type 7), File 1: GiantSpider_Move (action 1; it calls the step from D_006FD0E0), GiantSpider_Hurt
   (action 3;
 * jtbl_006FD120) and GiantSpider_Down (action 4; jtbl_006FD130) and the steps that go with them. The steps of all
 * actions are listed in giant_spider.c. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "enemy_ai.h"

/* The spider's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xAC];
    f32 fallSpeed;           /* 0xAC */
    u8 padB0[0xC0 - 0xB0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0xD8 - 0xCC];
    f32 move[3];             /* 0xD8: how far to move it this frame, as it is turned */
    f32 push[3];             /* 0xE4: the same, in the room's directions */
    u8 padF0[0x16C - 0xF0];
    u8 unk16C;               /* 0x16C */
    u8 pad16D[VER(0xD00, 0xD00) - VER(0x16D, 0x16D)];
    f32 normal[3];           /* 0xD00: the wall's normal */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to the surface it holds on to */
} GiantSpider;

extern u8 gFrameStep; /* frames per game frame */
extern u8 gEnemySetTimer[]; /* per enemy set: a timer (0xFF: off) */
extern void (*D_006FD0E0[])(Thing *t); /* the steps of action 1 */
extern void (*jtbl_006FD120[])(Thing *); /* the steps of action 3 */
extern void (*const jtbl_006FD130[6])(Thing *t); /* the steps of action 4 */
extern EnemySet gEnemySets[];

void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 get_first_room_owner(u16 room);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void GiantSpider_StartDownAfterHit(Thing *t);
s32 GiantSpider_IsBlockedByUnclimbableWall(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
extern void *D_0023B0E8;
extern void *D_0023B0EC;
extern void *D_0023B0F0;
#else
extern void *D_0023B0E8[];
#endif
extern f32 D_0047092C[];
extern u8 D_0071A050[];
s16 Spider_TraceNearestWall(Thing *t, f32 *normal, f32 *hit);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void *memset(void *p, int c, int n);
void GiantSpider_SetStepTimers(Thing *t);
void GiantSpider_SetRestingMotion(Thing *t);


/* What the spider keeps from 0xD00 on, which thing.h has otherwise. */
typedef struct {
    u8 pad0[ENM(0xD00)];
    f32 normal[3];           /* 0xD00: the wall's normal */
    f32 hit[3];              /* 0xD0C: the point on the wall */
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to the wall */
    f32 ceiling;             /* 0xD28 */
    f32 floorY;              /* 0xD2C: the floor under it */
} SpiderWall;

void GiantSpider_ChaseStep();
void GiantSpider_DieOtherSideStep(Enemy *t);
void GiantSpider_DieStep(Enemy *t);
void GiantSpider_Drop();
void GiantSpider_DropToFloor();
void GiantSpider_FallDownStep(Enemy *t);
void GiantSpider_Flinch(Enemy *t);
void GiantSpider_GetUpOtherSideStep(Enemy *t);
void GiantSpider_GetUpStep(Enemy *t);
void GiantSpider_IdleStep();
void GiantSpider_JumpOffSurfaceStep();
void GiantSpider_SlideBackStep();
void GiantSpider_StaggerStep();
void GiantSpider_StandStep();
void GiantSpider_TurnInPlaceStep();
void GiantSpider_TurnOntoSurface();
void GiantSpider_TurnToTargetStep();
void GiantSpider_WalkAboutStep(Enemy *t);

/* Moving on a surface. */
void (*D_006FD0E0[9])(Enemy *t) = {
    (void (*)(Enemy *t))GiantSpider_IdleStep, (void (*)(Enemy *t))GiantSpider_WalkAboutStep,
    (void (*)(Enemy *t))GiantSpider_TurnInPlaceStep, (void (*)(Enemy *t))GiantSpider_StandStep,
    (void (*)(Enemy *t))GiantSpider_ChaseStep, (void (*)(Enemy *t))GiantSpider_TurnToTargetStep,
    (void (*)(Enemy *t))GiantSpider_DropToFloor, (void (*)(Enemy *t))GiantSpider_TurnOntoSurface,
    (void (*)(Enemy *t))GiantSpider_SlideBackStep,
};

/* Hurt. */
void (*jtbl_006FD120[3])(Enemy *) = {
    (void (*)(Enemy *))GiantSpider_Flinch, (void (*)(Enemy *))GiantSpider_JumpOffSurfaceStep,
    (void (*)(Enemy *))GiantSpider_Drop,
};

/* Falling and getting up. */
void (* const jtbl_006FD130[6])(Enemy *t) = {
    (void (*const)(Enemy *t))GiantSpider_FallDownStep, (void (*const)(Enemy *t))GiantSpider_GetUpStep,
    (void (*const)(Enemy *t))GiantSpider_DieStep, (void (*const)(Enemy *t))GiantSpider_StaggerStep,
    (void (*const)(Enemy *t))GiantSpider_GetUpOtherSideStep, (void (*const)(Enemy *t))GiantSpider_DieOtherSideStep,
};

/* Action 0: sets the spider up: its matrix, shapes and flags; the ceiling height (500 in scenario 0, -1900 in room
   0x25 of scenario 0x29, also kept in D_0047092C); on a wall or ceiling (posture) it finds the wall and turns to it, or
   goes to the floor when there is none. A dead set or a spent timer leaves it down (action 4 step 5); else it starts
   action 1. Then it starts its resting motion and tells the others (code 7).
   File 1 only. */
void GiantSpider_Init(Thing *t) {
    SpiderWall *w = (SpiderWall *)t;
    u8 kind;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1;
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    t->shadowDef = D_0023B0E8;
    t->hitShape = D_0023B0EC;
    *(Vec4f *)&t->unkC70 = *(Vec4f *)D_0023B0F0;
#else
    t->shadowDef = D_0023B0E8[0];
    t->hitShape = D_0023B0E8[1];
    *(Vec4f *)&t->unkC70 = *(Vec4f *)D_0023B0E8[2];
#endif
    *(Vec4f *)t->sphere = *(Vec4f *)&t->unkC70;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->enemyFlags |= 0xC4;
    t->enemyFlags |= 0x201;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 3;
    t->lookBone = 3;
    FIELD(t, u8, ENM(0xCE8)) = 0;
    FIELD(t, u8, ENM(0xCFC)) = 0;
    if (gOptions.scenario == 0) {
        D_0047092C[0] = w->ceiling = 500.0f;
    } else if (gOptions.scenario == 0x29 && gOptions.room == 0x25) {
        D_0047092C[0] = w->ceiling = -1900;
    }
    if (t->posture != 0) {
        if (Spider_TraceNearestWall(t, w->normal, w->hit)) {
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(w->tilt, w->normal, t->posture);
            if (t->posture == 1) {
                func_3404F0(t->pos, w->hit, w->normal);
            }
        } else {
            t->posture = 0;
        }
    } else {
        w->normal[0] = 0.0f;
        w->normal[1] = 1.0f;
        w->normal[2] = 0.0f;
    }
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->hasGoal = 0;
    w->floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    if (t->hp <= 0 || gEnemySetTimer[t->set] != 0xFF || gEnemySetsDead[t->set * 0x60] == 1) {
        D_0071A050[t->set * 0x60] = 0;
        t->posture = 0;
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 5;
        t->act[3] = 0;
        t->hp = 0;
        if (t->act[1] != 2 && t->act[1] != 5) {
            t->act[1] = 5;
        }
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        GiantSpider_SetStepTimers(t);
    }
    t->tellOthers = 7;
    GiantSpider_SetRestingMotion(t);
}

/* Action 1, moving about: updates how interested the spider is in each player, looks for a target in steps 3 to 6,
   and runs the step it is in.
   File 1 only. */
void GiantSpider_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 3);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        Thing_PickTarget(t, 250);
    }
    D_006FD0E0[t->act[1]](t);
}

/* Action 1, step 1: walks about, steering clear of walls, until its wait is over (then it picks a new step), it sees a
   target, or a wall close by makes it turn (step 2) or jump down (step 6).
   File 1 only. */
void GiantSpider_WalkAboutStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 1, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        *(s16 *)t->unkC = 10 / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            GiantSpider_StartRandomIdle(t);
        } else if (t->timer3 == 0 && Thing_PickTarget(t, 250) != 0) {
            GiantSpider_ChooseAction(t);
        } else if (t->posture == 0 && --*(s16 *)t->unkC < 0 && ((GiantSpider *)t)->unk16C != 0) {
            GiantSpider_StartAction(t, 1, 2);
        } else if (GiantSpider_IsBlockedByUnclimbableWall(t) != 0) {
            GiantSpider_StartAction(t, 1, 6);
        } else {
            GiantSpider_SteerOffSurface(t);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}

/* Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (meaning not known) and runs the hurt step it is
   in.
   File 1 only. */
void GiantSpider_Hurt(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_006FD120[t->act[1]](t);
}

/* Action 3, step 0: flinches from a hit (motion 0xD). Then without health it goes down; with it, it attacks (action 2,
   step 1) one time in 3 when it stands on the floor, the target is ahead, and our machine runs its room, or picks its
   next action.
   File 1 only. */
void GiantSpider_Flinch(Thing *t) {
    s16 turn;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0xD, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartDownAfterHit(t);
                break;
            }
            if (gGame.playerNo == get_first_room_owner(t->scenario)) {
                if (t->posture == 0) {
                    turn = t->targetAngle;
                    if (turn < 0x2000 && turn > -0x2000 && random_number(1) % 3 == 0) {
                        GiantSpider_StartAction(t, 2, 1);
                        break;
                    }
                }
            }
            GiantSpider_ChooseAction(t);
        }
        break;
    }
}

/* Action 4, being down: lets go of what it held on to and runs the step it is in.
   File 1 only. */
void GiantSpider_Down(Thing *t) {
    if (t->act[2] == 0) {
        t->posture = 0;
    }
    jtbl_006FD130[t->act[1]](t);
}

/* Action 4, step 0: goes down with motion 0xF, then lies there (step 1) or is dead (step 2).
   File 1 only. */
void GiantSpider_FallDownStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantSpider_StartAction(t, 4, 1);
            } else {
                GiantSpider_StartAction(t, 4, 2);
            }
        }
        break;
    }
}

/* Action 4, step 1: gets up (with its health full again if it had none), then picks its next action.
   File 1 only. */
void GiantSpider_GetUpStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0x11, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartAction(t, 4, 0);
            } else {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Action 4, step 2: dies: plays its fall, then stays down for good.
   File 1 only. */
void GiantSpider_DieStep(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        GiantSpider_PlayMotion(t, 0x13, 0.0f);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        gEnemySets[t->set].dead = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            GiantSpider_PlayMotion(t, 0x15, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        GiantSpider_PlayMotion(t, 0x15, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    }
}

/* Action 4, step 4: gets up from the other side (with its health full again if it had none), then picks its next
   action.
   File 1 only. */
void GiantSpider_GetUpOtherSideStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0x10, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartAction(t, 4, 0);
            } else {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Action 4, step 5: dies on the other side: plays its fall, then stays down for good.
   File 1 only. */
void GiantSpider_DieOtherSideStep(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        GiantSpider_PlayMotion(t, 0x12, 0.0f);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        gEnemySets[t->set].dead = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            GiantSpider_PlayMotion(t, 0x14, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        GiantSpider_PlayMotion(t, 0x14, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    }
}

/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds.
   File 1 only. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Moves the giant spider by the movement its motion gives this frame, tilted to the wall or ceiling it holds on to.
   File 1 only. */
void GiantSpider_MoveByMotion(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    if (t->posture == 0) {
        flmatInit(rot);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rot);
    } else if (t->act[0] == 1 && t->act[1] == 7) {
        flmatCopy(rot, t->mtx);
    } else if (t->posture == 1) {
        flmatInit(rot);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    } else if (t->posture == 2) {
        flmatInit(rot);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    }
    if (!(t->moveFlags & 8)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(rot, scale);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(t->vel, t->rootMove, rot);
    t->vel[0] *= t->moveScale;
    t->vel[1] *= t->moveScale;
    t->vel[2] *= t->moveScale;
    t->pos[0] += t->vel[0];
    t->pos[1] = IdF32(t->pos[1] + t->vel[1]);
    t->pos[2] = IdF32(t->pos[2] + t->vel[2]);
}

/* The giant spider turns its matrix to the surface it clings to and moves by this frame's movement, its own and from
   outside.
   File 1 only. */
void GiantSpider_ApplyMovement(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    GiantSpider *spider = (GiantSpider *)t;

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    if (t->posture != 0) {
        flQuatCnv(spider->tilt, q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(w, spider->move, m);
    t->pos[0] = t->pos[0] + (w[0] + spider->push[0]);
    t->pos[1] = t->pos[1] + (w[1] + spider->push[1]);
    t->pos[2] = t->pos[2] + (w[2] + spider->push[2]);
    spider->move[2] = 0.0f;
    spider->move[1] = 0.0f;
    spider->move[0] = 0.0f;
    spider->push[2] = 0.0f;
    spider->push[1] = 0.0f;
    spider->push[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Keeps the spider on its wall: looks 100 units into the wall and moves it onto the point hit.
   File 1 only. */
void GiantSpider_SnapToWall(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    GiantSpider *spider = (GiantSpider *)t;

    to[0] = t->pos[0] - 100.0f * spider->normal[0];
    to[1] = t->pos[1] - spider->normal[1]; /* @bug: not scaled by 100 as x and z are */
    to[2] = t->pos[2] - 100.0f * spider->normal[2];
    if (Grid_ShortenSegment(
            t->pos, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        func_003404F0(t->pos, hit, spider->normal);
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    }
}

/* Scenario 0x29 only: tells whether a spider on the ceiling with no route point meets, within 130 units, a surface
   it cannot climb.
   File 1 only. */
s32 GiantSpider_IsBlockedByUnclimbableWall(Thing *t) {
    f32 normal[4];
    f32 end[4];
    f32 dir[4];
    f32 hit[3];
    s32 kind;
    GiantSpider *spider = (GiantSpider *)t;
    f32 len;

    if (gOptions.scenario != 0x29) {
        return 0;
    }
    if (t->hasGoal != 0) {
        return 0;
    }
    if (t->posture != 2) {
        return 0;
    }
    len = flvecCalcLength(spider->vel);
    if (len <= 0.0f) {
        return 0;
    }
    Vec3_Scale(dir, spider->vel, 130.0f / len);
    func_003404F0(end, dir, t->pos);
    if (Grid_ShortenSegment(
            t->pos, end, hit, normal, -1, 0, &kind) != 0) {
        if (kind & 1) {
            if (!(kind & 0x100000)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Starts the motion of a spider that has just been set up, by its action and step.
   File 1 only. */
void GiantSpider_SetRestingMotion(Thing *t) {
    if (t->act[0] == 4) {
        if (t->act[1] == 2) {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x15, 0.0f, 0.0f);
        } else {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x14, 0.0f, 0.0f);
        }
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks((DrawObjFull *)t);
}

/* Starts a jump or fall: keeps its speed and gravity and sets its timer to the number of frames it takes to come
   down the given height.
   File 1 only. */
void GiantSpider_SetFallTimer(Thing *t, f32 h, f32 v) {
    f32 g;

    g = (f32)(u32)gFrameStep;
    ((GiantSpider *)t)->fallSpeed = v;
    t->unkD0 = g;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * g * h)) / g;
    if (t->timer1 == 0) {
        t->timer1 = 1;
    }
}
