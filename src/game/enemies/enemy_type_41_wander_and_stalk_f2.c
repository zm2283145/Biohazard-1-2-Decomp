// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_41_wander_and_stalk_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 41: how it wanders, and how it goes after a target it has seen. */

#include "common.h"
#include "enemy_type_41_wander_and_stalk_f2.h"

/* Walks from nav point to nav point until its time is up; a target it notices is attacked when it is near.
   Runs as entry 0 of the table that func_006FE890 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepWander(ActorF2 *o) {
    Enemy41Counters *w = (Enemy41Counters *)o;

    if (o->unkD6B == 0 && Thing_PickTarget(o, 250) != 0) {
        if (Enemy_NoticeBrainTargetA(o, 0x8000, 150.0f) != 0) {
            if (Enemy41_PickCloseAttack(o) != 0) {
                return;
            }
        } else {
            func_00702220(o);
            return;
        }
    }
    switch (o->act[2]) {
    case 0xFF:
        o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, (s8)o->unkCB6, 0, o->unkBB5, o->rot[1]);
        if (o->unk1F2 != D_0071A0C2[0].v) {
            func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        }
        o->act[2] = 1;
        o->act[3] = 0;
        w->unkD66 = 0;
        o->timer1 = D_0024A5A0[random_number(1) & 3];
        o->timer1 = o->timer1 / gFrameStep;
        o->unkC54 = 0x3B;
        return;
    case 0:
        o->act[2]++;
        w->unkD66 = 0;
        o->timer1 += (s16)(120 / gFrameStep);
        if (o->unk1F2 != D_0071A0C2[0].v) {
            func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        }
        break;
    case 1:
        D_0024B2BC = o->unkC60[0] - o->pos[0];
        D_0024B2B8 = o->unkC60[2] - o->pos[2];
        D_0024B2B4 = Math_SafeSqrt(D_0024B2BC * D_0024B2BC + D_0024B2B8 * D_0024B2B8);
        if (D_0024B2B4 <= 40.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, (s8)o->unkCB6, 0, o->unkBB5, o->rot[1]);
            o->unkC54 = 0x44;
            if (Thing_IsInView(o, o->unkC60, 0x5550) == 0) {
                o->act[0] = 1;
                o->act[1] = 1;
                o->act[2] = 0xFF;
                o->act[3] = 0;
            }
        }
        if (o->unkC9F != 0) {
            o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkC60, o->unkBF6, 0xE38, 0);
        } else {
            o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        break;
    case 2:
        break;
    }
    if (--o->timer1 <= 0) {
        func_00701FE0(o);
    }
}

/* Enemy41_StepWander for the second kind.
   Runs as entry 0 of the table that func_007046C0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepWanderB(ActorF2 *o) {
    ChaseFrames *c = (ChaseFrames *)o;
    u8 started;

    if (o->unkD6B == 0 && Thing_PickTarget(o, 250) != 0) {
        if (Enemy_NoticeBrainTargetB(o, 0x8000, 150.0f) != 0) {
            Thanatos_PickAttackSecondCopy(o);
            return;
        }
        func_007086A0(o);
        return;
    }
    switch (o->act[2]) {
    case 0xFF:
        o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, o->unkBB5, o->rot[1]);
        if (o->unk1F2 != D_0071A0B6[0]) {
            func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        }
        o->act[2] = 1;
        o->act[3] = 0;
        c->unkD66 = 0;
        o->timer1 = D_24A5D8[random_number(1) & 3];
        o->timer1 = o->timer1 / gFrameStep;
        o->unkC54 = 59;
        return;
    case 0:
        o->act[2]++;
        c->unkD66 = 0;
        o->timer1 += (s16)(120 / gFrameStep);
        if (o->unk1F2 != 110) {
            func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        }
        break;
    case 1:
        started = 0;
        if (o->unk1F2 != o->unk212 && !(((TrackBlend *)o)->blend < ((TrackBlend *)o)->full)) {
            func_00708360((Thing *)o, 3, 0, o->motionTracks, 10.0f);
            started = 1;
        }
        D_0024B2E4 = o->unkC60[0] - o->pos[0];
        D_0024B2E0 = o->unkC60[2] - o->pos[2];
        D_0024B2DC = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
        if (D_0024B2DC <= 40.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, o->unkBB5, o->rot[1]);
            o->unkC54 = 68;
        }
        if (o->unkC9F != 0) {
            o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkC60, o->unkBF6, 0xE38, 0);
        } else {
            o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
        }
        if (started == 0) {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        }
        break;
    }
    if (--o->timer1 <= 0) {
        Enemy_ResetShapesAndDecide(o);
        return;
    }
}

/* Walks to its target, along the nav points while something is between them, and attacks in reach. After 60 frames far
   from it, or 90 near it, it changes to another action.
   Runs as entry 0 of the table that Enemy_RunWithTarget and func_006AF0B0 read.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepStalk(ActorF2 *o) {
    StalkFrames *w = (StalkFrames *)o;
    TrackBlend *v = (TrackBlend *)o;

    if ((u8)Thing_PickTarget(o, 250) == 0) {
        func_00701FE0(o);
        return;
    }
    switch (o->act[2]) {
    case 0xFF:
        o->unkC54 = 64;
    case 0:
        o->act[2] = 1;
        w->unkD66 = 0;
        w->unkD62 = 0;
        w->unkD64 = 0;
        if (D_0071A0C2[0].v != o->unk1F2) {
            func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        if (o->unk1F2 != o->unk212 && !(v->blend < v->full)) {
            func_00701F10((Thing *)o, 5, 0, o->motionTracks, 10.0f);
        }
        if (func_00701F00(o) != 0 && gate_related_actor_admission_by_room_owner_authority_candidate((Thing *)o, D_0024B2C4, 0x8000, 14, 200.0f)) {
            Enemy41_PickCloseAttack(o);
            return;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (func_006FFCC0(o)) {
            o->act[2] = 0;
        }
        return;
    }
    if (Actor_IsLineBlocked(o, D_0024B2C4)) {
        D_0024B2BC = o->unkC60[0] - o->pos[0];
        D_0024B2B8 = o->unkC60[2] - o->pos[2];
        D_0024B2B4 = Math_SafeSqrt(D_0024B2BC * D_0024B2BC + D_0024B2B8 * D_0024B2B8);
        if (o->unkD6E != 0) {
            if (--o->timer1 <= 0) {
                D_0024B2B4 = 0.0f;
            }
        } else {
            D_0024B2B4 = 0.0f;
        }
        if (D_0024B2B4 <= 40.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NextPoint(o->unkC60, D_0024B2C4->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD6E = 1;
    } else {
        o->unkD6E = 0;
        o->unkC60[0] = D_0024B2C4->pos[0];
        o->unkC60[2] = D_0024B2C4->pos[2];
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkC60, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
    }
    if (func_006FFC20(o) != 0 && o->targetDist < 130.0f && Thing_IsInView((Actor *)o, D_0024B2C4->pos, 0x5550) != 0) {
        o->act[2] = 2;
        func_00701F10((Thing *)o, 0, 0, 0.0f, 10.0f);
        return;
    }
    if ((u8)func_00701F00(o) == 0) {
        return;
    }
    if (!(o->targetDist < 300.0f)) {
        w->unkD62++;
        w->unkD64 = 0;
        if (w->unkD62 >= 60) {
            o->act[0] = 6;
            o->act[1] = 1;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        }
    } else {
        w->unkD64++;
        w->unkD62 = 0;
        if (w->unkD64 >= 90) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        }
    }
}

/* Enemy41_StepStalk for the second kind, which only counts the frames far from its target.
   Runs as entry 0 of the table that Npc_UpdateBrainB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepStalkB(ActorF2 *o) {
    StalkFrames *w = (StalkFrames *)o;
    TrackBlend *v = (TrackBlend *)o;

    if ((u8)Thing_PickTarget(o, 250) == 0) {
        Enemy_ResetShapesAndDecide(o);
        return;
    }
    switch (o->act[2]) {
    case 0xFF:
        o->unkC54 = 64;
    case 0:
        o->act[2] = 1;
        w->unkD66 = 0;
        if (D_0071A0BC[0].v != o->unk1F2) {
            func_00708360((Thing *)o, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        if (o->unk1F2 != o->unk212 && !(v->blend < v->full)) {
            func_00708360((Thing *)o, 4, 0, o->motionTracks, 10.0f);
        }
        if (gate_related_actor_admission_by_room_owner_authority_candidate((Thing *)o, D_0024B2EC, 0x4718, 14, 100.0f)) {
            Thanatos_PickAttackSecondCopy(o);
            return;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (func_00705B40(o)) {
            o->act[2] = 0;
        }
        return;
    }
    if (func_00708A50(o, D_0024B2EC)) {
        D_0024B2E4 = o->unkC60[0] - o->pos[0];
        D_0024B2E0 = o->unkC60[2] - o->pos[2];
        D_0024B2DC = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
        if (o->unkD6E != 0) {
            if (--o->timer1 <= 0) {
                D_0024B2DC = 0.0f;
            }
        } else {
            D_0024B2DC = 0.0f;
        }
        if (D_0024B2DC <= 40.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NextPoint(o->unkC60, D_0024B2EC->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD6E = 1;
    } else {
        o->unkD6E = 0;
        o->unkC60[0] = D_0024B2EC->pos[0];
        o->unkC60[2] = D_0024B2EC->pos[2];
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkC60, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
    }
    if (func_00705AA0(o) != 0 && o->targetDist < 100.0f && Thing_IsInView((Actor *)o, D_0024B2EC->pos, 0x5550) != 0) {
        o->act[2] = 2;
        func_00708360((Thing *)o, 0, 0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (Player_OwnsActorRoom(o) != 0) {
        if (!(o->targetDist < 300.0f)) {
            w->unkD62++;
            if (w->unkD62 >= 60) {
                o->act[0] = 6;
                o->act[1] = 1;
                o->act[2] = 0xFF;
                o->act[3] = 0;
            }
        }
    } else {
        w->unkD62 = 0;
    }
}
