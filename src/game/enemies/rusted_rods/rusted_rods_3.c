// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > rusted rods > rusted_rods_3.c */
/* Cluster of rusted steel rods (type 56). */

#include "common.h"
#include "rusted_rods.h"

#ifdef VERSION_F2
s32 is_session_submode_1_or_2();
#else
s32 is_session_submode_1_or_2(void);
#endif
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);

/* Places a waiting rod cluster ahead of Queen Leech during phase 2, spawns surface effect 89 and sound 15, and starts
   action 2. */
void RustedRods_StartDropAhead(RodsCluster *o) {
    f32 off[3];
    f32 rot[3];
    f32 fx[3];

    o->visible = 0;
    if (((RodsCluster *)D_0023BE58)->step3Phase == 2) {
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        off[0] = 0.0f;
        off[1] = 0.0f;
        off[2] = D_006D5B90[o->variantA][o->variantB] * 10;
        off[2] += 300.0f;
        o->variantB++;
        if (o->variantB > 7) {
            o->variantA++;
            o->variantA &= 3;
            o->variantB = 0;
        }
        Thing_RotateVector((Thing *)D_0023BE58, off, rot);
        o->pos[0] = D_0023BE58->pos[0] + rot[0];
        o->pos[1] = D_0023BE58->pos[1];
        o->pos[2] = D_0023BE58->pos[2] + rot[2];
        if (o->pos[2] < 3600.0f) {
            o->pos[2] = 3600.0f;
        }
        *(Vec3 *)fx = *(Vec3 *)o->pos;
        fx[1] += 40.0f;
        off[2] += 50.0f;
        Thing_RotateVector((Thing *)D_0023BE58, off, rot);
        fx[0] = D_0023BE58->pos[0] + rot[0];
        fx[1] = D_0023BE58->pos[1];
        fx[2] = D_0023BE58->pos[2] + rot[2];
        if (fx[2] < 3550) {
            fx[2] = 3550;
        }
        spawn_surface_effect89(fx);
        request_spatial_actor_sound_bank12((Thing *)o, 15, 0);
    }
}

/* Online, tells the others about this frame's event (unkC36). */
void func_0055F430(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}
