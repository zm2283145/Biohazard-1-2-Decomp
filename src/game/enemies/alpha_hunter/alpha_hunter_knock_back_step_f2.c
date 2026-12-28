// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_knock_back_step_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's alpha hunter: how it falls from a hard hit. */

#include "common.h"
#include "alpha_hunter_knock_back_step_f2.h"

/* The two attacks each check which frames the motion crossed this tick.
   The halfword at 0x10 selects the pair. */
FourFrames D_0071CF30 = {
    {38.0f, 52.0f, 44.0f, 60.0f},
};

/* Is thrown on its back or its front, with dust where it comes down, leans with the floor, and then gets up or lies
   dead.
   Runs as entry 2 of the table that AlphaHunter_RunHurtActionF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void AlphaHunter_KnockBackStepF2(ActorF2 *o) {
    FourFrames at;
    f32 before;
    u16 i;
    u16 end;
    u16 from;

    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        AlphaHunter_ChangeMotionF2(o, (o->timer2 = o->unkB37) ? 0xD : 0xC);
        break;
    case 1:
        before = o->motionTracks;
        if ((s8)tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f) > 0) {
            if (o->hp <= 0) {
                o->act[2]++;
                if (o->timer2 != 0) {
                    AlphaHunter_ChangeMotionF2(o, 0x22);
                } else {
                    AlphaHunter_ChangeMotionF2(o, 0x21);
                }
            } else if (o->timer2 != 0) {
                AlphaHunter_ChangeAction(o, 4, 3);
            } else {
                AlphaHunter_ChangeAction(o, 4, 1);
            }
        } else {
            at = D_0071CF30;
            if (o->timer2 != 0) {
                from = 1;
                end = from;
            } else {
                from = 0;
                end = 2;
            }
            from *= 2;
            for (i = 0; i < end; i++) {
                if (at.at[i + from] > before && at.at[i + from] <= o->motionTracks) {
                    Effect_Spawn41AtBone((Actor *)o, 3, 5.0f);
                }
            }
            if (o->floorKind == 1 && !(o->motionTracks <= 30.0f)) {
                AlphaHunter_LeanWithFloor((Thing *)o, o->timer2 & 1, 0);
            }
        }
        break;
    case 2:
        o->moveFlags = 4;
        if ((s8)tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f) > 0) {
            if (o->timer2 != 0) {
                if (D_0071A074[o->set].v == 1) {
                    AlphaHunter_ChangeAction(o, 4, 4);
                } else {
                    AlphaHunter_ChangeAction(o, 4, 2);
                }
            } else {
                if (D_0071A074[o->set].v == 1) {
                    AlphaHunter_ChangeAction(o, 4, 4);
                } else {
                    AlphaHunter_ChangeAction(o, 4, 0);
                }
            }
        }
        break;
    }
}
