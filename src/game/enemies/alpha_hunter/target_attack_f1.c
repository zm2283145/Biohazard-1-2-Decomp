// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > alpha hunter > target_attack_f1.c */
/* Alpha Hunter (type 22): selecting an attack step when in range of its target. */

#include "alpha_hunter.h"

/* Checks whether the hunter owns the room and can attack its target, choosing a close slash (fatal when the target is
   at a quarter health or below), a mid-range cooldown slash, a 200-range low-health slash, or a forward pounce. */
s32 AlphaHunter_TryStartAttack(Thing *t) {
    HunterTarget *p = (HunterTarget *)t->target;
    HunterStepSet steps = D_0023AB4C;

    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        return 0;
    }
    if (p == NULL) {
        return 0;
    }
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
        return 0;
    }
    if ((p->statusFlags & 0x02000178) || p->act[0] == 5) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if (t->unkBD4 <= 100.0f) {
        if (p->hp <= p->maxHp / 4) {
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 2, 0);
        } else {
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 2, 5);
        }
        func_005E3A90(t);
        func_005E3AF0(t, 0);
        return 1;
    }
    if (D_0023BEC0->midCooldown <= 0 && t->unkBD4 <= 150.0f) {
        D_0023BEC0->midCooldown = 180 / D_0023BF7C;
        if (p->equipKind == 0 || p->equipKind == 0x80) {
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 2, 3);
        } else {
            random_number(1);
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 2, steps.v[random_number(1) & 3]);
        }
        func_005E3A90(t);
        func_005E3AF0(t, 0);
        return 1;
    }
    if (D_0023BEC0->wideCooldown <= 0 && (t->hp <= t->maxHp / 3 || p->hp <= p->maxHp / 4) && t->unkBD4 <= 200.0f) {
        D_0023BEC0->wideCooldown = 300 / D_0023BF7C;
        save_actor_60f710_state_transition_and_select_event_code_candidate(t, 2, 2);
        func_005E3A90(t);
        func_005E3AF0(t, 0);
        return 1;
    }
    if (D_00306590.scenario != 0x23 || D_00306590.unk1C != 0x18) {
        if (!(t->unkBD8 >= 0x1000 || t->unkBD8 <= -0x1000)) {
            if (t->act[0] == 1 && t->act[1] == 4) {
                if (t->unkE <= 240 / D_0023BF7C) {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 2, 4);
                    func_005E3A90(t);
                    func_005E3AF0(t, 0);
                    return 1;
                }
            } else if (t->unkBE8[0] == 3 && t->unkBE8[1] == 0 && !(t->unkBD4 < 150.0f)) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 2, 4);
                func_005E3A90(t);
                func_005E3AF0(t, 0);
                return 1;
            }
        }
    }
    return 0;
}
