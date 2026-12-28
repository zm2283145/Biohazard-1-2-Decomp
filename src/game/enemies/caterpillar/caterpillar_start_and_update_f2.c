// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_start_and_update_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's caterpillar: how it starts in a room, and what it does every frame. */

#include "common.h"
#include "enums/act_caterpillar.h"
#include "caterpillar_start_and_update_f2.h"

PartPush D_0073C680[34] = {
    {1500, 937, 6}, {1500, 937, 6}, {1500, 937, 6},   {1500, 937, 6}, {1500, 937, 6}, {2000, 2000, 5},  {1500, 937, 6},
    {1500, 937, 6}, {1500, 937, 6}, {1500, 937, 6},   {1500, 937, 6}, {1500, 937, 6}, {-2000, -937, 6}, {1500, 937, 6},
    {1500, 937, 6}, {1500, 937, 6}, {-2000, -937, 6}, {1500, 937, 6}, {1500, 937, 6}, {1500, 937, 6},   {1500, 937, 6},
    {1500, 937, 6}, {1500, 937, 6}, {1500, 937, 6},   {1500, 937, 6}, {1500, 937, 6}, {1500, 937, 6},   {1500, 937, 6},
    {1500, 937, 6}, {1500, 937, 6}, {1500, 937, 6},   {1500, 937, 6}, {1500, 937, 6}, {1500, 937, 6},
};

/* Room entry copies the pair into params[0] and params[1].
   The first byte is also the next node. Rooms 28 and above use 0xFF for both. */
RoomNodes D_0073C750[28] = {
    {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF},
    {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF},
    {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {0xFF, 0xFF}, {2, 9},       {0xFF, 0xFF},
    {0xFF, 0xFF}, {0xFF, 0xFF}, {0, 8},       {0x0F, 0x0A}, {0, 0x0A},    {8, 3},       {3, 8},
};

void Caterpillar_Attack();
void Caterpillar_Die();
void Caterpillar_Enter();
void Caterpillar_GlideToSentPose();
void Caterpillar_Hide();
void Caterpillar_RunAction6();
void Caterpillar_RunHurtAction();
void Caterpillar_RunMoveActionF2();
void func_0069C690();

u32 D_0073C4B0[4] = {
    0x00000000U, 0x00000000U, 0x42F00000U, 0x42700000U,
};

u32 D_0073C4C0[4] = {
    0x00000000U, 0x00000000U, 0x428C0000U, 0x42700000U,
};

u32 D_0073C4D0[4] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x42200000U,
};

u32 D_0073C4E0[4] = {
    0x00000000U, 0x00000000U, 0xC2F00000U, 0x42A00000U,
};

u32 D_0073C4F0[4] = {
    0x00000000U, 0x00000000U, 0xC28C0000U, 0x42700000U,
};

u32 D_0073C500[8] = {
    (u32)D_0073C4B0, (u32)D_0073C4C0, (u32)D_0073C4D0, (u32)D_0073C4E0, (u32)D_0073C4F0, 0x00000000U,
    0x00000000U, 0x00000000U,
};

void (*D_0073C5D0[9])() = {
    Caterpillar_Enter, Caterpillar_RunMoveActionF2, Caterpillar_Attack, Caterpillar_RunHurtAction, Caterpillar_Die,
    func_0069C690, Caterpillar_RunAction6, Caterpillar_GlideToSentPose, Caterpillar_Hide,
};

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;

/* Type 33. */
ThingMotion6 D_0073C520[28] = {
    { 0, 0, 100 }, { 0, 0, 101 }, { 0, 0, 110 }, { 0, 0, 111 },
    { 0, 0, 112 }, { 0, 0, 120 }, { 0, 0, 121 }, { 0, 0, 124 },
    { 0, 0, 125 }, { 0, 0, 126 }, { 0, 0, 130 }, { 0, 0, 131 },
    { 0, 0, 132 }, { 1, 0, 200 }, { 2, 0, 201 }, { 0, 0, 202 },
    { 0, 0, 203 }, { 0, 0, 204 }, { 1, 0, 205 }, { 2, 0, 206 },
    { 0, 0, 207 }, { 0, 0, 208 }, { 1, 0, 300 }, { 1, 0, 301 },
    { 1, 0, 302 }, { 1, 0, 303 }, { 1, 0, 304 }, { 1, 0, 305 },
};

