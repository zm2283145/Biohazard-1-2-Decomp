/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_actions_f1.c */
/* Mutant shark Neptune (type 26), File 1: how it works. Neptune_Update runs one function per action: 1 Neptune_Move
   (waits in Neptune_WaitForPlayerStep), 2 Neptune_Attack (its leap, Neptune_LeapStep), 3 Neptune_Hurt (Neptune_Flinch,
   in neptune_shark_hit_f1.c) and a fourth action that chases its target (Neptune_RunChaseAction).
   Neptune_ResetForNextAttack gets it ready for another attack. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

/* A label the code reads by its absolute address. */
extern u8 D_0023B0B8[];
extern u8 D_0023B0C0[];

typedef struct {
    u8 pad0[VER(0xCE4, 0xCE4)];
    s16 cool0;
    s16 cool1;
} CoolView;
extern Thing *D_0023BFAC;
extern void (*D_006FC480[])(Thing *t);
extern void (*D_006FC4A0[])(Thing *t);
typedef struct {
    s16 v[4];
} Rot4;
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Neptune_TakeHit(Thing *t);
void GMutant_MoveByMotionStep(Thing *t);
void *memset(void *, int, int);
void Neptune_ForceDepth(u8 *o);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Neptune_SendActionOnline(Thing *t);
extern void (*jtbl_006FC4C0[])(Thing *t);
extern void (*jtbl_006FC4D0[])(Thing *t);
extern u8 gFrameStep;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern s16 D_006FC5D4[];
extern s32 D_0048BF78[];
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s32 a);
void set_actor_6ce_descriptor_after_track_count_scan_candidate(f32 f, Thing *t, s32 a, s32 b, s32 c);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
void Neptune_ResetForNextAttack(Thing *t);
typedef struct {
    u8 pad0[VER(0xCE4, 0xCE4)];
    s16 wait;
} TimerView;
extern void (*D_0023B0A0[2])(Thing *);
extern void (*jtbl_006FC4E0[])(Thing *);

extern Vec4f **D_006F4CE8[];
void Enemy_ForgetTargets(Thing *t);
void Neptune_StartIdleAction(Thing *t);

void Neptune_Attack(Enemy *t);
void Neptune_DieAndFloat();
void Neptune_Flinch();
void Neptune_Hurt(Enemy *t);
void Neptune_Init();
void Neptune_LeapStep(Enemy *t);
void Neptune_LungeAndBite();
void Neptune_Move(Enemy *t);
void Neptune_RunChaseAction(Enemy *t);
void Neptune_SwimRoute();
void Neptune_WaitForPlayerStep();

/* Actions when unk4 is set. */
void (*D_006FC480[6])(Enemy *t) = {
    (void (*)(Enemy *t))Neptune_Init, (void (*)(Enemy *t))Neptune_Move, (void (*)(Enemy *t))Neptune_Attack,
    (void (*)(Enemy *t))Neptune_Hurt, (void (*)(Enemy *t))Neptune_DieAndFloat,
    (void (*)(Enemy *t))Neptune_RunChaseAction,
};

/* Actions when unk4 is clear. */
void (*D_006FC4A0[6])(Enemy *t) = {
    (void (*)(Enemy *t))Neptune_Init, (void (*)(Enemy *t))Neptune_Move, (void (*)(Enemy *t))Neptune_Attack,
    (void (*)(Enemy *t))Neptune_Hurt, (void (*)(Enemy *t))Neptune_DieAndFloat,
    (void (*)(Enemy *t))Neptune_RunChaseAction,
};

/* Movement. */
void (*jtbl_006FC4C0[4])(Enemy *t) = {
    (void (*)(Enemy *t))Neptune_WaitForPlayerStep, (void (*)(Enemy *t))Neptune_SwimRoute,
    (void (*)(Enemy *t))Neptune_SwimRoute, (void (*)(Enemy *t))Neptune_SwimRoute,
};

/* Attacking. */
void (*jtbl_006FC4D0[3])(Enemy *t) = {
    (void (*)(Enemy *t))Neptune_LeapStep, (void (*)(Enemy *t))Neptune_LungeAndBite,
    (void (*)(Enemy *t))Neptune_LungeAndBite,
};

/* Hurt. */
void (*jtbl_006FC4E0[3])(Enemy *) = {
    (void (*)(Enemy *))Neptune_Flinch, (void (*)(Enemy *))Neptune_Flinch, (void (*)(Enemy *))Neptune_Flinch,
};

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;

/* Neptune, type 26. */
ThingMotion6 D_006FC5D0[16] = {
    { 0, 0, 100 }, { 0, 0, 100 }, { 0, 0, 111 }, { 0, 0, 112 },
    { 0, 0, 200 }, { 0, 0, 201 }, { 0, 0, 210 }, { 0, 0, 214 },
    { 0, 0, 212 }, { 0, 0, 213 }, { 0, 0, 214 }, { 0, 0, 300 },
    { 0, 0, 301 }, { 0, 0, 302 }, { 0, 0, 310 }, { 0, 0, 311 },
};

typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;

ActorHitSphere D_006FC530[] = {
    { { 0.0f, -10.0f,   0.0f },  60.0f, 27 },
    { { 0.0f,   0.0f, -40.0f }, 100.0f,  4 },
    { { 0.0f,   0.0f,   0.0f },  60.0f, 17 },
    { { 0.0f,   0.0f,   0.0f },  -1.0f,  0 },
};

