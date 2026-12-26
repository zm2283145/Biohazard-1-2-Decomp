// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > combat > shot_may_hit_f2.c */
#define UPSTREAM_F2_PORT 1
/* Whom a shot may hit in File 2. */

#include "common.h"
#include "object.h"
#include "enums/actor_type.h"
#include "shot_may_hit_f2.h"

/* Whether a shot may hit a character: not who fired it or who owns that one, and only the kinds its mask has. A rule of
   the game lets a shot at enemies hit the players as well.
   Runs when Hit_SweepAngle, Hit_SweepBall and Hit_SweepLine call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Shot_MayHit(ShotWho *s, ActorF2 *o) {
    u8 who = s->who;

    if (!(who & 0x80)) {
        if (s->by == o) {
            return 0;
        }
        if (s->by->owner == o) {
            return 0;
        }
    }
    if ((D_491366[0] & 2) && (who & 2)) {
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (((DrawObjFull *)o)->status & 0x20) {
                if (!((who | 5) & 2)) {
                    return 0;
                }
            } else if (!((who | 5) & 1)) {
                return 0;
            }
        } else if (o->type == ACTOR_TYPE_ENEMY) {
            if (s->by->type == ACTOR_TYPE_ENEMY) {
                if (s->by->kind == o->kind) {
                    return 0;
                }
            } else if (s->by->owner != NULL && ((ActorF2 *)s->by->owner)->type == ACTOR_TYPE_ENEMY &&
                       ((ActorF2 *)s->by->owner)->kind == o->kind) {
                return 0;
            }
            if (!((who | 1) & D_2496E4[o->type])) {
                return 0;
            }
        } else if (!((who | 1) & D_2496E4[o->type])) {
            return 0;
        }
    } else {
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (((DrawObjFull *)o)->status & 0x20) {
                if (!(who & 2)) {
                    return 0;
                }
            } else if (!(who & 1)) {
                return 0;
            }
        } else if (o->type == ACTOR_TYPE_ENEMY) {
            if (s->by->type == ACTOR_TYPE_ENEMY) {
                if (s->by->kind == o->kind) {
                    return 0;
                }
            } else if (s->by->owner != NULL && ((ActorF2 *)s->by->owner)->type == ACTOR_TYPE_ENEMY &&
                       ((ActorF2 *)s->by->owner)->kind == o->kind) {
                return 0;
            }
            if (!(who & D_2496E4[o->type])) {
                return 0;
            }
        } else if (!(who & D_2496E4[o->type])) {
            return 0;
        }
    }
    return 1;
}
