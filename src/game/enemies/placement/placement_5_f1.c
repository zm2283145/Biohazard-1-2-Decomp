// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > enemies > placement > placement_5_f1.c */
/* Drawing the room's enemies. */

#include "common.h"
#include "object.h"
#include "enemy.h"

extern DrawObjFull *D_0023BDF4;     /* the enemies in use */
extern u8 D_0048AEA2[];

s8 func_005902F0(f32 *pos, s8 range);

/* Draws each visible enemy within its draw distance and marks the others as not drawn. */
void walk_actor_list_tail_to_head(void) {
    DrawObjFull *o;
    ThingDef *defs;

    for (o = D_0023BDF4; o != NULL; o = o->next) {
        defs = D_00357500[o->kind].defs;
        if (o->active != 0 && o->visible != 0 && func_005902F0(o->unk38, defs[o->unk54D].unkC) == 0 &&
            D_0048AEA2[0] == 0) {
            o->draw(o);
            o->drawn = 1;
        } else {
            o->drawn = 0;
        }
    }
}
