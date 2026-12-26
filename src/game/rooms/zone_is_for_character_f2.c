// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > zone_is_for_character_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Whom a zone of File 2 is for. */

#include "common.h"
#include "zone_is_for_character_f2.h"
#include "enums/actor_type.h"

/* Whether a zone is for this character: by who runs it, its number or its set.
   File 2 only. */
s32 Zone_IsForCharacter(ZoneVisitor *z, ActorF2 *o) {
    if (z->modelSlot == 2) {
        return 0;
    }
    if (z->kind == 6) {
        return 0;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
    {
            DrawObjFull *p = (DrawObjFull *)o;

            switch (z->who) {
            case 0:
                break;
            case 1:
                if (is_locally_controlled_actor(p) != 1) {
                    return 0;
                }
                break;
            case 2:
                if (is_locally_controlled_actor(p) != 1) {
                    return 0;
                }
                if (((ActorF2 *)p)->set != z->whoId) {
                    return 0;
                }
                break;
            case 3:
                if (is_locally_controlled_actor(p) != 1) {
                    return 0;
                }
                if (p->kind != z->whoId) {
                    return 0;
                }
                break;
            case 4:
                if (is_secondary_actor_in_mode_zero(p) != 1) {
                    return 0;
                }
                break;
            case 5:
                if (is_secondary_actor_in_mode_zero(p) != 1) {
                    return 0;
                }
                if (((ActorF2 *)p)->set != z->whoId) {
                    return 0;
                }
                break;
            case 6:
                if (is_secondary_actor_in_mode_zero(p) != 1) {
                    return 0;
                }
                if (p->kind != z->whoId) {
                    return 0;
                }
                break;
            case 9:
                if (((ActorF2 *)p)->set != z->whoId) {
                    return 0;
                }
                break;
            default:
                return 0;
            }
            if (p->kind != gGame.playerNo) {
                return 0;
            }
        break;
    }
    case ACTOR_TYPE_NPC:
        if (z->who != 0) {
            return 0;
        }
        break;
    case ACTOR_TYPE_ENEMY:
        switch (z->who) {
        case 0:
        case 7:
            break;
        case 8:
            if (z->whoId != o->kind) {
                return 0;
            }
            break;
        default:
            return 0;
        }
        break;
    }
    return 1;
}
