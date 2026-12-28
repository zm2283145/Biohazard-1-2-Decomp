// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_brain_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2's walking enemies (the brains that func_00701F00 and Player_OwnsActorRoom belong to) choose what to do
   next: noticing their target, picking a step by chance, and whether the way to a point is free. */

#include "common.h"
#include "enemy_brain_steps_f2.h"

u8 D_00750010[16][4] = {
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
};

u8 D_00750200[16][4] = {
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
};

/* Whether the enemy notices its target within range: what gate_related_actor_admission_by_room_owner_authority_candidate gives, 0 if not. A target down
   to a third of its health may give 0xFFFF instead, by the enemy's chance in 16 (0xBC4).
   File 2 only. */
s32 Enemy_NoticeBrainTargetA(ActorF2 *o, s32 sight, f32 range) {
    s32 seen;

    if (!(func_00701F00(o) & 0xFF)) {
        return 0;
    }
    if (D_0024B2C4 == NULL) {
        return 0;
    }
    if (!(o->targetDist < range)) {
        return 0;
    }
    seen = (u16)gate_related_actor_admission_by_room_owner_authority_candidate((Thing *)o, D_0024B2C4, sight, 0xE, range);
    if (seen & 0x8000) {
        if (D_0024B2C4->hp <= D_0024B2C4->maxHp / 3) {
            D_0024B2C8 = random_number(1) & 0xF;
            if (o->unkBC4 > D_0024B2C8) {
                return 0xFFFF;
            }
        }
        return seen;
    }
    return 0;
}

/* Enemy_NoticeBrainTargetA for the second brain, with its own target and its chance at 0xC54.
   File 2 only. */
s32 Enemy_NoticeBrainTargetB(ActorF2 *o, s32 sight, f32 range) {
    s32 seen;

    if (!(Player_OwnsActorRoom(o) & 0xFF)) {
        return 0;
    }
    if (D_0024B2EC == NULL) {
        return 0;
    }
    if (!(o->targetDist < range)) {
        return 0;
    }
    seen = (u16)gate_related_actor_admission_by_room_owner_authority_candidate((Thing *)o, D_0024B2EC, sight, 0xE, range);
    if (seen & 0x8000) {
        if (D_0024B2EC->hp <= D_0024B2EC->maxHp / 3) {
            D_0024B2F0 = random_number(1) & 0xF;
            if (o->unkC54 > D_0024B2F0) {
                return 0xFFFF;
            }
        }
        return seen;
    }
    return 0;
}

/* With a player in sight it goes for that player, one of two ways by chance; else it takes one of 16 steps from a table
   and how long to go on with it.
   File 2 only. */
void Enemy_ChaseOrPickStepA(ActorF2 *o) {
    if (func_00701F00(o) && Enemy_FindPlayerInSight(o) != -1) {
        D_0024B2C8 = random_number(1) & 0xF;
        if (D_0024B2C8 < 8) {
            o->act[0] = 1;
            o->act[1] = 1;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        } else {
            o->act[0] = 2;
            o->act[1] = 3;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        }
    } else {
        D_0024B2C8 = random_number(1) & 0xF;
        for (D_0024B2D0 = 0; D_0024B2D0 < 4; D_0024B2D0++) {
            o->act[D_0024B2D0] = D_00750010[D_0024B2C8][D_0024B2D0];
        }
        o->act[2] = 0xFF;
        o->timer1 = D_24A598[random_number(1) & 3];
        o->timer1 /= gFrameStep;
    }
}

/* Enemy_ChaseOrPickStepA for the second brain, with its own table.
   File 2 only. */
void Enemy_ChaseOrPickStepB(ActorF2 *o) {
    if (Player_OwnsActorRoom(o) && (s8)func_00708950(o) != -1) {
        D_0024B2F0 = random_number(1) & 0xF;
        if (D_0024B2F0 < 8) {
            o->act[0] = 1;
            o->act[1] = 1;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        } else {
            o->act[0] = 2;
            o->act[1] = 4;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        }
    } else {
        D_0024B2F0 = random_number(1) & 0xF;
        for (D_0024B2F8 = 0; D_0024B2F8 < 4; D_0024B2F8++) {
            o->act[D_0024B2F8] = D_00750200[D_0024B2F0][D_0024B2F8];
        }
        o->act[2] = 0xFF;
        o->timer1 = D_0024A5D0[random_number(1) & 3];
        o->timer1 /= gFrameStep;
    }
}

/* On the machine that runs the room: takes one of 16 steps from a table, how long to go on with it, and a wait. The
   step is 3 when the halfword at 0xD60 is set.
   File 2 only. */
#if 0
void Thanatos_PickAttackSecondCopy(ActorF2 *o) {
    if (Player_OwnsActorRoom(o) & 0xFF) {
        D_0024B2F0 = random_number(1) & 0xF;
        for (D_0024B2F8 = 0; D_0024B2F8 < 3; D_0024B2F8++) {
            o->act[D_0024B2F8] = D_00750280[D_0024B2F0][D_0024B2F8];
        }
        if (((ActorAltF2 *)o)->unkD60_half != 0) {
            o->act[1] = 3;
        }
        o->act[2] = 0xFF;
        o->unkD6B = D_00750280[D_0024B2F0][3];
        o->timer1 = D_0024A5D0[random_number(1) & 3];
        o->timer1 /= gFrameStep;
        o->timer3 = draw_signed_byte_row_value_divide_clock(o->unkCA4);
    }
}
#endif

