/* GAME.BIN: setup, entry and contact actions for the 60BD20 actor. */

#include "common.h"
#include "ver.h"
#include "thing.h"

#ifdef VERSION_F2
#define configure_all_animation_tracks_from_category_motion_descriptor_candidate func_0057CC60
#endif

extern void *D_0023AC38[];
extern void *D_0023AC3C[];
extern Vec4f *D_0023AC40[];
extern u8 D_00386310[];
extern Vec3 D_006DAD50;
extern f32 D_00239E14;
extern f32 D_00239E18;

typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 entered;
    u8 padC2C[VER(0xC40 - 0xC2C, 0xC5C - 0xC49)];
    f32 rate;
    u8 padC44[VER(0xD00 - 0xC44, 0xD18 - 0xC60)];
    Vec3 velocity;
    u8 targetKindPlusOne;
    u8 slot;
} FlightView;

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;

extern Row60 D_0071A05A[];
extern Row60 D_0071A075[];

void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void flvecRotY(f32 *v, f32 angle);
void func_006050D0(Thing *t);
void func_005DD730(Thing *t);
f32 read_category_resource_float_at_bba_index(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start, f32 blend);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion);
void initialize_variant_f_vertical_flight_count_from_height_candidate_005DDCD0(Thing *t, f32 height, f32 speed);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 action);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(Thing *t, s32 action, s32 step);

static inline void set_category_scale(Thing *t) {
    f32 scale = read_category_resource_float_at_bba_index(t);

    t->scale[2] = scale;
    t->scale[1] = scale;
    t->scale[0] = scale;
}

/* Start hidden unless the record already has a saved action. */
void initialize_actor_60bd20(Thing *t) {
    FlightView *v = (FlightView *)t;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023AC38[0];
    t->unk1D8 = D_0023AC3C[0];
    t->unkC70 = *D_0023AC40[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 3;
    t->unk552 = 0xB;
    FIELD(t, u8, VER(0xCE8, 0xD00)) = 0;
    FIELD(t, u8, VER(0xCFC, 0xD14)) = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    v->targetKindPlusOne = 0;
    v->slot = 0;
    D_00386310[t->set] = 0xFF;
    set_category_scale(t);
    t->unkC27 = 0;
    if (v->entered != 0) {
        t->act[0] = 1;
        t->act[1] = 1;
        v->entered = 1;
    } else {
        t->act[0] = 5;
        t->act[1] = 0;
        v->entered = 0;
        t->visible = 0;
    }
    configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
    t->act[2] = 0;
    t->act[3] = 0;
    func_006050D0(t);
    func_005DD730(t);
    t->unkC36 = 1;
}

/* The height above the landing threshold and then the playback rate share a field. */
static inline void set_flight_rate(Thing *t, FlightView *v) {
    f32 height;

    height = t->pos[1] - (25.0f + t->unk170);
    v->rate = height;
    if (height <= D_00239E14) {
        v->rate = D_00239E14;
    }
    initialize_variant_f_vertical_flight_count_from_height_candidate_005DDCD0(t, v->rate, 10.0f);
    if (t->unkE > 0) {
        v->rate = FIELD(t, f32, 0x1E8) / (f32)t->unkE;
    } else {
        v->rate = 1.0f;
    }
}

static inline void start_flight(Thing *t, FlightView *v, Vec3 *step) {
    flvecRotY(&step->x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    v->velocity.x = step->x;
    v->velocity.z = step->z;
}

static inline void reset_flight_record(Thing *t, FlightView *v) {
    t->visible = 1;
    set_category_scale(t);
    t->hp = t->maxHp;
    t->unkC2E = 0;
    D_0071A075[t->set].v = 0;
    v->entered = 1;
    D_0071A05A[t->set].v = 1;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
}

static inline void move_in_flight(Thing *t, FlightView *v) {
    v->velocity.y -= t->unkD0;
    func_003404F0(t->pos, t->pos, &v->velocity.x);
}

/* Use the flight time to set the playback rate, then switch to motion 7 on landing. */
void tick_actor_60bd20_secondary_zero_ballistic_entry_and_health_reset_candidate(Thing *t) {
    FlightView *v = (FlightView *)t;
    Vec3 step = D_006DAD50;

    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 6);
        start_flight(t, v, &step);
        set_flight_rate(t, v);
        reset_flight_record(t, v);
        break;
    case 1:
        move_in_flight(t, v);
        if (--t->unkE < 0) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 7);
        } else {
            tick_actor_animation_tracks_candidate(t, v->rate);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 1, 1);
        }
        break;
    }
}

extern Vec3 D_006DADC0;

void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 id, s32 mode);
s32 test_entity_reference_descriptor_resolves_to_object_candidate(Thing *t);
s32 select_nearest_free_target_model_attachment_slot_candidate(Thing *t);

/* Try to attach to the target during the jump. If no slot opens up, finish the landing instead. */
void tick_actor_60bd20_primary_two_secondary_two_ballistic_contact_retry_candidate(Thing *t) {
    FlightView *v = (FlightView *)t;
    Vec3 step = D_006DADC0;

    if (!t->target) {
        return;
    }
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 6);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x15, 1);
        start_flight(t, v, &step);
        set_flight_rate(t, v);
        reset_flight_record(t, v);
        break;
    case 1:
        move_in_flight(t, v);
        if (--t->unkE < 0) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            t->parts[33] |= 1;
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 7);
        } else {
            if ((s8)test_entity_reference_descriptor_resolves_to_object_candidate(t) &&
                (s8)select_nearest_free_target_model_attachment_slot_candidate(t)) {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 2, 1);
            }
            tick_actor_animation_tracks_candidate(t, v->rate);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 1, 4);
        }
        break;
    }
}

