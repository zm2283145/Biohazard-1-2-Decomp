/* FILE 2 ONLY | game > enemies > thanatos > thanatos_wander_step_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Action 1, step 0: wanders from node to node of the room's route map, turning to the next one when it is within
   100. */

#include "thanatos_wander_step_decls.h"

/* Action 1, step 0: Thanatos walks its route, from route point to route point.

   What the player sees: it stalks from point to point, turning towards each, until it notices a player. Within 100
   game units of a point it picks the next (2 times in 16 it stops to wait instead, action 5). When the first point
   is behind it, it turns round first. When Thanatos_ShouldLeaveForTarget says so it goes to a jump spot (step 4).
   When its walk time (timer1, from D_0023B2F8: 2 to 10 seconds) runs out it chooses again.
   Runs every frame it is in action 1, step 0 (from Thanatos_Roam).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Thanatos_WanderStep(Thing *t) {
    GoalView *g = (GoalView *)t;
    f32 speed;
#ifdef VERSION_F2
    ThanatosCalm *calm = (ThanatosCalm *)t;
#endif
    s8 from;

    t->parts[33] |= 1; /* its attack is off: mark 1 of parts[33] on (motion_events.c switches attacks the same way) */
    /* It notices a player (interest 250 or more) and unkD65 (the extra byte its pickers copy) is 0: pick what to do
       about them. When the pick is to keep roaming, func_006C21E0 may give a frame to start its stride from (see
       there): then it goes to step 1 with motion 4 started at that frame. */
    if (
#ifdef VERSION_F2
        Enemy_IsRunHere(&t->actor) && t->act[2] != 0xFF && t->act[2] != 0 &&
#endif
        t->unkD65 == 0 && Thing_PickTarget(t, 0xFA)) {
        Thanatos_PickSpottedAction(t);
        if (t->act[0] == THANATOS_ACT_ROAM) {
            if (t->act[1] == 0) {
                speed = VER_LABEL((f32)func_006C21E0(t), (f32)(u32)func_006C21E0(t));
                if (speed) {
                    t->act[1] = 1;
#ifdef VERSION_F2
                    t->act[2] = 0xFF;
#endif
                    t->parts[33] = 0;
                    /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                    or_primary_animation_track_flags_82(t);
                    func_006C4300(t, 4, 0, speed, 10.0f);
                    return;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
        return;
    }
    switch (t->act[2]) {
    /* Piece 0xFF: chosen by its pickers. Take the nearest route point on its level as the next; none: choose again.
       Walk (motion 3, unless it is in motion 0xC8 already). With the point outside its view (0x7FF8, about half of
       all round) turn round first (motion 7, piece 2); else walk (piece 1) for a wait from D_0023B2F8 and tell the
       others (event 0x3B). */
    case 0xFF:
#ifdef VERSION_F2
        t->unkD65 = 1;
        calm->frames = 30 / gFrameStep;
#endif
        t->nextNode = flGetHierarchySI(t->pos, Thanatos_GetRoomFloorBand(t->room, t->pos));
        Nav_GetNodePos(&g->goal.x, t->nextNode);
        if (t->nextNode == 0xFF) {
            func_006C4410(t);
            return;
        }
        if ((u16)t->layers[0].motion != 0xC8) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
        }
#ifdef VERSION_F2
        t->tellOthers = 0x3B;
#endif
        if (Thing_IsInView(&t->actor, &g->goal.x, 0x7FF8) == 0) {
            t->act[2] = 2;
            func_006C4300(t, 7, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->timer1 = D_0023B2F8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
#ifndef VERSION_F2
        t->tellOthers = 0x3B;
#endif
        return;
    /* Piece 0: start walking (motion 3, unless it is in motion 0x6E already). */
    case 0:
#ifdef VERSION_F2
        t->unkD65 = 1;
        calm->frames = 30 / gFrameStep;
        t->timer1 += 120 / gFrameStep;
#endif
        t->act[2]++; /* on to the next piece */
        if ((u16)t->layers[0].motion != 0x6E) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
        }
        break;
    /* Piece 1: walk to the point. Within 100 game units: 2 times in 16 wait (action 5, step 0 or 1); else take a
       joined point at random as the next (none: choose again), tell the others (event 0x44) and roll a new walk
       time. */
    case 1:
        D_0023BFEC = g->goal.x - t->pos[0];
        D_0023BFE8 = g->goal.z - t->pos[2];
        D_0023BFE4 = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (D_0023BFE4 <= 100.0f) {
#ifdef VERSION_F2
            if (Enemy_IsRunHere(&t->actor) & 0xFF)
#endif
            {
                D_0023BFF8 = random_number(1) & 0xF;
                if (D_0023BFF8 > 0xD) {
                    t->act[0] = THANATOS_ACT_WAIT;
                    t->act[1] = D_0023BFF8 & 1;
                    t->act[2] = 0xFF;
                    t->act[3] = 0;
                    tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
                    return;
                }
            }
            from = t->node;
            t->node = t->nextNode;
            t->nextNode = Nav_RandomNeighbour(&g->goal.x, t->pos, from, 0);
            if (t->nextNode == 0xFF) {
                func_006C4410(t);
                return;
            }
            t->tellOthers = 0x44;
            t->act[2] = 1;
            t->timer1 = D_0023B2F8[random_number(1) & 3];
            t->timer1 = t->timer1 / gFrameStep;
        }
        /* Turn towards the point: with its target hidden, at turnSpeed2 within a 0xE38 view (about 20 degrees);
           else at turnSpeed within 0x6AA4 (about 150 degrees), over unkC84 frames. */
        if (VER_LABEL(t->targetHidden, (s8)t->targetHidden) != 0) {
            t->rot[1] += VER_LABEL(Enemy_TurnTowardPos, Enemy_TurnTowardPosF2)(t, &g->goal,
                t->turnSpeed2, 0xE38, 0);
        } else {
            t->rot[1] += VER_LABEL(Enemy_TurnTowardPos, Enemy_TurnTowardPosF2)(t, &g->goal,
                t->turnSpeed, 0x6AA4, t->unkC84);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
        if (VER_LABEL(Thanatos_ShouldLeaveForTarget, Thanatos_PickRoomNode)(t) != 0) {
            t->act[0] = THANATOS_ACT_ROAM;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        break;
    /* Piece 2: when the turning motion ends, walk again (motion 3) and wait 4 sixtieths (2 frames). */
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 4 / gFrameStep;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    /* Piece 3: after those frames, face the other way (half a turn) and walk on (piece 1). */
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
        }
        return;
    }
#ifdef VERSION_F2
    if (Enemy_IsRunHere(&t->actor) && --t->timer1 <= 0) {
        func_006C4410(t);
    }
    if (--calm->frames <= 0) {
        t->unkD65 = 0;
    } else {
        t->unkD65 = 1;
    }
#else
    /* Pieces 0 and 1 end here: when the walk time runs out, choose again. */
    if (--t->timer1 <= 0) {
        func_006C4410(t);
    }
#endif
}
