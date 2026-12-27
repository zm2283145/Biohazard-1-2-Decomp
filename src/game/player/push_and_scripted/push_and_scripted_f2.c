/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_f2.c */
/* Pushing objects, holding and releasing others, scripted walking. */

#include "common.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "savedtarget.h"
#include "gamecond.h"

s32 Char_CheckZonesAndIdle(ActorD *a);
void TimedText_ShowMode2For60(s32 id);
extern u8 D_0071DC78[];
void Char_DropHeldItems(ActorD *a, s32 x);
void Char_RunAction(ActorD *a);
void Char_SaveStart(ActorD *a);
void Char_StartMotionRef(ActorD *a, void *ref, f32 start, f32 blend);
s32 Char_TakeMotionChange(ActorD *a);
void activate_actor_animation_track_banks(ActorD *a);
void or_primary_animation_track_flags_82(ActorD *a);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(ActorD *a);
void serialize_actor_state_message_candidate(ActorD *a, s32 x);
void set_resource_instance_high_flag(u8 a, s32 b);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
extern f32 D_00239DDC;
extern u8 D_0023AC58;
extern u8 D_006DC128[];
extern u8 D_006DC188[];
extern u8 D_006DC198[];
extern u8 D_006DC1C8[];

void Char_ClearStart(ActorD *a);
s16 Char_GetTurnSpeed(ActorD *a);
void Char_StartMotion(ActorD *a, s16 id, f32 start, f32 blend);
void Player_StartYawModelTask(ActorD *a, u8 model, u8 b);

extern ActorD gPlayers[];
extern s32 D_24AFCC;
extern u8 D_00760631[];

/* A pool entry of 0xDB0 bytes whose first two bytes say it is in use and shown. */
typedef struct PoolEntry {
    s8 active; /* 0x00 */
    s8 visible; /* 0x01 */
    u8 padding[0xDB0 - 2];
} PoolEntry;
extern PoolEntry gEnemyPool[];
void func_007101B0(PoolEntry *e, u8 id, s32 a, u8 b);

u8 D_006DC170[32] = {
    0x10, 0, 0, 0, 0xE2, 2, 0xE2, 2, 0x10, 0, 0, 0, 0xE3, 2, 0xE3, 2,
    0x10, 0, 0, 0, 0xE0, 2, 0xE0, 2, 0x10, 0, 0, 0, 0xDE, 2, 0xDE, 2,
};

u8 D_006DC190[16] = {
    0x10, 0, 0, 0, 0xDF, 2, 0xDF, 2, 0x10, 0, 0, 0, 0xDD, 2, 0xDD, 2,
};

u8 D_006DC1A0[48] = {
    0x10, 0, 0, 0, 0xE1, 2, 0xE1, 2, 0x10, 0, 0, 0, 0xDD, 2, 0xDD, 2, 0x10, 0, 0, 0, 0xE1, 2, 0xE1, 2,
    0x10, 0, 0, 0, 0x4D, 2, 0x4D, 2, 0x10, 0, 0, 0, 0x49, 2, 0x49, 2, 0x10, 0, 0, 0, 0xE3, 2, 0xE3, 2,
};

u8 D_006DC3C0[16] = {
    0x10, 0, 0, 0, 0xF6, 0, 0xF6, 0, 0x10, 0, 0, 0, 0xF4, 0, 0xF4, 0,
};

/* Returns 0.
   File 2 only. */
