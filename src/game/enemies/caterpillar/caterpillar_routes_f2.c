// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_routes_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's caterpillar: how it crawls to a place by the nav nodes, goes after its target, and runs to a spot. */

#include "common.h"
#include "enums/act_caterpillar.h"
#include "caterpillar_routes_f2.h"

/* Keeps it running after its target: starts the motion, with its cry, or lets it go on.
   File 2 only. */
static inline void keep_chasing(ActorF2 *o) {
    if (gCaterpillarChaseMotion[0] != o->unk1F2) {
        Caterpillar_SetMotion(o, 3, 0, 0.0f, 10.0f);
        if (o->def == 0) {
            o->contactFlags = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x92, 1);
        }
    } else {
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
    }
}

/* Crawls to its goal from one nav node to the next and looks for a target on the way.
   Runs as entry 0 of the table that Caterpillar_RunMoveActionF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_CrawlAlongRoute(ActorF2 *o) {
    s16 yaw;
    s16 turn;
    f32 far;

    if (o->unkD83 == 0) {
        if (o->unkD85 != 0 && Caterpillar_IsRoomOwner(((Thing *)o)) != 0) {
            yaw = o->rot[1];
            o->rot[1] = 0;
            if (Thing_IsInView((Actor *)o, ((ActorF2 *)gCaterpillarTarget)->pos, 0x1554) != 0) {
                if (++o->unkD70 >= 30) {
                    o->act[0] = CATERPILLAR_ACT_RUN_MOVE_ACTION_F2;
                    o->act[1] = 5;
                    o->act[2] = 0xFF;
                    o->act[3] = 0;
                    o->rot[1] = yaw;
                    return;
                }
            } else {
                o->unkD70 = 0;
            }
            o->rot[1] = yaw;
        }
        if (Thing_PickTarget(o, 0xFA) != 0) {
            Caterpillar_ChooseMove(o);
            if (o->act[0] != CATERPILLAR_ACT_RUN_MOVE_ACTION_F2 || o->act[1] != 0) {
                tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
                return;
            }
        }
        o->unkD83 = 1;
        ((CrawlState *)o)->unkD6E = 30;
    }
    o->unkD89 = 1;
    switch (o->act[2]) {
    case 0xFF:
        if (o->unkBC4 != 0xFF) {
            o->unkCB7 = o->unkBC7;
            Nav_GetNodePos(o->unkC60, o->unkCB7);
            *(Vec3 *)&o->unkD30 = *(Vec3 *)o->unkC60;
            o->unkCB7 = Nav_NextPoint(o->unkC60, &o->unkD30, o->pos);
        } else {
            o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, D_24B1DC, o->rot[1]);
            if (o->unkCB7 == 0xFF) {
                Caterpillar_ChooseNextF2(o, 0);
                return;
            }
        }
        o->act[2] = 1;
        o->act[3] = 0;
        if (gCaterpillarCrawlMotion[0] != o->unk1F2) {
            Caterpillar_SetMotion(o, 2, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        }
        o->timer1 = gCaterpillarWaits[random_number(1) & 3];
        o->timer1 /= gFrameStep;
        o->unkC54 = 0x3B;
        return;
    case 0:
        o->act[2]++;
        if (gCaterpillarCrawlMotion[0] != o->unk1F2) {
            Caterpillar_SetMotion(o, 2, 0, (u32)Caterpillar_PickByMotionFrame(o), 20.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        }
        *(Vec3 *)&o->unkD30 = *(Vec3 *)o->unkC60;
        o->unkBC6 = 0;
        o->timer0 = 60 / gFrameStep;
        o->timer1 += (s16)(120 / gFrameStep);
        return;
    case 1:
        D_24B1EC = o->unkC60[0] - o->pos[0];
        D_24B1E8 = o->unkC60[2] - o->pos[2];
        far = Math_SafeSqrt(D_24B1EC * D_24B1EC + D_24B1E8 * D_24B1E8);
        if (far < 50.0f) {
            o->unkD83 = 0;
            if (o->unkBC4 != 0xFF) {
                if (o->unkCB7 == (&o->unkBC4)[o->unkBC6]) {
                    o->unkBC6 ^= 1;
                    o->unkCB6 = o->unkCB7;
                    o->unkCB7 = o->unkBC7 = (&o->unkBC4)[o->unkBC6];
                    Nav_GetNodePos(&o->unkD30, o->unkCB7);
                    o->unkCB7 = Nav_NextPoint(o->unkC60, &o->unkD30, o->pos);
                } else {
                    o->unkCB6 = o->unkCB7;
                    o->unkCB7 = Nav_NextPoint(o->unkC60, &o->unkD30, o->pos);
                }
            } else {
                o->unkCB6 = o->unkCB7;
                o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, D_24B1DC, o->rot[1]);
                if (o->unkCB7 == 0xFF) {
                    tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
                    Caterpillar_ChooseNextF2(o, 0);
                    return;
                }
            }
            o->unkC54 = 0x44;
            o->act[2] = 1;
            o->timer1 = gCaterpillarWaits[random_number(1) & 3];
            o->timer1 /= gFrameStep;
        }
        if (--o->timer1 <= 0) {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
            Caterpillar_ChooseNextF2(o, 0);
            return;
        }
        turn = Enemy_TurnTowardPosF2(((Thing *)o), o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
        switch (o->unkC9F) {
        case 0:
            o->rot[1] += turn;
            break;
        case 1:
            o->act[2] = 2;
            ((CrawlState *)o)->turnStep = 0x1D4;
            Caterpillar_SetMotion(o, 6, 0, (u32)Caterpillar_PickByMotionFrameKind(o, 6), 20.0f);
            break;
        case -1:
            o->act[2] = 2;
            ((CrawlState *)o)->turnStep = 0xFE2C;
            Caterpillar_SetMotion(o, 5, 0, (u32)Caterpillar_PickByMotionFrameKind(o, 5), 20.0f);
            return;
        }
        break;
    case 2:
        o->rot[1] += (s16)((CrawlState *)o)->turnStep;
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (Thing_IsInView((Actor *)o, o->unkC60, 0x4718) != 0) {
            o->act[2] = 1;
            Caterpillar_SetMotion(o, 2, 0, (u32)Caterpillar_PickByMotionFrame(o), 20.0f);
        }
        return;
    }
    tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
}

/* Goes after its target, round what is in the way. It attacks when it can, turns to catch another player, and begins
   its run after three seconds.
   Runs as entry 1 of the table that Caterpillar_RunMoveActionF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_CrawlAfterTarget(ActorF2 *o) {
    CrawlState *s = (CrawlState *)o;
    u16 found;
    s16 turn;
    f32 far;

    if (o->unkD84 == 0) {
        *(Vec3 *)o->unkC60 = *(Vec3 *)((ActorF2 *)gCaterpillarTarget)->pos;
    }
    if (o->unkD83 == 0) {
        if (Caterpillar_TryCloseAttack(o) != 0) {
            return;
        }
        if (Caterpillar_TryMoveAtTarget(o) != 0) {
            return;
        }
        found = Caterpillar_FindPlayerToCatch(o);
        if (found == 0xFFFF) {
            o->act[0] = CATERPILLAR_ACT_ATTACK;
            o->act[1] = 3;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        if (found & 0x8000) {
            o->act[0] = CATERPILLAR_ACT_ATTACK;
            o->act[1] = 0;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
            D_24B1F8 = random_number(1) & 0xF;
            if (D_24B1F8 < 4) {
                D_24B1F8 = 5;
            } else {
                D_24B1F8 = 0;
            }
            if (found & 1) {
                o->act[1] = D_24B1F8;
            } else {
                o->act[1] = D_24B1F8 + 1;
            }
            return;
        }
        if ((u8)Caterpillar_IsRoomOwner(((Thing *)o)) != 0 && o->unkD7E == 0) {
            o->rot[1] ^= 0x8000;
            if (Enemy_GetSideInView(o, ((ActorF2 *)gCaterpillarTarget), 0x8000, 0x16, 250.0f) != 0) {
                o->rot[1] ^= 0x8000;
                D_24B1F8 = random_number(1) & 1;
                o->act[0] = CATERPILLAR_ACT_ATTACK;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                if (found & 1) {
                    o->act[1] = 7;
                } else {
                    o->act[1] = 8;
                }
                return;
            }
            o->rot[1] ^= 0x8000;
        }
    }
    o->unkD89 = 1;
    switch (o->act[2]) {
    case 0xFF:
        o->unkC54 = 0x40;
    case 0:
        o->act[2] = 1;
        s->chaseTime = 0;
        o->unkD84 = 0;
        Enemy_TurnTowardPosF2(((Thing *)o), o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
        switch (o->unkC9F) {
        case 0:
            break;
        case 1:
            o->act[2] = 2;
            s->turnStep = 0x1D4;
            Caterpillar_SetMotion(o, 6, 0, (u32)Caterpillar_PickByMotionFrameKind(o, 6), 20.0f);
            return;
        case -1:
            o->act[2] = 2;
            s->turnStep = 0xFE2C;
            Caterpillar_SetMotion(o, 5, 0, (u32)Caterpillar_PickByMotionFrameKind(o, 5), 20.0f);
            return;
        }
        if (gCaterpillarCrawlMotion[0] != o->unk1F2) {
            Caterpillar_SetMotion(o, 2, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (o->unkC00[o->targetIndex] < 250) {
            Caterpillar_ChooseNextF2(o, 0);
            return;
        }
        break;
    case 2:
        o->rot[1] += (s16)s->turnStep;
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (Thing_IsInView((Actor *)o, o->unkC60, 0x6AA4) != 0) {
            o->act[2] = 1;
            Caterpillar_SetMotion(o, 2, 0, (u32)Caterpillar_PickByMotionFrame(o), 20.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (Caterpillar_CanKeepTarget(o) != 0) {
            o->act[2] = 0;
        }
        return;
    }
    if (Caterpillar_IsPathBlocked(o, ((ActorF2 *)gCaterpillarTarget)->kind) != 0) {
        if (o->unkD84 != 0) {
            D_24B1EC = o->unkC60[0] - o->pos[0];
            D_24B1E8 = o->unkC60[2] - o->pos[2];
            gCaterpillarGoalDistance = Math_SafeSqrt(D_24B1EC * D_24B1EC + D_24B1E8 * D_24B1E8);
        } else {
            gCaterpillarGoalDistance = 0.0f;
        }
        if (gCaterpillarGoalDistance <= 50.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 =
                resolve_actor_route_goal(o, o->targetIndex, o->unkC60, ((ActorF2 *)gCaterpillarTarget)->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD84 = 1;
    } else {
        o->unkD84 = 0;
        D_24B1EC = o->unkC60[0] - o->pos[0];
        D_24B1E8 = o->unkC60[2] - o->pos[2];
        far = Math_SafeSqrt(D_24B1EC * D_24B1EC + D_24B1E8 * D_24B1E8);
        if (Caterpillar_ShouldDropTarget(o) != 0 && o->targetDist < 200.0f &&
            Thing_IsInView((Actor *)o, ((ActorF2 *)gCaterpillarTarget)->pos, 0x5550) != 0) {
            o->act[2] = 3;
            o->contactFlags |= 1;
            Caterpillar_SetMotion(o, 0, 0, 0.0f, 10.0f);
            return;
        }
        if (far <= 50.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 =
                resolve_actor_route_goal(o, o->targetIndex, o->unkC60, ((ActorF2 *)gCaterpillarTarget)->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkC60[0] = ((ActorF2 *)gCaterpillarTarget)->pos[0];
        o->unkC60[2] = ((ActorF2 *)gCaterpillarTarget)->pos[2];
    }
    turn = Enemy_TurnTowardPosF2(((Thing *)o), o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
    switch (o->unkC9F) {
    case 0:
        o->rot[1] += turn;
        break;
    default:
        o->rot[1] += turn;
        break;
    }
    if (++s->chaseTime >= 180 / gFrameStep) {
        o->act[0] = CATERPILLAR_ACT_RUN_MOVE_ACTION_F2;
        o->act[1] = 2;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        or_primary_animation_track_flags_82(o);
        if (o->unk1F2 == 0x6E) {
            Caterpillar_SetMotion(o, 3, 0, 16.0f, 10.0f);
        } else {
            Caterpillar_SetMotion(o, 3, 0, 0.0f, 10.0f);
        }
    }
}

/* Runs to a spot by the nav nodes. At its saved place it slides into it and goes on with step 4 of its moves.
   Runs as entry 6 of the table that Caterpillar_RunMoveActionF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_RunToSpot(ActorF2 *o) {
    s32 hit;
    s16 turn;
    f32 far;

    switch (o->act[2]) {
    case 0xFF:
        o->act[2] = 1;
        o->act[3] = 0;
        o->timer1 = 300 / gFrameStep;
        if (Coll_IsBlockedOnGrid0(o->pos, &o->unkD30, 0x20FFFF, 0, &hit) == 0) {
            *(Vec3 *)o->unkC60 = *(Vec3 *)&o->unkD30;
        } else {
            o->unkCB7 = Nav_NextPoint(o->unkC60, &o->unkD30, o->pos);
            if (o->unkCB7 == 0xFF) {
                Caterpillar_ChooseNextF2(o, 0);
                return;
            }
        }
        o->unkC54 = 0x3B;
        keep_chasing(o);
        break;
    case 0:
        o->act[2]++;
        o->unkD78 = -0x8000;
        keep_chasing(o);
        break;
    case 1:
        D_24B1EC = o->unkC60[0] - o->pos[0];
        D_24B1E8 = o->unkC60[2] - o->pos[2];
        far = Math_SafeSqrt(D_24B1EC * D_24B1EC + D_24B1E8 * D_24B1E8);
        if (far <= 50.0f) {
            o->unkCB6 = o->unkCB7;
            if (Caterpillar_IsGoalSavedPoint(o) != 0) {
                if (Caterpillar_IsInZBandAtHeading(o) != 0) {
                    Caterpillar_StartMoveStep4(o);
                    return;
                }
                o->act[2] = 4;
                o->unkC9E = 1;
                o->contactFlags |= 1;
                Caterpillar_SetMotion(o, 4, 0, 0.0f, 10.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            } else {
                o->unkCB7 = Nav_NextPoint(o->unkC60, &o->unkD30, o->pos);
                if (o->unkCB7 == 0xFF) {
                    Caterpillar_ChooseNextF2(o, 0);
                    return;
                }
                o->act[2] = 1;
                o->timer1 = gCaterpillarWaits[random_number(1) & 3];
                o->timer1 /= gFrameStep;
            }
        }
        break;
    case 2:
    case 3:
        return;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        o->unkC9E = 1;
        if (Caterpillar_SlideToSpot(o, o->unkC60, o->unkD78, 60) != 0) {
            Caterpillar_StartMoveStep4(o);
            return;
        }
        D_24B1EC = o->unkC60[0] - o->pos[0];
        D_24B1E8 = o->unkC60[2] - o->pos[2];
        far = Math_SafeSqrt(D_24B1EC * D_24B1EC + D_24B1E8 * D_24B1E8);
        if (far <= 10.0f) {
            Caterpillar_StartMoveStep4(o);
        }
        return;
    }
    turn = Enemy_TurnTowardPosF2(((Thing *)o), o->unkC60, (s16)(o->unkBF6 * 15), 0x8000, o->unkCA0);
    o->rot[1] += turn;
    o->unk9A = turn;
    o->unkD1C = -(f32)(o->unk9A / 20);
    if (Caterpillar_IsRoomOwner(((Thing *)o)) != 0 && --o->timer1 <= 0) {
        Caterpillar_ChooseNextF2(o, 0);
    }
    tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
}
