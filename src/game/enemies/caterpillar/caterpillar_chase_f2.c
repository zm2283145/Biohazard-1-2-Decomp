// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_chase_f2.c */
#include "common.h"
/* The caterpillar (enemy type 10): chasing its target across the room. */

#ifdef VERSION_F2
#include "caterpillar_chase_f2.h"

/* File 2 only. */
static inline void show_itself(Thing *t) {
    if (t->def == 0) {
        t->contactFlags = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)t, 0x92, 1);
    }
}

/* Starts the motion it chases with, or goes on with it.
   File 2 only. */
static inline void start_crawl_motion(Thing *t) {
    if (D_0073C536[0] != t->motionTracks[0].motion) {
        Caterpillar_SetMotion((ActorF2 *)t, 3, 0, 0.0f, 10.0f);
    } else {
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
    }
}

/* Comes to rest, out of reach of hits.
   File 2 only. */
static inline void stop_crawling(Thing *t) {
    t->act[2] = 3;
    t->contactFlags |= 1;
    Caterpillar_SetMotion((ActorF2 *)t, 4, 0, 0.0f, 10.0f);
}

/* Goes on to the next node of the route to its target.
   File 2 only. */
static inline void next_route_node(Thing *t) {
    t->node = t->nextNode;
    t->nextNode = resolve_actor_route_goal((u8 *)t, t->targetIndex, t->goalPos, D_0024B1F4->pos, t->pos);
    t->timer1 = 600 / gFrameStep;
}

/* How far it is from the next place of its route, on the floor.
   File 2 only. */
static inline f32 measure_goal_distance(Thing *t) {
    D_24B1EC = t->goalPos[0] - t->pos[0];
    D_24B1E8 = t->goalPos[2] - t->pos[2];
    return Math_SafeSqrt(D_24B1EC * D_24B1EC + D_24B1E8 * D_24B1E8);
}

/* When its goal is not in the half before its head, stops the chase to turn round, by the side the goal is on.
   File 2 only. */
#define TURN_BACK_IF_BEHIND(bone)                                       \
    bone = *((ChaseModelBones *)t->model)->head;                        \
    from.x = bone.m[3][0];                                              \
    from.y = bone.m[3][1];                                              \
    from.z = bone.m[3][2];                                              \
    side = Enemy_GetViewSide((ActorD *)t, &from.x, t->goalPos, 0xF1B8); \
    if (!(side & 0x8000)) {                                             \
        t->act[2] = 4;                                                  \
        t->contactFlags |= 1;                                           \
        s->turnStep = 0x555;                                            \
        motion = (side & 1) == 0 ? 7 : 8;                               \
        or_primary_animation_track_flags_82((DrawObjFull *)t);             \
        Caterpillar_SetMotion((ActorF2 *)t, motion, 0, 0.0f, 10.0f);    \
        return;                                                         \
    }

/* Crawls after its target: straight at it while no wall is between them, else from node to node of the route to it.
   Turns round when the goal gets behind it, and stops after 300 frames, or when the target is too near, out of sight or
   not wanted any more.
   File 2 only. */
