/* FILE 2 ONLY | game > player > player_30_f2.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "gamecond.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "actor_f2.h"
#include "zone.h"
#include "game.h"
#include "job.h"
#include "object.h"
#include "thing.h"
extern u8 D_0048C007[];

/* Two step ids picked at random. */
typedef struct Bytes2 {
    u8 v[2];
} Bytes2;

extern EnemySet gEnemySets[];
extern u8 gFrameStep;
extern s32 gNavNodeCount;
extern Bytes2 D_249ADC;
extern f32 gEnemySpeeds[][3];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
void Actor_ChangeMotionSlow(ActorD *a, s32 motion, f32 start);
s32 Thing_PickTarget(ActorD *a, s32 range);
void func_005D8C20(ActorD *a);
void Enemy_UpdateRouteGoal(ActorD *a, s32 mode, s8 slot);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Scissortail_SetAction();
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorD *a, s32 motion);
void reroll_actor_step(ActorD *a);
s32 func_00630940(ActorD *a);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(ActorD *a);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(ActorD *a);
void Actor_SetAction();
void func_005D8CF0(ActorD *a);
void or_primary_animation_track_flags_82(ActorD *a);
s16 func_00346C50(const f32 *from, const f32 *to);
s16 S16_ClampAbs(s16 v, s16 limit);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 x, s32 slot, s32 y);

/* The fields of an actor that a hold-and-restore handler keeps from 0xCBC: the pose to put back, the per-frame step
   toward it and the state to resume. */
typedef struct SavedPose {
    u8 padBase[0xCBC];
    f32 pos[3]; /* 0xCBC */
    f32 step[3]; /* 0xCC8 */
    s16 timer; /* 0xCD4 */
    s16 yaw; /* 0xCD6 */
    s16 yawStep; /* 0xCD8 */
    u8 act[4]; /* 0xCDA */
    s16 unkC; /* 0xCDE */
    s16 unkE; /* 0xCE0 */
} SavedPose;
extern ActorD gPlayers[];
extern s32 D_24AFCC;
extern u32 D_0048FFF8[];
extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x50]; void (*v[1])(ActorD *); } f_D_0071C450;
} D_0071C400;
#undef D_0071C450
#define D_0071C450 (D_0071C400.f_D_0071C450.v)
extern void (*D_249AD0[2])(ActorD *, s32);
extern void (*D_249AD8[2])(ActorD *);

void func_005D9490(ActorD *a);
void func_005D95D0(ActorD *a);
void func_005D9440(ActorD *a);
void func_0057CC60(ActorD *a, s16 motion, f32 start, f32 blend);
s32 func_0063A470(ActorD *a, ActorD *e, f32 *p, s32 x);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void func_0062E1D0(ActorD *a);

/* A model's bones as func_00634EE0 reads them: their pointers are at 0x820 of the actor's model, the position of each
   at 0x30. */
typedef struct Located {
    u8 pad0[0x30];
    Vec3 pos; /* 0x30 */
} Located;

typedef struct LocatedList {
    u8 pad0[0x820];
    Located *item[1]; /* 0x820 */
} LocatedList;

/* A room object (a row of gRoomObjects): its place on the objects' grid in tiles and half tiles, and its item object.
   */
typedef struct DirRecord {
    s8 active; /* 0x00 */
    u8 unk1[0x15];
    s8 dx; /* 0x16 */
    s8 dz; /* 0x17 */
    u8 unk18[5];
    s8 hx; /* 0x1D */
    u8 unk1E;
    s8 hz; /* 0x1F */
    u8 unk20[0x2C - 0x20];
    ItemObj *obj; /* 0x2C */
} DirRecord;
extern u8 gRoomObjects[][0x40];
extern u8 gRoomGrid[];
extern s8 D_4912C8[];
extern u8 gWeapons[][0x44];
extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x1]; u8 v[1][16]; } f_D_007530B1;
} D_007530B0;
#undef D_007530B1
#define D_007530B1 (D_007530B0.f_D_007530B1.v)
extern s8 D_00753180[];
#undef D_00753181
#define D_00753181 ((s8 *)(((u8 *)D_00753180) + 0x1))
extern ActorD *gNpcList;
extern s16 D_0023BF0C;
#undef D_396E1C
#define D_396E1C ((u8 (*)[0x40])(((u8 *)gRoomObjects) + 0xC))
void Char_DropHeldItems(ActorD *a, s32 x);
s32 Char_FindItemSlot(ActorD *a, u16 id);
void Char_SaveStart(ActorD *a);
void Char_UpdateMatrix(ActorD *a);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(EnemySet *set, s8 *seq);
void Char_RotatedDisplacement(ActorD *a);
s8 find_signed_byte(s8 room, s8 *list);
void func_0057B590(ActorD *a, s32 x, s32 y, s32 z);
void Scissortail_ChooseTargetAction(ActorD *a);
void func_0062E560(ActorD *a);
void Player_Step(ActorD *a);
s8 Grid_FindOccupant(s8 x, s8 z);
s32 world_position_to_grid_cell(s32 *out, f32 *pos);
s32 get_first_room_owner(u16 room);
s32 is_locally_controlled_actor(ActorD *a);
s32 is_session_submode_1_or_2(void);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(ActorD *t, s32 range, s32 a, f32 far);
void Char_SendOwnState(ActorD *a, s32 kind);
s32 test_registry_entity_owned_by_current_local_actor(s32 a, s32 slot);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(ActorD *a, u8 what);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(ActorD *a, s32 motion, f32 start, f32 blend);
void Enemy_ForgetTargets();
void Char_StartMotion(ActorD *a, s16 id, f32 start, f32 blend);
void serialize_actor_state_message_candidate(ActorD *a, s32 x);
void Char_RunAction(ActorD *a);
s8 test_actor_and_related_flag176_bit_zero_candidate(s32 id);
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(ActorF2 *a);

/* The slot update message: the slot, whether it is set, and how often it was set. */
typedef struct {
    s8 kind;
    s8 size;
    s8 pad2;
    s8 type;
    s8 slot;
    s8 set;
    s16 count;
    u8 tail[0x28];
} ClaimMsg;

extern u8 gClaimHolders[];
extern s16 gClaimTimes[];
extern s16 gClaimCounts[];
void func_001AF000(s32 type, void *msg, s32 a, s32 b);

