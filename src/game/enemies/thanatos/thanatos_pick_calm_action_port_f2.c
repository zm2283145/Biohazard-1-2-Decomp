/* FILE 2 ONLY | game > enemies > thanatos > thanatos_pick_calm_action_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Thanatos Tyrant (enemy type 43): turning to face a point, its route moves, sliding onto a spot, and choosing what
   to do next (calm, on spotting a player, or attacking). Its actions are listed at the top of thanatos.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "game_enemies_targeting_decls.h"
#include "game_enemies_thanatos_decls.h"
#include "actor_step.h"
#include "hit_shapes_decls.h"
#include "neptune_shark.h"
#include "game_enemies_thanatos_file_types.h"
#include "enums/condition.h"
#ifdef VERSION_F2
#include "thanatos_pick_calm_action_f2_names.h"
#endif

extern u8 gFrameStep;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void Enemy_PickRoutePoint(void *out, s32 node, s32 scen);
void func_006C4410(void);
void Enemy_ForgetTargets(Thing *t);

extern DrawObjFull *D_0023BFF4;

#ifdef VERSION_F2
u8 func_006D4B20(Thing *t);
s8 func_006D4F90(Thing *t);
#endif

#ifdef VERSION_F1
/* Sets Thanatos turning to face point p: its turn each frame (turnStep, the field at 0x9A: rate times gFrameStep,
   the way that is shorter) and how many frames the turn takes (timer0, the field at 0xC).
   Called by Thanatos_StrikeStep, Thanatos_StrikeStep and Thanatos_TurnAndWatchTarget as a swing starts; you see it
   turn towards the player as it strikes.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Thanatos_SetTurnToPoint(Thing *t, Vec3 *p, s16 rate) {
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
    /* @bug: for a turn the other way (more than half a turn clockwise, so it turns back), the frame count uses
       d - 0x8000 where the turn left is 0x10000 - d. The two agree only for a quarter turn: for any other turn
       Thanatos stops turning too early or too late. */
    if (d > 0x8000) {
        step = rate * gFrameStep;
        t->turnStep = -step;
        t->timer0 = (d - 0x8000) / step;
    } else {
        step = rate * gFrameStep;
        t->turnStep = step;
        t->timer0 = d / step;
    }
}
#endif

/* Where in its stride Thanatos_WanderStep should start motion 4, when Thanatos, roaming, notices a far player. Out:
   0 (do not start it) when the target is within 300 game units, or in motion 0xC8 at any other frame; in motion 0xC8
   at frame 0x1A, 0x30, 0x3E or 0x6C (26, 48, 62 or 108) the frame to start motion 4 from (0x2A, 0x18, 0x1A or 0x28);
   in any other motion 1.
   The frame is read as a whole number with its lowest bit dropped (& 0x7E), so frame 0x8C (140) never comes up.
   Called by Thanatos_WanderStep.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 func_006C21E0(Thing *t) {
    if (t->targetDist <= 300.0f) {
        return 0;
    }
    if ((u16)t->layers[0].motion == 0xC8) {
        switch ((u8)((u8)(u32)t->layers[0].frame & 0x7E)) {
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
#endif

/* Thanatos leaves through a door: its enemy set moves on along its route list (when it has one), and the set's entry
   moves to the room the door link b leads to, the other players being told (event 0x23, with a random number 0 to 7).
   The route point it picks into pt is not used afterwards. In: a, the route point (node) number; b, the door link.
   Called by Thanatos_OpenAndCrossDoor, as it goes through the door: Thanatos is gone from this room.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Thanatos_AdvanceRoute(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&gEnemySets[t->set]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&gEnemySets[t->set], seq);
    }
    Enemy_PickRoutePoint(&pt, a, (s8)t->room);
    EnemySet_MoveThroughLinkAndTell(t, b, 0x23, random_number(1) & 7);
}
#endif

#endif

/* Where the slide keeps its forward speed between frames (the number at 0xD60 in File 1, 0xD7C in File 2). */
#define SLIDE_SAVED_Z(t) (*(f32 *)VER(&(t)->unkD60, &(t)->f2_unkD7C))


