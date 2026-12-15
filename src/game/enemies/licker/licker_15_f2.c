// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > licker > licker_15_f2.c */
/* Licker (type 0). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"

extern EnemySet D_0071A030[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

extern u8 D_0023BF7C;

void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *o, s32 motion, f32 start);

void func_005FCB30(Thing *t);

/* Waits hidden until its slot's record flag is set, then shows the character and plays motion 6; a delay scaled from
   its byte unkBAC[5] follows, after which the record is marked with 6 (and sent) while the animation keeps ticking.
   Step 3 hides it. */
void tick_hidden_signal(Thing *t) {
    s32 left;

    t->unk54A |= 5;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkBA3 = 0;
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 6, 0.0f);
            activate_actor_animation_track_banks(t);
            t->unkE = t->unkBAC[5] * 60 / D_0023BF7C;
        }
        break;
    case 2:
        left = t->unkE - 1;
        t->unkE = left;
        if ((s16)left < 0) {
            t->act[2]++;
            FIELD(t, u8, 0xC48) = 6;
            D_0071A030[t->set].unk2A = 6;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    }
}

/* Starts the idle step of action 1 and, when it was the plain idle, picks one of three variants at random; then reseeds
   the timers. */
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        switch (random_number(1) & 7) {
        case 0:
        case 1:
        case 2:
            t->act[1] = 1;
            break;
        case 3:
            t->act[1] = 2;
            break;
        case 4:
        case 5:
            t->act[1] = 3;
            break;
        default:
            t->act[1] = 0;
            break;
        }
    } else {
        t->act[1] = 0;
    }
    if (t->unk520 == 4 || t->unk520 == 5) {
        t->act[2] = 10;
    }
    func_005FCB30(t);
    t->unkC36 = 7;
}