void Job_Clear(Job *job);
void TimedText_ShowMode0(s32 text, s32 frames);
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 mode, s32 b, DrawObjFull *player);
s32 test_selected_player_BA0_mask20000(void);
void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
void flush_queued_actor_control_publication_candidate(Npc *n);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void func_0070DE90(ActorF2 *a);
void func_00703650(Npc *n);
void func_007036D0(Npc *n);
void func_00703740(Npc *n);
void func_00703710(Npc *n);
void func_007036F0(Npc *n);
void func_00703700(Npc *n);
void func_00703720(Npc *n);
void func_00703730(Npc *n);

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x10]; void (*v[1])(Thing *t); } f_jtbl_0074FF90;
} D_0074FF80;
#undef jtbl_0074FF90
#define jtbl_0074FF90 (D_0074FF80.f_jtbl_0074FF90.v)
extern void (*jtbl_24A410)(Thing *t);
extern void (*jtbl_24A570)(Thing *t);

f32 D_0071C4A0[4] = {
    10750.0f, 0.0f, 4500.0f, 0.0f,
};

f32 D_00728430[4] = {
    1.0f, 1.0f, 0.800000012f, 0.800000012f,
};

f32 D_006E6C50[8] = {
    50.0f, 50.0f, 40.0f, 50.0f, 30.0f, 20.0f,
    20.0f, 50.0f,
};

s8 D_00753180[16] = {
    4, 6, 5, 12, 5, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Idle step handler: step 0 starts motion 0 and, right after action 0, arms a wait of 60 ticks; a variant 4 enemy goes
   to step 2. Step 1 hands over to func_005D8C20 after the timer at 0xE has counted that many passes of the animation,
   or to func_005D8CF0 once the wait is over and it has a target. Step 2 plays the motion out and goes to action 2, step
   4.
   File 2 only. */
void func_005D4F40(ActorD *a) {
    s16 left;
    s16 wait;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        Actor_ChangeMotionSlow(a, 0, 0.0f);
        activate_actor_animation_track_banks(a);
        if (a->unk4 == 4) {
            a->act[2] = 2;
        }
        if (a->unkBFC == 0) {
            a->timer0 = 0x3C / gFrameStep;
        } else {
            a->timer0 = 0;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
            left = a->timer1 - 1;
            a->timer1 = left;
            if (left <= 0) {
                func_005D8C20(a);
            }
        } else {
            wait = a->timer0;
            if (wait > 0) {
                a->timer0 = wait - 1;
            } else if (Thing_PickTarget(a, 0xFA) != 0) {
                func_005D8CF0(a);
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Actor_SetAction(a, 2, 4);
        }
        break;
    }
}

/* Walk step handler: step 0 starts motion 3 and, when the room has route points, refreshes the route goal (keeping the
   old one when the previous action was the same step). Step 1 hands over to func_005D8C20 when the timer at 0xE runs
   out or to func_005D8CF0 once a target is picked, and otherwise turns toward the goal at 0xC60.
   File 2 only. */
void func_005D50A0(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        Actor_ChangeMotionSlow(a, 3, 0.0f);
        activate_actor_animation_track_banks(a);
        if (gNavNodeCount > 0) {
            if (a->unkBFC != 1 || a->unkBFD != 1) {
                Enemy_UpdateRouteGoal(a, 0, a->unkBB5);
            } else {
                Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            }
        }
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            func_005D8C20(a);
        } else if (Thing_PickTarget(a, 0xFA) != 0) {
            func_005D8CF0(a);
        } else if (gNavNodeCount > 0) {
            Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            a->rot[1] += S16_ClampAbs(func_00346C50(a->pos, a->unkC60) - a->rot[1], a->unkBF6);
        }
        tick_actor_animation_tracks_candidate(a, gEnemySpeeds[a->unkBB8.byte[1]][0]);
        break;
    }
}

/* Turn step handler: step 0 picks motion 8 or 7 and a turn rate by the side its target is on (the bearing at 0xBF4);
   step 1 turns the actor each frame and hands over to func_005D8CF0 when the animation ends or the target is within
   0x800 of straight ahead.
   File 2 only. */
void func_005D5770(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkBF4 > 0) {
            a->unk9A = (gFrameStep << 14) / 154;
            Actor_ChangeMotionSlow(a, 8, 0.0f);
        } else {
            a->unk9A = -(gFrameStep << 14) / 154;
            Actor_ChangeMotionSlow(a, 7, 0.0f);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        a->rot[1] += a->unk9A;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0 || (a->unkBF4 < 0x800 && a->unkBF4 > -0x800)) {
            func_005D8CF0(a);
        }
        break;
    }
}

/* Sets player flag 0x2B while the actor is below 4500 on the Z axis. Step 0 starts motion 0 and activates the track
   banks; step 1 starts action 1, step 0xB unless event flag 0x5E is set, and advances the tracks.
   File 2 only. */
void func_005D6240(ActorD *a) {
    if (a->pos[2] < 4500) {
        PlayerFlag_Put(0x2B, 1, 0);
    } else {
        PlayerFlag_Put(0x2B, 0, 0);
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        Actor_ChangeMotionSlow(a, 0, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (!(D_0048FFF8[0] & 0x40000000)) {
            Actor_SetAction(a, 1, 0xB);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Step handler: step 0 sets track flags and starts motion 0xC, step 1 starts motion 4 when it ends, and step 2 turns
   the actor toward the fixed point at D_0071C4A0 until the motion ends, then hands over to action 2, step 4.
   File 2 only. */
void func_005D6320(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Actor_ChangeMotionSlow(a, 0xC, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            Actor_ChangeMotionSlow(a, 4, 0.0f);
            activate_actor_animation_track_banks(a);
            a->unk9A = 0x24;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Actor_SetAction(a, 2, 4);
            break;
        }
        a->rot[1] += S16_ClampAbs(func_00346C50(a->pos, D_0071C4A0) - a->rot[1], a->unkBF6);
        break;
    }
}

/* Slides the actor back to a saved place: step 0 divides the move at 0xCC8 and the turn by 20 frames and starts motion
   3; step 1 applies them each frame and, after 20, puts back the position, heading, action and timers saved from
   0xCBC.
   File 2 only. */
void func_005D6BB0(ActorD *a) {
    SavedPose *s = (SavedPose *)a;
    s16 left;

    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        s->timer = 0x14;
        s->step[0] = s->step[0] / (f32)s->timer;
        s->step[1] = s->step[1] / (f32)s->timer;
        s->step[2] = s->step[2] / (f32)s->timer;
        s->yawStep /= s->timer;
        Actor_ChangeMotionSlow(a, 3, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, s->step, a->pos);
        a->rot[1] += s->yawStep;
        left = s->timer - 1;
        s->timer = left;
        if (left <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)s->pos;
            a->rot[1] = s->yaw;
            a->act[0] = s->act[0];
            a->act[1] = s->act[1];
            a->act[2] = s->act[2];
            a->act[3] = s->act[3];
            a->timer0 = s->unkC;
            a->timer1 = s->unkE;
        }
        break;
    }
}

/* Step handler: runs the per-step function (second action byte) from the table, and hides the actor and ends it in
   action 5, step 6 once it is no longer in its set's room.
   File 2 only. */
void func_005D6D30(ActorD *a) {
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE7 = 0xFF;
    }
    D_0071C450[a->act[1]](a);
    if (a->room != gEnemySets[a->unkBB0].room) {
        a->visible = 0;
        a->act[0] = 5;
        a->act[1] = 6;
        a->act[3] = 0;
        a->act[2] = 0;
    }
}

