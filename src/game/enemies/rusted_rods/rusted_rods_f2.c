/* FILE 2 ONLY | game > enemies > rusted rods > rusted_rods_f2.c */
/* Cluster of rusted steel rods (type 56). */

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

/* Runs the handler for the actor's substate, or hides the actor and puts it in action 5 when D_0023BE58's is hidden. */
void func_00562B40(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_00249730[o->act[1]](o);
    }
}

/* Hides the actor. */
void func_00562DE0(ActorF2 *a) {
    a->visible = 0;
}

/* Runs the handler for the actor's substate, or hides the actor and puts it in action 5 when D_0023BE58's is hidden. */
void func_00562DF0(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_00249734[o->act[1]](o);
    }
}
