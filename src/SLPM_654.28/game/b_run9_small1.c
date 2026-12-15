/* GAME.BIN (File 1 only): small actor, UI and helper functions from 0x6511E0 to 0x6D2B30, run 9 */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern s16 D_0023BDFC;
extern Thing *D_0023BE00;
extern Thing *D_0023BE04;
extern Thing *D_00386BA0[];
s16 func_00346C50(const f32 *a, const f32 *b);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
extern u8 D_0023BF7C;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 id);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 model);
typedef struct {
    u8 pad0[0xAD0];
    u8 link;
} LinkViewX;
extern f32 D_0023B088[2];
extern s16 D_0023B080[4];
typedef struct {
    u8 pad0[0xD44];
    s16 timer;
} BounceView;
extern u8 *D_0023BFBC;
extern s8 D_00723F98[];
u8 *ItemSlot_GetInfo(u8 id, void *base);
typedef struct {
    u8 v[0x60];
} Rec60;
extern Rec60 D_0071A030[];
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s32 scen);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(Thing *t, void *b, s32 c, s16 d);
u16 func_001ADEF0(s32 n);
void func_006C4410(void);
void func_006050D0(Thing *t);
void PlayerFlag_Put(s32 flag, s32 a, s32 b);
extern u8 D_0023B3B0[8];
extern u8 D_0023B3B1[8];
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(f32 a, s32 b, s32 c, s8 d);
typedef struct {
    u8 pad0[0xD6D];
    u8 mode;
    s8 timer;
} CamView;

/* Takes one thing out of the room's thing list, queues it in D_00386BA0 (up to 10) and clears its 0x1170 bytes,
   keeping its kind. Returns 0 when the queue is full. */
s32 func_006511E0(Thing *t) {
    u8 kind;

    if (D_0023BDFC == 0xA) {
        return 0;
    }
    kind = t->kind;
    D_00386BA0[D_0023BDFC] = t;
    D_0023BDFC++;
    if (D_0023BE04 == t) {
        if (t->next == NULL) {
            D_0023BE00 = NULL;
            D_0023BE04 = NULL;
        } else {
            t->next->prev = NULL;
            D_0023BE04 = t->next;
        }
        memset(t, 0, 0x1170);
        t->kind = kind;
        return 1;
    } else if (D_0023BE00 == t) {
        if (t->prev == NULL) {
            D_0023BE00 = NULL;
            D_0023BE04 = NULL;
        } else {
            t->prev->next = NULL;
            D_0023BE00 = t->prev;
        }
        memset(t, 0, 0x1170);
        t->kind = kind;
        return 1;
    } else {
        t->prev->next = t->next;
        t->next->prev = t->prev;
        memset(t, 0, 0x1170);
        t->kind = kind;
        return 1;
    }
}

/* Wait tick of a scene-interaction actor: runs its animation and, by the scene slot's interaction status, starts
   the matching reaction sequence (act[2] 3 or 5). */
void func_00674260(Thing *t) {
    t->unk54A = 0xC;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(FIELD(t, u8, 0xAD0))) {
    case 1:
    case 6:
        t->act[2] = 3;
        FIELD(t, u8, 0xD7A) = 1;
        t->unkE = 0x78 / D_0023BF7C;
        t->unk32 = 0xFF;
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, ((LinkViewX *)t)->link);
        break;
    case 4:
        t->act[2] = 5;
        FIELD(t, u8, 0xD7A) = 1;
        t->unkE = 0x1E;
        t->unk32 = 0xFF;
        select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 5:
        break;
    }
}

/* Returns v. */
static inline f32 F32Val(f32 v) {
    return v;
}

extern Vec3 D_006FC1F8;
extern f32 D_00239E18;
f32 func_00341860(f32 x);
s16 S16_ClampAbs(s16 v, s16 limit);
void flvecRotY(f32 angle, f32 *dst, f32 *src);

/* Turns the actor's heading speed toward the target when it is far enough away and the angle is large, then moves
   it horizontally along the heading. */
void advance_actor_6c_horizontal_heading_parameter_toward_target_candidate(Thing *t, s16 ang, Vec3 *target) {
    Vec3 off;
    f32 dx = target->x - t->pos[0];
    f32 dz = target->z - t->pos[2];
    f32 dist = func_00341860(dx * dx + dz * dz);
    f32 lim = (f32)(t->unkBAC[0] * 10);

    if (lim < 50.0f) {
        lim = 50.0f;
    }
    if (!(dist < lim) && (ang >= 0x38F || ang < -0x38E)) {
        t->unk9A += S16_ClampAbs(ang, 0x3D7);
    }
    off = D_006FC1F8;
    flvecRotY(D_00239E18 * (f32)(s32)(u16)t->unk9A / 65536.0f, &off.x, &D_006FC1F8.x);
    t->pos[0] += off.x;
    t->pos[2] += off.z;
}

/* Bounce motion (+0xD3C velocity, +0xD40 acceleration, +0xD44 timer): mode 0 starts it from the tables D_0023B088
   and D_0023B080, other modes fall under it, rest on the floor and flip the acceleration when the timer ends. */
