/* FILE 1 ONLY | game > enemies > type 60 > type_60_f1.c */
/* Enemy type 60, not identified. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

extern void (*D_0023B394[2])(Thing *t);
extern u8 gFrameStep;

void Effect_Spawn54AtOffset(u8 *pos, Vec3 *v);
void construct_actor_surface_tagged_orange(Thing *t, f32 *pos);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void Enemy60_StartAction(Thing *t, s32 a, s32 b);

/* Runs the function of its current step.
   File 1 only. */
void Enemy60_RunStep(Thing *t) {
    D_0023B394[t->act[1]](t);
}

/* Starts effect 0x54, an orange light and one of two sounds where it stands; after 10 frames attaches a contact
   descriptor (the step clears and sets hit bit 0 around it, so this is an attack window as well as an appearance) and
   starts action 1 after 90.
   File 1 only. */
void Enemy60_AppearStep(Thing *t) {
    Vec3 v;
    s8 odd;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 90;
        t->timer0 = 10;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        Effect_Spawn54AtOffset((u8 *)t->mtx, &v);
        construct_actor_surface_tagged_orange(t, t->pos);
        odd = random_number(1) & 1;
        request_bank1_sound_no_owner(t->pos, odd ? 0x19 : 0x18);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->timer1 = 0;
        }
        if (--t->timer0 <= 0) {
            t->act[2]++;
            t->grabAnswer = 0;
            t->parts[33] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x6F, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->parts[33] |= 1;
            Enemy60_StartAction(t, 1, 0);
        }
        break;
    }
}

/* Empty function.
   File 1 only. */
void Enemy60_UnusedActionThree(void) {
}

/* Empty function.
   File 1 only. */
void Enemy60_UnusedActionFour(void) {
}

/* Reads its sub-step when it has a target (no effect on the game).
   File 1 only. */
/* match: the original's read of act[2] goes nowhere and only a volatile read keeps it.
   File 1 only. */
static void Enemy60_UnusedStepRead(Thing *t) {
    if (t->target != NULL) {
        (void)*(volatile u8 *)&t->act[2];
    }
}

/* Sets how long action 1 step 0 waits: ten times a count held in the enemy, or 240 frames when that is 0.
   File 1 only. */
void Enemy60_SetStepTimers(Thing *t) {
    s32 delay;
    u8 action;

    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    action = t->act[0];
    switch (action) {
    case 1:
        switch (t->act[1]) {
        case 0:
            delay = t->params[0];
            if (delay != 0) {
                t->timer1 = (u8)delay * 10;
            } else {
                t->timer1 = 240 / gFrameStep;
            }
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    Enemy60_UnusedStepRead(t);
}
