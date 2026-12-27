/* BOTH GAMES | game > enemies > regis licker > regis_licker.c */
/* Regis Licker (type 20), both games: a boss licker.
 *
 * One function runs each action and calls the step in act[1]:
 *   Action 1, idle (RegisLicker_RunIdleAction): 0 IdleStep, 1 TurnToFaceTargetStep, 2 WaitInvulnerableStep.
 *   Action 2, attacking (RegisLicker_RunAttackAction): 0 PitchedAttackStep, the others in regis_licker.c's table.
 *   Action 3, hurt (RegisLicker_RunHurtAction): 0 Flinch, 1 and 2 reaction motions (regis_licker_flinch_f2.c).
 *   Action 4, down (RegisLicker_RunDownAction): 0 CollapseStep (File 2) or FallToFloorStep (File 1).
 * Setting up and updating it each frame: regis_licker_init_f1.c, regis_licker_update_f1.c. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "item.h"
#include "job.h"
#include "options.h"
#include "vu0.h"

s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 bank, s32 a);
extern f32 gEnemySpeedsColumn2[][3];
extern void (*jtbl_006D64A8[])(Thing *t);
extern void (*jtbl_006D64C0[])(Thing *t);
extern void (*jtbl_006D64D0[])(Thing *t);

void RegisLicker_StartMotion(Thing *t, s32 motion, f32 start);
void RegisLicker_AfterHitStep(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);

s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, void *p, u32 range, s32 a, f32 far);
void RegisLicker_SetAction(Thing *t, s32 act, s32 step);

void RegisLicker_AimTongueSlash(Thing *t);
u8 RegisLicker_TickBlendedMotion(Thing *t, f32 speed);
extern void (*jtbl_23A850)(Thing *t);

#ifndef VERSION_F2
void related_actor_motion_e();
void related_actor_motion_f();
#endif
void RegisLicker_Flinch(Enemy *t);
void RegisLicker_IdleStep(Enemy *t);
void RegisLicker_PitchedAttackStep(Enemy *t);
void RegisLicker_PullHeldVictim();
void RegisLicker_TongueSnare();
void RegisLicker_TripleSlash();
void RegisLicker_TurnToFaceTargetStep();
void RegisLicker_WaitInvulnerableStep(Enemy *t);
#ifdef VERSION_F2
void RegisLicker_FlinchSecondStep();
void RegisLicker_FlinchThirdStep();
#endif

/* Idle. */
void (*jtbl_006D64A8[3])(Enemy *t) = {
    (void (*)(Enemy *t))RegisLicker_IdleStep, (void (*)(Enemy *t))RegisLicker_TurnToFaceTargetStep,
    (void (*)(Enemy *t))RegisLicker_WaitInvulnerableStep,
};

/* Attacks. */
void (*jtbl_006D64C0[4])(Enemy *t) = {
    (void (*)(Enemy *t))RegisLicker_PitchedAttackStep, (void (*)(Enemy *t))RegisLicker_TongueSnare,
    (void (*)(Enemy *t))RegisLicker_PullHeldVictim, (void (*)(Enemy *t))RegisLicker_TripleSlash,
};

#ifdef VERSION_F2
/* Hurt. */
void (*jtbl_006D64D0[3])(Enemy *t) = {
    (void (*)(Enemy *t))RegisLicker_Flinch, (void (*)(Enemy *t))RegisLicker_FlinchSecondStep,
    (void (*)(Enemy *t))RegisLicker_FlinchThirdStep,
};
#else
/* Hurt. */
void (*jtbl_006D64D0[3])(Enemy *t) = {
    (void (*)(Enemy *t))RegisLicker_Flinch, (void (*)(Enemy *t))related_actor_motion_e,
    (void (*)(Enemy *t))related_actor_motion_f,
};
#endif

/* Action 1 (idle): runs the step in act[1]: 0 idle, 1 turn to face the target, 2 wait unhittable.
   Both games. */
void RegisLicker_RunIdleAction(Thing *t) {
    jtbl_006D64A8[t->act[1]](t);
}

/* Action 1, step 0. Idles (motion 0) until the wait ends, then turns to face a target that is within range.
   Both games. */
void RegisLicker_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        RegisLicker_StartMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->timer1 > 0) {
            t->timer1--;
        } else if (Thing_PickTarget(t, 0xFA)) {
            if (test_and_apply_related_actor_interaction_admission_candidate(t, t->target, 0x10000, 0xE, 400.0f)) {
                RegisLicker_SetAction(t, 1, 1);
            }
        }
        break;
    }
}

/* Action 1, step 2. Waits unhittable (motion 0) until its wait is over, then goes back to action 1, step 0.
   Both games. */
void RegisLicker_WaitInvulnerableStep(Thing *t) {
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        RegisLicker_StartMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            RegisLicker_SetAction(t, 1, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 2 (attacking): runs the step in act[1].
   Both games. */
void RegisLicker_RunAttackAction(Thing *t) {
    jtbl_006D64C0[t->act[1]](t);
}

/* Action 2, step 0. Plays an attack aimed up or down by the pitch blend, stretching one model part by the scale it
   works out, then goes back to action 1.
   Both games. */
void RegisLicker_PitchedAttackStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        RegisLicker_AimTongueSlash(t);
        t->parts[33] &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x3E, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            RegisLicker_SetAction(t, 1, 0);
        }
        if (FIELD(t, f32, VER(0xC40, 0xC5C)) != 1.0f) {
            flmatScaleFactor33((Mat44 *)(*(u8 **)((u8 *)t->model + 0x890) + 0x40), 1.0f, 1.0f,
                               FIELD(t, f32, VER(0xC40, 0xC5C)));
        }
        break;
    case 2:
        if (RegisLicker_TickBlendedMotion(t,
                gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            RegisLicker_SetAction(t, 1, 0);
        }
        if (FIELD(t, f32, VER(0xC40, 0xC5C)) != 1.0f) {
            flmatScaleFactor33((Mat44 *)(*(u8 **)((u8 *)t->model + 0x890) + 0x40), 1.0f, 1.0f,
                               FIELD(t, f32, VER(0xC40, 0xC5C)));
        }
        break;
    }
}

/* Action 3 (hurt): marks its enemy set as hurt and runs the step in act[1].
   Both games. */
void RegisLicker_RunHurtAction(Thing *t) {
    gEnemySetsDead[t->set * 0x60] |= 0x10;
    jtbl_006D64D0[t->act[1]](t);
}

/* Action 3, step 0. Plays a reaction motion (0xB plus the variant in act[3]), then goes on by its health.
   Both games. */
void RegisLicker_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        RegisLicker_StartMotion(t, t->act[3] + 0xB, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            RegisLicker_AfterHitStep(t);
        }
        break;
    }
}

/* Action 4 (down): makes it unhittable and runs the step in act[1].
   File 1 only. */
#ifdef VERSION_F2
extern void (*jtbl_249788[2])(Thing *t);
#endif
void RegisLicker_RunDownAction(Thing *t) {
#ifdef VERSION_F2
    t->castsShadow = 1;
#endif
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x301;
#ifdef VERSION_F2
    jtbl_249788[t->act[1]](t);
#else
    (&jtbl_23A850)[t->act[1]](t);
#endif
}
