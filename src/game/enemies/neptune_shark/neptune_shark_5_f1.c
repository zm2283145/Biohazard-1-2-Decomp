/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_5_f1.c */
/* Mutant shark Neptune (type 26). */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "neptune_shark.h"

extern EnemySet gEnemySets[];

void Enemy_RunHitReaction(Thing *t, u8 kind);
void Player_CountHit(void *o);
void set_actor_6ce_descriptor_after_track_count_scan_candidate(Thing *t, s32 motion, s32 a, s32 b, f32 start);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Action 4: plays its death motion (14 then 15), counts a kill for the target and floats up 20 units after 50
   frames.
   File 1 only. */
void Neptune_DieAndFloat(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
        Player_CountHit(D_0023BFAC);
        /* fall through */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x46;
        }
        t->act[2] = 1;
        t->act[3] = 1;
        t->hp = -1;
        gEnemySets[t->set].hp = -1;
        t->timer0 = 50;
        t->shadowDef = NULL;
        set_actor_6ce_descriptor_after_track_count_scan_candidate(t, 14, 10, 0, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_00239D14) != 0) {
            t->act[2] = 99;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(t, 15, 10, 0, 0.0f);
        }
        break;
    default:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        if (--t->timer0 <= 0) {
            t->act[3]++;
            t->accel[0] = D_00239CF0;
            t->accel[1] = D_00239E38;
            t->accel[2] = 20.0f + t->pos[1];
        }
        break;
    case 2:
        t->noFloor = 1;
        t->pos[1] += t->accel[0];
        t->vel[1] += t->accel[1];
        if (t->accel[2] <= t->pos[1]) {
            t->act[3]++;
            t->pos[1] = t->accel[2];
        }
        break;
    default:
        t->noFloor = 1;
        break;
    }
}
