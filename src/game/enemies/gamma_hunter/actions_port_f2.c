/* FILE 2 ONLY | game > enemies > gamma hunter > actions_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Route-walk and water-edge transition helpers for the gamma hunter (type 23); File 2 has only the water-edge check.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   The "Runs every frame" lines give each step's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "gamma_hunter.h"
#include "gamma_hunter_actions.h"
#include "enums/act_gamma_hunter.h"
#include "enums/floor_kind.h"
#include "enums/scenario.h"
#include "options.h"
#include "game_enemies_gamma_hunter_decls.h"
#include "actor_motion_step.h"
#ifdef VERSION_F2
#include "actions_f2_names.h"
#endif

Vec3 D_006D6390 = { 0.0f, 20.0f, -50.0f };

Vec3 D_006D63A0 = { 0.0f, 20.0f, 50.0f };

/* While the gamma hunter walks or chases along its route and touches a wall, checks whether the route crosses the
   water's edge and, if so, starts its leap into or out of the water (action 1, step 6).
   It looks at what lies under its route goal and 200 game units ahead of it (from 500 above, so the water's surface is
   found): both water while it is on land, or both dry while it swims, and the goal no more than an eighth of a turn to
   either side (0x2000; 0x10000 is a full turn), starts the leap.
   File 1 only: in scenario 0x29 (Decisions, Decisions), room 0xA, a swimming hunter that has reached route point 12
   (0xC) takes the other leap, step 7.
   Runs every frame it walks its route or chases (called by GammaHunter_WalkRoute and GammaHunter_ChaseTarget); you see
   it jump in or out of the water at the edge.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void GammaHunter_CheckWaterEdge(Thing *t) {
    Vec3 probe;
    Vec3 off = D_006D63B0;
    u8 kindGoal;
    u8 kindAhead;
    s16 diff;

    /* Only when it touches a wall. */
    if (t->wallFlags == 0) {
        return;
    }
    /* What lies under its route goal (floor kinds with 0x81 find the water's surface; 0x81 is water). */
    probe = t->goalPosVec;
    probe.y += 500.0f;
    Coll_GetFloorHeight(&probe.x, &kindGoal, 0x81);
    /* What lies 200 game units ahead of it (D_006D63B0, turned to its heading). */
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    func_003404F0(&probe.x, &off.x, t->pos);
    Coll_GetFloorHeight(&probe.x, &kindAhead, 0x81);
    /* How far its route goal lies to the side of its heading. */
    diff = func_00346C50(t->pos, t->goalPos) - t->rot[1];
#ifndef VERSION_F2
    if (gOptionsScenario[0] == 0x29 && gOptionsScenario[1] == 0xA && t->inWater != 0 && t->nextNode == 0xC) {
        GammaHunter_StartAction(t, 1, 7);
        return;
    }
#endif
    /* On land with water ahead and at the goal, or in water with dry ground ahead and at the goal: leap across when the
       goal is within an eighth of a turn. */
    if (t->inWater == 0 && kindGoal == 0x81 && kindAhead == 0x81) {
        if (!(diff >= 0x2000 || diff <= -0x2000)) {
            GammaHunter_StartAction(t, 1, 6);
        }
    } else if (t->inWater != 0 && kindGoal != 0x81 && kindAhead != 0x81) {
        if (!(diff >= 0x2000 || diff <= -0x2000)) {
            GammaHunter_StartAction(t, 1, 6);
        }
    }
}
#endif

