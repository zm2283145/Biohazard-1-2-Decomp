// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > common update > common_update_7_f2.c */
/* GAME.BIN (File 2): how an enemy picks a target and primes its score-hold timers. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "enemy.h"

extern u8 D_0071A075[];
extern u8 D_00737A90[];
extern DrawObjFull D_00476DD0[];
extern Npc D_003E8230[];
extern u8 D_0023BF7C;

u8 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s16 random_number(s32 n);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
void func_006050D0(Thing *t);

/* An enemy without a target takes the candidate it remembers (0x11C), with a chance of `chance` in 32, when the two are
   in the same room and the candidate is in play: sets the enemy set's target flag and starts the hold timers against
   it. Returns 1 when it did. Nothing happens while unkB9C is 1 or another machine owns the room. */
s32 bind_cached_target(Thing *t, s32 chance) {
    DrawObjFull *c;
    u8 set;

    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        return 0;
    }
    if (t->unkC94 & 0x20) {
        return 0;
    }
    if (t->unkB9C == 1) {
        return 0;
    }
    if (((u16)random_number(1) & 0x1F) >= (u8)chance) {
        return 0;
    }
    c = FIELD(t, DrawObjFull *, 0x11C);
    if (c->unk1E2 != t->scenario) {
        return 0;
    }
    if (c->type != 0 && c->type != 1) {
        return 0;
    }
    if (c->active == 0) {
        return 0;
    }
    if (Char_IsOutOfGame(c, 0) != 0) {
        return 0;
    }
    if (test_actor_category_two_substate_forty_one_candidate(c) != 0) {
        return 0;
    }
    if (c->unkBA0 & 8) {
        return 0;
    }
    if (!(c->unkCE8 & 0xFF000000)) {
        return 0;
    }
    t->target = c;
    t->unkC94 |= 0x20;
    set = t->set;
    D_0071A075[set * 0x60] |= 0x20;
    func_006050D0(t);
    t->unkC26 = c->kind;
    if (c->type == 0) {
        t->target = &D_00476DD0[c->unk6];
        t->unkC25 = 0;
    } else {
        t->target = &D_003E8230[c->unk6];
        t->unkC25 = 1;
    }
    t->unkBF8[(u8)t->unkC25][t->unkC26] = 0x1FFF;
    t->unkC30 = (s16)D_00737A90[t->kind] * (s16)(60 / D_0023BF7C);
    FIELD(t, s16, 0xC50) = 300 / D_0023BF7C;
    return 1;
}
