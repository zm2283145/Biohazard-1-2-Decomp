/* BOTH GAMES | game > player > eff_step_parent_delayed_uv_grid.c */
/* GAME.BIN: what interrupts and dispatches the players' actions, enemies that hide or take over a pose from another
   player, enemy routes between rooms, two waiting screens, effects and loading. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "vu0.h"
#include "ver.h"
#include "actor_step.h"
#include "actor_motion_step.h"

s32 Effect_Free(Obj250L *p);

/* Caches a follow effect's parent position and steps its 2x4 UV grid every two frames after a 22-frame delay.
   Both games. */
void Eff_StepParentDelayedUvGrid(Obj250L *p) {
    UvGridEffect *e = (UvGridEffect *)p;
    Obj250L *parent = e->parent;

    if (parent == NULL) {
        e->step = 3;
    }
    switch (e->step) {
    case 0:
        e->flags = 0x2C2C3;
        e->pos = parent->pos;
        e->scaleZ = 1.0f;
        e->scaleY = 1.0f;
        e->scaleX = 1.0f;
        e->colB = 1.0f;
        e->colG = 1.0f;
        e->colR = 1.0f;
        e->colA = 0.75f;
        e->visible = 1;
        e->step++;
        e->stepU = 0.5f;
        e->stepV = 0.25f;
        e->row = 0;
        e->col = 0;
        e->wait = 2;
        e->delay = 22;
        e->uvZero1 = 0.0f;
        e->uvZero0 = 0.0f;
        e->uvScaleU = 1.0f;
        e->uvScaleV = 1.0f;
    case 1:
        if (e->delay != 0) {
            e->delay--;
            return;
        }
        if (e->wait <= 0) {
            e->wait = 2;
            if (++e->col >= 2) {
                e->u = 0.0f;
                e->col = 0;
                if (++e->row >= 4) {
                    e->v = 0.0f;
                    e->row = 0;
                } else {
                    e->v += e->stepV;
                }
            } else {
                e->u += e->stepU;
            }
        }
        e->wait--;
        break;
    case 2:
        e->step++;
        e->visible = 0;
        break;
    case 3:
    default:
        Effect_Free(p);
        break;
    }
}
