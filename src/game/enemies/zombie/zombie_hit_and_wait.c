/* BOTH GAMES | game > enemies > zombie > zombie_hit_and_wait.c */
/* Zombie (type 1): Zombie_ReactToHit, which answers a hit and picks the next reaction (both games). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"

#ifdef VERSION_F2
#define Zombie_EnterHitReaction Zombie_StartHurtStep
#define Zombie_IsHitStrongerThanStage Zombie_IsStrongerHit
#define Enemy_HasNoHealthAndSetFlagged f2_func_00688010
#endif

typedef struct HitThing {
    s8 active;              /* 0x000 */
    s8 visible;             /* 0x001 */
    u8 type;                /* 0x002 */
    u8 pad3;
    u8 unk4;                /* 0x004: 6 and 9 are the two kinds with their own reaction */
    u8 pad5[3];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 pad0C[0x38 - 0xC];
    f32 pos[3];             /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0x115 - 0x94];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *held;             /* 0x11C: the object it is holding or held by */
    u8 pad120[0x138 - 0x120];
    s32 unk138;             /* 0x138 */
    u8 pad13C[4];
    u8 unk140;              /* 0x140: how it was hit: 1 or 2 count as a hard hit */
    u8 handler;             /* 0x141: its entry in gHitEffects */
    u8 pad142;
    u8 unk143;              /* 0x143: bit 4 raises the alarm */
#ifdef VERSION_F2
    u8 pad144[0x540 - 0x144];
    s16 hp;                 /* 0x540 */
    u8 pad542[0xB36 - 0x542];
    u8 unkB1E;              /* 0xB36 */
    u8 behind;              /* 0xB37 */
    u8 padB38[0xB3C - 0xB38];
    struct HitThing *unkB24;    /* 0xB3C */
    u8 padB40[0xBB0 - 0xB40];
    u8 set;                 /* 0xBB0 */
    u8 padBB1[2];
    u8 unkB9B;              /* 0xBB3 */
    u8 padBB4[2];
    u8 unkB9E;              /* 0xBB6 */
    u8 padBB7[0xBBB - 0xBB7];
    u8 unkBA3;              /* 0xBBB */
    u8 padBBC[0xBFC - 0xBBC];
    u8 lastAct[2];          /* 0xBFC */
    u8 padBFE[0xD05 - 0xBFE];
    u8 unkCEF;              /* 0xD05 */
    u8 padD06[0xD34 - 0xD06];
    u8 slots[0x10];         /* 0xD34 */
#else
    u8 pad144[0x544 - 0x144];
    s16 hp;                 /* 0x544 */
    u8 pad546[VER(0xB1E, 0xB1E) - VER(0x546, 0x546)];
    u8 unkB1E;              /* 0xB1E */
    u8 behind;              /* 0xB1F */
    u8 padB20[0xB24 - 0xB20];
    struct HitThing *unkB24;    /* 0xB24 */
    u8 padB28[0xB98 - 0xB28];
    u8 set;                 /* 0xB98 */
    u8 padB99[2];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[2];
    u8 unkB9E;              /* 0xB9E */
    u8 padB9F[0xBA3 - 0xB9F];
    u8 unkBA3;              /* 0xBA3 */
    u8 padBA4[0xBE8 - 0xBA4];
    u8 lastAct[2];          /* 0xBE8 */
    u8 padBEA[0xCEF - 0xBEA];
    u8 unkCEF;              /* 0xCEF */
    u8 padCF0[0xD1C - 0xCF0];
    u8 slots[0x10];         /* 0xD1C */
#endif
} HitThing;

extern void (*gHitEffects[])(HitThing *t, u8 a);
extern EnemySet gEnemySets[];
extern u8 D_0023AD28;
void *Enemy_FindAttacker();
s32 func_00346C50(f32 *from, f32 *to);
void clear_class_zero_actor_d2c_word_candidate(void *o);
s32 Enemy_ApplyHitDamage();
s32 Zombie_IsNotInHitOrDownStep(HitThing *t);
void create_three_model_works();
void Net_ReportHit(HitThing *t);
void Zombie_EnterHitReaction(HitThing *t);
s8 Zombie_EnterHitReactionByKind(HitThing *t);
void Zombie_EnterDown(HitThing *t);
s32 Zombie_IsInHitStep(HitThing *t);
s32 Zombie_IsHitStrongerThanStage(HitThing *t);
s32 Zombie_IsInDownedStep(HitThing *t);
s32 Zombie_HasFinishedActionFourMotion(Thing *t);
s32 Enemy_HasNoHealthAndSetFlagged(HitThing *t);
void refresh_actor_control_and_store_explicit_substate_candidate(HitThing *t, u8 motion);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(void *t, s8 n);
void Knockback_StartRandomPair(u8 *args, u8 *slots);

#define REPORT_HIT(t)     do {         if ((t)->unkB24 != NULL) {             (t)->unkB24->unkB1E = 6;             (t)->unkB1E = 6;         }         Net_ReportHit(t);     } while (0)

/* Reacts to a hit on an enemy that is in a hit-reaction action: reports the hit, takes its damage and picks its next
   reaction from its action and step. Always returns 1.
   Both games. */
