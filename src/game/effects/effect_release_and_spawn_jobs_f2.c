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

extern Vec3 D_0074E580[];
extern Vec3 D_0074E490[];
extern s32 D_0074E4C0[];
extern Vec3 *D_0074E570[];
extern s16 D_24A3D8[4];
extern u8 D_24A3E0[8];
s32 Effect_Free(Obj250L *e);
void Job_Clear(void *j);
Obj250L *func_005521C0(s32 a, f32 *m, Vec3 *pos, s32 id);
void func_005B14E0(Vec3 *pos, s32 a, s32 b);
void Effect_ReleaseParts(Obj250L *e);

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
