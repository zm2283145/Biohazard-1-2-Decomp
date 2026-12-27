/* FILE 2 ONLY | game > not sorted yet > job_spawn_effect_list_then_sound_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Spawns an effect at a table spot for each of the job's five numbers that is set (1 based), plays sound 165 and
   ends the job. */

#include "job_spawn_effect_list_then_sound_decls.h"

Vec3 D_0074E090[4] = {
    {7950.0f, 420.0f, 7500.0f},
    {8050.0f, 425.0f, 7500.0f},
    {8040.0f, 495.0f, 7570.0f},
    {7990.0f, 495.0f, 7615.0f},
};

/* Decisions, Decisions (job 18 of its list, D_00708230): starts an effect at a set spot (D_00708420) for each of the
   script's five numbers that is not 0 (each counts from 1). Each is effect 0x5C with a burst
   (spawn_yaw_effect5c_then_selector5_directional_burst_candidate); what it looks like is not known yet. It then plays sound 165 (0xA5) of sound table 2
   and ends the same frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Job_SpawnEffectListThenSound(Job *j) {
    s32 i;

    for (i = 0; i < 5; i++) {
        s32 n = j->args[i];

        if (n != 0) {
            n--;
            spawn_yaw_effect5c_then_selector5_directional_burst_candidate(&D_00708420[n], D_0023B378[n]);
#ifdef VERSION_F2
            if (n == 0) {
                s32 k;

                for (k = 0; k < 4; k++) {
                    Effect_StartTurnedDelayed(&D_0074E090[k], random_number(1) & 0x1F, 1.0f);
                }
            }
#endif
        }
    }
    request_bank2_sound_remapped(NULL, VER(0xA5, 0x174));
    Job_Clear(j);
}
