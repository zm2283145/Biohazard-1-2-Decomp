/* FILE 2 ONLY | game > not sorted yet > alpha_hunter_take_hit_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Answers a hit on the alpha hunter: notes the attacker and the side the hit came from (turning round first when
   it was in motion 0x1C and high enough), plays the hit effect, applies the damage and starts a hurt, strong hurt,
   down or knockback by its action. */

#include "alpha_hunter_take_hit_decls.h"

/* Answers a hit on the alpha hunter. AlphaHunter_Update calls it every frame the alpha hunter has a hit to answer;
   the player sees it flinch, reel, fall or die. It always answers 1.
   Its steps:
   - notes the attacker; if the alpha hunter was holding someone (its grab answer is 1), it lets go and tells a
     player or NPC attacker it is free (their grab answer becomes 6);
   - works out which side the hit came from (front or back); when it was playing animation 0x1C and that animation
     has passed frame 18, it first turns round (half a turn) and the side flips;
   - plays the hit's effect and takes the damage off (Enemy_ApplyHitDamage; the knock-down count of 1000 is never
     reached, so the answer is 1 for a kill, else 0);
   - picks its reaction by its action: hurt (action 2) gives a strong hurt on a kill, else a hurt; already reeling
     (action 3) gives a knockback (a body part jolts back) or a strong hurt; down (action 4) gives a fall, a hurt or a
     knockback by how it lies and how hard the hit was; any other action gives a strong hurt on a kill, else a hurt;
   - on a kill it starts its set's timer (with step 4 when its set respawns, 2 when it was lying, else 0) and marks its
     enemy set dead.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
s32 AlphaHunter_TakeHit(Thing *t) {
    Thing *src;
    s32 resp;
    s16 ang;
    u8 sub;

    src = Enemy_FindAttacker(t);
    t->partner = src;
    /* it was holding someone: let go, and tell a player or NPC attacker they are free */
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (src != NULL && (src->type == ACTOR_TYPE_PLAYER || src->type == ACTOR_TYPE_NPC)) {
            src->grabAnswer = 6;
        }
    }
    /* the side the hit came from: 0 front, 1 back */
    if (src != NULL) {
        ang = func_00346C50(t->pos, src->pos);
#ifdef VERSION_F2
        t->hitWhere = (u32)(u16)((u16)(ang - t->rot[1]) + 0x4000) >> 15;
#else
        t->hitWhere = (u32)(ang - t->rot[1] + 0x4000) >> 15;
#endif
        /* late in animation 0x1C: turn round first, so the other side was hit */
        if (t->motion == 0x1C && !(t->motionTracks[0].frame < 18.0f)) {
            t->rot[1] += (s16)0x8000;
            t->hitWhere ^= 1;
            flmatInit33((f32 *)((FlBone **)((Slot1468 *)t->model)->blockTable)[1]->local);
        }
    } else {
        t->hitWhere = 0;
    }
    gHitEffects[t->hitKind](t, 0x16); /* the hit's effect (blood, sparks), by the kind of hit */
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)src);
    }
    /* the damage: 1 a kill; 2 (the knock-down count reached 1000) is taken as 0 */
    resp = (u8)Enemy_ApplyHitDamage(t, src, 1000);
    if (resp == 2) {
        resp = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    /* the reaction, by what it was doing */
    if (t->act[0] == 2) {
        if (resp != 0) {
            AlphaHunter_StartStrongHurt(t);
        } else {
            VER_LABEL(AlphaHunter_StartHurt, AlphaHunter_StartHurtF2)(t);
        }
    } else if (t->act[0] == 3) {
        if (AlphaHunter_IsInStrongHurt(t)) {
            Knockback_StartRandomPair(D_0023AB40, (struct Knock *)D_0023BEC0);
        } else if (resp != 0) {
            AlphaHunter_StartStrongHurt(t);
#ifdef VERSION_F2
        } else if (AlphaHunter_IsStrongerHit(t)) {
            VER_LABEL(AlphaHunter_StartHurt, AlphaHunter_StartHurtF2)(t);
#endif
        } else {
            Knockback_StartRandomPair(D_0023AB40, (struct Knock *)D_0023BEC0);
        }
    } else if (t->act[0] == 4) {
        if (AlphaHunter_IsDead(t)) {
            if ((u8)resp == 1) {
                AlphaHunter_StartDown(t);
            } else {
                Knockback_StartRandomPair(D_0023AB40, (struct Knock *)D_0023BEC0);
            }
        } else if (AlphaHunter_IsGettingUpLate(t)) {
            if (resp != 0) {
                AlphaHunter_StartStrongHurt(t);
            } else if (t->hitStrength == 1 || t->hitStrength == 2) {
                VER_LABEL(AlphaHunter_StartHurt, AlphaHunter_StartHurtF2)(t);
            } else {
                Knockback_StartRandomPair(D_0023AB40, (struct Knock *)D_0023BEC0);
            }
        } else if (resp != 0) {
            AlphaHunter_StartDown(t);
        } else if (t->hitStrength == 2) {
            AlphaHunter_StartDown(t);
        } else {
            Knockback_StartRandomPair(D_0023AB40, (struct Knock *)D_0023BEC0);
        }
    } else if (resp != 0) {
        AlphaHunter_StartStrongHurt(t);
    } else {
        VER_LABEL(AlphaHunter_StartHurt, AlphaHunter_StartHurtF2)(t);
    }
    /* a kill: start the set's timer and mark the set dead */
    if ((u8)resp == 1) {
        if (gEnemySets[t->set].respawn == 1) {
            sub = 4;
        } else if (t->posture == 1) {
            sub = 2;
        } else {
            sub = 0;
        }
        refresh_actor_control_and_store_explicit_substate_candidate(t, sub);
        gEnemySets[t->set].dead = 1;
#ifdef VERSION_F2
        if (t->unk4 == 1 && t->params[0] != 0) {
            EvFlag_PutAsOurs(t->params[0], 1);
        }
#endif
    }
    return 1;
}