/* Keeps the gamma hunter's height and its water state up to date: finds the floor under it and the water's surface
   above it, and when it stands in water it floats with its body 135 game units under the surface, casts no shadow and
   counts as in water.
   It also sets the size of its body for hits and collision (its collision sphere: the ball the game tests hits against)
   from D_0023AB70, one size on land and one in water.
   Runs every frame from the hunter's update (GammaHunter_Update), except in its start-up action and while an attack is
   past its first piece; you see it bob at the surface when it swims.
   Name: worked out from what it does (first given by a fan's label list).


   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (water/floor probe)
/* Keeps the gamma hunter's height and its water state up to date: finds the floor under it and the water's surface
   above it, and when it stands in water it floats with its body 135 game units under the surface, casts no shadow and
   counts as in water.
   It also sets the size of its body for hits and collision (its collision sphere: the ball the game tests hits against)
   from D_0023AB70, one size on land and one in water.
   Runs every frame from the hunter's update, except in its start-up action and while an attack is past its first piece;
   you see it bob at the surface when it swims.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
void GammaHunter_UpdateWaterFloor(Thing *t) {
    GammaHunterView *gh = (GammaHunterView *)t;
    Vec3 probe;
    u8 waterKind;

    if (t->act[0] != GAMMA_HUNTER_ACT_INIT && (t->act[0] != GAMMA_HUNTER_ACT_ATTACK || t->act[2] == 0)) {
        /* The floor under it, and the water's surface (looked for from 500 game units up; 0x81 is water). */
        t->floorY = Coll_GetFloorHeight(t->pos, &t->floorKind, 0xFF);
        probe = *(Vec3 *)t->pos;
        probe.y += 500.0f;
        t->waterY = Coll_GetFloorHeight(&probe.x, &waterKind, 0x81);
        /* Water above a floor of kind 3 (a pool's bed): it swims. */
        if (waterKind == 0x81 && t->floorKind == 3) {
            t->noFloor = 1; /* it is not put on the floor */
            t->inWater = 1;
            /* Leaping (action 1, steps 6 and 7) and being thrown back (action 3, step 3) move it themselves. */
            if (VER_LABEL(t->act[0] == GAMMA_HUNTER_ACT_MOVE && (t->act[1] == 6 || t->act[1] == 7),
                    t->act[0] == GAMMA_HUNTER_ACT_MOVE && t->act[1] == 6)) {
                return;
            }
            if (t->act[0] == GAMMA_HUNTER_ACT_HURT && t->act[1] == 3) {
                return;
            }
            /* Floats 135 game units below the surface, with no shadow; pickup 0x81 marks it as in water. */
            t->pos[1] = t->waterY - 135.0f;
            t->castsShadow = 0;
            t->pickup = 0x81;
        /* A pool bed with no water, or no floor at all: it keeps the height it saved. */
        } else if ((waterKind != 0x81 && t->floorKind == 3) || t->floorKind == FLOOR_KIND_NONE) {
            t->noFloor = 1; /* it is not put on the floor */
            t->pos[1] = gh->savedFloorY;
        } else {
            t->inWater = 0;
            t->castsShadow = 1;
            t->pickup = 0;
        }
        /* Its body size for hits and collision: one for land, one for water (D_0023AB70). */
        t->postureQuat = *(ThingVec4 *)D_0023AB70[t->inWater];
        *(ThingVec4 *)t->sphere = t->postureQuat;
        *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
    }
}
#endif

/* Tilts the gamma hunter's body to match the slope of the floor while it is hurt or down (actions 3 and 4) on land, so
   it lies along a slope instead of floating over it.
   It reads the floor height 50 game units behind and 50 in front of it. Mode 0 sets the tilt at once; mode 1 tilts it
   200 a frame toward the slope and mode 2 tilts it 200 a frame back to level (angles: 0x10000 is a full turn, so 200 is
   about 1 degree). It stays level when either reading misses the floor, or when the two heights differ by less than 10
   or more than 99 game units and neither floor is a slope (floor kind 1).
   Runs every frame from the hurt and down steps (GammaHunter_CollapseStep, GammaHunter_DieStep, GammaHunter_FinishFall
   and 6 others); you see it lie along a slope.
   Name: worked out from what it does.


   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void GammaHunter_AlignToFloor(Thing *t, s32 mode) {
    u8 kindA;
    u8 kindB;
    Vec3 probeA;
    Vec3 probeB;
    Vec3 flat;
    Vec3 offA = D_006D6390;
    Vec3 offB = D_006D63A0;
    s16 pitch;

    /* In water, or not hurt or down: level. */
#ifdef VERSION_F2
    if (gOptions.scenario != SCENARIO_ELIMINATION_3) {
        return;
    }
