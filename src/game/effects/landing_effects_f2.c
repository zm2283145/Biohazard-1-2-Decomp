// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > effects > landing_effects_f2.c */
/* A landing effect (File 2): the landing effect's delayed spawn waits a moment and then spawns a surface effect in
   front of it. */
/* GAME.BIN (File 2): per-frame updates of effects: the landing effect, the effects that sample child records, the
   splash that starts where an effect meets the floor, a spinning particle and the pose arc that ends in four landing
   children. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"

/* The parts of the thing that the landing-effect update reads. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0xCFC - 0x44];
    s16 timer;          /* 0xCFC */
    u8 padCFE[2];
    u8 step;            /* 0xD00 */
} LandingFx;

void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Effect_SpawnSurfaceEffectOnFloor(f32 *at, f32 *size, s32 a);

/* A landing effect's update: in step 1 it counts its timer down, then spawns a surface effect 120 units ahead of it
   and moves on to step 2.
   File 2 only. */
void RustedRods_SpawnLandingEffect(LandingFx *t) {
    f32 off[3];
    f32 out[3];
    f32 at[3];
    f32 size[3];
    s16 timer;

    switch (t->step) {
    case 0:
        return;
    case 1:
        timer = t->timer - 1;
        t->timer = timer;
        if (timer <= 0) {
            *(Vec3 *)at = *(Vec3 *)t->pos;
            off[0] = 0;
            off[1] = 0;
            off[2] = 120.0f;
            Thing_RotateVector((Thing *)t, off, out);
            at[0] += out[0];
            at[2] += out[2];
            at[1] = -800.0f;
            size[0] = 1.0f;
            size[1] = 1.0f;
            size[2] = 1.0f;
            t->step++;
            Effect_SpawnSurfaceEffectOnFloor(at, size, 6);
        }
        return;
    case 2:
        break;
    }
}
