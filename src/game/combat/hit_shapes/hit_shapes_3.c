/* BOTH GAMES | game > combat > hit shapes > hit_shapes_3.c */
/* Hit shapes: how well a character stands its ground when two are pushed apart. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "gamedecl.h"

typedef struct {
    u8 b[8];
} Bytes8;

extern u8 D_006FFFF0[];     /* per enemy type, online */
extern u8 D_00700040[];     /* per enemy type, offline */
extern Bytes8 D_0023B280;   /* per player character: {8, 9, 5, 4, 7, 4, 3, 2} */

/* The value obj keeps at 0x199: of two characters that overlap, the one with the lower value is pushed away. Players
   have their character's, computer partners 10, NPCs (type 1) one for all, and enemies their type's, which differs
   offline and online. */
u8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(DrawObjFull *obj) {
    Bytes8 t = D_0023B280;
    u8 r = 0;

    switch (obj->type) {
    case 0:
        if (obj->isNpc == 0) {
            r = 10;
        } else {
            r = t.b[obj->unkB98];
        }
        break;
    case 1:
        r = VER(30, 90);
        break;
    case 2:
        if (is_idle() == 1) {
            r = D_00700040[obj->kind];
        } else {
            r = D_006FFFF0[obj->kind];
        }
        break;
    }
    return r;
}
