/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_crawl_along_route_f1.c */
/* Giant caterpillar (type 10). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "enemy.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "vu0.h"
#include "caterpillar.h"

s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */

/* match: one more (unused) integer parameter than the callee's definition, so the call leaves a2 = 0 */
void Caterpillar_SetMotion(Thing *t, s32 motion, s32 unused, f32 start, f32 blend);

/* Action 1, step 2: picks the next route node and crawls toward it with motion 4 until within 30 units of its
   target.
   File 1 only. */
void Caterpillar_CrawlAlongRoute(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
        if (t->nextNode == -1) {
            Caterpillar_ChooseNext(t);
            return;
        }
        t->timer1 = D_0023A8D0[random_number(1) & 3];
        t->timer1 /= gFrameStep;
        t->tellOthers = 0x3B;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (D_006D644C[0] != t->motionTracks[0].motion) {
            Caterpillar_SetMotion(t, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        D_0023BE6C = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->targetDist <= 30.0f) {
            if (D_0023BE6C != 0) {
                Caterpillar_ChooseNext(t);
                return;
            }
            t->act[2]++;
        }
        if (t->targetHidden != 0) {
            t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                                        t, (SeePos *)t->goalPos, t->turnSpeed, 0xE38, 0);
        } else {
            t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                                        t, (SeePos *)t->goalPos, t->turnSpeed, 0x6AA4, t->unkC84);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            Caterpillar_ChooseNext(t);
        }
        break;
    }
}