/* match: the matrix of the head is copied whole each time, to a place of its own. */
void Caterpillar_ChaseTarget(Thing *t) {
    ChaseState *s = (ChaseState *)t;
    Vec3 from;
    Mat44 m;
    Mat44 m2;
    u16 side;
    s32 motion;
    f32 left;
    s16 turn;

    if (!(u8)Caterpillar_WaitIfNotRoomOwner(t) &&
        func_00611900((ActorF2 *)t, (ActorF2 *)D_0024B1F4, 0xE38, 0x16, 400.0f) &&
        Caterpillar_ChooseMoveFromTable2((ActorF2 *)t)) {
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, D_24B1DC, t->rot[1]);
        if (t->nextNode == 0xFF) {
            func_0069E9E0((ActorF2 *)t, 0);
            return;
        }
        s->framesChasing = 0;
        start_crawl_motion(t);
        TURN_BACK_IF_BEHIND(m);
        t->act[2] = 1;
        t->act[3] = 0;
        show_itself(t);
        t->timer1 = D_00249FD0[random_number(1) & 3];
        t->timer1 /= gFrameStep;
        t->tellOthers = 0x3B;
        return;
    case 0:
        t->act[2]++;
        start_crawl_motion(t);
        t->timer0 = 60 / gFrameStep;
        s->framesChasing = 0;
        show_itself(t);
        return;
    case 1:
        if (t->interest[0][t->targetIndex] < 250 || t->targetDist <= 100.0f ||
            (s8)Thing_IsInView(t, t->goalPos, 0x9C68) == 0) {
            if (D_0073C536[0] == t->motionTracks[0].motion && t->motionTracks[0].frame >= 4.0f) {
                t->act[2] = 3;
                t->spin[1] = 0;
                t->contactFlags |= 1;
                Caterpillar_SetMotion((ActorF2 *)t, 4, 0, 0.0f, 10.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks((Actor *)t);
                return;
            }
            func_0069E9E0((ActorF2 *)t, 0);
            return;
        }
        break;
    case 2:
        return;
    case 3:
        t->rot[1] += t->spin[1];
        t->spin[1] = t->spin[1] + s->spinSlowdown;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) ||
            Caterpillar_IsPlayerNearAfterFrame((ActorF2 *)t, 34.0f)) {
            t->act[0] = 1;
            t->act[1] = 1;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        return;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 2 / gFrameStep;
        }
        return;
    case 5:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 0;
            t->rot[1] ^= -0x8000;
            show_itself(t);
            or_primary_animation_track_flags_82((DrawObjFull *)t);
            Caterpillar_SetMotion((ActorF2 *)t, 3, 0, 16.0f, 0.0f);
        }
        return;
    case 12:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 2 / gFrameStep;
        }
        return;
    case 13:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2]++;
            t->timer0 = 60 / gFrameStep;
            t->rot[1] ^= -0x8000;
            show_itself(t);
            or_primary_animation_track_flags_82((DrawObjFull *)t);
            Caterpillar_SetMotion((ActorF2 *)t, 3, 0, 16.0f, 0.0f);
        }
        return;
    case 14:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 0;
        }
        return;
    case 15:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (Caterpillar_CanKeepTarget((ActorF2 *)t)) {
            t->act[2] = 0;
        }
        return;
    }
    if (disabled_feature_query_zero(0x40)) {
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        return;
    }
    if (Caterpillar_IsPathBlocked(t, D_0024B1F4->kind)) {
        if (s->wasBlocked) {
            D_0024B1E4 = measure_goal_distance(t);
        } else {
            D_0024B1E4 = 0.0f;
        }
        if (D_0024B1E4 <= 50.0f) {
            next_route_node(t);
        }
        s->wasBlocked = 1;
    } else {
        s->wasBlocked = 0;
        left = measure_goal_distance(t);
        if (Caterpillar_ShouldDropTarget((ActorF2 *)t) && t->targetDist < 200.0f &&
            Thing_IsInView(t, D_0024B1F4->pos, 0x5550)) {
            stop_crawling(t);
            return;
        }
        if (left <= 50.0f) {
            next_route_node(t);
        }
        t->goalPos[0] = D_0024B1F4->pos[0];
        t->goalPos[2] = D_0024B1F4->pos[2];
    }
    TURN_BACK_IF_BEHIND(m2);
    turn = Enemy_TurnTowardPosF2(t, t->goalPos, t->turnSpeed2, 0x8000, t->unkC84);
    t->rot[1] += turn;
    t->spin[1] = turn;
    s->spinSlowdown = -(f32)(t->spin[1] / 30);
    if (++s->framesChasing >= 300 / gFrameStep) {
        stop_crawling(t);
        return;
    }
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
}

#endif