s32 func_00604230(void) {
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 func_00604240(void) {
    return 0;
}

/* In step 3 a coin flip either raises the player's value at 0xBD4 by 10 (to at most 100) and shows text 0x16, or clears
   it and shows text 0x17. Returns 1 when it did, or when the zone and idle check ends the action.
   File 2 only. */
s32 func_006049E0(ActorD *a) {
    u8 reset;

    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    if (a->act[2] != 3) {
        return 0;
    }
    /* match: the conditional form puts the flag in the original's register; `== 0` does not. */
    reset = (random_number(1) & 1) ? 0 : 1;
    if (reset != 0) {
        a->unkBD4 = a->unkBD4 + 10.0f;
        if (!(a->unkBD4 <= 100.0f)) {
            a->unkBD4 = 100.0f;
        }
    } else {
        a->unkBD4 = 0.0f;
    }
    if (reset != 0) {
        TimedText_ShowMode2For60(0x16);
    } else {
        TimedText_ShowMode2For60(0x17);
    }
    return 1;
}

/* Returns 0.
   File 2 only. */
s32 func_00604B80(void) {
    return 0;
}

/* Action-phase handler: phase 2 moves to phase 3 on flag 0x80 or when the stick value at 0xFB6 is above -0x40, phase 3
   ends once the value at 0x204 reaches 10, and phase 4 restarts the action as action 1 when any direction flag is held
   (returning 1). Returns 1 as well when the zone check ends the action.
   File 2 only. */
s32 route_actor_by_stick(ActorD *a) {
    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    switch (a->act[2]) {
    case 2:
        if ((a->unkF90 & 0x80) || a->unkFB6 > -0x40) {
            a->act[2] = 3;
        }
        break;
    case 3:
        if (!(a->unk200[1] < 10.0f)) {
            a->act[2] = 0xFF;
        }
        break;
    case 4:
        if (a->unkF90 & 0xF) {
            a->unkCEA |= 0x20;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_RunAction(a);
            return 1;
        }
        break;
    }
    return 0;
}

/* Action-phase handler: a player whose virus count has reached the character's limit drops what they hold and goes to
   action 4 step 9 (returning 1). Otherwise phase 0 sets byte 0xCE5 to 0x28, and phases below 10 end once the 0xCE5
   count is used up.
   File 2 only. */
s32 check_virus_gauge_full(ActorD *a) {
    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    if (a->unkBC4.word >= gVirusMax[a->unkBB0]) {
        a->unkBB8.word |= 0x140;
        Char_DropHeldItems(a, 0);
        a->motionKind = 0xA0;
        a->act[0] = 4;
        a->act[1] = 9;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0;
        return 1;
    }
    if (a->act[2] == 0) {
        a->unkCE5 = 0x28;
    } else if (a->act[2] < 0xA) {
        if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(a) <= 0) {
            a->unkCE5 = 0x28;
            a->act[2] = 0xA;
            serialize_actor_state_message_candidate(a, 1);
            return 1;
        }
    }
    return 0;
}

/* Action-phase handler for steps 0xA and 0xB: turns the actor left or right by 364 units a frame (twice that with the
   option byte set) while the left or right flag is held, and leaves the phase when the button is released. Returns 1
   when the zone check ends the action.
   File 2 only. */
s32 steer_actor_yaw(ActorD *a) {
    s16 step = 0x16C;
    s32 flags;

    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    switch (a->act[2]) {
    case 0xA:
    case 0xB:
        step *= (s16)(gOptions.halfRate ? 2 : 1);
        if (a->unkF90 & 8) {
            a->rot[1] -= step;
        }
        if (a->unkF90 & 4) {
            a->rot[1] += step;
        }
        flags = a->unkF90;
        if (!(flags & 0x10) || !(flags & 0x440)) {
            a->act[2] = 0xFF;
        }
        break;
    }
    return 0;
}

/* Action-state handler: marks the actor busy (status flags, byte 0x54B = 0x2B), starts the motion set entry at
   D_0071DC78 (phase 0 sets the state up and falls into phase 1) and plays it from then on.
   File 2 only. */
void func_00605820(ActorD *a) {
    a->moveFlags |= 0x1F;
    a->unkBBC.word |= 0x40;
    a->noHitTimer = 0xFF;
    a->unk54F = 0;
    a->unkBB8.word |= 0x800;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2B;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0;
        set_resource_instance_high_flag(a->unkC8C, 0);
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_0071DC78, 0.0f, 0.0f);
        activate_actor_animation_track_banks(a);
        return;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Plays the motion reference of descriptor 0x2D6 with the actor flags set and binds a callback task, waits for the
   animation and then returns to the base action with motion 0x2050.
   File 2 only. */
void play_descriptor_2d6_with_task(ActorD *a) {
    a->moveFlags |= 0x1F;
    a->unkBBC.word |= 0x40;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2B;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006DC128, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        Player_StartYawModelTask(a, a->doorModel, 3);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2]++;
        }
        break;
    case 3:
        a->motionKind = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Turns the actor by its turn speed, one way in step 0x75 and the other in step 0x76, while it holds motion 0x2DE; goes
   to action 1 step 0x74 when the motion set changes.
   File 2 only. */