/* The same step handler for the kind that raises flag 0x10 of its set (byte 0x45) and passes the set's number to the
   step function.
   File 2 only. */
void func_005D79A0(ActorD *a) {
    s32 id = a->unkBB0;

    gEnemySets[id].dead |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE7 = 0xFF;
        a->contactFlags |= 1;
    }
    D_249AD0[a->act[1]](a, id);
    if (a->room != gEnemySets[a->unkBB0].room) {
        a->visible = 0;
        a->act[0] = 5;
        a->act[1] = 6;
        a->act[3] = 0;
        a->act[2] = 0;
    }
}

/* The same step handler for the kind that also sets flags 0x301 at 0xCB0 and, on its first step, bit 0 of byte
   0x115.
   File 2 only. */
void func_005D7BF0(ActorD *a) {
    a->noHitTimer = 0xFF;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE7 = 0xFF;
        a->contactFlags |= 1;
    }
    D_249AD8[a->act[1]](a);
    if (a->room != gEnemySets[a->unkBB0].room) {
        a->visible = 0;
        a->act[0] = 5;
        a->act[1] = 6;
        a->act[3] = 0;
        a->act[2] = 0;
    }
}

/* Picks the actor's next step by its variant (byte 4): 0 chooses step 9 or 2 at random, 4, 2 and 3 run their own start
   functions, anything else starts step 1.
   File 2 only. */
void func_005D8C20(ActorD *a) {
    switch (a->unk4) {
    case 0:
        if (random_number(1) & 1) {
            Actor_SetAction(a, 1, 9);
        } else {
            Actor_SetAction(a, 1, 2);
        }
        break;
    case 4:
        func_005D9440(a);
        break;
    case 2:
        func_005D9490(a);
        break;
    case 3:
        func_005D95D0(a);
        break;
    default:
        Actor_SetAction(a, 1, 1);
        break;
    }
}

/* Calls Actor_SetAction with 2 and 4 while the actor is below 3900 on the Z axis, otherwise with 1 and 0xD.
   File 2 only. */
void func_005D9440(ActorD *a) {
    if (a->pos[2] < 3900) {
        Actor_SetAction(a, 2, 4);
    } else {
        Actor_SetAction(a, 1, 0xD);
    }
}

/* Picks the step for Actor_SetAction. With event flag 0x5E set, 0xC below 4000 on the Z axis and 0xB beyond it.
   Otherwise
   a set whose byte 0x39 is 1 starts step 9 below 0xD48 on Z; then the actor keeps step 9 or 0xB if it is in one, else
   takes 9 when its heading is within a quarter turn of 0 and 0xB when not.
   File 2 only. */
void func_005D9490(ActorD *a) {
    s32 step;

#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    if (D_0048FFF8[0] & 0x40000000) {
#else
    if (*(s32 *)0x48FFF8 & 0x40000000) { /* event flag 0x5E (in gEventFlags) */
#endif
        if (a->pos[2] < 4000.0f) {
            Actor_SetAction(a, 1, 0xC);
            return;
        }
        Actor_SetAction(a, 1, 0xB);
        return;
    }
    if (gEnemySets[a->unkBB0].unk39 == 1 && a->pos[2] < (f32)0xD48) {
        Actor_SetAction(a, 1, 9);
    }
    if (a->act[0] == 1) {
        step = a->act[1];
        if (step == 9 || step == 0xB) {
            Actor_SetAction(a, 1, step);
            return;
        }
    }
    if (a->rot[1] > -0x4000 && a->rot[1] < 0x4000) {
        Actor_SetAction(a, 1, 9);
        return;
    }
    Actor_SetAction(a, 1, 0xB);
}

/* Picks the next step in action 1: step 7 when the target is more than 0x2000 to either side, a random one of two steps
   from a table when it is within 600 units, otherwise step 4.
   File 2 only. */
void func_005D97B0(ActorD *a) {
    Bytes2 steps;

    if (a->unkBF4 < -0x2000 || a->unkBF4 > 0x2000) {
        Actor_SetAction(a, 1, 7);
        return;
    }
    if (a->unkBEC < 600.0f) {
        steps = D_249ADC;
        Actor_SetAction(a, 1, steps.v[random_number(1) & 1]);
    } else {
        Actor_SetAction(a, 1, 4);
    }
}

/* Arms the actor's timers for its next step: clears 0xC and 0xE, then in action 1 sets 0xE to a random wait (180 to 299
   ticks for steps 1 and 0x11, 60 to 119 for step 3, 120 to 239 for step 4) divided by gFrameStep.
   File 2 only. */
void func_005D98B0(ActorD *a) {
    a->timer1 = 0;
    a->timer0 = 0;
    if (a->act[0] == 1) {
        switch (a->act[1]) {
        case 0:
            a->timer1 = 0;
            break;
        case 1:
        case 0x11:
            a->timer1 = (random_number(1) % 120 + 0xB4) / gFrameStep;
            break;
        case 3:
            a->timer1 = (random_number(1) % 60 + 0x3C) / gFrameStep;
            break;
        case 4:
            a->timer1 = (random_number(1) % 120 + 0x78) / gFrameStep;
            break;
        }
    }
}

