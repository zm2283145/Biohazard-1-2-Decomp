/* FILE 2 ONLY | game > enemies > placement > placement_8_f2.c */
/* GAME.BIN, File 2: actor turning and probing, the room objects' grid tests and the things' draw loop. */
#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy.h"
extern DrawObjFull *D_24AFAC;
#define D_00490102 (*(u8 *)0x490102)
s8 func_00596B10(f32 *pos, s8 range, s32 alive);

/* Draws the room's things: runs the draw function of each active, visible one that func_00596B10 does not leave out,
   unless the byte at 0x490102 is set, and notes which were drawn. */
void func_00695990(void) {
    DrawObjFull *o;
    ThingDef *defs;

    for (o = D_24AFAC; o != NULL; o = o->next) {
        defs = D_00357500[o->kind].defs;
        if (o->active != 0 && o->visible != 0
            && func_00596B10(o->unk38, defs[o->unk54D].unkC, o->unk544 > 0) == 0
            && D_00490102 == 0) {
            o->draw(o);
            o->drawn = 1;
        } else {
            o->drawn = 0;
        }
    }
}