void steer_by_state_75_76(ActorD *a) {
    a->moveFlags |= 0x14;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return;
    }
    switch (a->act[1]) {
    case 0x75:
        a->rot[1] -= Char_GetTurnSpeed(a);
        break;
    case 0x76:
        a->rot[1] += Char_GetTurnSpeed(a);
        break;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2D;
        a->unkD14 = 1;
        Char_ClearStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
        if (a->motion != 0x2DE) {
            switch (a->act[1]) {
            case 0x75:
                Char_StartMotionRef(a, D_006DC188, 0.0f, 20.0f);
                break;
            case 0x76:
                Char_StartMotionRef(a, D_006DC188, 0.0f, 20.0f);
                break;
            }
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Plays motion 0x2DE: step 0x77 without turning, steps 0x78 and 0x79 turning the actor one way or the other by its turn
   speed; goes to action 1 step 0x74 when the motion set changes.
   File 2 only. */
void steer_states77_78_79(ActorD *a) {
    a->moveFlags |= 0x14;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return;
    }
    switch (a->act[1]) {
    case 0x77:
        break;
    case 0x78:
        a->rot[1] -= Char_GetTurnSpeed(a);
        break;
    case 0x79:
        a->rot[1] += Char_GetTurnSpeed(a);
        break;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
    case 1:
        a->act[2]++;
        a->motionKind = 0x2E;
        a->unkD14 = 1;
        Char_ClearStart(a);
        if (a->motion != 0x2DE) {
            Char_StartMotionRef(a, D_006DC188, 0.0f, 20.0f);
            activate_actor_animation_track_banks(a);
        }
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Plays motion 0x2DF: step 0x7A without turning, steps 0x7B and 0x7C turning the actor one way or the other by its turn
   speed; goes to action 1 step 0x74 when the motion set changes.
   File 2 only. */
void steer_states7a_7b_7c(ActorD *a) {
    a->moveFlags |= 0x14;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return;
    }
    switch (a->act[1]) {
    case 0x7A:
        break;
    case 0x7B:
        a->rot[1] += Char_GetTurnSpeed(a);
        break;
    case 0x7C:
        a->rot[1] -= Char_GetTurnSpeed(a);
        break;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
    case 1:
        a->act[2]++;
        a->motionKind = 0x2F;
        a->unkD14 = 1;
        Char_ClearStart(a);
        if (a->motion != 0x2DF) {
            Char_StartMotionRef(a, D_006DC190, 0.0f, 20.0f);
            activate_actor_animation_track_banks(a);
        }
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Plays the motion reference of descriptor 0x2DD, waits for the animation and switches to action 1 step 0x74.
   File 2 only. */
void play_descriptor_2dd_then_state_74(ActorD *a) {
    a->moveFlags |= 0x14;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2D;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006DC198, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[0] = 1;
            a->act[1] = 0x74;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
        }
        break;
    }
}

/* Plays the motion reference of descriptor 0x2E1, waits for the animation and then returns to the base action with
   motion 0x2050.
   File 2 only. */
void play_descriptor_2e1_then_return(ActorD *a) {
    a->moveFlags |= 0x14;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2D;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006DC1A0, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->motionKind = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Plays the motion reference of descriptor 0x2E3, then turns the actor half a circle and switches to action 1 step
   0x74.
   File 2 only. */
void play_descriptor2e3_turn_half_circle(ActorD *a) {
    a->moveFlags |= 0x14;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x2D;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006DC1C8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        a->rot[1] += 0x8000;
        Char_StartMotionRef(a, D_006DC170, 0.0f, 0.0f);
        a->act[0] = 1;
        a->act[1] = 0x74;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        break;
    }
}

/* Plays visual 0x37 at the global animation speed: starts its motion reference, waits for the animation and then
   returns to the base action with motion 0x2050.
   File 2 only. */
void play_visual37_descriptorf6(ActorD *a) {
    if (Char_TakeMotionChange(a) != 0) {
        a->motionKind = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->motionKind = 0x37;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006DC3C0, 0.0f, 10.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, D_00239DDC) == 1) {
            a->act[2]++;
        }
        break;
    case 3:
    case 0xFF:
        a->motionKind = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Plays visual 0x42 at unit rate: starts its motion reference, waits for the animation and then returns to the base
   action with motion 0x2050.
   File 2 only. */
void play_visual_42_then_return(ActorD *a) {
    if (Char_TakeMotionChange(a) != 0) {
        a->motionKind = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->motionKind = 0x42;
        a->unkD14 = 1;
        Char_SaveStart(a);
    case 1:
        a->act[2]++;
        a->unkBC0 = 1.0f;
        Char_StartMotionRef(a, &D_0023AC58, 0.0f, 10.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2]++;
        }
        break;
    case 3:
        a->motionKind = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* The player with status flag 0x20000000 whose byte at 0xCC0 equals the given actor's; NULL when there is none.
   File 2 only. */
ActorD *func_0060F750(ActorD *a) {
    u32 i;
    ActorD *e;

    for (i = 0; i < D_24AFCC; i++) {
        e = &gPlayers[i];
        if ((e->unkBB8.word & 0x20000000) && a->unkCC0 == e->unkCC0) {
            return e;
        }
    }
    return NULL;
}

/* Passes the pool entry of the actor's character to func_007101B0 when the entry is in use and shown.
   File 2 only. */
void func_0060F7C0(ActorD *a) {
    u8 slot = a->unkB35;
    u8 id = D_00760631[slot * 0x60];
    PoolEntry *e = &gEnemyPool[id];

    if (e == NULL || e->active == 0 || e->visible == 0) {
        return;
    }
    func_007101B0(e, id, slot * 0x60, slot);
}
