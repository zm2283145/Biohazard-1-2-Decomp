/* FILE 1 ONLY | game > other characters > scripted jobs > scripted_jobs_f1.c */
/* Scripted jobs of computer-run characters. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"

extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;
extern Vec3 D_006FB6B8;
extern u16 D_0048AFEC[];
extern u32 gEventFlags[];
s32 test_near_script_position(Thing *t);
f32 Char_GetDistance(Thing *o, f32 *pos);
void queue_actor_control_publication_mode_candidate(Thing *t, u8 kind);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Thing *t, u8 kind);
void Npc_FollowPlayer(Npc *n);

extern Vec3 D_006FB678;
typedef struct {
    Vec3 v[3];
} Pos3;
typedef struct {
    u8 pad[CHR(0xFB7)];
    u8 held;
    s8 heldB;
} HeldView;
void Npc_WalkTo(Thing *t, f32 *pos);

/* The fields of an actor that runs a scripted motion. */
typedef struct {
    u8 pad0[CHR(0xBA0)];
    s32 bits; /* 0xBA0: 0x80000 holds the actor's mode */
    u8 padBA4[CHR(0xFB7) - CHR(0xBA4)];
    u8 mode; /* 0xFB7 */
    s8 step; /* 0xFB8: the mode's own step */
    u8 padFB9[0xFCC - 0xFB9];
    s8 pending; /* 0xFCC: back to 0 once the publication is done */
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase; /* 0xFD2 */
    u8 padFD3[0xFF4 - 0xFD3];
    u16 yaw; /* 0xFF4 */
} MotionView;

Pos3 D_006FB690 = {
    { { 9510.0f, 500.0f, 12880.0f }, { 8280.0f, 500.0f, 13110.0f }, { 8410.0f, 900.0f, 13410.0f } },
};

/* Unless the actor is held, moves it to a mode (restarting its actions if the mode changes) and shows it.
   File 1 only. */
static inline void SetActorMode(Thing *t, MotionView *v, u8 mode) {
    if (!(v->bits & 0x80000)) {
        if (v->mode != mode) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->step = 0;
        }
        v->mode = mode;
        t->visible = 1;
    }
}

/* Tells whether an active player of kind 1 is in the same room as the actor and has none of the flags 0x1F0.
   File 1 only. */
s32 test_active_roster_record_id_one_in_same_room_without_ba0_1f0_candidate(Thing *t) {
    DrawObjFull *r;
    u32 i;

    r = gPlayers;
    for (i = 0; i < D_0023BE14; i++, r++) {
        if (r->active != 0 && r->character == 1 && r->room == t->scenario && !(r->status & 0x1F0)) {
            return 1;
        }
    }
    return 0;
}

/* 1 when the script position test passes, or when bit 3 of gEventFlags is set and bit 17 is clear.
   File 1 only. */
s32 test_script_position_or_global_flag8_without_flag20000_candidate(Thing *t) {
    u32 v;

    if (test_near_script_position(t) != 0) {
        return 1;
    }
    v = gEventFlags[0];
    if ((v & 8) && !(v & 0x20000)) {
        return 1;
    }
    return 0;
}

/* Tells whether the NPC's byte at 0xFCC is zero.
   File 1 only. */
s32 test_actor_signed_fcc_equals_zero(Npc *n) {
    /* match: `!(x != 0)` gives the original's sltu/xori; `x == 0` gives sltiu. */
    return !(FIELD(n, s8, CHR(0xFCC)) != 0);
}

/* Tells whether the actor is within 100 units of the fixed script position or script flag bit 3 is clear.
   File 1 only. */
s32 test_near_script_position(Thing *t) {
    Vec3 p = D_006FB678;

    /* match: 100.0f on the left; the other order compiles to c.lt, the original has c.le. */
    if (100.0f > Char_GetDistance(t, &p.x) || !(D_0048AFEC[0] & 8)) {
        return 1;
    }
    return 0;
}

/* Walks the actor to the idx-th of three fixed script positions (D_006FB690), kept as its goal at 0x1124; unless flag
   0x80000 is set it also shows the actor and, when its way changes to 1, clears its action.
   File 1 only. */
void steer_actor_toward_indexed_fixed_script_position_candidate(Thing *t, s32 idx) {
    Pos3 p = D_006FB690;
    HeldView *v = (HeldView *)t;

    FIELD(t, f32, CHR(0x1124)) = p.v[idx].x;
    FIELD(t, f32, CHR(0x1128)) = p.v[idx].y;
    FIELD(t, f32, CHR(0x112C)) = p.v[idx].z;
    Npc_WalkTo(t, &p.v[idx].x);
    if (!(FIELD(t, s32, CHR(0xBA0)) & 0x80000)) {
        if (v->held != 1) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->heldB = 0;
        }
        v->held = 1;
        t->visible = 1;
    }
}

/* Starts an actor's scripted motion: turns it as the kind says, puts it in mode 0xD and queues the publication; once
   the publication is done it puts the actor back to idle.
   File 1 only. */
void start_scripted_motion(Thing *t, s32 kind) {
    MotionView *v = (MotionView *)t;

    switch (v->phase) {
    case 0:
        if (kind == 0) {
            v->yaw = 0;
        } else if (kind == 1) {
            v->yaw = 0x4000;
        } else if (kind == 2) {
            v->yaw = 0x9000;
        }
        v->pending = 1;
        SetActorMode(t, v, 0xD);
        queue_actor_control_publication_mode_candidate(t, 1);
        v->phase = 1;
        /* fall through */
    case 1:
        if (v->pending == 0) {
            SetActorMode(t, v, 0);
        }
    }
}

/* Within 250 units of the fixed script position: queues the publication mode and finishes; otherwise, unless bit 3 of
   D_0048AFEC is set, publishes the actor transition.
   File 1 only. */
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

/* Calls Npc_FollowPlayer with its arguments.
   File 1 only. */
void tail_follow_script_roster_target_6bcba0(Npc *n) {
    Npc_FollowPlayer(n);
}

Vec3 D_006FB678 = { 9180.0f, 500.0f, 13060.0f };
Vec3 D_006FB6B8 = { 8390.0f, 500.0f, 13020.0f };
