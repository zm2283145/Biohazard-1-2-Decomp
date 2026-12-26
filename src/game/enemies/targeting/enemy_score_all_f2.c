// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > enemy_score_all_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2's enemies weigh whom to go for. */

#include "common.h"
#include "enemy_score_all_f2.h"

/* Weighs players, NPCs and other enemies as targets, as its kind asks for, from where part `part` of it is; while its
   mind is made up it wants one player only.
   Runs when Enemy_UpdatePlayerInterest calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_ScoreAll(Thing *t, f32 near, s32 on, f32 far, s32 part) {
    EnemyWants *w = (EnemyWants *)t;
    Mat44 m;
    Vec3 at;
    s8 i;
    s8 k;

    if (((ActorF2 *)t)->unkBB4 == 1 || on == 0) {
        return;
    }
    if (w->flags & 0x20) {
        if (--w->hold >= 0) {
            for (i = 0; i < 4; i++) {
                w->players[i] = 0;
            }
            for (i = 0; i < 10; i++) {
                w->npcs[i] = 0;
            }
            for (i = 0; i < 10; i++) {
                w->rivals[i] = 0;
            }
            w->players[w->who & 3] = 0x1FFF;
            if (--w->unkC50 < 0) {
                w->unkC50 = 0;
            }
            return;
        }
        w->flags &= ~0x20;
        w->hold = 0;
    }
    w->unkC50 = 0;
    m = *((Mat44 **)&((PartsModel *)((ActorF2 *)t)->model)->part)[(u8)part];
    at.x = m.m[3][0];
    at.y = m.m[3][1];
    at.z = m.m[3][2];
    D_0024B160 = -1;
    D_0024B15C = 0x7FFF;
    for (i = 0; i < 3; i++) {
        for (k = 0; k < 10; k++) {
            D_0070F540[i][k] = 0;
        }
    }
    switch (w->how) {
    case 4:
        Enemy_ScoreNpcTargets((ActorF2 *)t, near, on, far, (f32 *)&at);
        Enemy_ScorePlayers((ActorF2 *)t, on, near, (f32 *)&at, far);
        Enemy_LookForRival((ActorF2 *)t, near, on, far, (f32 *)&at);
        break;
    case 1:
    case 2:
        Enemy_ScoreNpcTargets((ActorF2 *)t, near, on, far, (f32 *)&at);
    case 0:
        Enemy_ScorePlayers((ActorF2 *)t, on, near, (f32 *)&at, far);
        break;
    case 5:
        Enemy_ScoreNpcTargets((ActorF2 *)t, near, on, far, (f32 *)&at);
    case 3:
        Enemy_LookForRival((ActorF2 *)t, near, on, far, (f32 *)&at);
        break;
    }
}
