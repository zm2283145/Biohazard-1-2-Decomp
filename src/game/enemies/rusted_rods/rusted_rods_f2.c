/* FILE 2 ONLY | game > enemies > rusted rods > rusted_rods_f2.c */
/* Cluster of rusted steel rods (type 56), File 2: its own copies of the step runners and of hiding the rods. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "options.h"
#include "talkcond.h"

extern DrawObjFull *D_0023BE58;
extern void (*D_00249730[1])(DrawObjFull *o);
extern void (*D_00249734[1])(DrawObjFull *o);

/* Runs the step of the first step table while the thing that spawned the rods is shown; otherwise hides the rods
   and starts action 5.
   File 2 only. */
void RustedRods_RunFirstStepTable(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_00249730[o->act[1]](o);
    }
}

/* Hides the rods.
   File 2 only. */
void RustedRods_Hide(ActorF2 *a) {
    a->visible = 0;
}

/* Runs the step of the second step table while the thing that spawned the rods is shown; otherwise hides the rods
   and starts action 5.
   File 2 only. */
void RustedRods_RunSecondStepTable(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_00249734[o->act[1]](o);
    }
}