extern Vec3 D_006DADA0;
extern Vec3 D_006DADB0;

void activate_actor_animation_track_banks(Thing *t);
void func_005DDFB0(Thing *t);
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(Thing *t);
u8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(Thing *t);

static inline void update_attachment(Thing *t, Thing *target) {
    if ((u8)test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(target)) {
        t->act[2]++;
    } else if (target->act[0] == 3 && target->act[1] == 0x41) {
        t->hp = 0;
        save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 3, 2);
        t->act[2] = 10;
        FIELD(t, Thing *, 0x11C) = target;
    } else if (FIELD(target, u8, VER(0x54F, 0x54B)) == 0xA0 ||
               (FIELD(target, u8, VER(0x54F, 0x54B)) == 0x90 && target->parts2[0] == 2)) {
        t->act[2]++;
    } else if (FIELD(t, s16, 0xC) < 0) {
        t->act[2]++;
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE < 0) {
            t->act[2]++;
        } else if (t->unkE % 5 == 0) {
            t->parts[33] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x14, 1);
        }
    }
    FIELD(t, s16, 0xC) -= calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(target);
    func_005DDFB0(t);
}

/* The last action byte packs the attachment in two nibbles. Turn away before jumping off. */
void tick_actor_60bd20_primary_two_secondary_one_latched_contact_and_release_candidate(Thing *t) {
    FlightView *v = (FlightView *)t;
    Vec3 step = D_006DADA0;
    Vec3 offset = D_006DADB0;
    Thing *target = t->target;

    if (!target) {
        return;
    }
    if (t->act[2] < 2) {
        t->unk54A |= 1;
    }
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 8);
        activate_actor_animation_track_banks(t);
        t->unkE = 10;
        FIELD(t, s16, 0xC) = 25;
        v->targetKindPlusOne = (t->act[3] >> 4) & 0xF;
        v->slot = t->act[3] & 0xF;
        func_005DDFB0(t);
        break;
    case 1:
        update_attachment(t, target);
        break;
    case 2:
        t->act[2]++;
        t->rot[1] += 0x8000;
        t->rot[0] = 0;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 6);
        flvecRotY(&offset.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] -= offset.x;
        t->pos[2] -= offset.z;
        t->parts[33] |= 1;
        start_flight(t, v, &step);
        v->targetKindPlusOne = 0;
        v->slot = 0;
        set_flight_rate(t, v);
        break;
    case 3:
        move_in_flight(t, v);
        if (--t->unkE < 0) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 7);
        } else {
            tick_actor_animation_tracks_candidate(t, v->rate);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 1, 4);
            } else {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 6);
            }
        }
        break;
    }
}

typedef struct {
    s32 bone;
    Vec3 offset;
} Attachment;

#ifdef VERSION_F2
#define D_006DAC10 D_0071CA50
s32 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
#endif

typedef struct {
    u8 pad0[0x820];
    FlBone *bones[0x200 / sizeof(FlBone *)];
} BoneView;

extern Attachment D_006DAC10[];
extern Thing *D_0023BDF4;
f32 flvecCalcDistance(const f32 *a, const f32 *b);

/* Facing the same way opens slots 3 through 9. The original occupancy mask only covers slots 0 through 7. */
s32 select_nearest_free_target_model_attachment_slot_candidate(Thing *t) {
    Thing *other;
    s32 i;
    s32 first;
    s32 last;
    s32 found = 0;
    s8 closest = -1;
    u8 used = 0;
    f32 best = 10000;
    s16 angle;
    Thing *target = t->target;

    if (!target) {
        return 0;
    }
#ifdef VERSION_F2
    if (target->type != 0) {
        return 0;
    }
    if (!(s8)test_actor_and_related_flag176_bit_zero_candidate(t)) {
        return 0;
    }
    if ((u8)test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(target)) {
        return 0;
    }
#endif
    for (other = D_0023BDF4; other; other = other->next) {
        FlightView *v = (FlightView *)other;

        if (other != t && other->active && other->visible && other->kind == 0x1E &&
            v->targetKindPlusOne - 1 == target->kind) {
            used |= (u8)(1 << v->slot);
        }
    }
    angle = target->rot[1] - t->rot[1];
    if (angle >= -0x4000 && angle <= 0x4000) {
        first = 3;
        last = 9;
    } else {
        first = 0;
        last = 2;
    }
    for (i = first; i <= last; i++) {
        if (!(used & (1 << i))) {
            Attachment *slot = &D_006DAC10[i];
            Vec3 pos = slot->offset;
            f32 distance;

            flvecRotY(&pos.x, D_00239E18 * (f32)(s32)(u16)target->rot[1] / 65536.0f);
            func_003404F0(&pos.x, &pos.x, ((BoneView *)target->model)->bones[slot->bone]->world[3]);
            distance = flvecCalcDistance(t->pos, &pos.x);
            if (!(best <= distance)) {
                closest = i;
                best = distance;
            }
        }
    }
    if (closest >= 0) {
        FlightView *v = (FlightView *)t;

        v->targetKindPlusOne = target->kind + 1;
        v->slot = closest;
        found = 1;
    }
    return found;
}
