/* FILE 1 ONLY | game > enemies > zombie > zombie_hit_and_wait_f1.c */
/* Zombie (type 1), File 1 only: Zombie_ReactToHit, which answers a hit and picks the next reaction, and
   Zombie_SetWait, which sets the wait before the next move. Both are NON_MATCHING drafts: the original assembly
   still builds, and each draft has one line on what differs. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"

/* An enemy as the hit-reaction code sees it. */
typedef struct HitThing {
    s8 active;              /* 0x000 */
    s8 visible;             /* 0x001 */
    u8 type;                /* 0x002 */
    u8 pad3;
    u8 unk4;                /* 0x004: 6 and 9 are the two kinds with their own reaction */
    u8 pad5[3];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 pad0C[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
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
    u8 pad144[0x544 - 0x144];
    s16 hp;                 /* 0x544 */
    u8 pad546[VER(0xB1E, 0xB1E) - VER(0x546, 0x546)];
    u8 unkB1E;              /* 0xB1E: 1 hit by the held object, 6 hit */
    u8 behind;              /* 0xB1F: the held object is behind it */
    u8 padB20[0xB24 - 0xB20];
    struct HitThing *unkB24;    /* 0xB24: the one that hit it */
    u8 padB28[0xB98 - 0xB28];
    u8 set;                 /* 0xB98: its entry in gEnemySets */
    u8 padB99[2];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[2];
    u8 unkB9E;              /* 0xB9E */
    u8 padB9F[0xBA3 - 0xB9F];
    u8 unkBA3;              /* 0xBA3 */
    u8 padBA4[0xBE8 - 0xBA4];
    u8 lastAct[2];          /* 0xBE8: action and step before this update */
    u8 padBEA[0xCEF - 0xBEA];
    u8 unkCEF;              /* 0xCEF */
    u8 padCF0[0xD1C - 0xCF0];
    u8 slots[0x10];         /* 0xD1C */
} HitThing;

extern void (*gHitEffects[])(HitThing *t, u8 a);
extern u8 gEnemySetsDead[];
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

/* Marks the one that hit `t` (if any) as having hit, so the hit is reported once. */
#define REPORT_HIT(t) \
    do { \
        if ((t)->unkB24 != NULL) { \
            (t)->unkB24->unkB1E = 6; \
            (t)->unkB1E = 6; \
        } \
        Net_ReportHit(t); \
    } while (0)


/* An enemy as the wait-time code sees it. */
typedef struct {
    u8 pad0[4];
    u8 unk4;                /* 0x04 */
    u8 pad5[3];
    u8 act[4];              /* 0x08: action, its step and sub-steps */
    s16 unkC;               /* 0x0C: a second countdown */
    s16 timer;              /* 0x0E: frames to wait */
    u8 pad10[0x9A - 0x10];
    s16 unk9A;              /* 0x09A */
    u8 pad9C[0x544 - 0x9C];
    s16 hp;                 /* 0x544 */
    u8 pad546[VER(0xB9B, 0xB9B) - VER(0x546, 0x546)];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[0xC2A - 0xB9C];
    u8 unkC2A;              /* 0xC2A */
} WaitThing;

extern u8 gFrameStep;           /* frames per game frame */
u16 random_number(s32 n);
s16 Enemy_RandomWaitFrames(void);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(WaitThing *t, u8 kind);
void Zombie_RandomiseChaseWait(WaitThing *t);
/* Sets an enemy's wait before its next move from its action and step: a fixed, random or difficulty-scaled number of
   frames (-1 when a downed fighter should not wait at all).
   File 1 only. */
#ifdef NON_MATCHING /* REG-ONLY, 95 words off, confidence high: asm read in full; the divisions by the frame-rate byte and the signed remainders compile to different shift and compare sequences; next: try the remainders on s32 temporaries */
void Zombie_SetWait(WaitThing *t) {
    u8 step;

    t->timer = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0x19:
        case 0:
            t->timer = Enemy_RandomWaitFrames();
            break;
        case 0x1A:
        case 1:
            t->timer = (random_number(1) % 600 + 300) / gFrameStep;
            break;
        case 8:
        case 7:
        case 3:
        case 2:
            t->timer = (random_number(1) & 1) + 2;
            break;
        case 0xD:
            t->timer = (random_number(1) & 1) + 2;
            t->timer |= (s16)((random_number(1) & 7) << 8);
            break;
        case 6:
            t->unkC = 60 / gFrameStep;
            t->timer = random_number(1) % 4 * 30 + 60;
            break;
        case 0x1C:
            t->unkC = 180 / gFrameStep;
            t->timer = random_number(1) % 5 * 30 + 120;
            break;
        case 4:
            t->unkC = random_number(1) & 7;
            t->timer = (random_number(1) & 1) + 2;
            break;
        case 0xA:
            t->unkC = random_number(1) & 7;
            t->timer = random_number(1) % 4 * 30 + 90;
            break;
        case 0x18:
            t->timer = 30;
            break;
        case 0x1D:
            t->unkC = t->unk9A;
            break;
        case 0x1F:
            t->unkC = 120 / gFrameStep;
            t->timer = ((random_number(1) & 3) * 60 + 60) / gFrameStep;
            break;
        case 0x24:
            t->timer = 120 / gFrameStep;
            break;
        }
        break;
    case 2:
        switch (t->act[1]) {
        case 0:
        case 1:
            t->unkC = (random_number(1) & 3) + 4;
            break;
        }
        break;
    case 4:
        if (t->unk4 == 6) {
            t->timer = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
            break;
        }
        step = t->act[1];
        if ((t->unkB9B & 1) && t->hp < 0 && (step == 0 || step == 2)) {
            t->act[2] = step >> 1;
            t->act[1] = 7;
        } else if ((step < 4 && (step & 1) == 0) || step == 9) {
            if (t->hp > 0) {
                t->timer = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
            } else {
                t->timer = -1;
            }
        }
        break;
    }
    Zombie_RandomiseChaseWait(t);
}
#endif
#undef MATS_SLOT
s32 func_00346C50(f32 *from, f32 *to);

extern u8 gFrameStep;
u16 random_number(s32 n);
