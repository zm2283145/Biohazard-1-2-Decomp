/* BOTH GAMES | game > enemies > thanatos > thanatos_8.c */
/* Thanatos Tyrant (type 43). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    u8 pad0[VER(0xD50, 0xD50)];
    s16 timer; /* 0xD50 */
} V6C0A30;

extern s8 D_0023BFFC;
extern u8 gFrameStep;
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);
s32 func_006C0BE0(Thing *t);
s32 Thanatos_ShouldLeaveForTarget(Thing *t);

extern u8 *D_0023BFF4;
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
extern void (*D_00707B10[])(Thing *t);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

#ifndef VERSION_F2
void Thanatos_StrikeStep(Enemy *t);
void Thanatos_TurnAndWatchTarget();
#endif

#ifndef VERSION_F2
/* Attacks. */
void (*D_00707B10[4])(Enemy *t) = {
    (void (*)(Enemy *t))Thanatos_StrikeStep, (void (*)(Enemy *t))Thanatos_StrikeStep,
    (void (*)(Enemy *t))Thanatos_TurnAndWatchTarget, (void (*)(Enemy *t))Thanatos_StrikeStep,
};
#endif

#ifdef VERSION_F1
/* Plays the actor's current motion, waits out its timer and the end of the animation, then branches on the result of
   func_006C0BE0: starts the follow-up action 8, arms the 0xD50 timer, or hands over.
   File 1 only. */
void Thanatos_WaitStep(Thing *t) {
    V6C0A30 *v = (V6C0A30 *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006C4300(t, t->act[1], 0, 0.0f, 20.0f);
        t->tellOthers = 0x3D;
        break;
    case 0:
        t->act[2] = 1;
        func_006C4300(t, t->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_0023BFFC = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            if (D_0023BFFC != 0) {
                func_006C4410(t);
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            switch (func_006C0BE0(t) & 0xFF) {
            case 1:
                t->act[0] = 8;
                t->act[1] = 0;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                break;
            case 2:
            case 3:
                v->timer = 0x12C / gFrameStep;
                if (Thanatos_ShouldLeaveForTarget(t) != 0) {
                    t->act[0] = 1;
                    t->act[1] = 4;
                    t->act[2] = 0xFF;
                    t->act[3] = 0;
                }
                break;
            default:
                func_006C4410(t);
                break;
            }
        }
        break;
    }
}

s32 Enemy_IsRunByThisMachine(Thing *t);
s8 Enemy_FindNextRouteDoorPose(Thing *t, s8 *id, s32 *yaw, f32 *pos);
s8 Thanatos_GetRoomFloorBand(u16 room, f32 *pos);

#ifdef NON_MATCHING /* 5 words off: the original fills the room check's return 1 into the b delay slot and moves the ld ra into
                       the return 2 branch; here they swap. Nested ifs, a switch, a ret variable and inlines did not move it. */
/* Picks how the Tyrant goes on from waiting. Returns 0 to stay (not run here, in room 0x56, someone it wants very
   much, or no next door on its route), 1 to go to the door (a room other than 0x50 and 0x56, or the door on its own
   floor), 2 when the door is on a higher floor band and 3 when it is on a lower one.
   File 1 only. */
s32 func_006C0BE0(Thing *t) {
    s16 i;
    s8 here;
    s8 there;
    s32 ret;

    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    if (t->room == 0x56) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (t->interest[0][i] > 250) {
            return 0;
        }
    }
    if (Enemy_FindNextRouteDoorPose(t, &t->doorId, &t->standHeading, t->standPos) == 0) {
        return 0;
    }
    if (t->room != 0x56 && t->room != 0x50) {
        return 1;
    }
    here = Thanatos_GetRoomFloorBand(t->room, t->pos);
    there = Thanatos_GetRoomFloorBand(t->room, t->standPos);
    if (here == -1 || there == -1) {
        return 0;
    }
    if (here == there) {
        return 1;
    }
    if (here < there) {
        return 2;
    }
    ret = 0;
    if (here > there) {
        ret = 3;
    }
    return ret;
}
#endif