/* Starts motion `motion` with a 40 frame blend (16 times gFrameStep for motion 0x10) unless it is already playing, in
   which case it only advances the animation tracks.
   File 2 only. */
void Actor_ChangeMotionSlow(ActorD *a, s32 motion, f32 start) {
    f32 blend = 40.0f;

    if (a->motion != motion) {
        if (motion == 0x10) {
            blend = 16.0f * gFrameStep;
        }
        func_0057CC60(a, motion, start, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(a, 1.0f);
}

/* Moves an enemy that is ours to run along its room route: its set's route position is looked up from the room (in room
   4 with byte 0xBBB 0) or advanced, then func_0057B590 gets the room and byte 0xBC7 is cleared. For anyone else's enemy
   it sets byte 0xBC7.
   File 2 only. */
void func_005DA620(ActorD *a) {
    if (test_registry_entity_owned_by_current_local_actor(2, a->unkBB0)) {
        if (a->unkBB8.byte[3] == 0 && a->room == 4) {
            gEnemySets[a->unkBB0].unk3B[5] = find_signed_byte(D_007530B1[a->unkBC4.byte[1]][0], D_00753180);
        } else {
            advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&gEnemySets[a->unkBB0], D_00753180);
        }
        func_0057B590(a, D_007530B1[a->unkBC4.byte[1]][0], a->unkBC4.byte[1], 0x23);
        a->unkBC4.byte[3] = 0;
    } else {
        a->unkBC4.byte[3] = 1;
    }
}

/* The room after the set's current one on its route (D_00753180, two bytes a stop), looking from the set's route
   position (byte 0x40) on and wrapping after five stops; the first room when the next entry is not positive. 5 for a
   set in room 4 whose byte 0x20 is 0, and -1 when the room is not on the route.
   File 2 only. */
s8 func_005DA7D0(EnemySet *set) {
    s8 result = -1;
    u8 idx;
    s32 i;
    s32 k;

    if (set->unk3B[5] == 0xFF) {
        set->unk3B[5] = 0;
    }
    if (set->posture == 0 && set->room == 4) {
        return 5;
    }
    idx = set->unk3B[5];
    if (idx >= 0 && idx < 5 && D_00753180[idx] == set->room) {
        result = D_00753181[idx];
        if (result <= 0) {
            result = D_00753180[0];
        }
    } else {
        for (i = 0; i < 5; i++) {
            k = (idx + i) % 5;
            if (D_00753180[k] == set->room) {
                result = D_00753181[k];
                if (result <= 0) {
                    result = D_00753180[0];
                }
                break;
            }
        }
    }
    return result;
}

/* Shows the actor on its first step and starts motion 0x64 on every track bank; after that it advances the animation
   tracks.
   File 2 only. */
void func_0060FFA0(ActorD *a) {
    a->moveFlags = 0x17;
    a->noHitTimer = 0xFF;
    a->unkBBC.byte[1] = 0;
    a->unkCB0 |= 0x301;
    switch (a->act[0]) {
    case 0:
        a->act[0]++;
        a->visible = 1;
        a->unk54F = 0;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(a, 0x64, 0.0f, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    default:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* When flag 0x80 of the actor's byte at 0xCEA is set and one of the buttons 0xF3F is held, sets flag 0x20, enters
   action 1 with motion 0x2050, sends the state and runs the action; returns 1 when it did.
   File 2 only. */
s32 func_00620160(ActorD *a) {
    if (a->unkCEA & 0x80) {
        if (a->unkF90 & 0xF3F) {
            a->unkCEA |= 0x20;
            a->motionKind = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
            serialize_actor_state_message_candidate(a, 1);
            Char_RunAction(a);
            return 1;
        }
    }
    return 0;
}

/* Turn step handler: step 0 picks the turn direction and motion 0x11 or 0x10 by the fourth action byte; step 1 turns
   the actor each frame, rerolls its step when the timer at 0xE runs out and, until then, reacts to a target as soon as
   func_00630940 finds one; steps 10 and 11 play the phase with motion 6.
   File 2 only. */
void func_0062A6D0(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->act[3] != 0) {
            a->unk9A = gFrameStep * 0xB6;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x11);
        } else {
            a->unk9A = gFrameStep * -0xB6;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x10);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        a->rot[1] += a->unk9A;
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            reroll_actor_step(a);
        } else if (func_00630940(a) != 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(a);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(a);
        break;
    }
}

/* The same step handler with motion 0x27, for the kind that also sets byte 0x32 to 0xFF; it hands over to action 4,
   step 1.
   File 2 only. */
void func_0062D320(ActorD *a) {
    s16 left;

    a->noHitTimer = 0xFF;
    a->unkCB0 |= 0x201;
    a->moveFlags |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x27);
        activate_actor_animation_track_banks(a);
        Enemy_ForgetTargets(a);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            Scissortail_SetAction(a, 4, 1);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x27);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Fade-out step handler: step 0 sets the timers to 60 ticks (over gFrameStep); step 1 fades the actor's colour and
   alpha
   to 0 as the timer runs down, then hands over to action 5, step 0 and sets its set's byte 0x2A to 1.
   File 2 only. */
void func_0062D410(ActorD *a) {
    s16 left;
    s32 q;
    s32 slot;

    a->noHitTimer = 0xFF;
    a->unkCB0 |= 0x201;
    a->moveFlags |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        q = 0x3C / gFrameStep;
        a->timer0 = q;
        a->timer1 = q;
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Scissortail_SetAction(a, 5, 0);
            a->unkC48 = 1;
            slot = a->unkBB0;
            gEnemySets[slot].hiddenStep = 1;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 1);
        } else {
            q = (a->timer1 * 0xFF) / a->timer0;
            a->unkCE6 = q;
            a->unkCE5 = q;
            a->unkCE4 = q;
            a->unkCE7 = q;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(a, 0.0f);
}

/* Saves the actor's action and step and restarts it in action 1: steps 0 to 3 are followed by a new one of them at
   random (mostly 2), any other by step 0, with phase 0xA after action 1 step 5.
   File 2 only. */
