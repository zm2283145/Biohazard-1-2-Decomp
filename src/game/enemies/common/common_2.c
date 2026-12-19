/* BOTH GAMES | game > enemies > common > common_2.c */
/* What enemies do on certain frames of their motions: sounds, splashes and effects. The first function picks the enemy
   type's own list; the others are the things such a list can ask for. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy_splash.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"

extern s8 D_0023A828[8];        /* x offsets the hit marks take in turn */

/* Whether a step of speed takes the motion of a layer past frame. */
s32 animation_event_crosses_frame_candidate_00543460(Thing *t, s32 layer, f32 frame, f32 speed);

void spawn_surface_effect89(u8 *at);
void Effect_SpawnSurfaceEffectOnFloor(u8 *at, f32 *size, s32 a);
void Effect_SpawnSurfaceEffectAtBone(Thing *t, s32 part, s32 a, f32 *size, s32 b, s32 c);

/* Makes a splash or another floor effect under part of the enemy's model, by kind, when the motion passes frame.
   Both games. */
void Enemy_SpawnFloorEffectAtFrame(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed) {
    f32 size[3];
    FlBone *b;

    if (animation_event_crosses_frame_candidate_00543460(t, 0, frame, speed)) {
        switch (kind) {
        case 0:
            spawn_surface_effect89((u8 *)((FlBone **)t->model->blockTable)[part]->world[3]);
            break;
        case 1:
            b = ((FlBone **)t->model->blockTable)[part];
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            Effect_SpawnSurfaceEffectOnFloor((u8 *)b->world[3], size, 0);
            break;
        case 2:
            b = ((FlBone **)t->model->blockTable)[part];
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            Effect_SpawnSurfaceEffectOnFloor((u8 *)b->world[3], size, 1);
            break;
        case 3:
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            Effect_SpawnSurfaceEffectAtBone(t, part, 0, size, 0, 1);
            break;
        case 4:
            b = ((FlBone **)t->model->blockTable)[part];
            size[0] = 2.0f;
            size[1] = 2.0f;
            size[2] = 2.0f;
            t->unkC37 &= 7;
            b->world[3][0] = t->pos[0] + D_0023A828[t->unkC37];
            Effect_SpawnSurfaceEffectOnFloor((u8 *)b->world[3], size, 1);
            t->unkC37++;
            t->unkC37 &= 7;
            break;
        }
    }
}