#endif
    if (t->inWater != 0 || (t->act[0] != GAMMA_HUNTER_ACT_HURT && t->act[0] != GAMMA_HUNTER_ACT_DOWN)) {
        t->rot[0] = 0;
        return;
    }
        /* The floor 50 game units behind it (D_006D6390) and 50 in front (D_006D63A0). */
        flvecRotY(&offA.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeA.x, &offA.x, t->pos);
        probeA.y = Coll_GetFloorHeight(&probeA.x, &kindA, 0xFF);
        flvecRotY(&offB.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeB.x, &offB.x, t->pos);
        probeB.y = Coll_GetFloorHeight(&probeB.x, &kindB, 0xFF);
        /* Either reading found no ordinary floor or slope: level. */
        if (kindA > 1 || kindB > 1) {
            t->rot[0] = 0;
            return;
        }
        {
            f32 diff = flAbs(probeA.y - probeB.y);

            /* Too small or too big a step for a real slope: level. */
            if (kindA != 1 && kindB != 1 && (diff < 10.0f || !(diff <= 99.0f))) {
                t->rot[0] = 0;
                return;
            }
        }
        flat.x = probeB.x;
        flat.y = probeA.y;
        flat.z = probeB.z;
        {
            /* The slope's angle from the two heights, turned into the game's angle units (0x10000 a full turn). */
            f32 horiz = flvecCalcDistance(&probeA.x, &flat.x);
            f32 hyp = flvecCalcDistance(&probeA.x, &probeB.x);
            f32 angle;

            if (hyp == 0.0f) {
                hyp = kTinyX;
            }
            angle = flArcCos(horiz / hyp);
            if (probeA.y <= probeB.y) {
                pitch = -(s16)((s16)(0.5f + 65536.0f * angle / kTwoPi) & 0xFFFF);
            } else {
                pitch = (s16)((s16)(0.5f + 65536.0f * angle / kTwoPi) & 0xFFFF);
            }
            /* Mode 1: tilt toward the slope, 200 a frame. */
            if ((s8)mode == 1) {
                if (probeA.y < probeB.y) {
                    t->rot[0] -= 200;
                    if (t->rot[0] < pitch) {
                        t->rot[0] = pitch;
                    }
                } else if (!(probeA.y <= probeB.y)) {
                    t->rot[0] += 200;
                    if (t->rot[0] > pitch) {
                        t->rot[0] = pitch;
                    }
                } else {
                    t->rot[0] = 0;
                }
            /* Mode 2: tilt back to level, 200 a frame. */
            } else if ((s8)mode == 2) {
                if (probeA.y < probeB.y) {
                    t->rot[0] += 200;
                    if (t->rot[0] > 0) {
                        t->rot[0] = 0;
                    }
                } else if (!(probeA.y <= probeB.y)) {
                    t->rot[0] -= 200;
                    if (t->rot[0] < 0) {
                        t->rot[0] = 0;
                    }
                } else {
                    t->rot[0] = 0;
                }
            } else {
                t->rot[0] = pitch;
            }
        }
}

/* Action 2, step 4: the gamma hunter holds the player it grabbed in front of it and swallows them.
   It stands 117.6 game units in front of the player (D_006D6330). Then it waits for the held player's struggle: a hit
   that breaks the hold (grab answer 6) knocks it off (motion 0x17), then it gets up (action 4, step 1); the player
   breaking free (answer 4) or leaving the held pose (motion kind 0xB0) makes it let go (motion 0x16) and idle (action
   1, step 3); otherwise after 4 loops of the hold motion (0x14) it tells the player they are swallowed (answer 99) and
   plays the swallow (0x15).
   When it leaves the attack it may not grab again for 6 seconds (timer0 = 360 / gFrameStep, which
   GammaHunter_ChooseAction checks).
   Runs every frame it is in action 2, step 4; you see it swallow the player.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 has its own, in grab_attack_steps.c.

   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (action 2, step 4 standing swallow)
#if 0
void GammaHunter_GrabSwallowFront(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x14, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        ofs = D_006D6330;
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        /* It holds for 4 loops of the hold motion before it swallows. */
        t->timer1 = 4;
        break;
    case 1:
        /* Hit while it holds (answer 6): it is knocked off, then gets up (piece 4). */
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            GammaHunter_PlayMotion(t, 0x17, 10.0f);
        /* The player broke free (answer 4) or is no longer held (motion kind 0xB0): it lets go (piece 3). */
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            GammaHunter_PlayMotion(t, 0x16, 0.0f);
        /* Each time the hold motion loops (answer 2) one loop is used up; after the last it tells the player they are
           swallowed (99). */
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x15, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 1);
        }
        break;
    }
    /* Leaving the attack: no grab for the next 6 seconds. */
    if (t->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
        t->timer0 = 360 / gFrameStep;
    }
}
#endif

