/* BOTH GAMES | game > not sorted yet > not_sorted_yet_22.c */
/* GAME.BIN: small tests and steps of the enemies and two jobs. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"
#include "savedtarget.h"
#include "vu0.h"
u16 random_number(s32 n);

void Vec3_Sub(f32 *a, f32 *b, f32 *c);

/* Updates the turn error toward the saved target and whether it is in the near band (within 200) or the far band
   (within 500); tells whether the target is within 500.
   Both games. */
s32 update_saved_target_band(SavedTargetThing *o) {
    f32 d;
    s32 r = 0;

    if (o->hasSaved == 1) {
        switch (o->savedKind) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
#ifndef VERSION_F2   /* File 2 leaves these kinds out */
        case 2:
        case 3:
        case 7:
        case 8:
        case 15:
        case 16:
        case 22:
#endif
            Vec3_Sub(o->toTarget, o->savedPos, o->pos);
            d = flvecCalcLength(o->toTarget);
            o->turnError = o->savedYaw - o->yaw;
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                o->farBand = 0;
            } else {
                o->farBand = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

extern s16 D_0023B380[4];
extern s32 D_0023B388[2];
typedef struct {
    u8 b[12];
} EffectRow;
extern EffectRow D_00708450[];
void Eff_SpawnTurned5cPairs(void *pos, s32 a, s32 b);
void Job_Clear(Job *j);

/* Spawns the table effect for each of the job's five selected entries, then clears the job.
   File 1 only. */
void spawn_job_effects(Job *job) {
    s32 i;
    s32 id;
    s32 k;

    for (i = 0; i < 5; i++) {
        id = job->args[i];
        if (id != 0) {
            k = id - 1;
            Eff_SpawnTurned5cPairs(&D_00708450[k], D_0023B380[k],
                                                                            D_0023B388[k]);
        }
    }
    Job_Clear(job);
}

void PlayerFlag_Put(s32 id, s32 on, u8 player);

/* Sets one of four completion flags of the job's player by a random pick, then the common flag, and ends the job.
   File 1 only. */
void signal_category_nine_variant(Job *job) {
    s16 pick = ((u16)random_number(0) >> 6) % 4;

    if (pick == 0) {
        PlayerFlag_Put(0x26, 1, job->player);
    }
    if (pick == 1) {
        PlayerFlag_Put(0x27, 1, job->player);
    }
    if (pick == 2) {
        PlayerFlag_Put(0x28, 1, job->player);
    }
    if (pick == 3) {
        PlayerFlag_Put(0x29, 1, job->player);
    }
    PlayerFlag_Put(0x59, 1, job->player);
    Job_Clear(job);
}

#ifndef VERSION_F2
EffectRow D_00708450[1] = {
    { { 0, 0xA0, 0x9A, 0x45, 0, 0x80, 4, 0x44, 0, 0xE0, 0x14, 0x46 } },
};
#endif
