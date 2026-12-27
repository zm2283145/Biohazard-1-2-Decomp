// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_stretch_on_target_f2.c */
#define UPSTREAM_F2_PORT 1
/* A File 2 enemy that can be hurt by nothing and lies in wait. */

#include "common.h"
#include "enemy_stretch_on_target_f2.h"

TintRow D_00750330 = {
    {0.7f, 0.6f, 0.5f, 1.0f},
};

/* Grows thin, waits with splashes over its target, and comes back to its own size.
   Runs as entry 2 of the table that Enemy_RunFrameUnhittable reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepShrinkAndGrow(ActorF2 *o) {
    ActorF2 *who = o->target;
    f32 speed;
    Vec3 ofs;
    TintRow tint;

    switch (o->act[1]) {
    case 0:
        o->act[1]++;
        func_00709C60((Thing *)o, 1, 0.0f);
        o->timer0 = 36 / gFrameStep;
        o->timer3 = 10;
        break;
    case 1:
        if (o->act[2] == 0 && --o->timer3 >= 0) {
            o->scaleX -= D_00239D24;
            o->scaleZ -= D_00239D24;
        }
        if (--o->timer0 < 0) {
            o->act[1]++;
            o->timer0 = 30 / gFrameStep;
        } else if (animation_event_crosses_frame_candidate_00543460((DrawObjFull *)o, 1, 20.0f, 1.0f) != 0) {
            request_spatial_actor_sound_bank12(who, 12, 0);
        }
        Enemy_AdvanceTracksAndLoop((DrawObjFull *)o, 1.0f);
        break;
    case 2:
        if (--o->timer1 < 0) {
            o->act[1]++;
            func_00709C60((Thing *)o, 3, 0.0f);
            o->timer0 = 62 / gFrameStep;
            o->timer3 = 10;
        }
        if (o->unk4 == 1 && --o->timer0 < 0) {
            tint = D_00750330;
            ofs = *(Vec3 *)((PartsModel *)who->model)->part[12]->m[3];
            ofs.y = who->pos[1];
            Effect_StartScaledAndTinted(0x41, NULL, (f32 *)&ofs, 0, 1.0f + 2.0f * o->scaleZ, (f32 *)&tint);
            request_spatial_actor_sound_bank12(who, 14, 0);
            o->timer0 = 30 / gFrameStep;
        }
        Enemy_AdvanceTracksAndLoop((DrawObjFull *)o, 1.0f);
        break;
    case 3:
        speed = 1.0f;
        if (--o->timer0 < 0) {
            o->scaleZ = 1.0f;
            o->scaleX = 1.0f;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
        } else if (animation_event_crosses_frame_candidate_00543460((DrawObjFull *)o, 1, 30.0f, speed) != 0) {
            request_spatial_actor_sound_bank12(who, 13, 0);
        }
        if (o->timer0 < 36) {
            if (o->act[2] == 0 && --o->timer3 >= 0) {
                o->scaleX += D_00239D24;
                o->scaleZ += D_00239D24;
            }
        }
        Enemy_AdvanceTracksAndLoop((DrawObjFull *)o, speed);
        break;
    }
}
