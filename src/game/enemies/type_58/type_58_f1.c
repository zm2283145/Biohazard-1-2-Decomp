/* FILE 1 ONLY | game > enemies > type 58 > type_58_f1.c */
/* Enemy type 58, not identified: a thing in the room that a weapon can destroy.
 *
 * t->unk4 is its variant, 0 to 3 (the functions of 3 do nothing). t->act[0] is its action: 0 setting up
 * (func_006A4F80), 1 whole, 2 being destroyed and 3 destroyed; each has a function per variant. t->act[2] is
 * where in the action it is.
 * Variant 1 is never visible itself: the room's object models 0 and 1 stand for it whole and destroyed. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

extern void (*D_006FE370[])(Thing *);   /* its actions */
extern void (*D_006FE390[])(Thing *);   /* whole, by variant */
extern void (*D_006FE3A0[])(Thing *);   /* hit, by variant */
extern u32 D_006E5940[][17];            /* per kind of weapon: [0] its flags */
extern u8 D_00470930[];
extern void (*jtbl_006FE3B0[])(Thing *t);
extern void (*jtbl_006FE3C0[])(Thing *t);
extern Vec3 D_006FE4A8;
extern u8 D_006E0751[];
extern u8 D_0030659C[];

void enqueue_work_pointer_with_tags2_7(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);
u8 resolve_resource_byte_id_table32(s32 n);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void spawn_scaled_effect_by_table(f32 scale, Vec3 *pos, s32 a);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);

/* Its frame: runs the function of its current action and queues it for this frame's later work, unless it has no
   shadow or no health left. */
void update_actor_6d75d0_response_state(Thing *t) {
    t->unk54A = 0x13;
    t->unkBA5 = 1;
    D_006FE370[t->act[0]](t);
    if (t->unk1A8 == NULL) {
        t->unk54A |= 4;
    }
    if (t->hp <= 0) {
        t->unk54A |= 4;
    }
    enqueue_work_pointer_with_tags2_7(t);
}

/* Sets variant 0 up: visible, without a shadow, and back 60, 60, 90 or 120 seconds after it is destroyed, by the
   difficulty. */
void initialize_actor_6d75d0_variant_zero(Thing *t) {
    t->visible = 1;
    t->shadow = 0;
    switch (D_0048C01A[0]) {
    case 0:
        t->unkBAC[0] = 60;
        break;
    case 1:
        t->unkBAC[0] = 60;
        break;
    case 2:
        t->unkBAC[0] = 90;
        break;
    case 3:
        t->unkBAC[0] = 120;
        break;
    }
}

/* Sets variant 1 up: hidden, with event flag 0x2D and its two room objects not looked up yet. */
void initialize_actor_6d75d0_variant_one(Thing *t) {
    t->visible = 0;
    t->shadow = 0;
    t->unkBAC[9] = 0x2D;
    t->unkBAC[4] = 0xFF;
    t->unkBAC[5] = 0xFF;
}

/* Sets variant 2 up: visible, without a shadow, with event flag 0x2C. */
void initialize_actor_6d75d0_variant_two_flag(Thing *t) {
    t->visible = 1;
    t->shadow = 0;
    t->unkBAC[9] = 0x2C;
}

/* Action 1, whole: runs its variant's function, and the one for a hit when it was hit; without health left it starts
   action 2. */
void tick_actor_6d75d0_active_variant(Thing *t) {
    t->unk32 = 0;
    D_006FE390[t->unk4](t);
    if (t->unk13F != 0) {
        D_006FE3A0[t->unk4](t);
    }
    if (t->hp <= 0) {
        t->act[0] = 2;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
    }
}

/* Variant 1, whole: looks up the room's object models 0 and 1 once, then keeps the first at 1 and the second at 0 in
   D_00470930. */
void tick_actor_6d75d0_active_resource_pair_visibility_candidate(Thing *t) {
    /* match: a one-case switch; an if gives two instructions fewer */
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBAC[4] = resolve_resource_byte_id_table32(0);
        t->unkBAC[5] = resolve_resource_byte_id_table32(1);
        break;
    }
    if (t->unkBAC[4] != 0xFF) {
        D_00470930[t->unkBAC[4]] = 1;
    }
    if (t->unkBAC[5] != 0xFF) {
        D_00470930[t->unkBAC[5]] = 0;
    }
}

/* Answers a hit: a weapon (0x142) with flag 0x10 that does any damage (0x138) destroys it, and the others are told. */
void admit_actor_6d75d0_resource_flag10(Thing *t) {
    u8 k;

    if (FIELD(t, s32, 0x138) > 0) {
        k = t->parts2[2];
        if (k < 0x3F && (D_006E5940[k][0] & 0x10)) {
            t->hp = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        }
    }
}

/* Action 2, being destroyed: runs its variant's function. */
void dispatch_actor_6d75d0_response(Thing *t) {
    t->unk32 = 0xFF;
    jtbl_006FE3B0[t->unk4](t);
}

/* Variant 0, being destroyed: an effect and the sound of byte 0xBAD, then action 3 once the sound's time is over
   (half as many frames when D_0030659C is set). */
void func_006A5360(Thing *t) {
    Vec3 v;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->visible = 1;
        v = D_006FE4A8;
        func_003404F0(&v, &v, (Vec3 *)t->pos);
        spawn_scaled_effect_by_table(1.0f, &v, 0);
        if (t->unkBAC[1] > 0) {
            t->parts[33] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, t->unkBAC[1], 1);
            t->unkE = D_006E0751[t->unkBAC[1] << 5];
            if (D_0030659C[0] != 0) {
                t->unkE /= 2;
            }
        } else {
            t->unkE = 0;
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            t->act[0] = 3;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
            t->parts[33] |= 1;
        }
        break;
    }
}

/* Action 3, destroyed: runs its variant's function. */
void dispatch_actor_6d75d0_recovery(Thing *t) {
    t->unk32 = 0xFF;
    jtbl_006FE3C0[t->unk4](t);
}

/* Variant 0, destroyed: gets its health back after the seconds of byte 0xBAC, tells the others and goes back to
   action 1; with 0 seconds it stays destroyed. */
void func_006A5840(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->hp = 0;
        if (t->unkBAC[0] > 0) {
            t->act[2] = 1;
            t->unkE = t->unkBAC[0] * (D_0030659C[0] ? 30 : 60);
        } else {
            t->act[2] = 2;
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            t->hp = t->maxHp;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        }
        if (t->hp > 0) {
            t->act[0] = 1;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
        }
        break;
    }
}

/* Variant 1, destroyed: hidden without health; keeps the room's object model 0 at 0 and model 1 at 1 in D_00470930. */
void tick_actor_6d75d0_variant_one_terminal_resource_pair_candidate(Thing *t) {
    /* match: a one-case switch; an if gives two instructions fewer */
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->hp = 0;
        t->unkBAC[4] = resolve_resource_byte_id_table32(0);
        t->unkBAC[5] = resolve_resource_byte_id_table32(1);
        break;
    }
    if (t->unkBAC[4] != 0xFF) {
        D_00470930[t->unkBAC[4]] = 0;
    }
    if (t->unkBAC[5] != 0xFF) {
        D_00470930[t->unkBAC[5]] = 1;
    }
}

/* Variant 2, destroyed: hidden without health. */
void tick_actor_6d75d0_variant_two_terminal(Thing *t) {
    /* match: a one-case switch gives the original's branch over the return; an if does not. */
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->hp = 0;
        break;
    }
}

/* For the variants that have nothing to do in an action. */
void actor_6d75d0_variant_callback_original(Thing *t) {
}
