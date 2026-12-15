/* FILE 1 ONLY | game > enemies > tentacle tip > tentacle_tip_f1.c */
/* Severed tentacle tip (type 55).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] the sub-step, where in the step it is:
 *
 *   action 1  moving     steps 0 to 2 idle, 3 waits with a target, 4 and 5 crawl to it, 6 turns to it, 7 and 8 go
 *                        for a pickup
 *   action 2  attacking
 *   action 4  dying      step 3 fades it out
 *   action 5  hidden, or coming back: step 4 waits for its enemy set, 6 for a target, 8 for its respawn point */

#include "common.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "object.h"
#include "thing.h"

/* Four angles copied as one value. */
typedef struct {
    s16 x, y, z, w;
} Rot4;

/* Where an enemy comes back into a room, from the room's respawn points (.epp). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} SpawnRecord;

extern EnemySet D_0071A030[];
extern DrawObjFull D_00476DD0[];        /* the players */
extern s8 D_0023BE14;                   /* how many players */
extern f32 D_3967D8[][15];              /* where the room's items lie (pos of D_003967D0) */
extern u16 D_003065AC[];                /* the room, its variant */
extern u8 D_0023BF7C;                   /* frames per game frame */
extern void (*D_006D80E0[])(Thing *t);  /* its actions */
extern void (*D_006F74F0[])(Thing *t, s32 lim);

s32 get_first_room_owner(u16 room);
u8 ItemObj_FindNearestPickup(f32 *pos, u8 *out);
void activate_actor_animation_track_banks(Thing *t);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 n);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);
s16 Thing_GetTargetAngle(Thing *t, void *target);
f32 Thing_UpdateTargetDistance(Thing *t, void *target);
s32 apply_variant_f_damage_and_choose_terminal_state_candidate(Thing *t);
void func_005B7E40(Thing *t);
void adjust_variant_f_surface81_height_in_scenario1c_rooms1d21_candidate(Thing *t);
void hide_variant_f_actor_on_scenario1c_room21_phase6_candidate(Thing *t);
void apply_variant_f_action_scaled_rotation_root_translation_candidate(Thing *t);
s32 is_session_submode_1_or_2(void);
void *memset(void *p, s32 c, u32 n);
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
f32 read_category_resource_float_at_bba_index(Thing *t);
SpawnRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void spawn_linked_effects_72_73_74(Thing *t);
void *Thing_GetHeldObject(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(void *o);
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, void *p, s32 lim);

/* Stays in motion 0, visible, until its enemy set may start (byte 0x2E). Then, if it is ours to run and a pickup is
   near, it starts action 5, step 5 with the pickup's number in act[3] and tells the others. */