/* Walks Thanatos onto a spot, using its spare number (act[3]) as its own two pieces:
     0  set the forward speed so the walk covers the distance to `to` in `frames` sixtieths of a second (frames /
        gFrameStep game frames), and a turn each frame that reaches heading `yaw` the shorter way round; note the
        direction to the spot (in unk96, its fourth angle);
     1  count down; then stand exactly at goalPos (its route point, which its caller has set to the spot) facing
        `yaw`.
   While it slides, D_0023BFE0 is 1: Thanatos_Update then moves it by this forward speed, not by its motion.
   Out: 1 when done, 0 while moving.
   Called by Thanatos_OpenAndCrossDoor every frame; you see it step onto its spot at the door.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 Thanatos_SlideToSpot(Thing *t, Vec3 *to, u16 yaw, u16 frames) {
    Vec3 p = *to;
    s16 ang[4];
    u32 y;
    u32 cur;
    u32 d;
    s32 n;

    switch (t->act[3]) {
    case 0:
        D_0023BFE0 = 1;
        t->act[3]++;
        D_0023BFEC = t->pos[0] - p.x;
        D_0023BFE8 = t->pos[2] - p.z;
        D_0023BFE4 = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        t->rootMove[0] = 0.0f;
        t->rootMove[1] = 0.0f;
        n = frames / gFrameStep;
        t->rootMove[2] = D_0023BFE4 / (f32)n;
        SLIDE_SAVED_Z(t) = t->rootMove[2];
        t->timer0 = n;
        y = yaw;
        cur = (u16)t->rot[1];
        if (cur < y) {
            d = y - cur;
        } else {
            d = cur - y;
        }
        if (d > 0x8000) {
            d = 0x10000 - d;
        }
        if (y < cur) {
            y += 0x10000;
        }
        y -= cur;
        if (y > 0x8000) {
            t->spin[1] = -(d / n);
        } else {
            t->spin[1] = d / n;
        }
        Geom_PitchAndHeadingTo(ang, t->pos, &p.x);
        t->unk96 = ang[1];
        break;
    case 1:
        D_0023BFE0 = 1;
        if (--t->timer0 <= 0) {
            t->act[3]++;
            *(Vec3 *)t->pos = t->goalPosVec;
            t->rot[1] = yaw;
            return 1;
        }
        t->rootMove[2] = SLIDE_SAVED_Z(t);
        t->rot[1] += t->spin[1];
        break;
    default:
        return 1;
    }
    return 0;
}
#endif

#ifdef VERSION_F2
/* The caterpillar's Thanatos_SlideToSpot: goes to `to` over `frames` frames and turns to `yaw`; the root motion a frame
   is worked out from a quarter of the time. Returns 1 at the end.
   Runs when Caterpillar_RunToSpot calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Caterpillar_SlideToSpot(Thing *t, Vec3 *to, u16 yaw, u16 frames) {
    Vec3 p = *to;
    s16 ang[4];
    u32 y;
    u32 cur;
    u32 d;
    s32 n;

    switch (t->act[3]) {
    case 0:
        gCaterpillarIsSliding = 1;
        t->act[3]++;
        D_24B1EC = t->pos[0] - p.x;
        D_24B1E8 = t->pos[2] - p.z;
        gCaterpillarGoalDistance = Math_SafeSqrt(D_24B1EC * D_24B1EC + D_24B1E8 * D_24B1E8);
        t->rootMove[0] = 0.0f;
        t->rootMove[1] = 0.0f;
        CATERPILLAR_SLIDE(t) = t->rootMove[2] = gCaterpillarGoalDistance / (f32)((s32)((u32)frames >> 2) / gFrameStep);
        n = frames / gFrameStep;
        t->timer0 = n;
        y = yaw;
        cur = (u16)t->rot[1];
        if (cur < y) {
            d = y - cur;
        } else {
            d = cur - y;
        }
        if (d > 0x8000) {
            d = 0x10000 - d;
        }
        if (y < cur) {
            y += 0x10000;
        }
        y -= cur;
        if (y > 0x8000) {
            t->spin[1] = -(d / n);
        } else {
            t->spin[1] = d / n;
        }
        Geom_PitchAndHeadingTo(ang, t->pos, &p.x);
        t->unk96 = ang[1];
        break;
    case 1:
        gCaterpillarIsSliding = 1;
        if (--t->timer0 <= 0) {
            t->act[3]++;
            t->rot[1] = yaw;
            return 1;
        }
        t->rootMove[2] = CATERPILLAR_SLIDE(t);
        t->rot[1] += t->spin[1];
        break;
    default:
        return 1;
    }
    return 0;
}
#endif

#ifdef VERSION_F1
/* Action 9, step 2: after coming into the room, Thanatos stands for 3 seconds (0xB4, 180 sixtieths), then chooses
   what to do, having forgotten everyone. Every frame its motion plays on and player flag 0x50 is set (what it marks
   is not known yet).
   Runs every frame it is in action 9, step 2 (from Thanatos_ComeIntoRoom); you see it pause in the doorway.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Thanatos_PauseAfterEntryStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer0 = 0xB4 / gFrameStep;
        break;
    case 1:
        if (--t->timer0 <= 0) {
            func_006C4410();
            Enemy_ForgetTargets(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f); /* move the animation on by one frame */
    PlayerFlag_Put(0x50, 1, 0);
}
#endif
#endif

