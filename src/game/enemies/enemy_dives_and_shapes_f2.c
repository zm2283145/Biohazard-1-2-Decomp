// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_dives_and_shapes_f2.c */
#define UPSTREAM_F2_PORT 1
/* Steps of File 2's enemies: the start of a dive, holding on to a head, a change of shape, the timers of type 16,
   coming back from the dead and going on with a motion (type 45), a dust cloud at each step. */

#include "common.h"
#include "enemy_dives_and_shapes_f2.h"
#include "partner_ai.h"

u32 D_00720840[16] = {
    0x00280000U, 0xFFFFFF03U, 0x00000000U, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00720880[16] = {
    0x00280001U, 0xFF13FF10U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0xC2A00000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007208C0[16] = {
    0x00780001U, 0xFF1FFF10U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00720900[16] = {
    0x00140000U, 0xFFFFFF03U, 0x00000000U, 0x00000000U, 0xC2200000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

s32 D_00720940[4] = {
    (s32)D_00720840, (s32)D_00720880, (s32)D_007208C0, (s32)D_00720900,
};

u32 D_00720950[12] = {
    0x00000000U, 0x00000000U, 0xC1A00000U, 0x42200000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00720980[12] = {
    0x00000000U, 0x00000000U, 0xC2200000U, 0x42B40000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 f2_D_007209B0[16] = {
    0x00000000U, 0x41A00000U, 0x41A00000U, 0x43480000U, 0x0000001EU, 0x00000000U, 0x41A00000U, 0xC1A00000U,
    0x430C0000U, 0x00000010U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U,
};

s32 D_007209F0[4] = {
    (s32)D_00720950, (s32)D_00720980, (s32)f2_D_007209B0, 0,
};

u32 D_00720A00[4] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x42200000U,
};

u32 D_00720A10[4] = {
    0x00000000U, 0x00000000U, 0xC2200000U, 0x42960000U,
};

u32 D_00720A20[4] = {
    0x00000000U, 0x00000000U, 0xC2200000U, 0x43700000U,
};

u32 D_00720A30[4] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x42960000U,
};

BodySphere *D_00720A40[4] = {
    (BodySphere *)D_00720A00, (BodySphere *)D_00720A10, (BodySphere *)D_00720A20, (BodySphere *)D_00720A30,
};

const Vec3 D_00720B50 = {
    0.0f, 0.0f, -50.0f,
};

const Tint D_00720B60 = {
    { 0.5f, 0.45f, 0.35f, 1.0f },
};

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;

typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F2;

/* G mutant, type 29. */
ThingMotion6 f2_D_00720770[34] = {
    { 0, 0, 100 }, { 0, 0, 105 }, { 0, 0, 110 }, { 0, 0, 115 },
    { 0, 0, 120 }, { 0, 0, 121 }, { 0, 0, 104 }, { 1, 0, 200 },
    { 2, 0, 201 }, { 0, 0, 300 }, { 0, 0, 301 }, { 0, 0, 302 },
    { 0, 0, 303 }, { 0, 0, 304 }, { 0, 0, 305 }, { 0, 0, 306 },
    { 0, 0, 307 }, { 0, 0, 317 }, { 0, 0, 310 }, { 0, 0, 319 },
    { 0, 0, 312 }, { 0, 0, 323 }, { 0, 0, 316 }, { 0, 0, 101 },
    { 0, 0, 102 }, { 0, 0, 103 }, { 0, 0, 320 }, { 0, 0, 321 },
    { 0, 0, 322 }, { 0, 0, 313 }, { 0, 0, 314 }, { 0, 0, 315 },
    { 0, 0, 318 }, { 0, 0, 311 },
};

CategoryMot8F2 D_00720A50[32] = {
    { 2, { 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0 }, 175, 175 },
    { 2, { 0, 0, 0 }, 176, 176 },
    { 2, { 0, 0, 0 }, 177, 177 },
    { 2, { 0, 0, 0 }, 157, 157 },
    { 2, { 0, 0, 0 }, 159, 159 },
    { 2, { 0, 0, 0 }, 158, 158 },
    { 2, { 0, 0, 0 }, 156, 156 },
    { 2, { 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0 }, 326, 326 },
    { 2, { 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0 }, 314, 314 },
    { 2, { 0, 0, 0 }, 315, 315 },
    { 2, { 0, 0, 0 }, 316, 316 },
    { 2, { 0, 0, 0 }, 327, 327 },
    { 2, { 0, 0, 0 }, 258, 258 },
    { 2, { 0, 0, 0 }, 257, 257 },
    { 2, { 0, 0, 0 }, 259, 259 },
    { 2, { 0, 0, 0 }, 260, 260 },
    { 2, { 0, 0, 0 }, 261, 261 },
    { 2, { 0, 0, 0 }, 262, 262 },
    { 2, { 0, 0, 0 }, 265, 265 },
    { 2, { 0, 0, 0 }, 264, 264 },
    { 2, { 0, 0, 0 }, 263, 263 },
};

/* Once its motion has ended: the crow dives at its target's chest, 20 units a frame, facing it, and cries (sound 0x10,
   or 0x11 for the dive that grabs).
   File 2 only. */
void Crow_StartDiveAtTarget(ActorF2 *o) {
    Vec3 to;
    s16 angle[4];
    ActorF2 *target = o->target;

    if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f) == 1) {
        o->act[2]++;
        PointToPoint(&to, &((ModelToChest *)target->model)->chest->pos, o->pos);
        Vec3_Scale(&o->unkD18, &to.x, 20.0f / Math_SafeSqrt(to.x * to.x + to.y * to.y + to.z * to.z));
        to = ((ModelToChest *)target->model)->chest->pos;
        Geom_PitchAndHeadingTo(angle, o->pos, &to);
        o->rot[1] = angle[1];
        if ((o->rot[0] = angle[0]) < 0) {
            o->rot[0] = 0x10000 - o->rot[0];
        }
        Crow_SetMotion((Thing *)o, 0xB, 0.0f);
        activate_actor_animation_track_banks(o);
        o->contactFlags &= 0xFE;
        switch (o->act[1]) {
        case 0:
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x10, 1);
            break;
        case 1:
            o->unkB36 = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x11, 1);
            break;
        }
    }
}