void variant_f_visible_idle_wait_for_resource_then_reentry_seek_candidate(Thing *t) {
    u8 pick;
    u8 owner;

    t->unk54A |= 1;
    t->unk32 = 0;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        owner = D_0048BF7D[0];
        if (owner == get_first_room_owner(t->scenario) && D_0071A030[t->set].unk2E != 0) {
            pick = ItemObj_FindNearestPickup(t->pos, t->unkC44);
            if (pick != 0) {
                t->unkC2B = 6;
                D_0071A030[t->set].unk2A = 6;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                set_variant_f_action_state_and_initialize_counters_candidate(t, 5, 5);
                t->act[3] = pick;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Heads its route at the pickup of act[3] and stays in motion 0 (sound 9 at frame 14) until another pickup, or none, is
   the nearest one. After a wait it then goes for the new one (action 1, step 7) or for its target. */
void variant_f_wait_resource_selection_change_and_emit_frame14_event_candidate(Thing *t) {
    u8 pick;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unkC38 = t->act[3];
        *(Vec3 *)t->unkC44 = *(Vec3 *)D_3967D8[t->unkC38];
        break;
    case 1:
        pick = ItemObj_FindNearestPickup(t->pos, t->unkC44);
        if (t->unkC38 != pick) {
            t->act[2]++;
            t->unkC38 = pick;
        }
        if (t->layers[0].unk0 == 14.0f) {
            request_spatial_actor_sound_bank12(t, 9, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (--t->unkE < 0) {
            if (t->unkC38 == 0) {
                choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
            } else {
                set_variant_f_action_state_and_initialize_counters_candidate(t, 1, 7);
                t->act[3] = t->unkC38;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* The tentacle tip's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of
   its current action, moves it and tells the others what it did. */
void tick_variant_f_actor_dispatch_and_root_motion_candidate(Thing *t) {
    s32 r;
    void *target;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x14;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    t->unkC94 |= 0x201;
    target = t->target;
    if (target != NULL) {
        t->unkBD4 = Thing_UpdateTargetDistance(t, target);
        t->unkBD8 = Thing_GetTargetAngle(t, target);
    }
    if (t->unk13F != 0) {
        r = apply_variant_f_damage_and_choose_terminal_state_candidate(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                func_005B7E40(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    adjust_variant_f_surface81_height_in_scenario1c_rooms1d21_candidate(t);
    hide_variant_f_actor_on_scenario1c_room21_phase6_candidate(t);
    D_006D80E0[t->act[0]](t);
    if (t->unkC82 == 0) {
        apply_variant_f_action_scaled_rotation_root_translation_candidate(t);
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    if (is_session_submode_1_or_2() == 1) {     /* match: the answer goes unused, but the test stays */
        return;
    }
}

/* Makes the nearest visible player in its room with status 2 (in danger) its target and returns 1, or 0 when there is
   none. */
u8 select_nearest_same_room_flagged_actor_priority_target_candidate(Thing *t) {
    u8 found = 0;
    s8 i;
    s8 best = -1;
    f32 bestDist = 10000;
    DrawObjFull *p = D_00476DD0;

    for (i = 0; i < D_0023BE14; i++, p++) {
        if (p->active != 0 && p->visible != 0 && Char_IsOutOfGame(p, 0) == 0 && p->unk1E2 == t->scenario &&
            (p->unkBA0 & 2)) {
            f32 d = flvecCalcDistance(t->pos, p->unk38);

            if (d < bestDist) {
                bestDist = d;
                best = i;
            }
        }
    }
    if (best >= 0) {
        t->target = &D_00476DD0[best];
        t->unkC25 = 0;
        t->unkC26 = best;
        t->unkBF8[0][best] = 0x1FFF;
        found = 1;
    }
    return found;
}

/* Hides it with full health and, after a wait, puts it at its respawn point (number 0xBB5), or 400 above the floor when
   the room has none, and starts action 5, step 9. */
void variant_f_hidden_restore_and_delayed_room_spawn_reposition_candidate(Thing *t) {
    SpawnRecord *record;
    f32 f;

    t->unk54A |= 1;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->color[0] = t->color[1] = t->color[2] = 0xFF;
        t->hp = t->maxHp;
        f = read_category_resource_float_at_bba_index(t);
        t->scale[2] = f;
        t->scale[1] = f;
        t->scale[0] = f;
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (--t->unkE < 0) {
            record = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(D_003065AC[0], D_003065AC[1],
                                                                                     t->unkBAC[9]);
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
            } else {
                t->pos[1] = 400.0f + t->unk170;
            }
            t->unkC2B = 0xA;
            D_0071A030[t->set].unk2A = 0xA;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate(t, 5, 9);
        }
        break;
    }
}

/* Fades it out over a second, getting flatter as it goes, then starts action 5, step 8. Coming from action 2 it also
   starts effects 0x72 to 0x74 and sound 0xC. */
void variant_f_counted_opacity_vertical_scale_fade_candidate(Thing *t) {
    f32 f;
    s32 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->color[0] = t->color[1] = t->color[2] = 0xFF;
        f = read_category_resource_float_at_bba_index(t);
        t->scale[2] = f;
        t->scale[1] = f;
        t->scale[0] = f;
        t->unkE = t->unk12 = 60 / D_0023BF7C;
        t->hp = 0;
        if (t->unkBE8[0] == 2) {
            spawn_linked_effects_72_73_74(t);
            request_spatial_actor_sound_bank12(t, 0xC, 0);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->unkC2B = 9;
            D_0071A030[t->set].unk2A = 9;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate(t, 5, 8);
        } else {
            n = t->unkE * 0xFF / t->unk12;
            t->color[0] = t->color[1] = t->color[2] = n;
            t->scale[1] = (f32)t->unkE / (f32)t->unk12;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 0.0f);
}

/* Answers a hit: takes the damage (0x138) and, when that kills the tip, marks its enemy set as dead, starts the step of
   action 4 that suits how it was hit and what it was doing, and returns 1. Otherwise returns 0. */
s32 apply_variant_f_damage_and_choose_terminal_state_candidate(Thing *t) {
    void *held = Thing_GetHeldObject(t);

    t->attacker = held;
    if (*(s32 *)&t->pad120[0x138 - 0x120] <= 0) {
        return 0;
    }
    D_006F74F0[t->parts2[1]](t, 0x37);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (*(s32 *)&t->pad120[0x138 - 0x120] > 0) {
        clear_class_zero_actor_d2c_word_candidate(held);
    }
    if ((s8)apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, held, 1000) == 1) {
        D_0071A030[t->set].unk45 = 1;
    } else {
        return 0;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->act[0] == 2) {
        t->parts[33] |= 1;
        t->act[0] = 4;
        t->act[1] = 2;
    } else if (t->act[0] == 4) {
        return 0;
    } else if (t->act[0] == 5 && t->act[1] == 4) {
        t->act[0] = 4;
        t->act[1] = 4;
    } else {
        t->act[0] = 4;
        if (t->parts2[0] == 2) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
