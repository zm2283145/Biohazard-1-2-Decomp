/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip.c */
/* Severed tentacle tip (type 55).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] the sub-step, where in the step it is:
 *
 *   action 1  moving     steps 0 to 2 idle, 3 waits with a target, 4 and 5 crawl to it, 6 turns to it, 7 and 8 go
 *                        for a pickup
 *   action 2  attacking
 *   action 4  dying      step 3 fades it out
 *   action 5  hidden, or coming back: step 4 waits for its enemy set, 6 for a target, 8 for its respawn point */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"

extern void (*D_0023A938[2])(Thing *t);
extern void (*D_006D8130[])(Thing *t);
extern void (*D_006D8150[])(Thing *t);
extern void (*D_006D8100[])(Thing *t);
extern EnemySet gEnemySets[];
extern u8 gFrameStep;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
f32 read_category_resource_float_at_bba_index(Thing *t);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t);
void enter_variant_f_resource_seek(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);
s16 Enemy_RandomWaitFrames(void);
s16 Enemy_ScaleDifficultyWait(Thing *t, u8 p);
void initialize_variant_f_turn_or_effect_nibble_phase_byte_candidate(Thing *t);

#ifndef VERSION_F2
void TentacleTip_ClimbOutAndDrop();
void TentacleTip_DropFromCeiling();
void TentacleTip_FadeOut();
void TentacleTip_FallDead();
void TentacleTip_HeadForItem();
void TentacleTip_LeapToItem();
void TentacleTip_SeekItem();
void TentacleTip_WaitForItem();
void func_005B5380(Enemy *t);
void tick_variant_f_turn();
void tick_variant_f_turn_2();
void tick_variant_f_turn_3();
void tick_variant_f_turn_wait();
void variant_f_hidden_wait(Enemy *t);
void variant_f_hide();
void variant_f_hide_until_room_class_gate();
void variant_f_motion0_boundary_count();
void variant_f_motion1_countdown();
void variant_f_motion_b_terminal_effect();
void variant_f_motion_terminal_effect();
void variant_f_twenty_update_saved_transform_interpolation_candidate();
#endif
void TentacleTip_DropAndEnterRoom();
void TentacleTip_RecoilAndDie();
void TentacleTip_Respawn();
void variant_f_hide_and_suppress_motion_terminal_action_candidate(Enemy *t);
#ifdef VERSION_F2
extern unsigned char TentacleTip_StepShrinkAway[];
void TentacleTip_DieMotionA();
void TentacleTip_DieMotionB();
#endif

#ifdef VERSION_F2
/* Death. */
void (*D_006D8130[4])(Enemy *t) = {
    (void (*)(Enemy *t))TentacleTip_DieMotionA, (void (*)(Enemy *t))TentacleTip_DieMotionB,
    (void (*)(Enemy *t))TentacleTip_RecoilAndDie, (void (*)(Enemy *t))TentacleTip_StepShrinkAway,
};

/* Hidden. */
void (*D_006D8150[3])(Enemy *t) = {
    (void (*)(Enemy *t))TentacleTip_Respawn, (void (*)(Enemy *t))TentacleTip_DropAndEnterRoom,
    (void (*)(Enemy *t))variant_f_hide_and_suppress_motion_terminal_action_candidate,
};
#else
/* Movement. */
void (*D_006D8100[10])(Enemy *t) = {
    (void (*)(Enemy *t))variant_f_motion0_boundary_count, (void (*)(Enemy *t))variant_f_motion1_countdown,
    (void (*)(Enemy *t))tick_variant_f_turn_wait, (void (*)(Enemy *t))func_005B5380,
    (void (*)(Enemy *t))tick_variant_f_turn, (void (*)(Enemy *t))tick_variant_f_turn_2,
    (void (*)(Enemy *t))tick_variant_f_turn_3, (void (*)(Enemy *t))TentacleTip_SeekItem,
    (void (*)(Enemy *t))TentacleTip_HeadForItem,
    (void (*)(Enemy *t))variant_f_twenty_update_saved_transform_interpolation_candidate,
};

/* Death. */
void (*D_006D8130[5])(Enemy *t) = {
    (void (*)(Enemy *t))variant_f_motion_terminal_effect, (void (*)(Enemy *t))variant_f_motion_b_terminal_effect,
    (void (*)(Enemy *t))TentacleTip_RecoilAndDie, (void (*)(Enemy *t))TentacleTip_FadeOut,
    (void (*)(Enemy *t))TentacleTip_FallDead,
};

