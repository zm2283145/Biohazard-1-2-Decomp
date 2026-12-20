/* FILE 1 ONLY | game > enemies > leechman > leechman_leave_room_f1.c */
/* Leechman (type 27), File 1: the room's points where it comes out and leaves, the steps that turn it while idle,
 * make it leave its room and grab, and the timers each step starts with. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "talkcond.h"
#include "game.h"
#include "job.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

/* A leechman at a room point (from 0xD0C; File 2: 0xD24). */
typedef struct {
    u8 pad0[VER(0xD0C, 0xD24)];
    f32 point[3];
    u8 padD18[0xD2E - 0xD18];
    s16 unkD2E;
} RoomPointView;
extern u8 gFrameStep;
extern s8 gRoomLeechmanPointCounts[];
extern f32 *D_006FC040[];
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s8 Leechman_FindNearestRoomPoint(DrawObjFull *o, f32 *point);
void EnemySet_RecordRoomChangeAndTell(DrawObjFull *o, s32 a, s32 b);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void Room_StartPairCurveOnce(s32 room, s32 point);
void Leechman_PlayMotion(DrawObjFull *o, s32 motion,
                                                                                       f32 start);
void Leechman_StartAction(DrawObjFull *o, s32 act, s32 step);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
s16 S16_ClampAbs(s16 v, s16 lim);
s32 Thing_TakeCandidateTarget(DrawObjFull *o);
void Leechman_ChooseAction(DrawObjFull *o);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 a, s32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 Leechman_FindTargetOrItem(DrawObjFull *o);
void Leechman_ChooseIdleStep(DrawObjFull *o);
void Leechman_NoticeTarget(DrawObjFull *o);
s32 Leechman_IsRoomClosed(u8 a, u16 room);

typedef struct {
    s16 v[8];
} Delays8;
Delays8 D_006D7020 = { { 1, 1, 1, 1, 1, 1, 2, 2 } };
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 p);
void Leechman_RollTurnSide(Thing *t);

/* Action 1, step 2: turns on the spot while idle, 1.5 degrees a frame, until its wait runs out (then it picks an
   idle step) or it finds a target or an item to go for.
   File 1 only. */
void Leechman_TurnWhileIdleStep(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->act[3] != 0) {
            ((Thing *)o)->unk9A = gFrameStep * 0x111;
            Leechman_PlayMotion(o, 8, 0.0f);
        } else {
            ((Thing *)o)->unk9A = gFrameStep * -0x111;
            Leechman_PlayMotion(o, 7, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->unk92 += ((Thing *)o)->unk9A;
        if (--o->timer1 < 0) {
            Leechman_ChooseIdleStep(o);
        } else if (Leechman_FindTargetOrItem(o) != 0) {
            Leechman_NoticeTarget(o);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Action 1, step 12: leaves its room: moves to the room's nearest leechman point, plays one motion, tells the other
   players it has moved to room 0x23 and goes to action 5, step 0.
   File 1 only. */
void Leechman_LeaveRoomStep(DrawObjFull *o) {
    Thing *t = (Thing *)o;
    RoomPointView *v = (RoomPointView *)o;

    o->moveFlags |= 5;
    t->noFloor = 1;
    o->unk31[1] = 0xFF;
    t->enemyFlags |= 0x201;
    t->unkC37 = 0;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Leechman_PlayMotion(o, 6, 0.0f);
        o->act[3] = Leechman_FindNearestRoomPoint(o, v->point);
        *(Vec3 *)o->pos = *(Vec3 *)v->point;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            v->unkD2E = 0;
            EnemySet_RecordRoomChangeAndTell(o, 0x23, 0x33);
            Leechman_StartAction(o, 5, 0);
        }
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 64.0f, 1.0f) != 0) {
            Room_StartPairCurveOnce((s8)o->room, (s8)o->act[3]);
        }
        break;
    }
}

/* Action 2, step 1: reaches for its target with one motion, turning toward it; when the motion ends it chooses its
   next action, and when the target answers the grab it takes the target and goes to action 2, step 2 or 3.
   File 1 only. */
void Leechman_GrabAttackStep(DrawObjFull *o) {
    Thing *t = (Thing *)o;

    if (o->unk24 != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            Leechman_PlayMotion(o, 0xE, 0.0f);
            t->grabAnswer = 0;
            o->unkF4[0x21] &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x4C, 1);
            break;
        case 1:
            o->unk92 += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                o->unkF4[0x21] |= 1;
                Leechman_ChooseAction(o);
                break;
            }
            if (t->grabAnswer == 1 && Thing_TakeCandidateTarget(o) != 0) {
                request_spatial_actor_sound_bank12(o, 0xE, 0);
                if (t->hitWhere == 0) {
                    Leechman_StartAction(o, 2, 2);
                    break;
                }
                Leechman_StartAction(o, 2, 3);
            }
            break;
        }
    }
}

