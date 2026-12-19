/* BOTH GAMES | game > player > player_19.c */
/* GAME.BIN: first-half functions that behave like the original but do not match yet. Each is guarded by NON_MATCHING with what
   differs; the original assembly still builds. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "thing.h"
#include "options.h"
#include "game.h"
void initialize_auxiliary_descriptor_route(u8 *o);
void initialize_compact_resource_record_route(u8 *o);

/* Runs the setup for a scene record by its type.
   Both games. */
void initialize_scene_record_request(DrawObjFull *o) {
    switch ((u8)o->visible) {
    case 1:
        initialize_auxiliary_descriptor_route((u8 *)o);
        break;
    case 2:
        initialize_compact_resource_record_route((u8 *)o);
        break;
    case 0:
        break;
    }
}

#include "talkcond.h"
