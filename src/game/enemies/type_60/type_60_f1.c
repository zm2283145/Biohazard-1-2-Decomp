/* FILE 1 ONLY | game > enemies > type 60 > type_60_f1.c */
/* Enemy type 60, not identified. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

extern void (*D_0023B394[2])(Thing *t);
extern u8 D_0023BF7C;

void spawn_effect54_with_local_vector(u8 *pos, Vec3 *v);
void construct_actor_surface_tagged_orange(Thing *t, f32 *pos);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void func_006CCC10(Thing *t, s32 a, s32 b);

/* Runs the function of its current step. */
void func_006CCA20(Thing *t) {
    D_0023B394[t->act[1]](t);
}

/* Starts effect 0x54, an orange light and one of two sounds where it stands; plays sound 0x6F after 10 frames and
   starts action 1 after 90. */
void func_006CCA40(Thing *t) {
    Vec3 v;
    s8 odd;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 90;
        FIELD(t, s16, 0xC) = 10;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        spawn_effect54_with_local_vector((u8 *)t->mtx, &v);
        construct_actor_surface_tagged_orange(t, t->pos);
        odd = random_number(1) & 1;
        request_bank1_sound_no_owner(t->pos, odd ? 0x19 : 0x18);
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->unkE = 0;
        }
        if (--FIELD(t, s16, 0xC) <= 0) {
            t->act[2]++;
            t->unkB1E = 0;
            t->parts[33] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x6F, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->parts[33] |= 1;
            func_006CCC10(t, 1, 0);
        }
        break;
    }
}

/* Empty function. */
void func_006CCBA0(void) {
}

/* Empty function. */
void func_006CCBB0(void) {
}

/* Reads its sub-step when it has a target (no effect on the game). */
/* match: the original's read of act[2] goes nowhere and only a volatile read keeps it. */
static void func_006CCC60(Thing *t) {
    if (t->target != NULL) {
        (void)*(volatile u8 *)&t->act[2];
    }
}

/* Sets how long action 1 step 0 waits: ten times byte 0xBAC, or 240 frames when that is 0. */
void func_006CCC80(Thing *t) {
    s32 delay;
    u8 action;

    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    action = t->act[0];
    switch (action) {
    case 1:
        switch (t->act[1]) {
        case 0:
            delay = t->unkBAC[0];
            if (delay != 0) {
                t->unkE = (u8)delay * 10;
            } else {
                t->unkE = 240 / D_0023BF7C;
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
    func_006CCC60(t);
}
