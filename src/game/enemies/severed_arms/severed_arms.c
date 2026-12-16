/* BOTH GAMES | game > enemies > severed arms > severed_arms.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "severed_arms.h"
#include "ver.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s16 func_00346C50(const f32 *a, const f32 *b);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 step);

typedef struct {
    u8 pad[0x10];
    s16 timer;
} TimerView;

/* Hides the actor, sets its flags and byte 0x32 to 0xFF, then runs the handler for its current phase. */
void tick_actor_6edec0_primary_one_secondary(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->visible = 0;
    D_0023B270[t->act[2]](t);
}

/* Moves to the next phase, sets a 30-frame wait and starts a random motion from 0 to 2. */
void func_006BB1C0(Thing *t) {
    t->act[2]++;
    FIELD(t, s16, 0x10) = 0x1E;
    func_006BBF30(t, random_number(1) % 3);
    activate_actor_animation_track_banks(t);
}

/* Plays a random sound on a timer and starts the actor's reaction when a target comes within 500 units. */
void tick_actor_6edec0_idle_timer_sound(Thing *t) {
    TimerView *v = (TimerView *)t;

    if (--v->timer <= 0) {
        v->timer = VER(0x1E, 0x96);
        request_spatial_actor_sound_bank12(t, random_number(1) % 2 + 0x32, 0);
    }
    if (Thing_PickTarget(t, 0xFA) != 0 && t->target != NULL && t->unkBD4 <= 500.0f) {
        func_006BBB60(t, 2, 0);
    }
}

/* Hides the actor, sets its flags and byte 0x32 to 0xFF, then runs the handler for its current phase. */
void tick_actor_6edec0_primary_one_states(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->visible = 0;
    D_0023B278[t->act[2]](t);
}

/* Moves to the next phase. */
void func_006BB330(Thing *t) {
    t->act[2]++;
}

/* Counts down the actor's wait and, once it is over and a target is within 500 units, puts the actor in action 2. */
void tick_actor_6edec0_delayed_near_link(Thing *t) {
    if (t->unkE <= 0) {
        t->unkE = 0;
        if (Thing_PickTarget(t, 0xFA) != 0 && t->target != NULL && t->unkBD4 <= 500.0f) {
            func_006BBB60(t, 2, 0);
        }
    } else {
        t->unkE--;
    }
}

/* Runs the handler for the actor's current substate when it has a target. */
void dispatch_actor_6edec0_primary_two_only(Thing *t) {
    if (t->target != NULL) {
        D_0023B248[t->act[1]](t);
    }
}

/* Runs the handler for the actor's current phase. */
void func_006BB400(Thing *t) {
    jtbl_006FFFB8[t->act[2]](t);
}

/* Moves to the next phase, shows the actor and starts its response. */
void func_006BB420(Thing *t) {
    t->act[2]++;
    t->visible = 1;
    t->unk32 = 0xFF;
    func_006BBF30(t, 9);
}

/* When the animation ends, moves to the next phase, clears the actor's link and stop bit and starts a random motion
   from 0 to 2. */
void func_006BB450(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkB1E = 0;
        t->parts[33] &= 0xFE;
        t->unkE = 0;
        func_006BBF30(t, random_number(1) % 3);
        activate_actor_animation_track_banks(t);
    }
}

/* Moves to the next phase, sets a one-second wait and sets the actor's stop bit. */
void begin_actor_6edec0_interaction_wait(Thing *t) {
    t->act[2]++;
    FIELD(t, s16, 0x10) = 0x3C / D_0023BF7C;
    t->parts[33] |= 1;
}

/* Plays the actor's entry motion to its end and starts the next one; an actor whose 0xB1E is 6 goes straight to step
   5. */
void tick_actor_6edec0_interaction_entry(Thing *t) {
    if (t->unkB1E == 6) {
        t->act[2] = 5;
        if (t->unkC39 != 0) {
            func_006BBF30(t, 5);
        } else {
            func_006BBF30(t, 8);
        }
        t->unk32 = 0xFF;
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 3;
        if (t->unkC39 != 0) {
            func_006BBF30(t, 4);
        } else {
            func_006BBF30(t, 7);
        }
        activate_actor_animation_track_banks(t);
    }
}