/* Chooses what Thanatos does when no one has caught its eye. Only on the machine that runs it (else
   Thanatos_WaitIfNotRoomOwner makes it wait). It first looks behind itself for a player (Thanatos_FindPlayerBehind),
   then copies a row of four numbers, picked by a random number 0 to 15 from the table D_00707BA0, into action, step,
   piece and spare number: 12 times in 16 it roams (action 1, step 0), once it waits (action 5, step 0) and 3 times it
   waits another way (action 5, step 2). The piece is then set to 0xFF, so the step tells the others, and its wait
   (timer1) is 2, 3 or 5 seconds at random (D_0023B2F0).
   Called by func_006C4410.
   How the games differ: File 2 uses its own check (func_006D4B20) and its own look behind (func_006D4F90).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Thanatos_PickCalmAction(Thing *t) {
    s32 i;

    /* File 2 asks its own check, which answers the other way round, and looks behind with its own routine */
    if (VER_LABEL(Thanatos_WaitIfNotRoomOwner(t) == 0, func_006D4B20(t) != 0)) {
        VER_LABEL(Thanatos_FindPlayerBehind, func_006D4F90)(t);
        D_0023BFF8 = random_number(1) & 0xF;
        /* Code note: the counter is copied into i inside the test, as the original does; the game plays the same. */
        for (gSharedLoopCounter = 0; (i = gSharedLoopCounter) < 4; gSharedLoopCounter++) {
            t->act[i] = D_00707BA0[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
    }
}
#endif

/* Chooses what Thanatos does when it has spotted a player. As Thanatos_PickCalmAction, from the table D_00707BE0:
   13 times in 16 it chases (action 6, step 0); 3 times in 16 it waits (action 5, step 0 twice, step 1 once). Only the
   first three numbers of the row are copied (the spare number is set to 0); the fourth goes into unkD65 (1 for the
   waits), which makes Thanatos_WanderStep ignore players for now.
   Called by Thanatos_WanderStep and Thanatos_Wait when they notice a player (File 2: Thanatos_StepMain); you see it
   go for the player or hold back.
   How the games differ: File 2 uses its own check first, as in Thanatos_PickCalmAction.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Thanatos_PickSpottedAction(Thing *t) {
    s32 i;

    if (VER_LABEL(Thanatos_WaitIfNotRoomOwner(t) == 0, func_006D4B20(t) != 0)) {
        D_0023BFF8 = random_number(1) & 0xF;
        for (gSharedLoopCounter = 0; (i = gSharedLoopCounter) < 3; gSharedLoopCounter++) {
            t->act[i] = D_00707BE0[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkD65 = D_00707BE3[D_0023BFF8 * 4];
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
    }
}
#endif

/* Chooses Thanatos's attack. As Thanatos_PickSpottedAction, from the table D_00707C20: 6 times in 16 attack step 0,
   3 times step 1, 5 times step 3 (the three swings of Thanatos_StrikeStep), once step 2 (Thanatos_TurnAndWatchTarget)
   and once a wait (action 5, unkD65 1). It also rolls timer3 (draw_signed_byte_row_value_divide_clock with unkC88, a number kept in the
   enemy). When its target is in danger (condition 2, the player's status shown as "Danger"), step 2 becomes step 1.
   Called by Thanatos_WalkToDoorStep when a player comes near; you see it swing.
   How the games differ: File 2 uses its own check first, as in Thanatos_PickCalmAction.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Thanatos_PickAttack(Thing *t) {
    s32 i;

    if (VER_LABEL(Thanatos_WaitIfNotRoomOwner(t) == 0, func_006D4B20(t) != 0)) {
        D_0023BFF8 = random_number(1) & 0xF;
        for (gSharedLoopCounter = 0; (i = gSharedLoopCounter) < 3; gSharedLoopCounter++) {
            t->act[i] = D_00707C20[D_0023BFF8][i];
        }
        t->act[2] = 0xFF;
        t->unkD65 = D_00707C23[D_0023BFF8 * 4];
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->timer3 = draw_signed_byte_row_value_divide_clock(t->unkC88);
        if (D_0023BFF4->condition == CONDITION_DANGER && t->act[1] == 2) {
            t->act[1] = 1;
        }
    }
}
#endif