/* Hidden. */
void (*D_006D8150[11])(Enemy *t) = {
    (void (*)(Enemy *t))variant_f_hide_until_room_class_gate, (void (*)(Enemy *t))TentacleTip_ClimbOutAndDrop,
    (void (*)(Enemy *t))variant_f_hide, (void (*)(Enemy *t))TentacleTip_DropFromCeiling,
    (void (*)(Enemy *t))TentacleTip_WaitForItem, (void (*)(Enemy *t))TentacleTip_LeapToItem,
    (void (*)(Enemy *t))variant_f_hidden_wait, (void (*)(Enemy *t))TentacleTip_DropAndEnterRoom,
    (void (*)(Enemy *t))TentacleTip_Respawn, (void (*)(Enemy *t))TentacleTip_DropAndEnterRoom,
    (void (*)(Enemy *t))variant_f_hide_and_suppress_motion_terminal_action_candidate,
};
#endif

/* Action 1: keeps track of the players, looks for a target in steps 3 to 6, makes sure it is visible at full size
   when a step starts, runs the function of its current step and looks for a pickup to go for.
   File 1 only. */
void dispatch_variant_f_primary_one(Thing *t) {
    f32 s;

    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 4);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = read_category_resource_float_at_bba_index(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    D_006D8100[t->act[1]](t);
    enter_variant_f_resource_seek(t);
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_50_f2.c. */
/* Stays in motion 0 until its wait runs out, then picks what to do about its target.
   File 1 only. */
void func_005B5380(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 2, the attack: makes sure it is visible at full size when a step starts and runs the function of its current
   step.
   Both games. */
void dispatch_variant_f_primary_two(Thing *t) {
    f32 s;

    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = read_category_resource_float_at_bba_index(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    D_0023A938[t->act[1]](t);
}

/* Action 4, dying: as action 2, with byte 0x32 set to 0xFF.
   Both games. */
void dispatch_variant_f_terminal_action_four(Thing *t) {
    f32 s;

    t->noHitTimer = 0xFF;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = read_category_resource_float_at_bba_index(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    D_006D8130[t->act[1]](t);
}

/* Action 5, hidden or coming back: as action 2, with byte 0x32 at 0xFF and flag 0x100 set, and without
   making itself visible.
   Both games. */
void dispatch_variant_f_persistent_hidden(Thing *t) {
    f32 s;

    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x100;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = read_category_resource_float_at_bba_index(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    D_006D8150[t->act[1]](t);
}

/* Stays hidden until its target is within 200, then starts action 5, step 7 and tells the others.
   File 1 only. */
void variant_f_hidden_wait(Thing *t) {
    t->moveFlags |= 1;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        break;
    case 1:
        if (t->target != NULL && t->targetDist < 200.0f) {
            t->unkC2B = 8;
            gEnemySets[t->set].hiddenStep = 8;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate(t, 5, 7);
        }
        break;
    }
}

/* Hides it and sets the flags that take it out of play.
   Both games. */
void variant_f_hide_and_suppress_motion_terminal_action_candidate(Thing *t) {
    t->moveFlags |= 0x1F;
    t->noFloor = 1;
    t->unkC82 = 1;
    t->visible = 0;
    if (t->act[2] == 0) {
        t->act[2]++;
    }
}

/* Picks act[3], the variant of the step: at random for action 1 step 2, or bytes 0xD0C and 0xD0D packed into one for
   action 2 step 1.
   Both games. */
void initialize_variant_f_turn_or_effect_nibble_phase_byte_candidate(Thing *t) {
    u16 r;

    if (t->act[0] == 1 && t->act[1] == 2) {
        r = random_number(1);
        t->act[3] = r & 1;
    } else if (t->act[0] == 2 && t->act[1] == 1) {
        t->act[3] = ((FIELD(t, u8, VER(0xD0C, 0xD24)) & 0xF) << 4) | (FIELD(t, u8, VER(0xD0D, 0xD25)) & 0xF);
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_41_f2.c. */
/* Sets how long the step it is starting waits: at random for actions 1 and 2, by the difficulty for action 5 step 8;
   then picks the step's variant.
   File 1 only. */
void func_005B7E40(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
        case 4:
            t->timer1 = (random_number(1) % 300 + 300) / gFrameStep;
            break;
        case 2:
        case 6:
            t->timer1 = (random_number(1) % 60 + 30) / gFrameStep;
            break;
        case 3:
            t->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
            break;
        case 5:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        case 7:
        case 8:
            t->timer1 = (random_number(1) % 60) / gFrameStep;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 0) {
            t->timer1 = random_number(1) % 100 + 100;
        }
        break;
    case 5:
        if (t->act[1] == 8) {
            t->timer1 = Enemy_ScaleDifficultyWait(
                t, t->unkC2A);
        }
        break;
    }
    initialize_variant_f_turn_or_effect_nibble_phase_byte_candidate(t);
}