/* Crow_StartDiveAtTarget for another flying enemy, with sounds 0xCE and 0xCF.
   File 2 only. */
void Enemy_StartDiveAtTarget(ActorF2 *o) {
    Vec3 to;
    s16 angle[4];
    ActorF2 *target = o->target;

    if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f) == 1) {
        o->act[2]++;
        PointToPoint(&to, &((ModelToChest *)target->model)->chest->pos, o->pos);
        Vec3_Scale(&o->unkD18, &to.x, 20.0f / Math_SafeSqrt(to.x * to.x + to.y * to.y + to.z * to.z));
        to = ((ModelToChest *)target->model)->chest->pos;
        Geom_PitchAndHeadingTo(angle, o->pos, &to);
        o->rot[1] = angle[1];
        if ((o->rot[0] = angle[0]) < 0) {
            o->rot[0] = 0x10000 - o->rot[0];
        }
        Enemy_SetMotion((Thing *)o, 0xB, 0.0f);
        activate_actor_animation_track_banks(o);
        o->contactFlags &= 0xFE;
        switch (o->act[1]) {
        case 0:
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0xCE, 1);
            break;
        case 1:
            o->unkB36 = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0xCF, 1);
            break;
        }
    }
}

/* Moves the enemy to its place at its target's head, 5 units a frame until it is there.
   File 2 only. */
void Enemy_StayAtTargetHead(ActorF2 *o) {
    Vec3 ofs = D_0074EC98;
    Vec3 at;
    Vec3 way;

    Actor_GetPartPosition(o->target, 0x15, &at);
    flvecRotY(&ofs, 6.2831855f * (f32)(s32)(u16)o->rot[1] / 65536.0f);
    at.x += ofs.x;
    at.z += ofs.z;
    at.y += 32.0f;
    way.x = at.x - o->pos[0];
    way.y = at.y - o->pos[1];
    way.z = at.z - o->pos[2];
    if (!(Math_SafeSqrt(way.x * way.x + way.y * way.y + way.z * way.z) <= 5.0f)) {
        Vec3_AddScaledDirection(5.0f, &way.x, o->pos, o->pos);
    } else {
        o->pos[0] = at.x;
        o->pos[1] = at.y;
        o->pos[2] = at.z;
    }
}

/* Changes the enemy's shape: its shadow, hit shape, sphere, rates and shown parts, in its set too. Not from shape 2,
   nor from shape 0 in form 1.
   File 2 only. */
void Enemy_ChangeShape(ActorF2 *o, u8 shape) {
    if (o->unk5 != 2 && (o->unk5 != 0 || o->unk4 != 1)) {
        s8 n = shape;

        if (o->unk5 != n) {
            ShapeParts parts = D_00249CF8;

            o->unk5 = shape;
            o->def = shape;
            D_00760633[o->set].v = shape;
            o->shadowDef = D_00720940[n];
            o->hitShape = D_007209F0[n];
            *(BodySphere *)o->unkC8C = *D_00720A40[n];
            *(BodySphere *)o->sphere = *(BodySphere *)o->unkC8C;
            *(BodySphere *)o->prevSphere = *(BodySphere *)o->sphere;
            o->chaseRange = D_00720210[n].crit;
            o->unkBD8 = D_00720210[n].walk;
            o->unkCE4 = parts.v[n * 3];
            o->unkCE5 = parts.v[n * 3 + 1];
            o->unkCE6 = parts.v[n * 3 + 2];
        }
    }
}

/* Goes back to a set spot for 15 seconds, turning to it as it walks (motions 2 and 3); there, or when the time is up,
   it goes on as func_0070D990 decides.
   File 2 only. */
