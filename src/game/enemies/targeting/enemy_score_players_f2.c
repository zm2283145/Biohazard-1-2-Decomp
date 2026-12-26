// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > enemy_score_players_f2.c */
#define UPSTREAM_F2_PORT 1
/* How well a File 2 enemy knows each of the four players. */

#include "common.h"
#include "enemy_score_players_f2.h"

/* Scores the four players for an enemy: 0 for one who is out, hidden, held or fading; one in view by distance and
   angle; one in another room fades from its mind when the enemy is hurt.
   @bug: the place of its eyes is a pointer, and it passes on where that pointer is instead of the pointer.
   Runs when Enemy_ScoreAll calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
/* match: Char_IsOutOfGame is not declared here, so that the call gives an int, which the original tests whole. */
void Enemy_ScorePlayers(ActorF2 *o, u32 a, f32 c, f32 *bone, f32 d) {
    DrawObjFull *p;
    s8 i;

    for (i = 0; i < 4; i++) {
        p = &gPlayers[i];
        if (Char_IsOutOfGame(p, 0) != 0 || (((ActorF2 *)p)->unkBB8 & 0x400) || p->motionKind == 10 ||
            (((ActorF2 *)p)->unkBB8 & 8) || (((ActorF2 *)p)->unkBB8 & 0x1C8) || (((ActorF2 *)p)->unkBB8 & 0x8000) ||
            (p->flags & 0x10000) || !(((ActorF2 *)p)->unkCF0 & 0x0FF00000)) {
            o->unkC00[i] = 0;
        } else if (((ActorF2 *)p)->room != o->room || p->visible == 0) {
            if (o->unkBB2 != 0) {
                Enemy_FadeAwareness((Thing *)o, (u32)Thing_MeasurePlayerDistance((Thing *)o, i), o->unkCA6, 0, i);
            } else {
                o->unkC00[i] = 0;
            }
        } else {
            Enemy_ScoreTargetInView((Thing *)o, (Thing *)p, c, a, d, (f32 *)&bone, 0, i);
        }
    }
}