/* Starts the actor's motion by its link state and moves it on when its animation and wait end. */
void tick_actor_6edec0_interaction_repeat(Thing *t) {
    Thing *other = t->target;
    u8 link = t->unkB1E;

    if (link == 5) {
        t->act[2] = 5;
        if (t->unkC39 != 0) {
            func_006BBF30(t, 5);
        } else {
            func_006BBF30(t, 8);
        }
        t->unk32 = 0xFF;
        return;
    }
    if (link == 4 || link == 6) {
        t->act[2] = 5;
        if (t->unkC39 != 0) {
            func_006BBF30(t, 5);
        } else {
            func_006BBF30(t, 8);
        }
        t->unk32 = 0xFF;
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->unkE <= 0) {
            t->act[2] = 5;
            other->unkB1E = 0x63;
        }
    }
}

/* Sets bit 4 of byte 0x45 of the actor's enemy set and runs the handler for its current substate. */
void func_006BB970(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_0023B250[t->act[1]](t);
}

/* Starts motion 0xA and a flag, then moves the actor to action 4 or action 1 by a flag in its record when the
   animation ends. */
void func_006BB9C0(Thing *t) {
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006BBF30(t, 0xA);
        t->parts[33] |= 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (D_0071A030[t->set].unk45 & 1) {
                func_006BBB60(t, 4, 0);
            } else {
                func_006BBB60(t, 1, 1);
            }
        }
        break;
    }
}

/* Runs the handler for the actor's current substate. */
void func_006BBAA0(Thing *t) {
    D_0023B254[t->act[1]](t);
}

/* Hides the actor and puts 0xFF in its byte 0x32. */
void func_006BBAC0(Thing *t) {
    t->visible = 0;
    t->unk32 = 0xFF;
}

/* Runs the handler for the actor's current substate. */
void func_006BBAD0(Thing *t) {
    D_0023B258[t->act[1]](t);
}

/* Hides the actor and starts motion 0, then puts it in action 1. */
void func_006BBAF0(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        func_006BBF30(t, 0);
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
}

/* Resolves hit damage on the severed arms, interrupts any active grab, plays a hit sound, and starts the reaction or
   knockdown. */
s32 SeveredArms_TakeHit(Thing *t, s32 unused) {
    DrawObjFull *attacker;
    u8 death;

    attacker = Thing_GetHeldObject(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (attacker != NULL && (attacker->type == 0 || attacker->type == 1)) {
            ((Thing *)attacker)->grabAnswer = 6;
        }
    }
    if (attacker != NULL) {
        t->hitWhere = (((func_00346C50(t->pos, attacker->pos) - t->rot[1]) & 0xFFFFU) + 0x4000 & 0xFFFFU) >> 15;
    } else {
        t->hitWhere = 0;
    }
    D_006F74F0[t->hitKind](t, 0x3B);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(attacker);
    }
    death = apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, attacker, 1000);
    if (death == 2) {
        death = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    request_spatial_actor_sound_bank12(t, (s32)random_number(1) % 2 + 48, 0);
    if (t->act[0] == 2) {
        t->contactFlags |= 1;
        switch (t->act[1]) {
        case 1:
            if (t->act[2] < 5) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                    t->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                if (death) {
                    enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate(t);
                } else {
                    enter_actor_6edec0_primary_three_and_classify_byte140_candidate(t);
                }
            } else if (death) {
                enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate(t);
            } else {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(
                    D_0023B260, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
            }
            break;
        default:
            if (death) {
                enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate(t);
            } else {
                enter_actor_6edec0_primary_three_and_classify_byte140_candidate(t);
            }
            break;
        }
    } else if (t->act[0] == 3) {
        initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(
            D_0023B260, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
    } else if (t->act[0] == 4) {
        initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(
            D_0023B260, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
    } else if (death) {
        enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate(t);
    } else {
        enter_actor_6edec0_primary_three_and_classify_byte140_candidate(t);
    }
    if (death == 1) {
        refresh_actor_control_and_store_explicit_substate_candidate(t, 0);
        D_0071A075[t->set * 0x60] = 1;
    }
    return 1;
}