/* Runs the handler for the actor's sub-action and sets player flag 0x50.
   File 1 only. */
void Thanatos_Attack(Thing *t) {
    D_00707B10[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}
#endif

/* The motion of each strike step, and its two strike sizes. */
extern u8 D_0023B2C0[4];
extern u8 D_0023B2C8[4][2];
extern u8 D_0023B2A8[8];
extern s16 D_0023B2B0[4];
extern s16 D_0023B2B8[4];
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void Thanatos_SetTurnToPoint(Thing *t, Vec3 *p, s16 rate);
s32 Thanatos_IsInStrikeFrames(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);

/* Action 2, steps 0, 1 and 3: strikes at its target with the step's motion (D_0023B2C0), turned toward it first when
   it is out of view, setting its two strike sizes (0xC78, 0xC68) from D_0023B2C8. It stops (func_006C4410) on the
   motion's event bit 0x40. Past the step's frame (D_0023B2A8) it turns after a target that has left its view, as
   Thanatos_TurnAndWatchTarget does.
   File 2 clears its motion tracks from step 0xFF too, and in step 1 waits until the target is out of view.
   Both games. */
void Thanatos_StrikeStep(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006C4300(t, D_0023B2C0[t->act[1]], 0, 0.0f, 10.0f);
#ifdef VERSION_F2
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
#endif
        if (Thing_IsInView(t, ((Thing *)D_0023BFF4)->pos, 0x1554) == 0) {
            Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)D_0023BFF4)->pos, 0xB6);
        }
        t->unkC80 = 1;
        t->unkC81 = 1;
        t->unkC70.v[2] = D_0023B2C8[t->act[1]][0];
        t->unkC68 = D_0023B2C8[t->act[1]][1];
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        if (Thing_IsInView(t, ((Thing *)D_0023BFF4)->pos, 0x1554) == 0) {
            Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)D_0023BFF4)->pos, 0xB6);
        }
        t->unkC80 = 1;
        t->unkC81 = 1;
        t->unkC70.v[2] = D_0023B2C8[t->act[1]][0];
        t->unkC68 = D_0023B2C8[t->act[1]][1];
        func_006C4300(t, D_0023B2C0[t->act[1]], 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        /* File 2 waits until the target is out of view. */
#ifdef VERSION_F2
        if (Thing_IsInView(t, ((Thing *)D_0023BFF4)->pos, 0x1554) == 0) {
#else
        if (Thing_IsInView(t, ((Thing *)D_0023BFF4)->pos, 0x1554) != 0) {
#endif
            t->act[2] = 2;
            t->timer0 = -1;
        }
        /* fall through */
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (((MotionTrack *)&t->layers[0])->event & 0x40) {
            func_006C4410(t);
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (!(t->layers[0].frame < (f32)D_0023B2A8[t->act[1]])) {
            if (Thing_IsInView(t, ((Thing *)D_0023BFF4)->pos, 0x1554) == 0) {
                t->act[3] = 1;
                Thanatos_SetTurnToPoint(t, (Vec3 *)((Thing *)D_0023BFF4)->pos, D_0023B2B8[t->act[1]]);
            } else {
                t->act[3] = 99;
            }
        }
        break;
    case 1:
        if (Thing_IsInView(t, ((Thing *)D_0023BFF4)->pos, D_0023B2B0[t->act[1]]) != 0) {
            t->act[3]++;
        } else if (Thanatos_IsInStrikeFrames(t) != 0) {
            t->rot[1] += t->unk9A;
        }
        break;
    }
}

#ifdef VERSION_F1
/* Tells whether something blocks the line from the actor to its current target (D_0023BFF4).
   File 1 only. */
s32 Thanatos_IsPathToTargetBlocked(u8 *o) {
    s32 hit;

    return Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), (f32 *)(D_0023BFF4 + 0x38), 0x20FFFF, 0, &hit) != 0;
}
#endif