/* Sets the caterpillar up: its first target, its nav nodes for the room, and the action it starts with. One without
   health left lies there dead.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_InitF2(ActorF2 *o) {
    CrawlState *s = (CrawlState *)o;

    o->enemyFlags &= ~0x20;
    o->target = gCaterpillarTarget = (Thing *)&gPlayers[(u8)Enemy_FindFirstPlayerInPlay(o)];
    s->unkD69 = 0;
    s->unkD84 = 0;
    s->unkD55 = 3;
    s->unkD67 = 0;
    o->unkD00 = 0;
    o->unkD14 = 0;
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 0;
    o->castsShadow = 0;
    s->unkD72 = 0;
    s->unkD76 = 60 / gFrameStep;
    s->unkD7C = 0;
    s->unkD7E = 0;
    s->unkD80 = 0;
    s->unkD87 = 8;
    o->unkBCD = o->unkBC4;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    if (o->room >= 28) {
        o->unkBC4 = 0xFF;
        o->unkBC5 = 0xFF;
    } else {
        o->unkBC4 = D_0073C750[o->room].v;
        o->unkBC5 = D_0073C751[o->room][0];
        o->unkCB7 = o->unkBC7 = o->unkBC4;
    }
    s->healed = o->hp - 1200;
    if (s->healed < 0) {
        s->healed = 0;
    }
    if (o->hp <= 0) {
        o->visible = 1;
        o->castsShadow = 1;
        o->act[0] = CATERPILLAR_ACT_DIE;
        o->act[1] = 0;
        o->act[2] = 99;
        o->act[3] = 0;
        o->moveFlags |= 4;
        o->noHitTimer = 0xFF;
        o->contactFlags |= 1;
        o->enemyFlags |= 0x201;
        Caterpillar_SetMotion(o, 23, 0, 0.0f, 10.0f);
        return;
    }
    switch (o->unkC48) {
    case 1:
        o->act[0] = 6;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        Caterpillar_SetMotion(o, 0, 0, 0.0f, 0.0f);
        break;
    case 2:
        o->act[0] = 6;
        o->act[1] = 1;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        Caterpillar_SetMotion(o, 14, 0, 0.0f, 0.0f);
        break;
    default:
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        Caterpillar_SetMotion(o, 0, 0, 0.0f, 0.0f);
        break;
    }
    o->enemyFlags |= 0x201;
    o->unkBF6 = 500;
    o->unkBF8 = 2000;
    o->unkCA0 = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->unkC4C = 0;
    o->unkCB7 = 0;
    o->unkCB6 = 0;
    o->targetIndex = 0;
    o->maxHp = o->hp;
    for (D_24B200 = 0; D_24B200 < ((u8 *)o->anims)[1]; D_24B200++) {
        ((TrackedCharF2 *)o)->track[D_24B200].unk1B = 0;
    }
    o->shadowDef = D_249FA0[o->def];
    o->hitShape = D_249FA8[o->def];
    *(FourFloats *)o->unkC8C = *D_007350C4[0][o->def];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 20;
    o->lookBone = 20;
    s->unkD82 = 0;
}

/* Runs the caterpillar for a frame: its target, a hit, its action, how it moves, bleeds, turns its head and tilts to
   the floor, and tells the others when its step changed.
   Runs as entry 22 of the table that Placement_CreateRoomEnemies reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_UpdateF2(ActorF2 *o) {
    CrawlState *s = (CrawlState *)o;

    gCaterpillarTarget = o->target;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->moveFlags &= 0xFFFB;
    o->unkC54 = 0;
    o->enemyFlags &= ~0x201;
    o->noHitTimer = 0;
    o->noFloor = 0;
    o->unkC9E = 0;
    gCaterpillarIsSliding = 0;
    s->unkD89 = 0;
    o->unkBCC = 0;
    if ((gCaterpillarTarget = o->target) != NULL) {
        o->targetDist = Thing_GetPlayerDistance(o, (s8)((ActorF2 *)gCaterpillarTarget)->kind);
    } else {
        o->targetDist = 100000000;
    }
    if (o->act[0] != CATERPILLAR_ACT_RUN_HURT_ACTION && o->act[0] != CATERPILLAR_ACT_DIE) {
        Enemy_UpdatePlayerInterest((Thing *)o, o->unkBE4, o->unkCA8, o->unkBE8, 0x14);
    }
    if (Caterpillar_IsInPlay(o) != 0 && (u8)o->hitPending != 0) {
        Caterpillar_TakeHitF2(o);
    }
    if (o->def == 0 && o->pos[1] >= 390.0f) {
        s->unkD85 = 1;
        D_24B1DC = 1;
    } else {
        s->unkD85 = 0;
        D_24B1DC = o->unkBB5;
    }
    if (o->act[0] != CATERPILLAR_ACT_RUN_HURT_ACTION) {
        Enemy_DecayKnockDown(o);
    }
    D_0073C5D0[o->act[0]](o);
    if (s->unkD85 != 0) {
        *(FourFloats *)o->unkC8C = *D_007350C4[0][2];
        *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    }
    if (s->unkD6E > 0) {
        s->unkD83 = 1;
        s->unkD6E--;
    } else {
        s->unkD83 = 0;
        s->unkD6E = 0;
    }
    if (o->unkC9E == 0) {
        if (gCaterpillarIsSliding != 0) {
            Actor_MoveByMotionStep(o);
        } else {
            Char_RotatedDisplacement(o);
        }
    } else {
        memset(o->velocity, 0, 12);
    }
    if (s->unkD7C != 0) {
        s->unkD7C--;
    }
    if (s->unkD80 > 0) {
        s->unkD80--;
    } else {
        s->unkD80 = 0;
    }
    if (s->unkD7E > 0) {
        s->unkD7E--;
    } else {
        s->unkD7E = 0;
    }
    if (s->unkD89 != 0) {
        if (s->unkD88 < 0) {
            request_spatial_actor_sound_bank12(o, 0x13, 0);
        }
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(o, &s->unkD88);
    }
    Caterpillar_SpawnEffectWhenWeak(o);
    Caterpillar_TurnHeadToTarget(o, 0);
    enqueue_work_pointer_with_tags2_7(o);
    Caterpillar_TurnHitPart(o);
    if (o->room != 25 && o->room != 27) {
        Caterpillar_TiltToFloor((Thing *)o, 0, 250, 100.0f, -50.0f);
        Caterpillar_UpdateBodyTwist(o);
    }
    o->unkBCC = o->unkC54;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, (s8)o->unkC54);
}

/* Lets the part of its body that was hit give way to the blow, then come back over some frames.
   Runs when Caterpillar_UpdateF2 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_TurnHitPart(ActorF2 *o) {
    PartTurner *p = (PartTurner *)o;
    f32 back[4][4];
    Vec3 hit;
    f32 x;
    f32 z;

    p->done = 0;
    switch (p->how) {
    case 0:
        return;
    case 1:
        if (--p->wait == 0) {
            p->how++;
        }
        break;
    case 2:
        flmatInvert(back, o->mtx);
        flvecApplyMat33(&hit, o->hitDir, back);
        p->how++;
        x = hit.x;
        z = hit.z;
        if (x < 0.0f) {
            x *= -1.0f;
        }
        if (z < 0.0f) {
            z *= -1.0f;
        }
        p->turn[0] = D_0073C680[p->part].x;
        p->turn[1] = D_0073C682[p->part][0];
        if (!(x <= z)) {
            p->turn[0] = p->turn[0] * hit.x;
            p->turn[1] = p->turn[1] * hit.z;
        } else {
            p->turn[1] = p->turn[1] * hit.x;
            p->turn[0] = p->turn[0] * hit.z;
        }
        p->step[0] = -(p->turn[0] / D_0073C684[p->part][0]);
        p->step[1] = -(p->turn[1] / D_0073C684[p->part][0]);
        p->step[0] /= (s16)gFrameStep;
        p->step[1] /= (s16)gFrameStep;
        break;
    case 3:
        p->turn[0] += p->step[0];
        p->turn[1] += p->step[1];
        if (p->step[0] > 0) {
            if (p->turn[0] >= 0) {
                p->turn[0] = 0;
            }
        } else if (p->turn[0] <= 0) {
            p->turn[0] = 0;
        }
        if (p->step[1] > 0) {
            if (p->turn[1] >= 0) {
                p->turn[1] = 0;
            }
        } else if (p->turn[1] <= 0) {
            p->turn[1] = 0;
        }
        if (p->turn[0] == 0 && p->turn[1] == 0) {
            p->how = 0;
            p->done = 1;
            return;
        }
        break;
    }
    compose_actor_model_node_basis_from_signed16_angle_triple_candidate((DrawObjFull *)o, p->part, p->turn);
}
