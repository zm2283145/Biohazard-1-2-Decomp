/* BOTH GAMES | game > enemies > severed arms > severed_arms.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "thing.h"
#include "ver.h"

extern void (*D_0023B270[2])(Thing *t);
extern void (*D_0023B278[2])(Thing *t);
extern void (*D_0023B254[2])(Thing *t);
extern void (*D_0023B258[2])(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void func_006BBF30(Thing *t, s32 motion);
u16 random_number(s32 n);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 Thing_PickTarget(Thing *t, s32 range);

typedef struct {
    u8 pad[0x10];
    s16 timer;
} TimerView;

void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
void func_006BBB60(Thing *t, s32 a, s32 b);

extern u8 D_0023BF7C;
/* match: declared with 2 entries (8 bytes) so that it is addressed through gp, as in the original; its real length is
   not known. */
extern void (*D_0023B248[2])(Thing *);
extern void (*jtbl_006FFFB8[])(Thing *t);

extern EnemySet D_0071A030[];
extern void (*D_0023B250[2])(Thing *);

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
