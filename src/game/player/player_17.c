// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > player_17.c */
/* Making effects. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"

#ifdef VERSION_F2   /* File 2 names the things' draw function by its code address */
void func_00341EB0(DrawObjFull *obj);
#define D_00341EB0 func_00341EB0
#endif
void dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers(Obj250L *e);
Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where);

/* A new effect in list 1 for target, updated by dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers, with b.
   Both games. */
Obj250L *construct_secondary_follow_work_with_parent_variant_and_shared_render_callback(void *target, s32 b) {
    Obj250L *e = Effect_Alloc(NULL, 1, 0);

    if (e == NULL) {
        return NULL;
    }
    e->active = 1;
    e->unk4 = b;
    e->unk30 = b;
    FIELD(e, u8, 0x1FE) = 1;
    e->target = target;
    e->update = dispatch_eight_follow_work_variants_to_parent_grid_or_timed_scalar_handlers;
    e->draw = D_00341EB0;
    e->unk1F4 = D_0036397C;
    return e;
}

/* In room 0x14 of scenario 1, with at least 8 effects free: makes the seven effects 1 to 7 of
   construct_secondary_follow_work_with_parent_variant_and_shared_render_callback (stopping when one can't be made).
   Both games. */
void spawn_seven_parentless_follow_work_variants_in_scenario1_room14(void) {
    s32 i;

    if (gOptions.scenario == 1 && gOptions.room == 0x14 && D_0023BDC0 >= 8) {
        for (i = 1; i < 8; i++) {
            if (construct_secondary_follow_work_with_parent_variant_and_shared_render_callback(NULL, i) == NULL) {
                break;
            }
        }
    }
}
