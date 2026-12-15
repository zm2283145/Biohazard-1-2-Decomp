/* BOTH GAMES | game > enemies > zombie > paired.c */
/* Zombie. Follow a paired enemy. */

#include "common.h"
#include "ver.h"
#include "enemy.h"

s8 tick_actor_animation_tracks_candidate(Enemy *t, f32 speed);
typedef struct {
    s32 v;
    u8 pad[0x5C];
} I60;
extern I60 D_0071A040[];
extern I60 D_0071A048[];
extern Vec3 D_006E5568;
extern f32 D_00239E18;
void flvecRotY(f32 *v, f32 angle);
void func_00678E60(Enemy *t, s32 motion, s8 mode);

/* Step 3 of the paired enemy action. Keep the offset from the set until the partner responds
   or five repetitions have finished. */
void func_0066CDB0(Enemy *t) {
    Enemy *partner = t->target;
    Vec3 offset = D_006E5568;

    flvecRotY(&offset.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = offset.x + D_0071A040[t->set].v;
    t->pos[2] = offset.z + D_0071A048[t->set].v;
    if (t->unkB1E == 5) {
        t->act[2] = 5;
        func_00678E60(t, VER(0x25, 0x3E), 0);
        t->noHitTimer = 0xFF;
        return;
    }
    if (t->unkB1E == 3) {
        t->act[2]++;
        func_00678E60(t, VER(0x6C, 0x3D), 0);
        t->noHitTimer = 0xFF;
        return;
    }
    if (t->unkB1E == 4 || t->unkB1E == 6) {
        t->act[2] = 5;
        func_00678E60(t, VER(0x25, 0x3E), 0);
        t->noHitTimer = 0xFF;
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->timer1 <= 0) {
            t->act[2] = 4;
            partner->unkB1E = 0x63;
            func_00678E60(t, VER(0x6C, 0x3D), 0);
            t->noHitTimer = 0xFF;
        } else {
            func_00678E60(t, VER(0x70, 0x3C), 0);
        }
    }
}
