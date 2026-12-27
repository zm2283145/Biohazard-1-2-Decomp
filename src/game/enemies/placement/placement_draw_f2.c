/* FILE 2 ONLY | game > enemies > placement > placement_draw_f2.c */
/* File 2: drawing the room's enemies (Enemies_DrawAll). */
#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy.h"
extern u8 D_0048AEA2[];
extern DrawObjFull *gEnemyList;
#define D_00490102 (*(u8 *)D_0048AEA2)
s8 Camera_IsPointInRangeLongReach(f32 *pos, s8 range, s32 alive);

/* Draws the room's enemies: runs the draw function of each active, visible one that is not off screen, and notes
   which were drawn.
   File 2 only. */
void Enemies_DrawAll(void) {
    DrawObjFull *o;
    ThingDef *defs;

    for (o = gEnemyList; o != NULL; o = o->next) {
        defs = gThingKinds[o->kind].defs;
        if (o->active != 0 && o->visible != 0
            && Camera_IsPointInRangeLongReach(o->pos, defs[o->form].unkC, o->hp > 0) == 0
            && D_00490102 == 0) {
            o->draw(o);
            o->drawn = 1;
        } else {
            o->drawn = 0;
        }
    }
}
