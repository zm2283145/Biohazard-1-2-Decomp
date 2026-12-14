/* GAME.BIN (File 1 only): room grid object (D_00395720) requests and two script position tests (run 11) */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* One of the room's grid objects (0x3C bytes each, 32 of them). */
typedef struct {
    s8 used;            /* 0x00 */
    u8 room;            /* 0x01 */
    u8 pad2[0x1A - 2];
    u8 sides;           /* 0x1A: which sides it is reached from */
    u8 unk1B;
    s8 push;            /* 0x1C: how long it has been pushed */
    u8 move;            /* 0x1D: the way it is pushed */
    u8 unk1E;           /* 0x1E: the way it is claimed from the second input */
    u8 pad1F[0x24 - 0x1F];
    s32 flags;          /* 0x24 */
    void *obj;          /* 0x28: its thing */
    u8 pad2C[0x3C - 0x2C];
} GridObj3C;

extern GridObj3C D_00395720[];
extern Vec3 D_006FB6B8;
extern u16 D_0048AFEC[];
extern u32 D_0048AD90[];

s32 is_session_submode_1_or_2(void);
s32 test_near_script_position(Thing *t);
f32 Char_GetDistance(Thing *o, f32 *pos);
void queue_actor_control_publication_mode_candidate(Thing *t, u8 kind);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Thing *t, u8 kind);

/* Claims the object's secondary direction for the heading angle when the session mode allows it and the object is
   free (neither flag 0x10 nor 0x20): returns 1 when the claim is held. */
s8 claim_room_grid_object_secondary_direction_when_input_gate_allows_candidate(u8 id, u16 angle) {
    GridObj3C *o;
    s8 r;
    u8 m;

    r = 0;
    if (is_session_submode_1_or_2() == 0) {
        return 0;
    }
    o = &D_00395720[id & 0x1F];
    if (o->used == 0) {
        return 0;
    }
    if (o->flags & 0x30) {
        return 0;
    }
    m = (1 << (((s32)angle + 0x2000) / 0x4000 & 3)) & o->sides;
    if (m != 0) {
        if (o->unk1E == 0) {
            o->unk1E = m;
            r = 1;
        }
        if (o->unk1E == m) {
            r = 1;
        }
    }
    return r;
}

/* Counts one more frame of a push on the object's primary direction for the heading angle (quarter turns, rounded),
   latching the direction on the first frame. */
void accumulate_room_grid_object_primary_direction_request_candidate(u8 id, u16 angle) {
    GridObj3C *o;
    u8 m;

    o = &D_00395720[id & 0x1F];
    if (o == NULL || o->used == 0) {
        return;
    }
    m = (1 << (((s32)angle + 0x2000) / 0x4000 & 3)) & o->sides;
    if (o->move == 0) {
        o->move = m;
    }
    if (o->move == m) {
        o->push++;
    }
}

/* Lets the object's push count run down by one frame; when it reaches zero (or flag 2 is set) clears flag 2 and the
   latched direction. */
void decay_room_grid_object_request_and_clear_transition_direction_candidate(u8 id) {
    GridObj3C *o;

    o = &D_00395720[id & 0x1F];
    if (o == NULL || o->used == 0) {
        return;
    }
    if (o->push > 0) {
        o->push--;
    }
    if ((o->flags & 2) || o->push == 0) {
        o->flags &= ~2;
        o->move = 0;
    }
}

/* 1 when the script position test passes, or when bit 3 of D_0048AD90 is set and bit 17 is clear. */
s32 test_script_position_or_global_flag8_without_flag20000_candidate(Thing *t) {
    u32 v;

    if (test_near_script_position(t) != 0) {
        return 1;
    }
    v = D_0048AD90[0];
    if ((v & 8) && !(v & 0x20000)) {
        return 1;
    }
    return 0;
}

/* Within 250 units of the fixed script position: queues the publication mode and finishes; otherwise, unless bit 3 of
   D_0048AFEC is set, publishes the actor transition. */
s32 complete_script_phase_near_fixed_position_or_publish_when_bit8_clear_candidate(Thing *t) {
    Vec3 p = D_006FB6B8;

    if (250.0f > Char_GetDistance(t, (f32 *)&p)) {
        queue_actor_control_publication_mode_candidate(t, 1);
        return 1;
    }
    if (!(D_0048AFEC[0] & 8)) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(t, 1);
        return 1;
    }
    return 0;
}
