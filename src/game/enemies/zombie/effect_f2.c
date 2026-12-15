/* FILE 2 ONLY | game > enemies > zombie > effect_f2.c */
/* Zombie. Timed effect and fade. */

#include "common.h"
#include "actor_f2.h"
#include "gamedecl.h"
extern s32 D_0048FE74[];
extern u8 D_0071A05A[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void emit_type_one_visual_effect(ActorF2 *a);

/* Alternate two motions for 15 ticks, fire the effect once at frame 138 of the next motion, then fade out. */
void func_00681470(ActorF2 *a) {
    u8 shade;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->visible = 0;
        if (D_0048FE74[0] & 0x400) {
            a->act[2]++;
            a->visible = 1;
            a->unkC48 = 0x11;
            D_0071A05A[a->unkBB0 * 0x60] = a->unkC48;
            func_00678E60(a, 0x1E, 0);
        }
        break;
    case 1:
        a->act[2]++;
        a->unkE = 15;
        a->unkC = 0;
        /* fall through */
    case 2:
        if (--a->unkE <= 0) {
            a->act[2]++;
            a->unkE = 138;
            func_00678E60(a, 0x21, 0);
        } else if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkC++;
            if (a->unkC & 1) {
                func_00678E60(a, 0x1F, 0);
            } else {
                func_00678E60(a, 0x1E, 0);
            }
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            func_00678E60(a, 0x12, 0);
        } else if (a->unkE != 0 && !(a->unk1E4 < a->unkE)) {
            a->unkE = 0;
            emit_type_one_visual_effect(a);
        }
        break;
    case 4:
        if (a->unkCE4 < 8) {
            a->unkCE4 = 0;
            a->act[2]++;
            a->visible = 0;
            reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        } else {
            a->unkCE4 -= 8;
        }
        shade = a->unkCE4;
        a->unkCE6 = shade;
        a->unkCE5 = shade;
        a->unkCE7 = shade;
        tick_actor_animation_tracks_candidate(a, 0.0f);
        break;
    case 5:
        a->visible = 0;
        break;
    }
}
