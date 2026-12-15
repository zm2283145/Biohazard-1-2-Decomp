/* BOTH GAMES | game > enemies > g mutant > g_mutant_3.c */
/* G-Mutant (type 29): going on after a step, changing between its walks, and whether it may act. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern void *D_0023ACCC[];
extern void *D_0023ACD0[];
extern Vec4f **D_006F4CF4[];

#ifdef VERSION_F2
s32 is_session_submode_1_or_2();
#else
s32 is_session_submode_1_or_2(void);
#endif
s32 get_first_room_owner(u16 slot);
void func_006050D0(Thing *t);
void select_actor_state_five_pattern_and_random_route_hold(Thing *t);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);

/* Picks the next action, with its shadow and drawing values (unk1A8 to unk1BC) back to normal: action 5 when unkC30 is
   set, else action 1 with nothing remembered about the players. */
void func_00658520(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->unkC2E = 0;
    FIELD(t, u8, 0x115) |= 1;
    t->unk1A8 = D_0023ACCC[0];
    t->unk1D8 = D_0023ACD0[0];
    t->unkC70 = **D_006F4CF4[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    FIELD(t, u8, VER(0xD2B, 0xD43)) = 0;
    if (t->unkC30 != 0) {
        select_actor_state_five_pattern_and_random_route_hold(t);
        return;
    }
    func_006050D0(t);
    FIELD(t, u8, VER(0xD24, 0xD3C)) = 6;
    select_actor_state_one_pattern_with_health_weighted_rejection(t);
    FIELD(t, s16, VER(0xD12, 0xD2A)) = 1;
}

/* Brings the second motion layer over to the motion of the first. Returns 0 only while the second one has not ended. */
s32 func_006567C0(Thing *t, s32 motion) {
    if ((u16)t->layers[0].frame == (u16)t->layers[1].frame) {
        return 1;
    }
    if (!(t->layers[1].unk0 < FIELD(t, f32, 0x208))) {
        func_00658760(t, motion, 0, t->layers[0].unk0, 10.0f);
        return 1;
    }
    return 0;
}

/* Whether it may act: no news for the other players waiting (unkC36) and, online, our machine runs its room. */
s32 func_00655FD0(Thing *t) {
    s32 who;

    if ((u8)t->unkC36 != 0) {
        return 0;
    }
    if (is_session_submode_1_or_2() == 1) {
        who = get_first_room_owner(t->scenario);
        if (D_0048BF60.unk1D != who) {
            return 0;
        }
    }
    return 1;
}
