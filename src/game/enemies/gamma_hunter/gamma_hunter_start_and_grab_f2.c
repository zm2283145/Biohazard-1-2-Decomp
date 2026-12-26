// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_start_and_grab_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's gamma hunter: how it is set up, and its two grabs that swallow. */

#include "common.h"
#include "enums/act_gamma_hunter.h"
#include "gamma_hunter_start_and_grab_f2.h"

/* Sets up a gamma hunter: its shapes, its marks, and its first step, or its death when its set was dead.
   Runs as entry 0 of the table that GammaHunter_UpdateF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void GammaHunter_StartF2(ActorF2 *o) {
    func_00340310(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->shadowDef = D_00249B54[0];
    o->hitShape = D_00249B58[0];
    *(FourFloats *)o->unkC8C = *D_00249B60[0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->enemyFlags |= 0x40;
    o->enemyFlags |= 0x201;
    ((DrawObjFull *)o)->collMask = 0x20FFFF;
    ((DrawObjFull *)o)->collMask2 = 0;
    o->unk54D = 5;
    o->lookBone = 0x11;
    o->unkD00 = 0;
    o->unkD14 = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->unkBF6 = 182;
    o->unkBF8 = 364;
    if (gEnemySetsDead[o->set].v & 2) {
        o->act[0] = GAMMA_HUNTER_ACT_DOWN;
        o->act[1] = o->deathStep;
        o->act[2] = 5;
        o->act[3] = 0;
        if (o->act[1] != 0 && o->act[1] != 3 && o->act[1] != 6) {
            if (o->inWater != 0) {
                o->act[1] = 0;
            } else {
                o->act[1] = 6;
            }
        }
        GammaHunter_SetStepTimers(o);
        o->unkC54 = 1;
    } else if (gEnemySetsDead[o->set].v & 1) {
        o->act[0] = GAMMA_HUNTER_ACT_DOWN;
        o->act[1] = o->deathStep;
        o->act[2] = 5;
        o->act[3] = 0;
        if (o->act[1] != 2 && o->act[1] != 5 && o->act[1] != 8) {
            if (o->inWater != 0) {
                o->act[1] = 2;
            } else {
                o->act[1] = 8;
            }
        }
    } else {
        o->act[0] = GAMMA_HUNTER_ACT_MOVE;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        GammaHunter_SetStepTimers(o);
        o->unkC54 = 1;
    }
    GammaHunter_RestartMotion((DrawObjFull *)o);
    construct_actor_attached_type32_effect_unless_definition_excludes_candidate(o, 2);
}

/* Runs the 5-step standing grab-and-swallow sequence in motions 0x14 to 0x17.
   Runs as entry 4 of the table that GammaHunter_Attack reads.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void GammaHunter_GrabSwallowFront(ActorF2 *t) {
    ActorF2 *target = t->target;
    Vec3 ofs;

    if (target != NULL) {
        t->moveFlags |= 0xC;

        t->enemyFlags |= 0x2000;
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            GammaHunter_PlayMotion((Thing *)t, 20, 0.0f);
            activate_actor_animation_track_banks(t);
            ofs = D_006D6330;
            flvecRotY(&ofs, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
            t->pos[0] = target->pos[0] + ofs.x;
            t->pos[2] = target->pos[2] + ofs.z;
            t->timer1 = 4;
            break;
        case 1:
            if (t->unkB36 == 6) {
                t->act[2] = 4;
                GammaHunter_PlayMotion((Thing *)t, 23, 10.0f);
            } else if (t->unkB36 == 4 || target->motionKind != 0xB0) {
                t->act[2] = 3;
                GammaHunter_PlayMotion((Thing *)t, 22, 0.0f);
            } else if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)t, 1.0f) == 2 && --t->timer1 <= 0) {
                t->act[2]++;
                target->unkB36 = 99;
            }
            break;
        case 2:
            t->act[2]++;
            GammaHunter_PlayMotion((Thing *)t, 21, 0.0f);
            break;
        case 3:
            if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)t, 1.0f) > 0) {
                GammaHunter_StartAction(t, 1, 3);
            }
            break;
        case 4:
            if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)t, 1.0f) > 0) {
                GammaHunter_StartAction(t, 4, 1);
            }
            break;
        }
        if (t->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
            t->timer0 = 360 / gFrameStep;
        }
    }
}
#endif

/* Runs the 5-step leaping grab-and-swallow sequence in motions 0x19 to 0x1C.
   Runs as entry 6 of the table that GammaHunter_Attack reads.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void GammaHunter_GrabSwallowJump(ActorF2 *t) {
    ActorF2 *target = t->target;
    Vec3 ofs;

    if (target != NULL) {
        t->moveFlags |= 0xC;
        t->noFloor = 1;
        t->enemyFlags |= 0x2000;
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            GammaHunter_PlayMotion((Thing *)t, 25, 0.0f);
            activate_actor_animation_track_banks(t);
            ofs = D_006D6340;
            flvecRotY(&ofs, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
            t->pos[0] = target->pos[0] + ofs.x;
            t->pos[2] = target->pos[2] + ofs.z;
            t->timer1 = 4;
            break;
        case 1:
            if (t->unkB36 == 6) {
                t->act[2] = 4;
                GammaHunter_PlayMotion((Thing *)t, 28, 10.0f);
            } else if (t->unkB36 == 4 || target->motionKind != 0xB0) {
                t->act[2] = 3;
                GammaHunter_PlayMotion((Thing *)t, 27, 0.0f);
            } else if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)t, 1.0f) == 2 && --t->timer1 <= 0) {
                t->act[2] = 2;
                target->unkB36 = 99;
            }
            break;
        case 2:
            t->act[2]++;
            GammaHunter_PlayMotion((Thing *)t, 26, 0.0f);
            break;
        case 3:
            if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)t, 1.0f) > 0) {
                GammaHunter_StartAction(t, 1, 3);
            }
            break;
        case 4:
            if ((s8)tick_actor_animation_tracks_candidate((ActorF2 *)t, 1.0f) > 0) {
                GammaHunter_StartAction(t, 4, 7);
            }
            break;
        }
        if (t->act[0] != GAMMA_HUNTER_ACT_ATTACK) {
            t->timer0 = 180 / gFrameStep;
        }
    }
}
#endif
