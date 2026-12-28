// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_starts_and_deaths_f2.c */
#define UPSTREAM_F2_PORT 1
/* How several of File 2's enemies are set up, and how they die. */

#include "common.h"
#include "enemy_starts_and_deaths_f2.h"

#include "hit_shapes.h"

ShadowDef D_0071C670 = {
    HIT_SHAPE_CAPSULE, 30, { 27, NO_BONE }, { 6, 9 },
};

Vec4f D_0071C700[2] = { { { 0.0f, 0.0f, 15.0f, 50.0f } } };

typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;

ActorHitSphere D_0071C6B0[] = {
    { { 0.0f,  -5.0f,  0.0f }, 25.0f, 27 },
    { { 0.0f, -10.0f, 10.0f }, 32.0f,  2 },
    { { 0.0f, -70.0f,  5.0f }, 30.0f,  2 },
    { { 0.0f,   0.0f,  0.0f }, -1.0f,  0 },
};

/* Sets up enemy type 45: its shapes, its marks, and its first step by the room, by whether its set was dead, and by its
   kind.
   Runs as entry 0 of the table that Enemy45_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy45_Start(ActorF2 *o) {
    u8 n;
    Enemy45Bytes *b = (Enemy45Bytes *)o;

    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    b->unkD5A = 60;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->unkC4C = 0;
    o->noFloor = 1;
    o->enemyFlags |= 0x201;
    b->unkD3D = 0;
    o->unkCB6 = 0xFF;
    o->unkCB7 = 0xFF;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->shadowDef = D_249AF8[0];
    o->hitShape = D_249AFC[0];
    *(FourFloats *)o->unkC8C = *D_007350F4[0][0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->unk54D = 2;
    o->lookBone = 27;
    b->unkD29 = 3;
    b->unkD3B = 10;
    Zombie_ResetHeadLook(o);
    o->unkD00 = 0;
    o->unkD14 = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    func_005EA0B0(o);
    if (gOptionsRoom[0] != D_0071A052[o->set].v) {
        Enemy45_GoOnWithMotion(o, 0, 0);
        o->act[0] = 5;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
        return;
    }
    if (gEnemySetsDead[o->set].v & 3) {
        Enemy45_GoOnWithMotion(o, D_24B100[o->deathStep], 0);
        o->act[0] = 4;
        o->act[1] = o->deathStep;
        o->act[2] = 3;
        o->act[3] = 0;
        o->hp = 0;
        return;
    }
    if ((n = o->unkC48) != 0) {
        Enemy45_GoOnWithMotion(o, D_24B108[n], 0);
        o->act[0] = 5;
        o->act[1] = o->unkC48;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
        o->unkC9E = 1;
        if (o->act[1] == 3) {
            o->castsShadow = 0;
        }
        return;
    }
    Enemy45_GoOnWithMotion(o, 0, 0);
    ((u8 *)&o->unkBB8)[3] = 0;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    o->noFloor = 0;
    Enemy45_SetStepTimers(o);
    o->unkC54 = 1;
}

/* Sets up enemy type 60: whom it goes for, its shapes and its health marks.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy60_Start(ActorF2 *o) {
    Enemy60Marks *m = (Enemy60Marks *)o;

    ((Thing *)o)->target = (void *)(D_0024B298 = (ActorF2 *)&gPlayers[(u8)Enemy_FindFirstPlayerInPlay((Thing *)o)]);

    o->targetIndex = D_0024B298->kind;
    ((u8 *)o)[0xD5D] = 0;
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->visible = 1;
    o->castsShadow = 1;
    switch (o->unkC48) {
    case 1:
        o->act[0] = 0;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->timer1 = (s16)gEnemySetsStartDelay[o->set].v * 60 / gFrameStep;
        break;
    default:
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        break;
    }
    o->enemyFlags |= 0x201;
    func_006D36F0((Thing *)o, 0, 0, 0.0f, 0.0f);
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->unkC4C = 0;
    m->unkD6E = 0;
    o->unkD83 = 0;
    m->unkD62 = 1;
    o->unkD68 = 0;
    o->unkCB7 = 0;
    o->unkCB6 = 0;
    o->maxHp = o->hp;
    o->unkD66 = o->hp - 1000;
    for (D_0024B2A4 = 0; D_0024B2A4 < ((u8 *)o->anims)[1]; D_0024B2A4++) {
        ((u8 *)o)[D_0024B2A4 * 32 + 0x1FF] = 0;
    }
    ((u8 *)o)[0xD49] = 8;
    ((u8 *)o)[0xD5B] = 12;
    o->shadowDef = D_00707D74[0];
    o->hitShape = D_24A324[0];
    *(FourFloats *)o->unkC8C = *D_007350EC[0][1];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 16;
    o->lookBone = 22;
    o->unkCA0 = 1;
    m->unkD60 = 0;
    o->unkD00 = 0;
    o->unkD14 = 0;
}

/* Sets up enemy type 44: its shapes, its first step or its death, and its two parts that move by themselves.
   Runs as entry 0 of the table that Enemy44_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_Start(ActorF2 *o) {
    Enemy44Marks *m = (Enemy44Marks *)o;

    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->shadowDef = D_24A600[0];
    o->hitShape = D_24A604[0];
    *(FourFloats *)o->unkC8C = *D_24A608[0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->enemyFlags |= 0x201;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 46;
    o->lookBone = 46;
    o->unkD00 = 0;
    o->unkD14 = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->unkBF6 = 91;
    o->unkBF8 = 546;
    if (gEnemySetsDead[o->set].v & 2) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 5;
        o->act[3] = 0;
    } else if (gEnemySetsDead[o->set].v & 1) {
        o->act[0] = 4;
        o->act[1] = 2;
        o->act[2] = 5;
        o->act[3] = 0;
        if (!(gEventFlags[2] & 0x80)) {
            EvFlag_PutAsOurs(0x47, 1);
        }
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    }
    Enemy_FindLinkedKinds(o);
    ((ActorAltF2 *)o)->unkD24 = (u16)random_number(1) % 180 + 120;
    ((u8 *)o)[0xBCA] = 0;
    o->timer0 = 120 / gFrameStep;
    o->unkC55 = 0xFF;
    m->unkD28 = m->unkD30 = Enemy44_HurtFirstPart(o, 0, 120);
    ((ActorAltF2 *)o)->unkD26 = 0;
    m->unkD34 = -1;
    Enemy44_HurtSecondPart(o, 1, ((u8 *)&o->unkBB8)[3]);
    D_0071A069[o->set].v = 0;
    m->unkD40 = 0;
    o->unkBC6 = o->unkBC7 = 0xFF;
    ((u8 *)o)[0xBC8] = ((u8 *)o)[0xBC9] = 0;
    m->unkD42 = m->unkD44 = 0;
    Enemy44_SetStepTimer(o);
    o->unkC54 = 1;
    Enemy44_StartMotions(o);
}

/* Dies: goes through its last motion turning dark, lies there, and fades out.
   Runs as entry 2 of the table that func_005620F0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy13_StepDie(ActorF2 *o) {
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0:
        o->hp = 0;
        if (o->unk1F2 == 305 && !(o->motionTracks < o->unk1E8)) {
            o->act[2] = 3;
            o->timer1 = o->timer3 = 60 / gFrameStep;
        } else {
            o->act[2]++;
            Actor_StartMotionIfNew(o, 305);
            request_spatial_actor_sound_bank12(o, 3, 0);
            o->timer1 = o->timer3 = (s16)(o->unk1E8 - o->motionTracks) / gFrameStep;
        }
        o->unkCE7 = o->unkCE4 = o->unkCE5 = o->unkCE6 = 255;
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->unkCE4 = o->unkCE5 = o->unkCE6 = 0;
            o->timer1 = o->timer3 = 60 / gFrameStep;
            break;
        }
        if (--o->timer1 >= 0) {
            o->unkCE4 = o->unkCE5 = o->unkCE6 = o->timer1 * 255 / o->timer3;
        }
        break;
    case 2:
        if (--o->timer1 <= 0) {
            o->act[2] = 5;
            o->unkCE7 = 0;
        } else {
            o->unkCE7 = o->timer1 * 255 / o->timer3;
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 3:
        if (--o->timer1 <= 0) {
            o->act[2] = 5;
            o->unkCE7 = o->unkCE4 = o->unkCE5 = o->unkCE6 = 0;
        } else {
            o->unkCE7 = o->unkCE4 = o->unkCE5 = o->unkCE6 = o->timer1 * 255 / o->timer3;
        }
        break;
    case 5:
        o->visible = 0;
        break;
    }
}

/* Enemy13_StepDie of enemy type 35.
   Runs as entry 2 of the table that func_00579FA0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy35_StepDie(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->hp = 0;
        if (o->unk1F2 == 300 && !(o->motionTracks < o->unk1E8)) {
            o->act[2] = 3;
            o->timer1 = o->timer3 = 60 / gFrameStep;
        } else {
            o->act[2]++;
            func_0057A6E0(o, 300);
            request_spatial_actor_sound_bank12(o, 7, 0);
            o->timer1 = o->timer3 = (s16)(o->unk1E8 - o->motionTracks) / gFrameStep;
        }
        o->unkCE7 = o->unkCE4 = o->unkCE5 = o->unkCE6 = 255;
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->unkCE4 = o->unkCE5 = o->unkCE6 = 0;
            o->timer1 = o->timer3 = 60 / gFrameStep;
            break;
        }
        if (--o->timer1 >= 0) {
            o->unkCE4 = o->unkCE5 = o->unkCE6 = o->timer1 * 255 / o->timer3;
        }
        break;
    case 2:
        if (--o->timer1 <= 0) {
            o->act[2] = 5;
            o->unkCE7 = 0;
        } else {
            o->unkCE7 = o->timer1 * 255 / o->timer3;
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 3:
        if (--o->timer1 <= 0) {
            o->act[2] = 5;
            o->unkCE7 = o->unkCE4 = o->unkCE5 = o->unkCE6 = 0;
        } else {
            o->unkCE7 = o->unkCE4 = o->unkCE5 = o->unkCE6 = o->timer1 * 255 / o->timer3;
        }
        break;
    case 5:
        o->visible = 0;
        break;
    }
}
