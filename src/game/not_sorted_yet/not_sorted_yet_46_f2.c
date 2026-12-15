/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_46_f2.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "vu0.h"
#include "object.h"

s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void f2_func_00687AD0(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
void activate_actor_animation_track_banks(ActorF2 *a);
void func_006F1F50(ActorF2 *a, s32 x);
void func_006F1CB0(ActorF2 *a, s32 x, s32 y);

extern EnemySet D_0071A030[];
extern Vec3 D_0074E9C8;
void func_006F1C10(ActorF2 *a, s32 slot, Vec3 *pos);

/* The same as func_00676230, but the second timer ends at zero instead of below it. */
void func_00678430(ActorF2 *a) {
    s16 left;

    left = a->unkC - 1;
    a->unkC = left;
    if (left <= 0) {
        a->unkC = 0;
    }
    left = a->unkE - 1;
    a->unkE = left;
    if (left <= 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2 && a->unkC <= 0) {
        f2_func_00687AD0(a);
    }
}

/* Action handler of a drop: step 0 starts motion 1, step 1 plays it until frame 16 and step 2 lowers the actor by 5 a
   frame until it reaches the floor (0x170), then goes to action 4 step 1. */
void func_006F1910(ActorF2 *a) {
    f32 y;
    f32 lim;

    a->unk32 = 0xFF;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk115 |= 1;
        func_006F1F50(a, 1);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (!(a->unk1E4 < 16.0f)) {
            a->act[2]++;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        lim = a->unk170;
        y = a->pos[1] - 5.0f;
        a->pos[1] = y;
        if (y <= lim) {
            a->pos[1] = a->unk170;
            func_006F1CB0(a, 4, 1);
        }
        break;
    }
}

/* Action handler that brings the actor back: steps 0 and 1 play motion 2, step 2 fades it out by 8 a frame, and step 3
   puts it at D_0074E9C8 with full health, clears its set's flags and has func_006F1C10 pick its next action. Step 5
   hides it and goes on to step 3. */
void func_006F1AA0(ActorF2 *a) {
    Vec3 pos;
    u8 val;
    s32 slot;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_006F1F50(a, 2);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
        }
        break;
    case 2:
        if (a->unkCE4 < 8) {
            a->act[2]++;
            a->unkCE4 = 0;
            a->visible = 0;
            a->unkCE4 = 0xFF;
        } else {
            a->unkCE4 -= 8;
        }
        val = a->unkCE4;
        a->unkCE6 = val;
        a->unkCE5 = val;
        a->unkCE7 = val;
        break;
    case 3:
        pos = D_0074E9C8;
        a->visible = 1;
        slot = a->unkBB0;
        D_0071A030[slot].unk45 = 0;
        *(Vec3 *)a->pos = pos;
        a->unk540 = a->unk542;
        a->unk10 = 0;
        func_006F1C10(a, slot, &pos);
        break;
    case 5:
        a->act[2] = 3;
        a->visible = 0;
        func_006F1F50(a, 2);
        break;
    }
}