/* Action 2, step 6: the gamma hunter holds the player it caught with its grab from the water (action 2, step 5) and
   swallows them, as in step 4 but with the other motions.
   It stands 117.6 game units in front of the player (D_006D6340). A hit that breaks the hold (grab answer 6) knocks it
   off (motion 0x1C), then it gets up (action 4, step 7); the player breaking free (answer 4) or leaving the held pose
   (motion kind 0xB0) makes it let go (0x1B) and idle (action 1, step 3); otherwise after 4 loops of the hold (0x19) it
   tells the player they are swallowed (answer 99) and plays the swallow (0x1A).
   When it leaves the attack it may not grab again for 3 seconds (timer0 = 180 / gFrameStep).
   Runs every frame it is in action 2, step 6; you see it swallow the player.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 has its own, in grab_attack_steps.c.

   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (action 2, step 6 leaping swallow)
#if 0
void GammaHunter_GrabSwallowJump(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x19, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        ofs = D_006D6340;
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        /* It holds for 4 loops of the hold motion before it swallows. */
        t->timer1 = 4;
        break;
    case 1:
        /* Hit while it holds (answer 6): it is knocked off (piece 4). */
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            GammaHunter_PlayMotion(t, 0x1C, 10.0f);
        /* The player broke free (answer 4) or is no longer held (motion kind 0xB0): it lets go (piece 3). */
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            GammaHunter_PlayMotion(t, 0x1B, 0.0f);
        /* Each loop of the hold motion (answer 2) uses one up; after the last it tells the player they are swallowed
           (99). */
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2] = 2;
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x1A, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 7);
        }
        break;
    }
    /* Leaving the attack: no grab for the next 3 seconds. */
    if (t->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
        t->timer0 = 180 / gFrameStep;
    }
}
#endif

#ifdef VERSION_F1
/* Action 2, step 2: after its lunge from the water caught a player, the gamma hunter drags the player into the water.
   It finds the edge between it and the player and the wall up to 200 game units behind the player, slides to 50 game
   units out from that wall over 5 frames (motion 0x11, the pull, started at animation frame 18), then sinks back over
   16 60ths of a second to 135 game units under the water's surface, 75 game units back (D_006D6320; motion 0x12). Then
   it idles (action 1, step 3), or falls down (action 3, step 2) if it has no health.
   Runs every frame it is in action 2, step 2; you see it pull you under.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 has its own, in gamma_hunter.c.

   Games: File 1 only.
   Versions: Japanese. */
#if 0
void GammaHunter_StepSwallowPull(Thing *t) {
    GammaPullView *gh = (GammaPullView *)t;
    Thing *target = t->target;
    f32 hitPos[3];
    f32 normal1[4];
    f32 probe[4];
    f32 normal2[4];
    union {
        Vec3 v;
        f32 q[4];
    } ofs;
    s32 hitFlags;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x11, 18.0f);
        /* The edge between it and the player (a line test: 0 when nothing is in the way). */
        if (Grid_ShortenSegment(
                t->pos, target->pos, hitPos, normal1, -1, 0, &hitFlags) == 0) {
            return;
        }
        /* The wall up to 200 game units behind the player. */
        Vec3_Scale(probe, normal1, 200.0f);
        func_003404F0(probe, probe, target->pos);
        if (Grid_ShortenSegment(
                target->pos, probe, hitPos, normal2, -1, 0, &hitFlags) == 0) {
            return;
        }
        /* Its pull: to 50 game units out from that wall, in 5 equal moves. */
        Vec3_Scale(probe, normal1, 50.0f);
        gh->pullVel[0] = (hitPos[0] + probe[0] - t->pos[0]) / 5.0f;
        gh->pullVel[2] = (hitPos[2] + probe[2] - t->pos[2]) / 5.0f;
        t->timer1 = 5;
        break;
    case 1:
        t->moveFlags |= 1; /* for this frame: walls do not stop it */
        if (--t->timer1 >= 0) {
            t->pos[0] += gh->pullVel[0];
            t->pos[2] += gh->pullVel[2];
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        /* Sink back over 16 60ths of a second (8 frames), 75 game units back and down to 135 below the surface. */
        t->timer1 = 16 / gFrameStep;
        ofs.v = D_006D6320;
        flvecRotY(&ofs.v.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        gh->pullVel[0] = ofs.v.x / (f32)t->timer1;
        gh->pullVel[2] = ofs.v.z / (f32)t->timer1;
        gh->pullVel[1] = (t->waterY - 135.0f - t->pos[1]) / (f32)t->timer1;
        GammaHunter_PlayMotion(t, 0x12, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                GammaHunter_StartAction(t, 1, 3);
            } else {
                GammaHunter_StartAction(t, 3, 2);
            }
        }
        if (--t->timer1 >= 0) {
            func_003404F0(t->pos, t->pos, gh->pullVel);
        }
        break;
    }
}
#endif
#endif

