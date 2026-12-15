/* FILE 1 ONLY | game > not sorted yet > func_005E30B0_f1.c */
/* GAME.BIN: the players' action states that play set motions (at doors, at room objects, with the weapon in hand, when
   hit), an enemy's motion variants, item slots and two game state steps. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

/* The halfword at 0x3E of an enemy set.
   match: at its own symbol; as a cast of EnemySet's bytes the offset goes into the store instead of the address. */
typedef struct {
    s16 v;
    u8 pad2[0x5E];
} EnemySetHalf3E;
extern EnemySet D_0071A030[];
extern EnemySetHalf3E D_0071A06E[];
void activate_actor_animation_track_banks(DrawObjFull *o);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(Thing *t, s32 a);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* On its first step resets an enemy with its first motion: white, on the route node nearest to it, its enemy set's
   bytes set again, the others told; then starts action 7 step 3. */
/* match: `switch (act[2]) { default: return; case 0: ... }` gives the original's early-return layout (branch over a
   jump with the epilogue load in its delay slot). */
void func_005E30B0(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->visible = 0;
        D_0071A030[t->set].unk23[1] = D_0071A030[t->set].unk43[0];
        D_0071A06E[t->set].v = D_0071A030[t->set].unk41 % 8;
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
        Nav_GetNodePos(t->unkC44, flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->act[0] = 7;
        t->act[1] = 3;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
}
