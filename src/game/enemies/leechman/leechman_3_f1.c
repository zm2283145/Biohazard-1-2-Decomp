/* FILE 1 ONLY | game > enemies > leechman > leechman_3_f1.c */
/* Leechman (type 27). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "camera.h"
#include "zone.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

/* The pose and action an enemy glides to (as Thing has them for File 1). */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    f32 savedPos[3];    /* 0xCA4 */
    f32 delta[3];       /* 0xCB0 */
    s16 count;          /* 0xCBC */
    s16 savedYaw;       /* 0xCBE */
    s16 turn;           /* 0xCC0 */
    u8 saved[4];        /* 0xCC2 */
    s16 savedC;         /* 0xCC6 */
    s16 savedE;         /* 0xCC8 */
    u8 flag;            /* 0xCCA */
} ActorLerp;

extern DrawObjFull D_00476DD0[];
extern s8 D_006FC010[];
extern u8 D_0023BF7C;
extern EnemySet D_0071A030[];
void func_3404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(Thing *t, s32 id, f32 blend);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(Thing *t, s32 a, s32 b);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 Thing_PickTarget(Thing *t, s32 range);
u8 choose_nearest_resource_action_or_cached_same_room_related_actor(Thing *t);
u8 find_unowned_flagged_resource_id_by_group_and_content_candidate(void *a, s32 content);
void remove_type3200_and_route_operation_four_candidate(s32 id);
s8 reject_room_1b_or_nonvariant_two_room20(u8 variant, u16 room);

/* Glides an enemy to the pose another player sent over 20 frames, walking with motion 2 (3 when it is more than 200
   away), then takes over the action and timers sent with it. */
void func_0059CEB0(Thing *t) {
    ActorLerp *l = (ActorLerp *)t;

    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 3, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else {
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 2, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_3404F0(t->pos, l->delta, t->pos);
        t->rot[1] = t->rot[1] + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)l->savedPos;
            t->rot[1] = l->savedYaw;
            t->act[0] = l->saved[0];
            t->act[1] = l->saved[1];
            t->act[2] = l->saved[2];
            t->act[3] = l->saved[3];
            *(s16 *)t->unkC = l->savedC;
            t->unkE = l->savedE;
        }
        break;
    }
}

/* An enemy hidden for a minute (3600 frames) in a room that has positions, then told to the others as set state 2
   and put in action 5 step 1. */
void hide_secondary_actor_until_long_room_wait_then_publish_reentry_state_two_candidate(Thing *t) {
    t->unk54A |= 0x1F;
    t->visible = 0;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        if (D_006FC010[t->scenario] > 0) {
            t->act[2]++;
            t->unkE = 0xE10 / D_0023BF7C;
            D_0071A030[t->set].unk23[1] = 0;
        } else {
            t->act[2] = 0xFF;
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 2;
            D_0071A030[t->set].unk2A = 2;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 5, 1);
        }
        break;
    }
}

/* Looks for a target (within 250) and for an item to go for; returns whether it found either. */
u8 refresh_related_target_and_resource_choice_then_return_either_success_candidate(Thing *t) {
    u8 target = Thing_PickTarget(t, 0xFA);
    u8 resource = choose_nearest_resource_action_or_cached_same_room_related_actor(t);

    return target || resource;
}

/* An enemy that goes for the nearest item on the floor (action 1 step 8), or else for the player it remembers when
   they are in the room. Returns whether it found one. */
u8 choose_nearest_resource_action_or_cached_same_room_related_actor(Thing *t) {
    u8 nearest;
    u8 r = 0;
    s8 k;
    DrawObjFull *p;

    if (t->act[1] >= 8) {
        return 0;
    }
    nearest = ItemObj_FindNearestPickup(t->pos, &FIELD(t, f32, 0xD00));
    if (nearest != 0) {
        save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 1, 8);
        FIELD(t, u8, VER(0xC38, 0xC56)) = nearest;
        r = 1;
        t->act[3] = nearest;
    } else {
        k = FIELD(t, s8, 0xD32);
        /* @bug: k is signed, so this is always true, and a stored 0xFF would read slot -1. */
        if (k != 0xFF) {
            if (D_00476DD0[k].active != 0 && D_00476DD0[k].visible != 0 && t->scenario == D_00476DD0[k].unk1E2) {
                p = &D_00476DD0[k];
                t->target = p;
                t->unkC25 = 0;
                t->unkC26 = k;
                t->unkBF8[0][k] = 0x1FFF;
                r = 1;
            }
        }
    }
    return r;
}

/* The number + 1 of the player an enemy remembers (0xD32) when that player is in another room that has positions in
   D_006FC040 and is not closed to it, otherwise 0. */
/* match: the original compares the signed byte with 0xFF (never true) and tests the other range ends separately; the
   three failures share one `return 0`. */
s8 return_cached_actor_slot_plus_one(Thing *t) {
    s8 slot = FIELD(t, s8, 0xD32);
    DrawObjFull *p;

    if (slot == 0xFF || slot < 0 || slot >= 4) {
        return 0;
    }
    p = &D_00476DD0[slot];
    if (p == NULL) {
        return 0;
    }
    if (p->active != 0 && p->unk1E2 != t->scenario && D_006FC010[p->unk1E2] > 0 &&
        reject_room_1b_or_nonvariant_two_room20(t->unkBA9, p->unk1E2) == 0) {
        return slot + 1;
    }
    return 0;
}

/* Removes the first type 0x3200 item lying in a room; returns 1 when there was one. */
s32 remove_first_room_unowned_resource_3200_if_nonzero_slot_candidate(void *room) {
    u8 id = find_unowned_flagged_resource_id_by_group_and_content_candidate(room, 0x3200);

    if (id != 0) {
        remove_type3200_and_route_operation_four_candidate(id);
        return 1;
    }
    return 0;
}