ActorHitSphere D_006FC580[] = {
    { { 0.0f, 0.0f, 0.0f },  0.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

/* D_006F4CE8 selects the drawing values by variant. */
Vec4f D_006FC5B0 = { { 0.0f, 0.0f, 200.0f,  50.0f } };

Vec4f D_006FC5C0 = { { 0.0f, 0.0f, 110.0f, 120.0f } };

/* Runs the shark for one frame: clears its per-frame flags and speed, keeps its last position, picks its target,
   reacts to a hit, runs the handler for its action and counts down its two cooldowns.
   File 1 only. */
void Neptune_Update(Thing *t) {
    t->moveFlags = 0x18;
    if (t->unk4 == 0) {
        t->moveFlags |= 5;
    }
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->unkC37 = 0;
    t->enemyFlags &= ~0x201;
    t->noFloor = 0x63;
    t->unkC82 = 0;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->rootMove[2] = 0;
    t->rootMove[1] = 0;
    t->rootMove[0] = 0;
    FIELD(t, s8, VER(0xCE8, 0xCE8)) = 0;
    if ((D_0023BFAC = t->target) != NULL) {
        t->targetDist = Thing_GetPlayerDistance(t, D_0023BFAC->kind);
    }
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
    if (t->parts[75] != 0) {
        Neptune_TakeHit(t);
    }
    if (t->unk4 != 0) {
        D_006FC480[t->act[0]](t);
    } else {
        D_006FC4A0[t->act[0]](t);
    }
    if (t->unkC82 == 0) {
        GMutant_MoveByMotionStep(t);
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
    Neptune_ForceDepth((u8 *)t);
    if (((CoolView *)t)->cool0 > 0) {
        FIELD(t, s16, VER(0xCE4, 0xCE4)) = ((CoolView *)t)->cool0 - 1;
    } else {
        FIELD(t, s16, VER(0xCE4, 0xCE4)) = 0;
    }
    if (((CoolView *)t)->cool1 > 0) {
        FIELD(t, s16, VER(0xCE6, 0xCE6)) = ((CoolView *)t)->cool1 - 1;
    } else {
        FIELD(t, s16, VER(0xCE6, 0xCE6)) = 0;
    }
    enqueue_work_pointer_with_tags2_7(t);
    Neptune_SendActionOnline(t);
}

/* Action 1 (waiting): runs the step in act[1].
   File 1 only. */
void Neptune_Move(Thing *t) {
    jtbl_006FC4C0[t->act[1]](t);
}

/* Action 2 (attacking): switches its floor handling off and runs the step in act[1].
   File 1 only. */
void Neptune_Attack(Thing *t) {
    t->noFloor = 1;
    t->moveFlags |= 0x4;
    jtbl_006FC4D0[t->act[1]](t);
}

/* Action 2, step 0. The leap: act[2] steps the main motion (rise, hold, turn around, fall) while act[3] runs a
   second, shorter vertical step in parallel.
   File 1 only. */
void Neptune_LeapStep(Thing *t) {
    TimerView *tv = (TimerView *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->tellOthers = 0x41;
    case 0:
        t->act[2] = 1;
        t->act[3] = 0;
        t->visible = 1;
        construct_actor_attached_type32_effect_unless_definition_excludes_candidate(t, 1);
        t->pos[1] = -1380.0f;
        if (D_006FC5D4[0] != (u16)t->layers[0].motion) {
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 0, 0xA, 0);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->pos[0] <= 500.0f)) {
            t->act[2]++;
            t->noHitTimer = 0xFF;
            t->act[3] = 2;
            t->pos[1] = -1280.0f;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 5, 0xA, 0);
        }
        break;
    case 2:
        t->noHitTimer = 0xFF;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, (D_0048BF78[0] & 1) + 2, 0xA, 0);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] ^= 0x8000;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 0, 0, 0);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[0] -= 1.0f;
        if (t->pos[0] < 250.0f) {
            t->act[2]++;
            FIELD(t, f32, VER(0xCDC, 0xCDC)) = -6.0f;
            t->unkD0 = 0.0f;
        }
        break;
    case 5:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[1] += FIELD(t, f32, VER(0xCDC, 0xCDC));
        t->vel[1] += t->unkD0;
        if (t->pos[1] <= -1380.0f) {
            Neptune_ResetForNextAttack(t);
            tv->wait = 0x78 / gFrameStep;
            tv->wait += (s16)(random_number(1) & 0x3F);
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        t->act[3]++;
        FIELD(t, f32, VER(0xCDC, 0xCDC)) = 10.0f;
        t->unkD0 = 0.0f;
        break;
    case 1:
        t->pos[1] += FIELD(t, f32, VER(0xCDC, 0xCDC));
        t->vel[1] += t->unkD0;
        if (!(t->pos[1] < -1280.0f)) {
            t->act[3]++;
            t->pos[1] = -1280.0f;
        }
        break;
    }
}

/* Runs the step in act[1] of the shark's fourth action, after copying the target player's position into the shark.
   File 1 only. */
void Neptune_RunChaseAction(Thing *t) {
    *(Vec3 *)t->unkC44 = *(Vec3 *)D_0023BFAC->pos;
    D_0023B0A0[t->act[1]](t);
}

/* Action 3 (hurt): marks its enemy set as hurt and runs the step in act[1].
   File 1 only. */
void Neptune_Hurt(Thing *t) {

    gEnemySetsDead[t->set * 0x60] |= 0x10;
    jtbl_006FC4E0[t->act[1]](t);
}

/* Gets the shark ready for its next attack: forgets its targets, picks its first action and restores its shadow,
   hit shape and collision sphere.
   File 1 only. */
void Neptune_ResetForNextAttack(Thing *t) {
    Vec4f *q;

    Enemy_ForgetTargets(t);
    Neptune_StartIdleAction(t);
    t->shadowDef = *(void **)D_0023B0B8;
    t->hitShape = *(void **)D_0023B0C0;
    q = D_006F4CE8[0][t->unk4];
    t->unkC70 = *q;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
}