/* Sets the timers an enemy starts its action and step with: action 1 by step (step 0 from D_006D7020), action 4's
   even steps below 8 by the difficulty; then picks the motion variant.
   File 1 only. */
void Leechman_SetStepTimers(Thing *t) {
    Delays8 tbl;

    t->timer1 = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            tbl = D_006D7020;
            t->timer1 = tbl.v[random_number(1) & 7];
            break;
        case 2:
        case 4:
        case 7:
            t->timer1 = (random_number(1) % 0x3C + 0x1E) / gFrameStep;
            break;
        case 5:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        case 3:
            t->timer1 = (random_number(1) % 0x12C + 0x12C) / gFrameStep;
            break;
        }
        break;
    case 4:
        if (t->act[1] < 8) {
            if ((t->act[1] & 1) == 0) {
                t->timer1 = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(
                    t, t->unkC2A);
            }
        }
        break;
    }
    Leechman_RollTurnSide(t);
}

/* Finds the room's leechman point nearest to the leechman, within 10000 units, copies it to `out` and returns its
   number; returns -1 for a room that is closed or has no points, or when none is near enough.
   File 1 only. */
s8 Leechman_FindNearestRoomPoint(DrawObjFull *o, f32 *out) {
    f32 dist;
    f32 nearest = 10000;
    s32 i;
    s32 best = -1;
    f32 *points;

    if ((s8)Leechman_IsRoomClosed(*((u8 *)&o->motionSpeed + 1), o->room) != 0) {
        return -1;
    }
    points = D_006FC040[o->room];
    if (points == NULL) {
        return -1;
    }
    for (i = 0; i < gRoomLeechmanPointCounts[o->room]; i++) {
        dist = flvecCalcDistance(o->pos, points + i * 3);
        if (dist < nearest) {
            nearest = dist;
            best = i;
        }
    }
    if (best >= 0) {
        *(Vec3 *)out = *(Vec3 *)(D_006FC040[o->room] + best * 3);
    }
    return best;
}

extern DrawObjFull gPlayers[]; /* the players */
u16 random_number(s32 n);
extern s8 gRoomLeechmanPointCounts[]; /* per room: how many points it has for a leechman to come out at */
extern f32 *D_006FC040[]; /* and the points (3 floats each) */
extern ItemSlot gRoomItems[];
extern s8 D_0023BE14; /* how many players are in the game */

/* match: a macro, not a function: the original writes the search out in each case */
#define KEEP_NEAREST_POINT(from)                                                                                       \
    for (k = 0; k < gRoomLeechmanPointCounts[at]; k++) { \
        f32 dist = flvecCalcDistance(from, points + k * 3);                                                            \
                                                                                                                       \
        if (dist < bestDist) {                                                                                         \
            bestDist = dist;                                                                                           \
            best = (u8)k;                                                                                              \
        }                                                                                                              \
    }

/* Picks the point of a room where a leechman comes out: nearest to a certain item (modes 0 and 1), to a player (2
   and 3), or at random; returns its number, or 255 when the room has none.
   File 1 only. */
u8 Leechman_PickSpawnPoint(s32 room, s8 mode) {
    u8 best = 0xFF;
    f32 bestDist = 10000;
    f32 *points;
    s32 at = (u8)room;
    s8 k;
    s32 i;
    ItemSlot *it;
    DrawObjFull *p;

    points = D_006FC040[at];
    if (points == NULL) {
        return 0xFF;
    }
    switch (mode) {
    case 0:
    case 1:
        for (it = gRoomItems, i = 0; i < 256; i++, it++) {
            if (it->active != 0 && it->owner == 0 && (it->flags & 1) && (u8)it->room == (u8)room &&
                it->itemId == 0x3200) {
                KEEP_NEAREST_POINT(it->pos);
            }
        }
        break;
    case 2:
        for (p = gPlayers, i = 0; i < D_0023BE14; i++, p++) {
            if (p->active != 0 && p->room == at && (p->status & 2)) {
                KEEP_NEAREST_POINT(p->pos);
            }
        }
        break;
    case 3:
        for (p = gPlayers, i = 0; i < D_0023BE14; i++, p++) {
            if (p->active != 0 && p->room == at) {
                KEEP_NEAREST_POINT(p->pos);
            }
        }
        break;
    default:
        best = (random_number(1) % gRoomLeechmanPointCounts[at]) & 0xFF;
        break;
    }
    return best;
}