/* Gives the enemy the shadow, hit shape and body sphere of its shape again and has it choose: action 7 when
   func_00708890 says so, else Enemy_ChaseOrPickStepB.
   File 2 only. */
void Enemy_ResetShapesAndDecide(ActorF2 *o) {
    o->unkD6B = 0;
    ((ActorAltF2 *)o)->unkD6E = 0;
    o->unkC4C = 0;
    o->contactFlags |= 1;
    o->shadowDef = D_00719FB0[o->def];
    o->hitShape = f2_D_0071A060[o->def];
    *(BodySphere *)o->unkC8C = *D_007350E4[0][o->def];
    *(BodySphere *)o->sphere = *(BodySphere *)o->unkC8C;
    *(BodySphere *)o->prevSphere = *(BodySphere *)o->sphere;
    if (func_00708890(o)) {
        o->act[0] = 7;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
    } else {
        Enemy_ChaseOrPickStepB(o);
    }
}

/* Gives the enemy its shadow, hit shape and body sphere again after a hit, then has it choose. One whose health fell to
   its mark (0xD66) starts action 2, step 4, and the mark goes 1000 lower.
   File 2 only. */
void Enemy_RecoverFromHit(ActorF2 *o) {
    o->unkD81 = 0;
    ((ActorAltF2 *)o)->unkD60_half = 0;
    o->unkC4C = 0;
    o->shadowDef = D_00707D74[0];
    o->hitShape = D_24A324[0];
    *(BodySphere *)o->unkC8C = *D_007350EC[0][1];
    *(BodySphere *)o->sphere = *(BodySphere *)o->unkC8C;
    *(BodySphere *)o->prevSphere = *(BodySphere *)o->sphere;
    if (func_006DE5A0(o) && o->unk4 != 0 && o->unkD66 >= o->hp) {
        o->unkD66 = o->hp - 1000;
        o->act[0] = 2;
        o->act[1] = 4;
        o->act[2] = 0xFF;
        o->act[3] = 0;
    } else {
        func_006DDFB0(o);
    }
}

/* Whether something stands between the enemy and its saved point (0xD20): tested from `side` and from 40 to the other
   side of it, 100 up. 1 too when the point is 100 or more above or below.
   File 2 only. */
s32 Enemy_IsWayToPointBlockedA(ActorF2 *o, f32 side) {
    s32 which;
    Vec3 ahead;
    Vec3 turned;
    Vec3 from;
    f32 dy;

    dy = o->unkD20[1] > o->pos[1] ? o->unkD20[1] - o->pos[1] : o->pos[1] - o->unkD20[1];
    if (!(dy < 100.0f)) {
        return 1;
    }
    ahead.x = side;
    ahead.y = from.y = 100.0f + o->pos[1];
    ahead.z = 0.0f;
    Thing_RotateVector(o, &ahead, &turned);
    from.x = o->pos[0] + turned.x;
    from.z = o->pos[2] + turned.z;
    if (Coll_IsBlockedOnGrid0(&from.x, o->unkD20, 0x20FFFF, 0, &which)) {
        return 1;
    }
    ahead.x = -40.0f;
    Thing_RotateVector(o, &ahead, &turned);
    from.x = o->pos[0] + turned.x;
    from.z = o->pos[2] + turned.z;
    return (u8)Coll_IsBlockedOnGrid0(&from.x, o->unkD20, 0x20FFFF, 0, &which);
}

/* A second copy of Enemy_IsWayToPointBlockedA, which the player code calls for another enemy.
   Runs when Enemy_FindDoorPlaceB and func_00708AF0 call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy_IsWayToPointBlockedB(ActorF2 *o, f32 side) {
    s32 which;
    Vec3 ahead;
    Vec3 turned;
    Vec3 from;
    f32 dy;

    dy = o->unkD20[1] > o->pos[1] ? o->unkD20[1] - o->pos[1] : o->pos[1] - o->unkD20[1];
    if (!(dy < 100.0f)) {
        return 1;
    }
    ahead.x = side;
    ahead.y = from.y = 100.0f + o->pos[1];
    ahead.z = 0.0f;
    Thing_RotateVector(o, &ahead, &turned);
    from.x = o->pos[0] + turned.x;
    from.z = o->pos[2] + turned.z;
    if (Coll_IsBlockedOnGrid0(&from.x, o->unkD20, 0x20FFFF, 0, &which)) {
        return 1;
    }
    ahead.x = -40.0f;
    Thing_RotateVector(o, &ahead, &turned);
    from.x = o->pos[0] + turned.x;
    from.z = o->pos[2] + turned.z;
    return (u8)Coll_IsBlockedOnGrid0(&from.x, o->unkD20, 0x20FFFF, 0, &which);
}

/* Walks an enemy to its saved point (0xD20) along the room's route, taking the next node when it is within 40 of this
   one or its time is up, and turns it that way. With no way to the point left, the next step starts.
   File 2 only. */
void Enemy_WalkToSavedPoint(ActorF2 *o) {
    if (func_00702650(o, o->unkD20) == 0) {
        o->act[1]++;
        o->act[2] = 0;
        o->act[3] = 0;
    } else {
        if (o->unkD6E != 0) {
            if (--o->timer1 <= 0) {
                o->targetDist = 0.0f;
            }
        } else {
            o->targetDist = 0.0f;
        }
        if (o->targetDist <= 40.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NextPoint(o->unkC60, o->unkD20, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD6E = 1;
    }
    tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkC60, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
    }
}
