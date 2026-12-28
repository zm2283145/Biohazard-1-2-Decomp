/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_f1.c */
/* The giant caterpillar (enemy type 10): its update each frame, and gliding to the pose another machine sent. */

#include "common.h"
#include "thing.h"
#include "item.h"

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} Rot4;

extern Thing *D_0023BE64;               /* its target */
extern void (*D_006D7470[])(Thing *t);  /* its actions */

f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void activate_actor_animation_track_banks(void *t);
void enqueue_work_pointer_with_tags2_7(void *t);
void Caterpillar_TellOthersOfAction(Thing *t);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Caterpillar_SetMotion(Thing *t, f32 start, f32 blend, s32 motion, s32 unused);
void Caterpillar_TakeHit(Thing *t);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void GMutant_MoveByMotionStep(Thing *t);
void *memset(void *p, int c, int n);
s8 tick_actor_animation_tracks_candidate(void *t, f32 speed);

void Caterpillar_DieAndShrink();
void Caterpillar_FlinchBack();
void Caterpillar_GlideToSentPose(Enemy *t);
void Caterpillar_Init();
void Caterpillar_RunCrawlAction();
void Caterpillar_RunMoveAction();
void Caterpillar_SpitShot();
void Caterpillar_WaitAndDropIn();

/* Actions. */
void (*D_006D7470[8])(Enemy *t) = {
    (void (*)(Enemy *t))Caterpillar_Init, (void (*)(Enemy *t))Caterpillar_RunMoveAction,
    (void (*)(Enemy *t))Caterpillar_SpitShot, (void (*)(Enemy *t))Caterpillar_FlinchBack,
    (void (*)(Enemy *t))Caterpillar_DieAndShrink, (void (*)(Enemy *t))Caterpillar_RunCrawlAction,
    (void (*)(Enemy *t))Caterpillar_WaitAndDropIn, (void (*)(Enemy *t))Caterpillar_GlideToSentPose,
};

typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;

CategoryMot12F1 D_006FB6E0[23] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 110, 110 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 111, 111 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 112, 112 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 120, 120 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 121, 121 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 122, 122 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 123, 123 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 124, 124 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 203, 203 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 204, 204 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 307, 307 },
};

/* Runs the caterpillar for a frame: remembers where it was, measures the distance to its target, answers a hit, runs
   its action and moves it, and tells the other players what it started.
   File 1 only. */
void Caterpillar_Update(Thing *t) {
    t->moveFlags = 0x14;
    t->noHitTimer = 0;
    t->unkC82 = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x201;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->rootMove[2] = 0;
    t->rootMove[1] = 0;
    t->rootMove[0] = 0;
    if ((D_0023BE64 = t->target) != NULL) {
        t->targetDist = Thing_GetPlayerDistance(t, D_0023BE64->kind);
    }
    if (t->act[0] == 1 || t->act[0] == 5) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
    }
    if (t->hitPending != 0) {
        Caterpillar_TakeHit(t);
    }
    D_006D7470[t->act[0]](t);
    if (t->unkC82 == 0) {
        GMutant_MoveByMotionStep(t);
    } else {
        memset((u8 *)t + 0xC0, 0, 0xC);
    }
    enqueue_work_pointer_with_tags2_7(t);
    Caterpillar_TellOthersOfAction(t);
}

/* Action 7. Glides to the pose another machine sent over 20 frames, then takes its position, heading, action and
   timers.
   File 1 only. */
void Caterpillar_GlideToSentPose(Thing *t) {
    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->slideTime = 20;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        Caterpillar_SetMotion(t, 0.0f, 10.0f, 4, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->timer1 = t->unkCC8;
        }
        break;
    }
}