s32 Zombie_ReactToHit(HitThing *t) {
    HitThing *held;
    void (*handler)(HitThing *, u8);
    u8 result;
    s32 hardHit = 0;
    s8 finished = 0;
    u8 motion;

    held = Enemy_FindAttacker(t);
    t->held = held;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        if (held != NULL && (held->type == 0 || held->type == 1)) {
            held->unkB1E = 6;
        }
    }
    if (held != NULL) {
        t->behind = (u32)(u16)((u16)((s16)func_00346C50(t->pos, held->pos) - t->yaw) + 0x4000) >> 15;
    } else {
        t->behind = 0;
    }
    handler = gHitEffects[t->handler];
    if (t->unkB9B & 1) {
        handler(t, 0x11);
    } else {
        handler(t, 1);
    }
    if (t->unk138 > 0) {
        clear_class_zero_actor_d2c_word_candidate(held);
    }
    result = Enemy_ApplyHitDamage(t, held, 1000);
    if ((t->unk4 == 6 || t->unk4 == 9) && result == 2) {
        result = 0;
    }
    if (Zombie_IsNotInHitOrDownStep(t) != 0 && (t->unk143 & 0x10)) {
        if (!(gEnemySets[t->set].dead & 8)) {
            create_three_model_works(t, 3);
        }
        gEnemySets[t->set].dead |= 8;
    }
    t->lastAct[0] = t->act[0];
    t->lastAct[1] = t->act[1];

    if (t->act[0] == 2) {
        t->flags115 |= 1;
        switch (t->act[1]) {
        case 0:
        case 1:
            if (t->act[2] < 6) {
                REPORT_HIT(t);
                if (result) {
                    Zombie_EnterHitReaction(t);
                } else {
                    hardHit = Zombie_EnterHitReactionByKind(t);
                }
            } else if (result) {
                Zombie_EnterHitReaction(t);
            } else if ((t->unkCEF != 0 && t->unk140 == 1) || t->unk140 == 2) {
                hardHit = Zombie_EnterHitReactionByKind(t);
            } else {
                t->unkCEF = 1;
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
            break;
        case 2:
            if (t->act[2] < 4) {
                REPORT_HIT(t);
                if (result) {
                    Zombie_EnterHitReaction(t);
                } else {
                    hardHit = Zombie_EnterHitReactionByKind(t);
                }
            } else if (result) {
                Zombie_EnterHitReaction(t);
            } else {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
            break;
        case 8:
            if (t->act[2] < 5) {
                REPORT_HIT(t);
                t->hp = 0;
                result = 1;
                Zombie_EnterHitReaction(t);
            } else {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
                return 1;
            }
            break;
        default:
            if (result) {
                Zombie_EnterHitReaction(t);
            } else {
                hardHit = Zombie_EnterHitReactionByKind(t);
            }
            break;
        }
    } else if (t->act[0] == 3) {
        if (Zombie_IsInHitStep(t) != 0) {
            Knockback_StartRandomPair(&D_0023AD28, t->slots);
        } else if (result) {
            Zombie_EnterHitReaction(t);
        } else if (Zombie_IsHitStrongerThanStage(t) != 0) {
            hardHit = Zombie_EnterHitReactionByKind(t);
        } else {
            Knockback_StartRandomPair(&D_0023AD28, t->slots);
        }
    } else if (t->act[0] == 4) {
        if (Zombie_IsInDownedStep(t) != 0) {
            if (result == 1) {
                Zombie_EnterDown(t);
            } else {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
        } else if (Zombie_HasFinishedActionFourMotion((Thing *)t) != 0) {
            if (result) {
                Zombie_EnterHitReaction(t);
            } else if (t->unk140 == 1 || t->unk140 == 2) {
                hardHit = Zombie_EnterHitReactionByKind(t);
            } else {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
        } else if (result) {
            Zombie_EnterDown(t);
            finished = 1;
        } else if (t->unk140 == 2) {
            Zombie_EnterDown(t);
            hardHit = 1;
            finished = 1;
        } else {
            Knockback_StartRandomPair(&D_0023AD28, t->slots);
        }
    } else {
        if (result) {
            Zombie_EnterHitReaction(t);
        } else {
            hardHit = Zombie_EnterHitReactionByKind(t);
            if (t->unk4 == 6 || t->unk4 == 9) {
                Knockback_StartRandomPair(&D_0023AD28, t->slots);
            }
        }
    }

    if (result == 1) {
        if (t->unk4 == 6) {
            motion = 8;
        } else if (t->unk4 == 9) {
            motion = 9;
        } else if (Enemy_HasNoHealthAndSetFlagged(t) != 0) {
            if (t->unkBA3 == 1) {
                motion = 0xB;
            } else {
                motion = 0xA;
            }
        } else if (t->unkBA3 == 1) {
            motion = 2;
        } else {
            motion = 0;
        }
        refresh_actor_control_and_store_explicit_substate_candidate(t, motion);
        gEnemySets[t->set].dead = 1;
    } else if (result == 2 || hardHit != 0) {
        if (t->unk4 == 6) {
            t->act[0] = 3;
            t->act[1] = VER(6, 7);
        } else {
            gEnemySets[t->set].dead = 2;
            t->unkB9E = t->unkBA3 == 1 ? 2 : 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 9);
        }
    }
    if (t->act[0] == 4) {
        t->act[3] = finished;
    }
    return 1;
}