/* Works out what a hit does to the gamma hunter: who hit it, from which side, the hit effect and sound, the damage, and
   which hurt or down step it goes to.
   A hit while it grabs (action 2, steps 2, 4 and 6, first two pieces) breaks the hold (both get grab answer 6). A hit
   it shrugs off only shakes it (Knockback_StartRandomPair with the pair D_0023A830; the answer is 2).
   Runs from the hunter's update (GammaHunter_Update) on each frame a hit lands; you see it flinch, fall or let go.
   Out: 1 when it changed step, 2 when it only shook, 0 when a grab was broken.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 GammaHunter_TakeHit(Thing *t) {
    Thing *hit;
    s8 res;
    u8 act0;

    /* Who hit it, kept as its partner; a player struggling in its grab (answer 1) is told it is free (6). */
    hit = Enemy_FindAttacker(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    /* Which half the hit came from: 0 in front, 1 behind. */
    t->hitWhere = ((u32)(u16)(Thing_GetPlayerAngleFromFacing(t, (s8)hit->kind) + 0x4000)) >> 15;
    /* The hit effect for this kind of hit on a gamma hunter (enemy type 0x17, 23) and its hurt sound. */
    gHitEffects[t->hitKind](t, 0x17);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)hit);
    }
    /* The damage, with 1000 as the knock-down limit: 1 killed, 2 knocked down, 0 neither; its enemy set notes it. */
    res = Enemy_ApplyHitDamage(t, hit, 1000);
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (res == 2) {
        gEnemySets[t->set].dead = 2;
    }
    if (res != 0) {
        t->hitStrength = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->hp > 0) {
        /* Still alive: it may turn on the attacker (unkC24, a byte of its set not named yet, decides). */
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
    }
    act0 = t->act[0];
    /* Hit while attacking: its attack cannot hurt any more (contact bit 1). */
    if (act0 == GAMMA_HUNTER_ACT_ATTACK) {
        t->contactFlags |= 1;
        /* Hit while it holds someone: early on the hold breaks; later it only shakes. */
        if (t->act[1] == 2 || t->act[1] == 4 || t->act[1] == 6) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                t->grabAnswer = 6;
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            Knockback_StartRandomPair(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
        /* Hit during the leap attack: thrown back (action 3, step 3); else hurt by the hit's strength. */
        if (t->act[1] == 0) {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = 3;
        } else {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = t->hitStrength;
        }
    /* Already flinching: a killing or knock-down hit makes it fall (step 2), else it only shakes. */
    } else if (act0 == GAMMA_HUNTER_ACT_HURT) {
        if (res != 0 && (t->act[1] == 0 || t->act[1] == 1)) {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = 2;
        } else {
            Knockback_StartRandomPair(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
    /* Lying down: a killing hit kills it where it lies (2 steps on: steps 2, 5 or 8); while getting up it falls again
       (action 3, step 2); else it only shakes. */
    } else if (act0 == GAMMA_HUNTER_ACT_DOWN) {
        if (res == 1 && (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6)) {
            t->act[0] = GAMMA_HUNTER_ACT_DOWN;
            t->act[1] += 2;
        } else if (res == 1 && (t->act[1] == 1 || t->act[1] == 4 || t->act[1] == 7)) {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = 2;
        } else {
            Knockback_StartRandomPair(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
    /* Hit while leaping: thrown back; otherwise hurt by the hit's strength. */
    } else if (t->act[1] == 6 || t->act[1] == 7) {
        t->act[0] = GAMMA_HUNTER_ACT_HURT;
        t->act[1] = 3;
    } else {
        t->act[0] = GAMMA_HUNTER_ACT_HURT;
        t->act[1] = t->hitStrength;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif

#ifdef VERSION_F2
/* File 2's gamma hunter takes a hit: as in File 1, with one way out for a knock and a reaction timer by where it was
   hit and how it lies.
   Runs when GammaHunter_UpdateF2 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
u8 GammaHunter_TakeHitF2(Thing *t) {
    s32 res;
    s32 knocked = 0;
    u8 step;
    s8 back;
    Thing *hit;

    hit = Enemy_FindAttacker(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    t->hitWhere = ((u32)(u16)(Thing_GetPlayerAngleFromFacing(t, (s8)hit->kind) + 0x4000)) >> 15;
    gHitEffects[t->hitKind](t, 0x17);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)hit);
    }
    res = (s8)Enemy_ApplyHitDamage(t, hit, 1000);
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (res == 2) {
        gEnemySets[t->set].dead = 2;
    }
    if (res != 0) {
        t->hitStrength = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->hp > 0) {
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
    }
    if (t->act[0] == GAMMA_HUNTER_ACT_ATTACK) {
        t->contactFlags |= 1;
        if (t->act[1] == 2 || t->act[1] == 4 || t->act[1] == 6) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                t->grabAnswer = 6;
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            Knockback_StartRandomPair(D_249778, (Knock *)t->unkCD8);
            knocked = 1;
        } else if (t->act[1] == 0) {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = 3;
        } else {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = t->hitStrength;
        }
    } else if (t->act[0] == GAMMA_HUNTER_ACT_HURT) {
        if (res != 0 && (t->act[1] == 0 || t->act[1] == 1)) {
            t->act[0] = GAMMA_HUNTER_ACT_HURT;
            t->act[1] = 2;
        } else {
            Knockback_StartRandomPair(D_249778, (Knock *)t->unkCD8);
            knocked = 1;
        }
    } else if (t->act[0] == GAMMA_HUNTER_ACT_DOWN) {
        if (res == 1) {
            if (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6) {
                t->act[0] = GAMMA_HUNTER_ACT_DOWN;
                t->act[1] += 2;
            } else if (t->act[1] == 1 || t->act[1] == 4 || t->act[1] == 7) {
                t->act[0] = GAMMA_HUNTER_ACT_HURT;
                t->act[1] = 2;
            } else {
                Knockback_StartRandomPair(D_249778, (Knock *)t->unkCD8);
                knocked = 1;
            }
        } else {
            Knockback_StartRandomPair(D_249778, (Knock *)t->unkCD8);
            knocked = 1;
        }
    } else if (t->act[1] == 6) {
        t->act[0] = GAMMA_HUNTER_ACT_HURT;
        t->act[1] = 3;
    } else {
        t->act[0] = GAMMA_HUNTER_ACT_HURT;
        t->act[1] = t->hitStrength;
    }
    back = knocked;
    if (back == 0) {
        t->act[2] = 0;
        t->act[3] = 0;
    }
    if (res == 1 || (res == 2 && gEnemySetTimer[t->set] != 0xFF)) {
        if (t->inWater != 0) {
            if (res == 1) {
                step = 8;
            } else {
                step = 6;
            }
        } else if (t->act[0] == GAMMA_HUNTER_ACT_HURT) {
            if (t->act[1] == 3) {
                if (res == 1) {
                    step = 2;
                } else {
                    step = 0;
                }
            } else if (t->hitWhere == 0) {
                if (res == 1) {
                    step = 2;
                } else {
                    step = 0;
                }
            } else {
                if (res == 1) {
                    step = 5;
                } else {
                    step = 3;
                }
            }
        } else if (t->act[0] == GAMMA_HUNTER_ACT_DOWN) {
            if (t->act[1] < 3) {
                if (res == 1) {
                    step = 2;
                } else {
                    step = 0;
                }
            } else {
                if (res == 1) {
                    step = 5;
                } else {
                    step = 3;
                }
            }
        }
        refresh_actor_control_and_store_explicit_substate_candidate(t, step);
    }
    return (u8)(back + 1);
}
#endif