void func_006998C0(Thing *t, s8 mode, s8 idx) {
    f32 vel;
    BounceView *b = (BounceView *)t;

    if (mode == 0) {
        FIELD(t, f32, 0xD3C) = 0.0f;
        FIELD(t, f32, 0xD40) = D_0023B088[idx];
        b->timer = D_0023B080[idx] / 2;
        return;
    }
    /* match: F32Val makes the D40 load come first, as in the original */
    vel = FIELD(t, f32, 0xD3C) + F32Val(FIELD(t, f32, 0xD40));
    FIELD(t, f32, 0xD3C) = vel;
    t->pos[1] += vel;
    if (t->unk174 != 0xFF) {
        if (t->pos[1] < FIELD(t, f32, 0xD28)) {
            t->pos[1] = FIELD(t, f32, 0xD28);
        }
    }
    if (--b->timer <= 0) {
        b->timer = D_0023B080[idx];
        FIELD(t, f32, 0xD40) = -FIELD(t, f32, 0xD40);
    }
}

/* Stores in D_00723F98 the byte at offset 0x10 of the item info for an inventory slot (0 when the slot is empty);
   base == NULL selects the current inventory's slot, else a slot at +0x1D38 of the global base. */
s32 func_006AEE70(s32 idx, u8 *base) {
    u8 *slot;
    s32 v;

    if (base == NULL) {
        base = D_0023BFBC;
        slot = base + base[5] * 0x720 + idx * 0x98 + 0x20;
    } else {
        slot = D_0023BFBC + idx * 0x98 + 0x1D38;
    }
    if (slot[0] == 0) {
        v = 0;
    } else {
        v = (s8)ItemSlot_GetInfo(slot[1], base)[0x10];
    }
    D_00723F98[0] = v;
    return v;
}

/* Sets the turn rate (+0x9A) and the frame count (+0xC) needed to face point p, turning the short way round. */
void func_006C1270(Thing *t, Vec3 *p, s16 rate) {
    Vec3 v = *p;
    u32 d;
    u32 cur;
    s32 step;

    d = (u16)func_00346C50(t->pos, &v.x);
    cur = (u16)t->rot[1];
    if (d < cur) {
        d += 0x10000;
    }
    d -= cur;
    if (d > 0x8000) {
        step = rate * D_0023BF7C;
        FIELD(t, s16, 0x9A) = -step;
        FIELD(t, s16, 0xC) = (d - 0x8000) / step;
    } else {
        step = rate * D_0023BF7C;
        FIELD(t, s16, 0x9A) = step;
        FIELD(t, s16, 0xC) = d / step;
    }
}

/* Maps the frame of motion 0xC8 (low byte, bits 0x7E) to 0x18, 0x1A, 0x28 or 0x2A; 1 for another motion, 0 when the
   target is within 300 units. */
s32 func_006C21E0(Thing *t) {
    if (t->unkBD4 <= 300.0f) {
        return 0;
    }
    if (FIELD(t, u16, 0x1F2) == 0xC8) {
        switch ((u8)((u8)(u32)t->layers[0].unk0 & 0x7E)) {
        case 0x1A:
            return 0x2A;
        case 0x30:
            return 0x18;
        case 0x3E:
            return 0x1A;
        case 0x6C:
            return 0x28;
        case 0x8C:
            return 0x18;
        default:
            return 0;
        }
    }
    return 1;
}

/* Advances the record route of this actor's slot, samples its first route point and updates the actor's record
   position from the resolved descriptor with a random 0 to 7 variant. */
void func_006C31B0(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&D_0071A030[t->set]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&D_0071A030[t->set], seq);
    }
    sample_first_route_point_with_unrestricted_following_node_candidate(&pt, a, FIELD(t, s8, 0x1E2));
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(t, b, 0x23, (s16)(func_001ADEF0(1) & 7));
}

/* Two-step timer tick (act[2] 0 and 1): sets a countdown, then calls func_006C4410 and func_006050D0 when it ends;
   runs the actor's animation and sets player flag 0x50 every frame. */
void func_006C3B20(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, s16, 0xC) = 0xB4 / D_0023BF7C;
        break;
    case 1:
        if (--FIELD(t, s16, 0xC) <= 0) {
            func_006C4410();
            func_006050D0(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Camera step sequence (mode 1 to 3 at +0xD6D, countdown at +0xD6E): when the countdown ends it queues the next
   camera task from the D_0023B3B0 table and advances the mode; mode 4 resets it. */
void func_006D0030(Thing *t) {
    CamView *v = (CamView *)t;

    switch (v->mode) {
    case 0:
        v->timer = 0;
        break;
    case 1:
    case 2:
    case 3:
        if (--v->timer <= 0) {
            v->timer = D_0023B3B1[v->mode * 2];
            v->timer = v->timer / D_0023BF7C;
            queue_camera_mode_five_task_parameters_and_clear_phase_candidate((f32)D_0023B3B0[v->mode * 2], 0, 0, v->timer);
            v->mode++;
        }
        break;
    case 4:
        v->mode = 0;
        break;
    }
}

/* Like func_006C21E0 but keyed on the whole low byte of the motion 0xC8 frame. */
s32 func_006D2B30(Thing *t) {
    if (t->unkBD4 <= 300.0f) {
        return 0;
    }
    if (FIELD(t, u16, 0x1F2) == 0xC8) {
        switch ((u8)(u32)t->layers[0].unk0) {
        case 0x1A:
            return 0x2A;
        case 0x30:
            return 0x18;
        case 0x3E:
            return 0x1A;
        case 0x6C:
            return 0x28;
        case 0x8C:
            return 0x18;
        default:
            return 0;
        }
    }
    return 1;
}
