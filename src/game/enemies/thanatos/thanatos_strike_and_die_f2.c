// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_strike_and_die_f2.c */
#define UPSTREAM_F2_PORT 1
/* Thanatos in File 2: when it goes for a player at once, and how it dies. */

#include "common.h"
#include "thanatos_strike_and_die_f2.h"

/* Dies: marks its set, plays its fall, turned round when it was in the middle of a turn, then its last motion; after a
   second and a half it sets the event flag for it.
   Runs as entry 4 of the table that Thanatos_UpdateScripted reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Thanatos_StepDieB(ActorF2 *o) {
    o->noHitTimer = 0xFF;
    o->contactFlags |= 1;
    o->moveFlags = 0xE;
    o->enemyFlags |= 0x201;
    D_0024B294 = (ActorF2 *)o->unk11C;
    switch (o->act[2]) {
    case 0:
        Enemy_RunHitReaction(o, o->kind);
        Player_CountHit(D_0024B294);
    case 0xFF:
        if (o->act[2] == 0xFF) {
            o->unkC54 = 0x46;
        }
        o->act[2] = 1;
        D_0071A04C[o->set].v = -1;
        gEnemySetsDead[o->set].v |= 1;
        if (D_00709540[0] == o->unk1F2 && o->motionTracks >= 40.0f) {
            o->rot[1] += -0x8000;
            flmatInit33((u8 *)((ModelPartsNext *)o->model)->parts[0] + 0x40);
        }
        func_006D36F0((Thing *)o, 0x16, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0) {
            o->act[2]++;
            o->timer0 = 90 / gFrameStep;
            func_006D36F0((Thing *)o, 0x1C, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2]++;
            if (o->unk4 == 0) {
                EvFlag_PutAsOurs(0x99, 1);
            }
        }
        break;
    default:
        o->moveFlags |= 1;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
