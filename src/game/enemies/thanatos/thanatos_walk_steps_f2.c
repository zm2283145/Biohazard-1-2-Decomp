// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_walk_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* Thanatos in File 2: how he walks about, goes back to his spot and goes after his target. */

#include "common.h"
#include "thanatos_walk_steps_f2.h"

/* Walks from nav point to nav point until his time is up, then chooses anew.
   Runs as entries 2 and 3 of the table that func_006CF640 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Thanatos_RouteAheadStep(ActorF2 *o) {
    u8 started;

    if (o->unkD81 == 0) {
        Thing_PickTarget((Thing *)o, 250);
    }
    switch (o->act[2]) {
    case 0xFF:
        o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, o->unkBB5, o->rot[1]);
        if (o->unkCB7 == 0xFF) {
            func_006C4410(o);
            return;
        }
        if (o->unk1F2 != 0x6E) {
            func_006C4300((Thing *)o, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        }
        if (Thing_IsInView(o, o->unkC60, 0x7FF8) == 0) {
            o->act[0] = 1;
            o->act[1] = 2;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        } else {
            o->act[2] = 1;
            o->act[3] = 0;
        }
        o->timer1 = D_0023B2F8[random_number(1) & 3];
        o->timer1 /= gFrameStep;
        o->unkC54 = 0x3B;
        return;
    case 0:
        o->act[2]++;
        o->timer1 += (s16)(120 / gFrameStep);
        if (o->unk1F2 != 0x6E) {
            or_primary_animation_track_flags_82(o);
            func_006C4300((Thing *)o, 4, 0, 0.0f, 10.0f);
            o->contactFlags = 0;
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        }
        break;
    case 1:
        started = 0;
        if (o->unk1F2 != o->unk212 && !(((TrackBlend *)o)->blend < ((TrackBlend *)o)->full)) {
            or_primary_animation_track_flags_82(o);
            func_006C4300((Thing *)o, 4, 0, o->motionTracks, 10.0f);
            o->contactFlags = 0;
            started = 1;
        }
        if (o->targetDist <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, o->unkBB5, o->rot[1]);
            o->unkC54 = 0x44;
            if (Thing_IsInView(o, o->unkC60, 0x71C) == 0) {
                return;
            }
            o->act[2] = 1;
            o->timer1 = D_0023B2F8[random_number(1) & 3];
            o->timer1 /= gFrameStep;
        }
        if (o->unkC9F != 0) {
            o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8, 0xE38, 0);
        } else {
            o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
        }
        if (started == 0) {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            func_006C4410(o);
        }
        return;
    }
    if (Enemy_IsRunHere(o) != 0) {
        if (--o->timer1 <= 0) {
            func_006C4410(o);
        }
    }
}
#endif

/* Goes to the spot he keeps; a player within 170 units on the way becomes his target.
   Runs as entry 4 of the table that func_006CF640 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Thanatos_ReturnHomeStep(ActorF2 *o) {
    s32 hit;
    u8 started;

    o->contactFlags |= 1;
    switch (o->act[2]) {
    case 0xFF:
        o->act[2] = 1;
        o->act[3] = 0;
        o->timer1 = D_0023B2F8[random_number(1) & 3];
        o->timer1 /= gFrameStep;
        o->timer1 *= 2;
        if (!Coll_IsBlockedOnGrid0(o->pos, &((ThanatosWork *)o)->spot.x, 0x20FFFF, 0, &hit)) {
            *(Vec3 *)o->unkC60 = ((ThanatosWork *)o)->spot;
        } else {
            o->unkCB7 = Nav_NextPoint(o->unkC60, &((ThanatosWork *)o)->spot.x, o->pos);
            if (o->unkCB7 == 0xFF) {
                func_006C4410(o);
                return;
            }
        }
        o->unkC54 = 0x3B;
        if (Thing_IsInView(o, o->unkC60, 0x6388) == 0) {
            o->act[2] = 2;
            func_006C4300((Thing *)o, 7, 0, 0.0f, 10.0f);
            return;
        }
        if (D_0074CC2C[0] != o->unk1F2) {
            func_006C4300((Thing *)o, 4, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        }
        break;
    case 0:
        o->act[2]++;
        o->timer1 += (s16)(120 / gFrameStep);
        if (o->unk1F2 != 0x6E) {
            func_006C4300((Thing *)o, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        }
        break;
    case 1:
        started = 0;
        for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
            if (o->targetIndex != gSharedLoopCounter) {
                if (gate_related_actor_admission_by_room_owner_authority_candidate((Thing *)o, &gPlayers[gSharedLoopCounter], 0x4718, 20, 170.0f)) {
                    D_0023BFF4 = (ActorF2 *)&gPlayers[gSharedLoopCounter];
                    o->target = D_0023BFF4;
                    o->targetIndex = gSharedLoopCounter;
                    o->act[0] = 6;
                    o->act[1] = 1;
                    o->act[2] = 5;
                    o->act[3] = 0;
                    return;
                }
            }
        }
        D_0023BFEC = o->unkC60[0] - o->pos[0];
        D_0023BFE8 = o->unkC60[2] - o->pos[2];
        D_0023BFE4 = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (D_0023BFE4 <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            if (Actor_IsAtSavedPoint(o)) {
                if (D_0023BFE4 <= 30.0f) {
                    Thanatos_StartGoHome(o);
                    return;
                }
                o->act[2] = 4;
                func_006C4300((Thing *)o, 5, 0, 0.0f, 5.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            } else {
                o->unkCB7 = Nav_NextPoint(o->unkC60, &((ThanatosWork *)o)->spot.x, o->pos);
                if (o->unkCB7 == 0xFF) {
                    func_006C4410(o);
                    return;
                }
                o->act[2] = 1;
                o->timer1 = D_0023B2F8[random_number(1) & 3];
                o->timer1 /= gFrameStep;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            o->timer0 = 2 / gFrameStep;
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2] = 1;
            o->rot[1] ^= -0x8000;
            func_006C4300((Thing *)o, 4, 0, 0.0f, 10.0f);
        }
        return;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (Thanatos_SlideToSpot((Thing *)o, (Vec3 *)o->unkC60, o->unkD64, 20) != 0) {
            Thanatos_StartGoHome(o);
            return;
        }
        D_0023BFEC = o->unkC60[0] - o->pos[0];
        D_0023BFE8 = o->unkC60[2] - o->pos[2];
        D_0023BFE4 = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (D_0023BFE4 <= 30.0f) {
            Thanatos_StartGoHome(o);
        }
        return;
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8 * 2, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
    }
    if (started == 0) {
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
    }
    if (Enemy_IsRunHere(o) != 0) {
        if (--o->timer1 <= 0) {
            func_006C4410(o);
        }
    }
}
#endif

/* Goes after his target, along the nav points while something is between them, and attacks in reach. He may begin to
   run.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Thanatos_StepGoAfterTarget(ActorF2 *o) {
    f32 d;

    o->contactFlags |= 1;
    switch (o->act[2]) {
    case 0xFF:
        o->unkC54 = 0x40;
    case 0:
        o->act[2] = 1;
        o->unkD84 = 0;
        if (Thing_IsInView(o, o->unkC60, 0x7FF8) == 0) {
            o->act[2] = 2;
            func_006C4300((Thing *)o, 7, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            return;
        }
        if (D_00707EA6[0] != o->unk1F2) {
            func_006C4300((Thing *)o, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (Enemy_IsRunHere(o) != 0) {
            d = (u32)func_006C21E0(o);
            if (d) {
                o->act[1] = 1;
                o->act[2] = 0xFF;
                or_primary_animation_track_flags_82(o);
                func_006C4300((Thing *)o, 4, 0, d, 10.0f);
                o->act[3] = D_24A2D8[random_number(1) & 7];
                o->contactFlags = 0;
                return;
            }
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (o->unkC00[o->targetIndex] < 250) {
            func_006C4410(o);
            return;
        }
        if (gate_related_actor_admission_by_room_owner_authority_candidate((Thing *)o, D_0023BFF4, 0x4718, 20, 170.0f)) {
            Thanatos_PickAttack(o);
            return;
        }
        if (Thanatos_PickRoomNode(o) != 0) {
            o->act[0] = 1;
            o->act[1] = 4;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            o->timer0 = 4 / gFrameStep;
            func_006C4300((Thing *)o, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2] = 1;
            o->rot[1] ^= -0x8000;
        }
        return;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (Thanatos_CanKeepTarget(o)) {
            o->act[2] = 0;
        }
        return;
    }
    if (Enemy_IsTargetBlocked(o, D_0023BFF4->kind) != 0) {
        D_0023BFEC = o->unkC60[0] - o->pos[0];
        D_0023BFE8 = o->unkC60[2] - o->pos[2];
        D_0023BFE4 = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (o->unkD84 != 0) {
            if (--o->timer1 <= 0 || ((ThanatosWork *)o)->stuck >= 30) {
                D_0023BFE4 = 0.0f;
            }
        } else {
            D_0023BFE4 = 0.0f;
        }
        if (D_0023BFE4 <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = resolve_actor_route_goal(o, o->targetIndex, o->unkC60, D_0023BFF4->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD84 = 1;
    } else {
        o->unkD84 = 0;
        D_0023BFEC = o->unkC60[0] - o->pos[0];
        D_0023BFE8 = o->unkC60[2] - o->pos[2];
        d = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (d <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = resolve_actor_route_goal(o, o->targetIndex, o->unkC60, D_0023BFF4->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkC60[0] = D_0023BFF4->pos[0];
        o->unkC60[2] = D_0023BFF4->pos[2];
    }
    if (func_006D2460(o) != 0 && o->targetDist < 170.0f && Thing_IsInView(o, D_0023BFF4->pos, 0x5550) != 0) {
        o->act[2] = 4;
        func_006C4300((Thing *)o, 2, 0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
    }
}

/* Runs after his target, or whoever comes near; he stops, or leaps, when his target is as far as his random number
   asks.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Thanatos_StepRunAfterTarget(ActorF2 *o) {
    ThanatosWork *w = (ThanatosWork *)o;
    f32 d;
    u16 frame;

    switch (o->act[2]) {
    case 0xFF:
        o->act[3] = D_24A2D8[random_number(1) & 7];
        o->unkC54 = 0x40;
    case 0:
        o->act[2] = 1;
        o->unkD84 = 0;
        if (Thing_IsInView(o, o->unkC60, 0x7FF8) == 0) {
            o->act[2] = 3;
            o->contactFlags |= 1;
            func_006C4300((Thing *)o, 7, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            return;
        }
        if (D_0074CC2C[0] != o->unk1F2) {
            or_primary_animation_track_flags_82(o);
            func_006C4300((Thing *)o, 4, 0, 0.0f, 10.0f);
        }
        o->contactFlags = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
            if (o->targetIndex != gSharedLoopCounter) {
                if (gate_related_actor_admission_by_room_owner_authority_candidate((Thing *)o, &gPlayers[gSharedLoopCounter], 0x4718, 20, 170.0f)) {
                    D_0023BFF4 = (ActorF2 *)&gPlayers[gSharedLoopCounter];
                    o->target = D_0023BFF4;
                    o->targetIndex = gSharedLoopCounter;
                    o->act[2] = 5;
                    return;
                }
            }
        }
        if (Thanatos_PickRoomNode(o) != 0) {
            o->act[0] = 1;
            o->act[1] = 4;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        switch ((u8)filter_kind_by_distance(o, o->act[3])) {
        case 1:
        case 2:
            o->act[2] = 2;
            func_006C4300((Thing *)o, 5, 0, 0.0f, 5.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            o->contactFlags |= 1;
            return;
        case 3:
            o->act[2] = 5;
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        }
        return;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            o->timer0 = 4 / gFrameStep;
            func_006C4300((Thing *)o, 4, 0, 0.0f, 10.0f);
        }
        return;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2] = 1;
            o->rot[1] ^= -0x8000;
            o->contactFlags = 0;
        }
        return;
    case 5:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        frame = (u16)o->motionTracks & 0x7FFE;
        if (frame == 14 || frame == 30 || frame == 44) {
            o->act[2]++;
            o->contactFlags |= 1;
            w->leap.z = 6.0f;
            w->pull.z = -0.3f;
            request_spatial_actor_sound_bank12(o, 0x33, 0);
            func_006C4300((Thing *)o, 6, 0, 16.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            return;
        }
        break;
    case 6:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (o->unk1F1 & 0x40) {
            func_006C4410(o);
            return;
        }
        if (!(o->motionTracks < 36.0f) && !(w->leap.z <= 0.0f)) {
            w->bodyY += w->leap.z;
            w->leap.z = w->leap.z + w->pull.z;
        }
        return;
    case 7:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (Thanatos_CanKeepTarget(o)) {
            func_006C4410(o);
        }
        return;
    }
    if (Enemy_IsTargetBlocked(o, D_0023BFF4->kind) != 0) {
        D_0023BFEC = o->unkC60[0] - o->pos[0];
        D_0023BFE8 = o->unkC60[2] - o->pos[2];
        d = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (o->unkD84 != 0) {
            if (--o->timer1 <= 0 || w->stuck >= 30) {
                d = 0.0f;
            }
        } else {
            d = 0.0f;
        }
        if (d <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = resolve_actor_route_goal(o, o->targetIndex, o->unkC60, D_0023BFF4->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD84 = 1;
    } else {
        o->unkD84 = 0;
        D_0023BFEC = o->unkC60[0] - o->pos[0];
        D_0023BFE8 = o->unkC60[2] - o->pos[2];
        d = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (d <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = resolve_actor_route_goal(o, o->targetIndex, o->unkC60, D_0023BFF4->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkC60[0] = D_0023BFF4->pos[0];
        o->unkC60[2] = D_0023BFF4->pos[2];
    }
    if (func_006D2460(o) != 0 && o->targetDist < 170.0f && Thing_IsInView(o, D_0023BFF4->pos, 0x5550) != 0) {
        o->act[2] = 7;
        func_006C4300((Thing *)o, 2, 0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6, 0x6AA4, 1);
    }
}