void Enemy_StepGoBackToSpot(ActorF2 *o) {
    f32 dx;
    f32 dz;
    f32 dist;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Enemy44_PickMotion(o, 1, 2);
        o->timer1 = 900 / gFrameStep;
        Enemy_ForgetTargets(o);
        break;
    case 1:
        dx = D_00750850[0].x - o->pos[0];
        dz = D_00750850[0].z - o->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if ((--o->timer1 < 0 || dist < 200.0f) && (s8)func_0070F8F0(o) != 0) {
            func_0070D990(o);
        } else if (o->motion == 2 || o->motion == 3) {
            o->rot[1] += S16_ClampAbs(func_00346C50(o->pos, &D_00750850[0].x) - o->rot[1], o->unkBF6);
        }
        Enemy44_AdvanceMotions((Thing *)o, 1.0f);
        break;
    }
}

/* Sets how long an enemy of type 16 goes on with its step of action 1, by chance: 5 to 10 seconds in steps 1 and 4, 1
   to 2 in step 2, in step 3 by its posture.
   File 2 only. */
void Enemy16_SetStepTimer(ActorF2 *o) {
    o->timer1 = 0;
    o->timer0 = 0;
    if (o->act[0] == 1) {
        switch (o->act[1]) {
        case 1:
        case 4:
            o->timer1 = (random_number(1) % 300 + 300) / gFrameStep;
            break;
        case 2:
            o->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
            break;
        case 3:
            if (o->unkBBB != 0) {
                o->timer1 = (random_number(1) % 480 + 300) / gFrameStep;
            } else {
                o->timer1 = (random_number(1) % 120 + 60) / gFrameStep;
            }
            break;
        }
    }
}

/* Goes on with the motion of an enemy of type 45, or starts another one, blended over 10 frames; at once in the steps
   that must not blend.
   File 2 only. */
void Enemy45_GoOnWithMotion(ActorF2 *o, s32 motion, s8 whole) {
    f32 blend = 10.0f * gFrameStep;

    if (o->motion != motion) {
        if (o->act[0] == 0) {
            blend = 0.0f;
        } else if (o->act[0] == 1 || o->act[0] == 4) {
        } else if (o->act[0] == 5) {
            if (o->act[1] == 3 && motion == 0xD) {
                blend = 0.0f;
            }
        } else if (o->act[0] == 2) {
            if (o->act[1] == 2 && motion == 4) {
                blend = 0.0f;
            }
        } else if (o->act[0] == 10) {
            blend = 0.0f;
        } else if (o->act[0] == 7) {
            if ((o->act[1] == 2 || o->act[1] == 3) && o->act[2] == 0) {
                blend = 0.0f;
            }
        }
        switch (whole) {
        case 1:
            func_0057CD80((Thing *)o, motion, 1, 0.0f, blend);
            break;
        default:
            Enemy_StartMotionLayers((Thing *)o, motion, 0.0f, blend);
            break;
        }
    } else {
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
    }
}

/* An enemy of type 45 that died: hidden until its set's time is up, then it stands at the room's respawn point with
   full health and starts action 10.
   File 2 only. */
void Enemy45_StepComeBack(ActorF2 *o) {
    RespawnPoint *at;

    o->moveFlags = 5;
    o->enemyFlags |= 0x209;
    o->noHitTimer = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        Enemy_ForgetTargets(o);
        break;
    case 1:
        if (gEnemySetTimer[o->set] == 0xFF) {
            at = (RespawnPoint *)lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(o->room, gRoomVariant[o->room], o->unkBCD);
            if (at != NULL) {
                gEnemySetsDead[o->set].v = 0;
                D_0071A073[o->set].v = at->variant;
                o->pos[0] = at->pos[0];
                o->pos[1] = at->pos[1];
                o->pos[2] = at->pos[2];
                o->rot[1] = at->yaw;
                o->hp = o->maxHp;
                o->noFloor = 1;
                Enemy45_SetStep(o, 0xA, at->step);
            }
        }
        break;
    case 3:
        o->act[2] = 1;
        o->visible = 0;
        Enemy45_GoOnWithMotion(o, 0, 0);
        break;
    }
}

/* Starts effect 0x92 at the enemy's foot when its motion passes the frame.
   File 2 only. */
void Enemy_SpawnStepDustAtFrame(s32 frame, ActorF2 *o, f32 scale, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460((DrawObjFull *)o, 0, frame, speed)) {
        Vec3 ofs = D_00720B50;
        Tint tint = D_00720B60;
        ofs.z *= o->scaleZ;
        flvecRotY(&ofs.x, kGpTwoPi * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        Effect_StartScaledAndTinted(0x92, (Mat44 *)o->mtx, &ofs.x, 0, 1.4f * scale, tint.v);
    }
}

/* Whether player n is in this room with nothing between them and the actor (10 up).
   File 2 only. */
s32 Actor_IsPlayerInClearLine(ActorF2 *o, u8 n) {
    s32 which;
    Vec3 from = *(Vec3 *)o->pos;

    if (gOptions.room != D_47BF12[n].v) {
        return 0;
    }
    if (gPlayers[n].active != 0) {
        Vec3 to = D_00476E08[n].v;

        to.y += 10.0f;
        if (Coll_IsBlockedOnGrid0(&from.x, &to.x, -1, 0, &which) == 0) {
            return 1;
        }
    }
    return 0;
}
