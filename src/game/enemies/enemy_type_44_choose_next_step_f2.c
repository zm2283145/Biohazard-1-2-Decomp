// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_44_choose_next_step_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* What File 2's enemy type 44 does next. */

#include "common.h"
#include "enemy_type_44_choose_next_step_f2.h"

/* Chooses what to do next unless it was hit: answers a player who is near, or walks or stands, seven times in eight
   the second.
   File 2 only. */
void Enemy44_ChooseNextStep(ActorF2 *o) {
    if ((s8)Enemy_CheckDeathOrHit(o) == 0) {
        o->unkBFC = o->act[0];
        o->unkBFD = o->act[1];
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            if (((Enemy44Work *)o)->rest <= 0 && Enemy44_AnswerNearestPlayer(o) != 0) {
                return;
            }
        }
        o->act[0] = 1;
        {
            typedef enum { NO, YES } B;
            s32 r = random_number(1) & 7;

            o->act[1] = r == 0 ? NO : YES;
        }
        o->act[2] = 0;
        o->act[3] = 0;
        Enemy44_SetStepTimer(o);
        o->unkC54 = 1;
    }
}
