// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_44_hurt_with_body_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's enemy type 44 is hurt with its body. */

#include "common.h"
#include "enemy_type_44_hurt_with_body_f2.h"

/* Hurts the first part by a tenth of the body's health while it is not yet all aglow, with its glow, motion and sound.
   File 2 only. */
void Enemy44_HurtWithBody(ActorF2 *a) {
    Enemy44Part *o = (Enemy44Part *)a;

    if (o != NULL && o->active != 0 && o->kind == 0x2C) {
        if (o->hp <= 0) {
            a = NULL;
            if (a) {
                return;
            }
            return;
        }
        if (o->to < 1.0f && o->body != NULL) {
            o->to = Enemy44_HurtFirstPart(o, (s16)(o->body->maxHp / 10));
            Enemy44_StartGlowChange((ActorF2 *)o);
            o->timer0 = 120 / gFrameStep;
            Enemy44_StartTrackMotion((DrawObjFull *)o, 0x1F, 2, 0.0f);
            request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 0x30, 0);
        }
    }
}