void reroll_actor_step(ActorD *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->act[0] == 1 && a->act[1] >= 0 && a->act[1] < 4) {
        switch (random_number(1) & 0xF) {
        case 0:
            a->act[1] = 0;
            break;
        case 1:
            a->act[1] = 1;
            break;
        case 2:
            a->act[1] = 3;
            break;
        default:
            a->act[1] = 2;
            break;
        }
    } else {
        a->act[1] = 0;
    }
    if (a->unkBFC == 1) {
        if (a->unkBFD == 5) {
            a->act[2] = 0xA;
        }
    }
    func_0062E560(a);
    a->unkC54 = 7;
}

/* Picks the actor's next action from the interaction response code for its target: code 1 gives action 1 step 6 or 7 by
   chance; code 3 runs Scissortail_ChooseTargetAction when the target can be hit and a roll succeeds, else action 1 step 5 (close) or 4;
   code 4 always runs Scissortail_ChooseTargetAction; anything else gives action 1 step 4. Returns the code, or 0 without a target.
   File 2 only. */
s32 choose_response_action(ActorD *a) {
    ActorD *t = a->target;
    s32 code;

    if (t == NULL) {
        return 0;
    }
    a->act[2] = 0;
    a->act[3] = 0;
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(a, 0x2AA8, 0x19, a->unkBD8);
    switch (code) {
    case 1:
        a->act[0] = 1;
        if ((random_number(1) & 0xF) < 0xA) {
            a->act[1] = 6;
        } else {
            a->act[1] = 7;
        }
        break;
    case 3:
        if ((random_number(1) & 0xF) < 0xA && !(t->unkBB8.word & 0x8DC8) && a->unkBFC != 2) {
            Scissortail_ChooseTargetAction(a);
        } else if (a->unkBEC <= a->unkBD4) {
            a->act[0] = 1;
            a->act[1] = 5;
        } else {
            a->act[0] = 1;
            a->act[1] = 4;
        }
        break;
    case 4:
        Scissortail_ChooseTargetAction(a);
        break;
    default:
        a->act[0] = 1;
        a->act[1] = 4;
        break;
    }
    return code;
}

/* Picks the actor's next step: while it has health left, restarts action 1 or hands over to func_0062E1D0 by its second
   action byte; otherwise starts action 4, step 2.
   File 2 only. */
void func_0062E170(ActorD *a) {
    if (a->hp > 0) {
        if (a->act[1] == 1) {
            Scissortail_SetAction(a, 1, 0);
        } else {
            func_0062E1D0(a);
        }
    } else {
        Scissortail_SetAction(a, 4, 2);
    }
}

/* While its set's byte 0x39 is set and it is not in action 1 step 9 or 0xA, keeps the enemy hidden. The player who owns
   its room counts down the timer at 0x12; when that runs out it either picks a target and starts action 1 step 0xA or
   rearms the timer (180 ticks scaled by gFrameStep).
   File 2 only. */
void func_00630260(ActorD *a) {
    u8 slot = a->unkBB0;
    s16 left;

    if (gEnemySets[slot].unk39 != 0) {
        if (a->act[0] == 1) {
            if (a->act[1] == 9 || a->act[1] == 0xA) {
                return;
            }
        }
        a->visible = 0;
        a->noHitTimer = 0xFF;
        if (gGamePlayerNo[0] == get_first_room_owner(a->room)) {
            left = a->timer3 - 1;
            a->timer3 = left;
            if (left < 0) {
                if (Thing_PickTarget(a, 0xFA) != 0) {
                    Scissortail_SetAction(a, 1, 0xA);
                    return;
                }
                a->timer3 = 0xB4 / gFrameStep;
            }
        }
    }
}

/* Starts the motion for the actor's step: 0x27 in action 4, 0 in action 5, otherwise the one named by its fourth
   action byte, then activates the track banks.
   File 2 only. */
