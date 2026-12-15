// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_7_f2.c */
/* More File 2 versions of shared functions that differ from File 1 in shape: motion event schedules, action choices,
   the resource action block test, the room record pass and the child render work. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void or_primary_animation_track_flags_82(Thing *t);

/* Switches the character to another motion, blending 10 frames from most states (none between the paired motions 0x10
   and 0x11), or keeps ticking the current one. */
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1 && cur != 0x1A && cur != 0xD && cur != 0xC) {
            blend = 10.0f;
        } else if (cur == 0x10 && motion == 0x11) {
            blend = 0.0f;
        } else if (motion == 0x25) {
            blend = 10.0f;
        } else if (motion == 0x14) {
            or_primary_animation_track_flags_82(t);
            blend = 10.0f;
        } else if (cur == 0x25 || motion == 0x26) {
            or_primary_animation_track_flags_82(t);
            blend = 10.0f;
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}
