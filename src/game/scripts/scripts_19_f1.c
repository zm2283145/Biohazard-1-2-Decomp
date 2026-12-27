/* FILE 1 ONLY | game > scripts > scripts_19_f1.c */
/* GAME.BIN (File 1 only): small actor functions, a job that spawns effects and a cutscene light's key records. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"
extern s16 D_0023C034;
extern u8 gPlayers[];

s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);

/* Returns the index of the first of the four players behind the actor, within 500 units, that the actor may act on, or
   -1 (it turns the actor half round for the test and back).
   File 1 only. */
s8 func_006D3F80(Thing *t) {
    u8 *p = gPlayers;

    t->rot[1] ^= 0x8000;
    for (D_0023C034 = 0; D_0023C034 < 4; D_0023C034++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= 0x8000;
            return D_0023C034;
        }
        p += CHARACTER_SIZE;
    }
    t->rot[1] ^= 0x8000;
    return -1;
}