void func_00630BD0(ActorD *a) {
    s32 motion;

    if (a->act[0] == 4) {
        func_0057CC60(a, 0x27, 0.0f, 0.0f);
    } else if (a->act[0] == 5) {
        func_0057CC60(a, 0, 0.0f, 0.0f);
    } else {
        motion = a->act[3];
        func_0057CC60(a, (s16)motion, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(a);
}

/* Copies the position of bone `idx` of the actor's model into `out`, or the actor's own position when it has no model
   or no bones.
   File 2 only. */
void func_00634EE0(ActorD *a, u8 idx, Vec3 *out) {
    LocatedList *list = a->model;
    Located **tbl = list->item;
    Vec3 *p;

    if (list == NULL) {
        p = (Vec3 *)a->pos;
    } else if (list->item[0] != NULL) {
        p = &tbl[idx]->pos;
    } else {
        p = (Vec3 *)a->pos;
    }
    *out = *p;
}

/* In action 5 with flag 0x800000 set, lets a player use the item in hand (an offline partner counts as holding the
   buttons 0x440): when the weapon's flags at gWeapons allow it and the slot still holds some, sets the high bit of
   byte 0xCE5 and returns 1.
   File 2 only. */
s32 ready_held_item_use(ActorD *a) {
    s32 item;
    s32 flags;

    if (a->act[0] != 5) {
        return 0;
    }
    if (!(a->unkBBC.word & 0x800000)) {
        return 0;
    }
    if (a->type == 0 && is_session_offline() == 1 && a->unkBB4 != 0 && (a->unkBBC.word & 0x800000)) {
        a->unkF90 |= 0x440;
    }
    if (a->unkF90 & 0x440) {
        item = a->unkC8C;
        if (item != 0) {
            flags = *(s32 *)gWeapons[a->unkCB8];
            if (flags & 0x800) {
                if (flags & 0x400000) {
                    return 0;
                }
                if (gRoomItems[(u8)item].count != 0) {
                    *(s8 *)&a->unkCE5 |= ~0x7F;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Sets or clears flag 0x800000 of a player. For an offline partner a random percentage below the character's entry in
   D_006E6C50 sets it; everyone else always gets it.
   File 2 only. */
void choose_actor_gauge_flag(ActorD *a) {
    if (a->type == 0) {
        if (is_session_offline() == 1) {
            if (a->unkBB4 != 0) {
                if ((f32)(random_number(1) % 100) < D_006E6C50[a->unkBB0]) {
                    a->unkBBC.word |= 0x800000;
                } else {
                    a->unkBBC.word &= ~0x800000;
                }
                return;
            }
        }
    }
    a->unkBBC.word |= 0x800000;
}

/* Runs func_0063A470 against every player other than the actor itself and returns the last non-zero result.
   File 2 only. */
s32 func_0063A6B0(ActorD *a, s32 x, f32 range) {
    f32 r = range;
    s32 result = 0;
    u32 i;

    for (i = 0; i < D_24AFCC; i++) {
        ActorD *e = &gPlayers[i];

        if (a->kind != e->kind) {
            s32 hit = func_0063A470(a, e, &r, x);

            if (hit != 0) {
                result = hit;
            }
        }
    }
    return result;
}

/* Runs func_0063A470 against every actor of another kind in the table and every actor of the linked list, and returns
   the last non-zero result.
   File 2 only. */
s32 func_0063A750(ActorD *a, s32 x, f32 range) {
    f32 r = range;
    s32 result = 0;
    u32 i;
    ActorD *e;

    for (i = 0; i < D_24AFCC; i++) {
        e = &gPlayers[i];
        if (a->kind != e->kind) {
            s32 hit = func_0063A470(a, e, &r, x);

            if (hit != 0) {
                result = hit;
            }
        }
    }
    for (e = gNpcList; e != NULL; e = e->next) {
        s32 hit = func_0063A470(a, e, &r, x);

        if (hit != 0) {
            result = hit;
        }
    }
    return result;
}

/* Kills our own player (the first one offline): drops what they hold, sets action 4 step 7 with the dead status flags
   and sends that state. With `restore` 1 it then puts back the health, status flags, action and byte 0x54B.
   File 2 only. */
void kill_player_actor(s32 restore) {
    ActorD *p;
    s32 flags;
    s16 hp;
    u8 state;
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;

    if (is_session_offline() == 1) {
        p = &gPlayers[0];
    } else {
        p = &gPlayers[gGamePlayerNo[0]];
    }
    *(s8 *)D_0048C007 = 1;
    clear_gameplay_ui_owner_gate_and_close_candidate();
    Log_EventRecordWithValues(0x26, 0, 0);
    if (restore == 1) {
        hp = p->hp;
        flags = p->unkBB8.word;
        act0 = p->act[0];
        act1 = p->act[1];
        act2 = p->act[2];
        act3 = p->act[3];
        state = p->motionKind;
    }
    p->unkBB8.word |= 0x10000;
    p->hp = 0;
    p->unkBB8.word |= 0x140;
    p->unkD96 = 0;
    Char_DropHeldItems(p, 0);
    p->motionKind = 0xA0;
    p->act[0] = 4;
    p->act[1] = 7;
    p->act[2] = 0;
    p->act[3] = 0;
    Char_SaveStart(p);
    p->unkBB8.word |= 0x400000;
    Char_SendOwnState(p, 1);
    if (p->unkD96 != 0) {
        Char_SendOwnState(p, 7);
        p->unkD96 = 0;
    }
    if (restore == 1) {
        p->hp = hp;
        p->unkBB8.word = flags;
        p->act[0] = act0;
        p->act[1] = act1;
        p->act[2] = act2;
        p->act[3] = act3;
        p->motionKind = state;
    }
}

/* The actor's virus count as a percentage of what its character can take.
   File 2 only. */
f32 func_0063BCD0(ActorD *a) {
    u32 total = gVirusMax[a->unkBB0];
    u32 have = a->unkBC4.word;

    return 100.0f * ((f32)have / (f32)total);
}

/* The virus count that is `percent` of what the player's character can take, plus 5.
   File 2 only. */
u32 actor_gauge_threshold(ActorD *a, f32 percent) {
    return (u32)(percent / 100.0f * gVirusMax[a->unkBB0]) + 5;
}

/* Rolls eight times against a percentage (the argument plus the value at 0xBD4, plus 5 when the actor has item 0x1A3,
   kept between 0 and 100) and returns a byte with a bit set for each success; flag 0x800 of the actor's status counts
   as a free success and is used up by it.
   File 2 only. */
s32 roll_eight_chances(ActorD *a, f32 base) {
    u32 i;
    s32 mask = 0;
    f32 chance = base;

    if (base == 0.0f) {
        return 0;
    }
    chance += a->unkBD4;
    chance += Char_FindItemSlot(a, 0x1A3) != 0 ? 5.0f : 0.0f;
    if (!(chance < 100.0f)) {
        chance = 100.0f;
    }
    if (chance < 0.0f) {
        chance = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        if (!(a->unkBBC.word & 0x800)) {
            if (!((f32)(random_number(1) % 100) < chance)) {
                continue;
            }
        } else {
            a->unkBBC.word &= ~0x800;
        }
        mask = (mask | ((1 << i) & 0xFF)) & 0xFF;
    }
    return mask;
}

/* Starts action 1, step 0xB8 unless the blocking test 7 says no; returns 1 when blocked, 0 when started.
   File 2 only. */
s32 func_0063D680(ActorD *a) {
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(a, 7)) {
        return 1;
    }
    a->motionKind = 0x3F;
    a->act[0] = 1;
    a->act[1] = 0xB8;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    return 0;
}

/* For the local player's actor: sends its full state and, if it carries held-item flags, an item event, while the actor
   is briefly in action 0x30; then restores the status flags, action bytes and motion it had.
   File 2 only. */
void publish_terminal_state(ActorD *a) {
    u8 savedAct0;
    u8 savedAct1;
    u8 savedAct2;
    u8 savedAct3;
    u32 savedFlags;
    u16 savedMotion;

    if (is_locally_controlled_actor(a)) {
        a->unkBB8.word |= 0x200;
        a->unkBBC.word |= 0x20000000;
        announce_own_player_left_room(a->kind);
        savedFlags = a->unkBB8.word;
        savedAct0 = a->act[0];
        savedAct1 = a->act[1];
        savedAct2 = a->act[2];
        savedAct3 = a->act[3];
        savedMotion = a->room;
        a->room = 0;
        a->act[0] = 1;
        a->act[1] = 0x30;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_SendOwnState(a, 1);
        a->unkD96 = 0;
        Char_DropHeldItems(a, 0);
        if (a->unkD96 != 0) {
            Char_SendOwnState(a, 7);
            a->unkD96 = 0;
        }
        a->unkBB8.word = savedFlags;
        a->act[0] = savedAct0;
        a->act[1] = savedAct1;
        a->act[2] = savedAct2;
        a->act[3] = savedAct3;
        a->room = savedMotion;
    }
}

/* Offline, scales a partner's two counters at 0x138 and 0x14E by the difficulty's factor (D_00728430).
   File 2 only. */
void func_0063E180(ActorD *a) {
    if (is_session_offline() != 0 && a->type == 0 && a->unkBB4 != 0) {
        a->damage = (s32)((f32)a->damage * D_00728430[*(u8 *)&gGameDifficulty & 3]);
        a->staggerDamage = (u32)((f32)(u32)a->staggerDamage * D_00728430[*(u8 *)&gGameDifficulty & 3]);
    }
}

/* The room object record under the actor, when its height is within 90 units of the actor's; NULL otherwise.
   File 2 only. */
void *func_0063E290(ActorD *a) {
    s32 cell[2];
    s32 row;
    f32 base;

    if ((s8)world_position_to_grid_cell(cell, a->pos) == 0) {
        return NULL;
    }
    row = (s8)Grid_FindOccupant(cell[0], cell[1]);
    if (row <= 0) {
        return NULL;
    }
    base = *(f32 *)D_396E1C[row];
    if (!(a->pos[1] <= 90.0f + base)) {
        return NULL;
    }
    if (a->pos[1] + 90.0f < base) {
        return NULL;
    }
    return gRoomObjects[row];
}

/* Works out where a room object stands: the grid's origin plus 50 units a tile and 25 a half tile. Leaves `out` alone
   when the record is unused.
   File 2 only. */
#if 0
static void func_0063E350(Vec3 *out, DirRecord *r) {
    if (r == NULL || r->active == 0) {
        return;
    }
    if (out != NULL) {
        *out = *(Vec3 *)gRoomGrid;
        out->x += 50.0f * r->dx;
        out->z += 50.0f * r->dz;
        out->x += 0.5f * (50.0f * r->hx);
        out->z += 0.5f * (50.0f * r->hz);
    }
}
#endif

/* Finds how far a room object's item object must move to stand 51 units from the object's place, along the line between
   them on the ground: writes the move to `out` and returns 0, or returns 1 when they are less than a unit apart.
   File 2 only. */
#if 0
s32 func_0063E440(DirRecord *r, Vec3 *out) {
    Vec3 pos;
    Vec3 delta;
    Vec3 dir;

    func_0063E350(&pos, r);
    delta.x = pos.x - r->obj->pos[0];
    delta.y = pos.y - r->obj->pos[1];
    delta.z = pos.z - r->obj->pos[2];
    ((f32 *)&delta)[1] = 0.0f; /* match: a plain delta.y store goes through the cached member pointer */
    if (flvecCalcLength(&delta.x) < 1.0f) {
        return 1;
    }
    dir = delta;
    flvecNormalize(&dir.x);
    dir.x *= 51.0f;
    dir.y *= 51.0f;
    dir.z *= 51.0f;
    dir.x -= delta.x;
    dir.y -= delta.y;
    dir.z -= delta.z;
    *out = dir;
    return 0;
}
#endif

/* Clears the actor's per-frame fields, then runs the start-of-frame helpers (position displacement and matrix).
   File 2 only. */
void reset_player_frame_and_step(ActorD *a) {
    D_0023BF0C = 0;
    a->collMask = 0x1FFFF;
    a->collMask2 = 0;
    a->unkC92 = 0;
    a->unkD96 = 0;
    a->unkBB6 = 0;
    a->moveFlags = 0;
    a->unkBF4 = 0;
    a->unkBF6 = 0;
    if (D_4912C8[0] == 0) {
        a->unk54F = 1;
    }
    a->unkCBD = 0;
    a->unkFBB = 0;
    if (is_session_submode_1_or_2() == 1) {
        if (a->type == 0 && a->kind != gGamePlayerNo[0]) {
            memset(&a->unkF88, 0, 0x30);
        }
    }
    a->noHitTimer = 0;
    Player_Step(a);
    Char_RotatedDisplacement(a);
    Char_UpdateMatrix(a);
}

/* Whether player `id` cannot be caught: not in the game or down, failing the id's flag test, in state 0x1A, 0xA0 or
   0xB0 (byte 0x54B), in state 0x90 with byte 0x140 at 2, or in state 0x41 as character 2, 6 or 7.
   File 2 only. */
s32 func_0065A490(s32 id, ActorF2 *a) {
    if (test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(a) & 0xFF) {
        return 1;
    }
    if (test_actor_and_related_flag176_bit_zero_candidate(id) == 0) {
        return 1;
    }
    switch (a->motionKind) {
    case 0x1A:
    case 0xA0:
    case 0xB0:
        return 1;
    case 0x90:
        if (a->hitStrength == 2) {
            return 1;
        }
        break;
    case 0x41:
        if (a->unkBB0 == 2 || a->unkBB0 == 6 || a->unkBB0 == 7) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Claims or releases a player's timed slot and, in a running session, sends the new state to the other players.
   File 2 only. */
void claim_timed_slot(s32 slot, s32 set, s16 time, u8 owner) {
    ClaimMsg msg;
    u8 *claimed;
    u8 held;

    if (is_session_submode_1_or_2() == 1 && is_session_offline() == 0) {
        if (set != 0) {
            held = gClaimHolders[slot];
            if (held != 0xFF && held != gGamePlayerNo[0]) {
                gClaimTimes[slot] = 0;
            }
            gClaimTimes[slot] = time;
            gClaimCounts[slot]++;
        } else {
            gClaimTimes[slot] = time;
        }
        msg.slot = slot;
        msg.kind = 2;
        msg.size = 8;
        msg.type = 3;
        msg.set = set;
        msg.count = gClaimCounts[slot];
        func_001AF000(5, &msg, 1, 4);
        return;
    }
    if (set != 0) {
        claimed = &gClaimHolders[slot];
        held = *claimed;
        if (held != 0xFF && held != owner) {
            gClaimTimes[slot] = 0;
            return;
        }
        *claimed = owner;
        return;
    }
    gClaimHolders[slot] = 0xFF;
}

/* Hides the actor and sets its byte 0x32 to 0xFF.
   File 2 only. */
void func_006F21D0(ActorF2 *a) {
    a->visible = 0;
    a->noHitTimer = 0xFF;
}

/* Runs the handler for the actor's current substate.
   File 2 only. */
void func_006F6BE0(Thing *t) {
    (&jtbl_24A410)[t->act[1]](t);
}

/* Job: shows the message of the job's third argument for 60 frames and ends the job; unless test_selected_player_BA0_mask20000 allows the
   local player, the map cannot be opened any more.
   File 2 only. */
void func_006FB020(Job *job) {
    if (test_selected_player_BA0_mask20000() != 0) {
        job->step = 4;
    } else {
        gGame.unkB9 = 3;
    }
    TimedText_ShowMode0((u16)job->args[2], 60);
    Job_Clear(job);
}

/* Runs the handler for the actor's current substate.
   File 2 only. */
void func_006FE170(Thing *t) {
    (&jtbl_24A570)[t->act[1]](t);
}

/* Hides the actor: its flags at 0x546 become 0xF, its bytes 0x32 and 0xC55 0xFF and 0.
   File 2 only. */
void func_006FE870(ActorF2 *a) {
    a->visible = 0;
    a->moveFlags = 0xF;
    a->noHitTimer = 0xFF;
    a->unkC55 = 0;
}

/* Runs the handler for the actor's current substate.
   File 2 only. */
void func_006FF230(Thing *t) {
    jtbl_0074FF90[t->act[1]](t);
}

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it.
   File 2 only. */
void func_00703560(Npc *n) {
    switch (n->state) {
    case 0:
        func_00703650(n);
        break;
    case 1:
        func_007036D0(n);
        break;
    case 2:
        func_00703740(n);
        break;
    case 3:
        func_00703710(n);
        break;
    case 5:
        func_007036F0(n);
        break;
    case 6:
        func_00703700(n);
        break;
    case 7:
        func_00703720(n);
        break;
    case 4:
        func_00703730(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Hides the actor: its flags at 0x546 become 0xF, its bytes 0x32 and 0xC55 0xFF and 0.
   File 2 only. */
void func_007046A0(ActorF2 *a) {
    a->visible = 0;
    a->moveFlags = 0xF;
    a->noHitTimer = 0xFF;
    a->unkC55 = 0;
}

/* Runs the interaction update of mode 2 for player p with b - 0x10. Returns 2.
   File 2 only. */
s32 func_00707E90(DrawObjFull *p, u8 b) {
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (u8)(b - 0x10), p);
    return 2;
}

/* Puts the actor in action 0xA, step 0.
   File 2 only. */
void func_00708D80(ActorF2 *a) {
    a->act[0] = 0xA;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Hides the actor.
   File 2 only. */
void func_00709BF0(ActorF2 *a) {
    a->visible = 0;
}

/* Sets bit 4 of byte 0x45 of the actor's enemy set.
   File 2 only. */
void func_0070D200(ActorF2 *a) {
    gEnemySets[a->unkBB0].dead |= 0x10;
}

/* Saves the actor's action and step, starts the given ones with their timers (func_0070DE90) and sets its message
   number (0xC54) to 1.
   File 2 only. */
void func_0070DE40(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_0070DE90(a);
    a->unkC54 = 1;
}

/* Whether the actor stands in the box x 6250 to 6850, z 6550 to 7150.
   File 2 only. */
s8 func_0070FA20(ActorF2 *a) {
    f32 x = a->pos[0];
    f32 z;

    if (x < 6250.0f) {
        return 0;
    }
    if (x > 6850.0f) {
        return 0;
    }
    z = a->pos[2];
    if (z < 6550.0f) {
        return 0;
    }
    return !(z > 7150.0f);
}

/* Puts the actor in action 1, step 8.
   File 2 only. */
void func_00710190(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

typedef struct {
    s32 v[2][4];
} Times16;
extern Times16 D_0074EF10;

void Char_StartMotionIfNew(Thing *t, s32 motion, f32 start);
void func_0058D260(Thing *t);
void func_0058D2D0(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
extern u32 gScriptCounters[];

/* Enemy_StepFollowRoute's walk step for another enemy: step 0 starts motion 1 (unless it is already playing) and sets
   its route goal; step 1 hands over to func_0058D260 when the timer at 0xE runs out, or to func_0058D2D0 once a
   target is picked (with sound 4 or 5 when it stands), and otherwise turns toward the goal at 0xC60.
   File 2 only. */
void func_0058BB30(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        Char_StartMotionIfNew((Thing *)a, 1, 0.0f);
        activate_actor_animation_track_banks(a);
        if (gNavNodeCount > 0) {
            if (a->unkBFC != 1 || a->unkBFD != 1) {
                Enemy_UpdateRouteGoal(a, 0, a->unkBB5);
            } else {
                Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            }
        }
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            func_0058D260((Thing *)a);
        } else if (Thing_PickTarget(a, 0xFA) != 0) {
            func_0058D2D0((Thing *)a);
            if (a->unkBB8.byte[3] == 0) {
                request_spatial_actor_sound_bank12((Thing *)a, (random_number(1) & 1) + 4, 0);
            }
        } else if (gNavNodeCount > 0) {
            Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            a->rot[1] += S16_ClampAbs(func_00346C50(a->pos, a->unkC60) - a->rot[1], a->unkBF6);
        }
        tick_actor_animation_tracks_candidate(a, gEnemySpeeds[a->unkBB8.byte[1]][0]);
        break;
    }
}

/* Job: ends at once for a computer partner; otherwise sets script counter 2 to the difficulty's entry of
   D_0074EF10 (the first row offline, the second online), then ends.
   File 2 only. */
void func_006FB9F0(Job *j) {
    Times16 t = D_0074EF10;
    ActorD *p = &gPlayers[j->player];

    if (p->unkBB4 != 0) {
        Job_Clear(j);
        return;
    }
    if (is_session_offline() == 1) {
        gScriptCounters[2] = t.v[0][gGame.difficulty % 4];
    } else {
        gScriptCounters[2] = t.v[1][gGame.difficulty % 4];
    }
    Job_Clear(j);
}

Times16 D_0074EF10 = {
    { { 9000, 3600, 1800, 1800 }, { 3600, 1500, 1350, 600 } },
};
