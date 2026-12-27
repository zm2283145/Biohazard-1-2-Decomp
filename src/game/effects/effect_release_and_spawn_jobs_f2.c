/* FILE 2 ONLY | game > effects > effect_release_and_spawn_jobs_f2.c */
/* Effects: releasing one, and the jobs that start effects at fixed places. */

#include "common.h"
#include "effect.h"
#include "vu0.h"

/* A job that starts effects: the values it was given. */
typedef struct {
    u8 pad00[0x60];
    s32 w[6];               /* 0x60 */
} EffectJob;

extern s16 D_24A3D8[4];
extern u8 D_24A3E0[8];
s32 Effect_Free(Obj250L *e);
void Job_Clear(void *j);
Obj250L *func_005521C0(s32 a, f32 *m, Vec3 *pos, s32 id);
void func_005B14E0(Vec3 *pos, s32 a, s32 b);
void Effect_ReleaseParts(Obj250L *e);

Vec3 D_0074E490[4] = {
    {4540.0f, 200.0f, 4560.0f},
    {4540.0f, 170.0f, 4650.0f},
    {4900.0f, 177.0f, 2100.0f},
    {4900.0f, 183.0f, 2190.0f},
};

s32 D_0074E4C0[4] = {
    93,
    -1,
    93,
    -1,
};

u32 D_0074E4D0[12] = {
    0x45897000U, 0x42480000U, 0x4547D000U, 0x458E2800U, 0x42480000U, 0x454D5000U,
    0x4592A800U, 0x42480000U, 0x45543000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0074E500[8] = {
    0x44CE4000U, 0x42480000U, 0x43DF0000U, 0x44D0C000U, 0x42480000U, 0x442D8000U, 0x00000000U, 0x00000000U,
};

u32 D_0074E520[12] = {
    0x4598D000U, 0x42480000U, 0x455D4000U, 0x459BB000U, 0x42480000U, 0x45642000U,
    0x459D1800U, 0x42480000U, 0x456D5000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0074E550[8] = {
    0x45882800U, 0x42480000U, 0x43F08000U, 0x45822000U, 0x42480000U, 0x44288000U, 0x00000000U, 0x00000000U,
};

Vec3 *D_0074E570[4] = {
    (Vec3 *)D_0074E4D0,
    (Vec3 *)D_0074E500,
    (Vec3 *)D_0074E520,
    (Vec3 *)D_0074E550,
};

Vec3 D_0074E580[2] = {
    {8150.0f, 380.0f, 3710.0f},
    {8150.0f, 380.0f, 3830.0f},
};

/* Releases an effect's matrix records and returns its slot to the pool.
   File 2 only. */
void Effect_Release(Obj250L *e) {
    Effect_ReleaseParts(e);
    Effect_Free(e);
}

/* Starts an effect for each of the job's four values from the second that is not 0xFF, then ends the job.
   File 2 only. */
void EffectJob_StartListedEffects(EffectJob *job) {
    s32 i;
    s32 id;

    for (i = 1; i < 5; i++) {
        id = job->w[i];
        if (id != 0xFF) {
            func_005B14E0(&D_0074E490[id], D_24A3D8[id], D_0074E4C0[id]);
        }
    }
    Job_Clear(job);
}

/* Starts effect 5 at each position of the list chosen by the job's first value, then ends the job.
   File 2 only. */
void EffectJob_SpawnEffectsAtList(EffectJob *job) {
    f32 m[16];
    Vec3 *list;
    s32 i;

    list = D_0074E570[job->w[0]];
    flmatInit(m);
    for (i = 0; i < D_24A3E0[job->w[0]]; i++) {
        func_005521C0(0, m, &list[i], 5);
    }
    Job_Clear(job);
}

/* Starts effect 7 at two positions, with the job's second value as their delay, then ends the job.
   File 2 only. */
void EffectJob_SpawnTwoDelayedEffects(EffectJob *job) {
    f32 m[16];
    s32 i;
    Obj250L *e;

    flmatInit(m);
    for (i = 0; i < 2; i++) {
        e = func_005521C0(0, m, &D_0074E580[i], 7);
        if (e != NULL) {
            e->timer0 = job->w[1];
        }
    }
    Job_Clear(job);
}
