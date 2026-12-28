/* BOTH GAMES | game > enemies > scissortail > scissortail_11.c */
/* Scissortail (type 36).
 *
 * t->unkBA3 says how it is aligned: 0 upright on the floor, 1 or 2 to the normal of the surface it clings to. */

#include "common.h"
#include "ver.h"
#include "enemy_knock.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "scissortail_surface.h"

/* Four angles copied as one value. */
typedef struct {
    s16 v[4];
} Angles;

/* A kind of weapon (0x44 bytes): its flags. */
typedef struct {
    u32 flags;          /* 0x00 */
    u8 unk4;            /* 0x04 */
    u8 unk5;            /* 0x05 */
    u8 unk6;            /* 0x06 */
    u8 unk7;            /* 0x07 */
    u8 pad8[0x38 - 0x08];
    f32 muzzleOfs[3];   /* 0x38 */
} ActionWeaponRow;

/* Where an enemy comes back into a room, from the room's respawn points (.epp). */
typedef struct {
    u8 kind;
    u8 pad1;
    u16 yaw;
    s32 pos[3];
} RelocDescriptor;

/* The scissortail's own two bytes: the probe point it has reached, and whether it has one. */
typedef struct {
    u8 pad0[VER(0xD2E, 0xD2E)];
    u8 unkD2E;
    u8 unkD2F;
} ProbeView;

extern void (*D_006DE5C0[])(Thing *t);  /* its actions */
extern f32 D_00239E34;
extern ActionWeaponRow gWeapons[];
extern u8 D_00389695[];
extern s32 D_0038965C[];
extern u8 gFrameStep;                   /* frames per game frame */
extern EnemySet gEnemySets[];
extern f32 D_00239D80;
extern f32 D_00239D14;
extern f32 D_00239D7C;
extern u8 gEnemySetTimer[];
extern Vec3 D_006DE7B0;
extern f32 D_006DE6C0[];
extern f32 D_006DE6C8[];

void accumulate_aligned_root_translation(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Enemy_RunKnockbacks();
void Scissortail_SetStepTimers(Thing *t);
s32 Scissortail_TakeHit(Thing *t);
void Scissortail_BuildMatrixAndMove(Thing *t);
void Scissortail_StepOntoWall(Thing *t);
void Scissortail_PitchToSlope(Thing *t);
s16 heading_to_target_aligned(void *v, f32 *target);
void hide_c37_actor_and_periodically_request_state_e_under_room_owner_gate_candidate(Thing *t);
void *memset(void *p, s32 c, u32 n);
f32 Enemy_MeasureTargetDistance();
s8 func_00581A00(s32 item, DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
void Char_TidyItems(DrawObjFull *o);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 n);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 get_first_room_owner(u16 room);
RelocDescriptor *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void Scissortail_ChooseTargetAction(Thing *t);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 Grid_ShortenSegment(const f32 *from,
                                                                                           const f32 *to,
                                                                                           f32 *hit, f32 *normal, s32 mask,
                                                                                           s32 b, s32 *kind);

#ifndef VERSION_F2
Vec3 D_006DE7B0 = { 0.0f, 0.0f, 150.0f };
#endif

Vec3 D_006DE7C0 = { 0.0f, 0.0f, 150.0f };

#ifndef VERSION_F2
void dispatch_actor_655d40_substates();
void dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback();
void dispatch_recovery_table712580_and_run_internal_motion25_hold_or_completion_path();
void dispatch_surface_reentry_table7125a0_and_run_internal_motion29_attachment_sequence();
void mark_actor_record_status_bit10_dispatch_reaction_table_and_run_internal_variant_motion();
#endif

#ifndef VERSION_F2
/* Actions. */
void (*D_006DE5C0[6])(Enemy *t) = {
    (void (*)(Enemy *t))Scissortail_Init, (void (*)(Enemy *t))dispatch_actor_655d40_substates,
    (void (*)(Enemy *t))dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback,
    (void (*)(Enemy *t))mark_actor_record_status_bit10_dispatch_reaction_table_and_run_internal_variant_motion,
    (void (*)(Enemy *t))dispatch_recovery_table712580_and_run_internal_motion25_hold_or_completion_path,
    (void (*)(Enemy *t))dispatch_surface_reentry_table7125a0_and_run_internal_motion29_attachment_sequence,
};
#endif

#ifndef VERSION_F2
KnockDef D_006DE6A8[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};
#endif

#ifndef VERSION_F2
Vec4f D_006DE980 = { { 0.0f, 100.0f,  0.0f, 95.0f } };

Vec4f D_006DE990 = { { 0.0f,   0.0f, 20.0f, 65.0f } };
#endif

#ifdef VERSION_F1
/* The scissortail's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of
   its current action, moves it and keeps it above the floor. Outside scenario 6 a live one of variant 0 also has bones
   41 and 42 scaled.
   File 1 only. */
void update_aligned_actor(Thing *t) {
    DrawObjFull *target;
    s32 r;
    s32 step;
    f32 lowest;

    *(f32 *)&t->unkD1C[0xC] = t->floorY;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Angles *)t->prevRot = *(Angles *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = heading_to_target_aligned(t, target->pos) - t->rot[1];
    }
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        r = Scissortail_TakeHit(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                Scissortail_SetStepTimers(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0 || t->unkC37 != 0) {
        t->enemyFlags |= 0x301;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    D_006DE5C0[t->act[0]](t);
    if (t->unkC82 == 0) {
        accumulate_aligned_root_translation(t);
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
    if (t->unkC37 != 0) {
        t->shadow = 0;
    } else {
        t->shadow = 1;
    }
    Scissortail_PitchToSlope(t);
    hide_c37_actor_and_periodically_request_state_e_under_room_owner_gate_candidate(t);
    if (t->posture == 1) {
        t->moveFlags |= 4;
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006DE6A8, t->unkCD8);
    if (t->posture != 0) {
        t->noFloor = 1;
    }
    /* match: steps 6 and 7, and 0xA and 0xB, as ranges; plain tests compile another way. */
    if (t->act[0] == 1 &&
        (t->act[1] == 2 || (u32)(t->act[1] - 6) <= 1 || (u32)(t->act[1] - 0xA) <= 1 || t->act[1] == 0x10) &&
        t->act[2] != 0) {
        switch (t->posture) {
        case 0:
            Scissortail_StepOntoWall(t);
            break;
        case 1:
            Scissortail_FollowSurfaceEdge(t);
            break;
        }
    }
    if (t->act[1] != 0xF) {
        step = t->posture;
        if (step != 2) {
            if (step == 1) {
                lowest = *(f32 *)&t->unkD1C[0xC] + 50.0f * t->scale[2];
                if (t->pos[1] < lowest) {
                    t->pos[1] = lowest;
                }
            }
            Scissortail_BuildMatrixAndMove(t);
        }
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    if (gOptionsScenario[0] != 6 && t->hp > 0 && t->def == 0) {
        flmatScale33(((FlBone **)t->model->blockTable)[41]->local[0], D_00239E34);
        flmatScale33(((FlBone **)t->model->blockTable)[42]->local[0], D_00239E34);
    }
}

/* Action 0 of the scissortail: sets up its model matrix, collision spheres, wall or floor posture, and starting
   action (hidden in action 5, dead in action 4, or active in action 1).
   File 1 only. */
void Scissortail_Init(ScissortailSurfaceView *t) {
    u8 floorKind;

    func_00340310(t->e.rot[0], t->e.rot[1], t->e.rot[2], (Mat44 *)t->e.mtx);
    t->e.visible = 1;
    t->shadowReady = 1;
    t->drawAlpha = 1.0f;
    t->routeDone = 0;
    t->e.motion = -1;
    if (t->e.def == 0) {
        t->e.shadowDef = D_006DE8A8[0];
        t->e.hitShape = D_006DE960[0];
        *(ThingVec4 *)t->e.prevSphere = *(ThingVec4 *)t->e.sphere = t->baseSphere = *D_006DE9A0[0];
    } else if (t->e.def == 1) {
        t->e.shadowDef = D_006DE8A8[1];
        t->e.hitShape = D_006DE960[1];
        *(ThingVec4 *)t->e.prevSphere = *(ThingVec4 *)t->e.sphere = t->baseSphere = *D_006DE9A0[1];
    } else {
        t->e.shadowDef = D_006DE8A8[2];
        t->e.hitShape = D_006DE960[2];
        *(ThingVec4 *)t->e.prevSphere = *(ThingVec4 *)t->e.sphere = t->baseSphere = *D_006DE9A0[2];
    }
    t->e.enemyFlags |= 4;
    t->e.enemyFlags |= 0x201;
    t->e.collMask = 0x20FFFF;
    t->floorFlags = 0;
    t->shadowKind = 3;
    t->shadowAlpha = 0x19;
    t->recoilFlag = 0;
    t->extraFlag = 0;
    t->e.chaseRange = 180.0f;
    t->farRange = 700.0f;
    memset(t->e.prevAct, 0, 4);
    memset(t->timersClear, 0, 8);
    t->curItem = 0;
    t->e.timer3 = 600 / gFrameStep;
    if (gOptions.scenario == 1 && gOptions.room == 0x12) {
        *(ThingVec4 *)t->e.prevSphere = *(ThingVec4 *)t->e.sphere = t->baseSphere = *D_006DE9A0[3];
        t->e.enemyFlags &= ~0xC0;
        t->e.hasGoal = 1;
    } else {
        t->e.enemyFlags |= 0xC0;
        t->e.hasGoal = 0;
    }
    t->e.turnSpeed = 0x16C;
    t->e.turnSpeed2 = 0x2D8;
    if (t->e.posture == 1) {
        if (Scissortail_ProbeNearestWall((Thing *)t, (Vec3 *)t->normal, (Vec3 *)t->point) != 0) {
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(t->tilt, t->normal, (s8)t->e.posture);
            func_003404F0(t->e.pos, t->point, t->normal);
        } else {
            t->e.posture = 0;
        }
    } else {
        t->normal[0] = 0.0f;
        t->normal[1] = 1.0f;
        t->normal[2] = 0.0f;
    }
    t->floorY2 = Coll_GetFloorHeight(t->e.pos, &floorKind, 0xFF);
    if (t->startHidden != 0) {
        t->e.act[0] = 5;
        t->e.act[1] = t->startHidden - 1;
        t->e.act[2] = 0;
        t->e.act[3] = 0;
        t->e.visible = 0;
    } else if (gEnemySetsDead[t->e.set * 0x60] & 3) {
        D_0071A050[t->e.set * 0x60] = 0;
        t->e.posture = 0;
        t->e.act[0] = 4;
        t->e.act[1] = 3;
        t->e.act[2] = 5;
        t->e.act[3] = 0;
    } else {
        t->e.act[0] = 1;
        t->e.act[1] = 0;
        t->e.act[2] = 0;
        t->e.act[3] = 0;
        if (t->e.hp <= 0) {
            t->e.hp = t->e.maxHp;
        }
        Scissortail_SetStepTimers((Thing *)t);
        t->e.tellOthers = 7;
    }
    select_terminal_motion((Thing *)t);
}

/* Fades it out over a second, with sound 0x11; then starts action 5, step 6, notes 7 in its enemy set and tells the
   others.
   File 1 only. */
void fade_actor_out_with_sound(Thing *t) {
    s32 fade;

    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = *(s16 *)t->unkC = 0x3C / gFrameStep;
        request_spatial_actor_sound_bank12(t, 0x11, 0);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            Scissortail_SetAction(t, 5, 6);
            t->unkC2B = 7;
            gEnemySets[t->set].hiddenStep = 7;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        } else {
            fade = t->timer1 * 0xFF / *(s16 *)t->unkC;
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = fade;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 0.0f);
}

/* Hides it with full health, then, once gEnemySetTimer has no entry for its set, puts it at its respawn point (number
   0xBB5) and starts the step of action 5 that point's kind asks for.
   File 1 only. */
void relocate_actor_to_room_slot(Thing *t) {
    ProbeView *v = (ProbeView *)t;
    RelocDescriptor *desc;
    s8 state;

    t->noFloor = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->hp = t->maxHp;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        v->unkD2F = 0;
        v->unkD2E = 0;
        break;
    case 1:
        if (gEnemySetTimer[t->set] == 0xFF) {
            desc = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(gOptions.room,
                                                                                      gOptions.roomVariant,
                                                                                              t->params[9]);
            if (desc != NULL) {
                t->pos[0] = desc->pos[0];
                t->pos[1] = desc->pos[1];
                t->pos[2] = desc->pos[2];
                t->rot[1] = desc->yaw;
                switch (desc->kind) {
                case 2:
                    Scissortail_SetAction(t, 5, 7);
                    break;
                case 4:
                    Scissortail_SetAction(t, 5, 8);
                    break;
                default:
                    t->act[2]++;
                    break;
                }
                if (t->act[0] == 5) {
                    state = t->act[1] + 1;
                    t->unkC2B = state;
                    gEnemySets[t->set].hiddenStep = state;
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                }
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        break;
    }
}

/* Picks the next action from what it can do to its target: come closer, wait near it or attack, at random for some of
   the answers. Returns the answer, 0 with no target.
   File 1 only. */
s32 choose_state_from_response(Thing *t) {
    DrawObjFull *target = t->target;
    s32 code;

    if (target == NULL) {
        return 0;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x2AA8, 0x19,
                                                                                        ((DrawObjFull *)t)->walkScale);
    switch (code) {
    case 1:
        t->act[0] = 1;
        if ((random_number(1) & 0xF) < 0xA) {
            t->act[1] = 6;
        } else {
            t->act[1] = 7;
        }
        break;
    case 2:
        t->act[0] = 1;
        t->act[1] = 9;
        break;
    case 3:
        if ((random_number(1) & 0xF) < 0xA && !(target->status & 0x02000000) && t->prevAct[0] != 2) {
            Scissortail_ChooseTargetAction(t);
        } else if (t->targetDist <= t->chaseRange) {
            t->act[0] = 1;
            t->act[1] = 5;
        } else {
            t->act[0] = 1;
            t->act[1] = 4;
        }
        break;
    case 4:
        Scissortail_ChooseTargetAction(t);
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 4;
        break;
    }
    return code;
}

/* On the floor with byte 0xC38 set, one that is ours to run sometimes starts action 1, step 0xD: 4, 8, 20 or 80 times
   in 100, more often the less health it has left. Otherwise it picks what to do about its target.
   File 1 only. */
void flinch_when_wounded(Thing *t) {
    f32 ratio;
    u16 chance;

    if (gGame.playerNo == get_first_room_owner(t->scenario) && t->pickup != 0 && t->posture == 0) {
        ratio = (f32)t->hp / (f32)t->maxHp;
        if (ratio >= D_00239D80) {
            chance = 4;
        } else if (ratio >= D_00239D14) {
            chance = 8;
        } else if (ratio >= D_00239D7C) {
            chance = 0x14;
        } else {
            chance = 0x50;
        }
        if ((random_number(1) % 100) < chance) {
            Scissortail_SetAction(t, 1, 0xD);
            if (t->motion == 0x1E || t->motion == 0x1F) {
                t->act[2] = 2;
            }
            return;
        }
    }
    select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
}
#endif

/* Picks act[3], the variant of the current action and step: at random for most, by which side its target is on for
   action 1 step 9, by the distance to its target for action 2 step 1, and by its motion when hurt.
   File 2 has no action 1 step 9.
   Both games. */
void select_variant_for_step(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            t->act[3] = random_number(1) % 3;
            break;
        case 3:
            t->act[3] = random_number(1) & 1;
            break;
        case 4:
            t->act[3] = random_number(1) % 3;
            break;
        case 5:
            /* match: motions 3 and 4 as one range; three plain tests, or 3 to 5, compile another way. */
            if ((u32)(t->motion - 3) <= 1 || t->motion == 5) {
                t->act[3] = random_number(1) % 3;
            }
            break;
#ifndef VERSION_F2
        case 9: /* File 2 has no action 1 step 9 */
            if (t->targetAngle > 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
#endif
        }
    } else if (t->act[0] == 2) {
        if (t->act[1] == 1) {
            if (t->targetDist > 300.0f) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
        }
    } else if (t->act[0] == 3 && t->act[1] == 0) {
        if (t->motion >= 3 && t->motion < 6) {
            t->act[3] = (random_number(1) & 1) + 2;
        } else {
            t->act[3] = random_number(1) & 1;
        }
    } else if (t->act[0] == 4 && t->act[1] == 3) {
        t->act[3] = random_number(1) & 7;
    }
}

#ifdef VERSION_F1
/* Looks for a wall a quarter turn to one side of yaw. When there is one it starts step 8 of action 1 (from steps 4 to
   8) or step 3, turning to the other side, and returns 1.
   File 1 only. */
s32 probe_sideways_and_turn(Thing *t, s16 yaw, s8 side) {
    s32 kind;
    Vec3 dir = D_006DE7B0;
    f32 hit[3];
    f32 normal[3];
    s32 angle;

    Vec3_Scale(&dir.x, &dir.x, t->scale[2]);
    if (side == 0) {
        angle = (s16)((s16)yaw + 0x4000);
    } else {
        angle = (s16)((s16)yaw - 0x4000);
    }
    /* match: the angle is narrowed to 16 bits here as well, both signed and unsigned. */
    flvecRotY(&dir.x, kTwoPi * (f32)(s32)(u16)(s16)angle / 65536.0f);
    func_003404F0(&dir.x, &dir.x, t->pos);
    if (Grid_ShortenSegment(t->pos, &dir.x, hit,
                                                                                               normal, 0x20FFFF, 0,
                                                                                          &kind) != 0) {
        if (t->act[1] >= 4 && t->act[1] < 9) {
            Scissortail_SetAction(t, 1, 8);
        } else {
            Scissortail_SetAction(t, 1, 3);
            t->act[3] = side ^ 1;
        }
        return 1;
    }
    return 0;
}
#endif

/* Probes a sideways segment on the scissortail's surface; when the probe drops below its floor height or misses a
   supporting surface, starts a turn or retreat step and returns 1.
   Both games. */
s32 Scissortail_CanStepSideways(ScissortailSurfaceView *t, s16 yaw, s8 side, f32 *normal) {
    s32 kind;
    Vec3 dir = D_006DE7C0;
    Vec3 end;
    Vec3 hit;
    Vec3 nrm;
    f32 m[16];
    s16 turn;

    Vec3_Scale(&dir.x, &dir.x, t->scaleZ);
    switch (side) {
    case 0:
        turn = yaw + 0x4000;
        break;
    case 1:
        turn = yaw - 0x4000;
        break;
    case 2:
        turn = yaw + 0x4000;
        break;
    case 3:
        turn = yaw - 0x4000;
        break;
    }
    flvecRotY(&dir.x, VER_LABEL(kTwoPi, D_00239D30) * (f32)(turn & 0xFFFF) / 65536.0f);
    flQuatCnv(t->tilt, m);
    flvecApplyMat33_2(&dir.x, m);
    func_003404F0(&dir.x, &dir.x, t->e.pos);
    if (dir.y < t->floorY2) {
        if (t->e.act[1] >= 4 && t->e.act[1] < 8) {
            Scissortail_SetAction((Thing *)t, 1, 8);
        } else {
            Scissortail_SetAction((Thing *)t, 1, 3);
            t->e.act[3] = (side & 1) ^ 1;
        }
        return 1;
    }
    if (side < 2) {
        dir.x += t->normal[0] * (150.0f * t->scaleX);
        dir.z += t->normal[2] * (150.0f * t->scaleZ);
        end = dir;
        end.x -= normal[0] * (150.0f * t->scaleX);
        end.z -= normal[2] * (150.0f * t->scaleZ);
    } else {
        dir.x -= t->normal[0] * (150.0f * t->scaleX);
        dir.z -= t->normal[2] * (150.0f * t->scaleZ);
        end = dir;
        dir.x += normal[0] * (150.0f * t->scaleX);
        dir.z += normal[2] * (150.0f * t->scaleZ);
    }
    if (Grid_ShortenSegment(&dir.x, &end.x, &hit.x, &nrm.x, -1, 0, &kind) != 1) {
        if (t->e.act[1] >= 4 && t->e.act[1] < 8) {
            Scissortail_SetAction((Thing *)t, 1, 8);
        } else {
            Scissortail_SetAction((Thing *)t, 1, 3);
            t->e.act[3] = (side & 1) ^ 1;
        }
        return 1;
    }
    return 0;
}

#ifdef VERSION_F1
/* When it has reached a probe point, starts action 1 at step 0x12 (within 100 of the point) or 0x11 and returns 1.
   File 1 only. */
s32 enter_probe_state_by_distance(Thing *t) {
    ProbeView *v = (ProbeView *)t;
    f32 dx;
    f32 dz;
    u8 idx;

    /* match: idx * 4 + idx * 2 (a probe point is six floats); idx * 6 and an array of structs multiply another way. */
    if (v->unkD2F != 0) {
        idx = v->unkD2E;
        dx = D_006DE6C0[idx * 4 + idx * 2] - t->pos[0];
        dz = D_006DE6C8[idx * 4 + idx * 2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) < 100.0f) {
            Scissortail_SetAction(t, 1, 0x12);
        } else {
            Scissortail_SetAction(t, 1, 0x11);
        }
        return 1;
    }
    return 0;
}

/* Character o uses an item. Counts the use for our own player's results; a use with result 0 only sounds, and result 2
   uses the held item up, which empties the hand. Returns the result.
   File 1 only. */
s32 apply_item_use_result(DrawObjFull *o, s32 item) {
    s32 result;
    u8 *held = &o->handItem;

    if ((u8)item == 0) {
        return 0;
    }
    result = func_00581A00(item, o);
    if (is_locally_controlled_actor(o) == 1 && result != 0) {
        D_00389695[0] = 1;
        if (gWeapons[(u16)o->weaponKind].flags & 0x10) {
            D_0038965C[0]++;
        }
    }
    switch ((s8)result) {
    case 0:
        request_actor_sound_or_class1_remap(o, 1);
        break;
    case 1:
        break;
    case 2:
        Char_TakeOutItem(o, *held);
        *held = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        Char_TidyItems(o);
        break;
    case 3:
        break;
    }
    return result;
}
#endif

#ifdef VERSION_F1
typedef struct Knock Knock;
extern void (*gHitEffects[])(Thing *, s32);
extern u8 D_0023ACB0[8];
void *Enemy_FindAttacker(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);

/* Answers a hit on the scissortail: notes the attacker, plays the hit effect and sound and applies the damage (a kill
   or a knockdown marks its enemy set). By its action it then starts a hurt (action 3) or a knockback. Returns 0 when a
   grab hit does nothing, 1 when it starts a new action and 2 when it starts a knockback.
   File 1 only. */
s32 Scissortail_TakeHit(Thing *t) {
    Thing *src;
    s8 resp;

    src = Enemy_FindAttacker(t);
    t->partner = src;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        src->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 0x24);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)src);
    }
    resp = Enemy_ApplyHitDamage(t, src, 1000);
    if (resp == 1) {
        gEnemySetsDead[t->set * 0x60] = 1;
    } else if (resp == 2) {
        gEnemySetsDead[t->set * 0x60] = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == 2) {
        t->contactFlags |= 1;
        if (t->act[1] == 3) {
            if (t->act[2] < 5) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                if (t->hitStrength == 0) {
                    return 0;
                }
                t->act[0] = 3;
                t->act[1] = 5;
            } else {
                Knockback_StartRandomPair(D_0023ACB0, (Knock *)t->unkCD8);
                return 2;
            }
        } else if ((t->act[1] == 1 || t->act[1] == 2) && !(t->pos[1] <= FIELD(t, f32, ENM(0xD28)))) {
            t->act[0] = 3;
            t->act[1] = 4;
        } else if (resp != 0) {
            t->act[0] = 3;
            t->act[1] = FIELD(t, u8, ENM(0xBA3)) + 2;
        } else {
            t->act[0] = 3;
            t->act[1] = 0;
        }
    } else if (t->act[0] == 3) {
        if (resp != 0 && (t->act[1] == 0 || t->act[1] == 1)) {
            t->act[0] = 3;
            t->act[1] = FIELD(t, u8, ENM(0xBA3)) + 2;
        } else {
            Knockback_StartRandomPair(D_0023ACB0, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (t->act[0] == 4) {
        if (resp == 1 && t->act[1] == 1) {
            t->act[0] = 3;
            t->act[1] = FIELD(t, u8, ENM(0xBA3)) + 2;
        } else {
            Knockback_StartRandomPair(D_0023ACB0, (Knock *)t->unkCD8);
            return 2;
        }
    } else {
        if (t->act[1] == 5) {
            memset(t->interest, 0, 0x28);
        }
        if (t->act[0] == 1 && t->act[1] == 0xF) {
            Knockback_StartRandomPair(D_0023ACB0, (Knock *)t->unkCD8);
            return 2;
        }
        if (resp != 0) {
            t->act[0] = 3;
            t->act[1] = FIELD(t, u8, ENM(0xBA3)) + 2;
        } else {
            t->act[0] = 3;
            switch (t->hitStrength) {
            case 0:
                t->act[1] = 0;
                break;
            case 1:
                t->act[1] = 1;
                break;
            case 2:
                t->act[1] = FIELD(t, u8, ENM(0xBA3)) + 2;
                break;
            }
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif


#ifdef VERSION_F1
f32 flvecCalcLength(const void *lpvec);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
s16 S16_ClampAbs(s16 v, s16 limit);
typedef struct {
    u8 pad0[0xBC];
    f32 speed;
    f32 vel[3];
} MoveView;

/* Turns the scissortail away from a wall or a drop ahead of it: probes a segment ahead along its velocity (and a
   parallel one set off by its side vector) and, on a wall contact, turns toward the point pushed off the wall by its
   turning speed.
   File 1 only. */
void Scissortail_TurnFromWallAhead(Thing *t) {
    MoveView *m = (MoveView *)t;
    s32 kind;
    f32 dir[3];
    f32 hit[3];
    f32 nrm[3];
    f32 a[3];
    f32 b[3];
    f32 len;
    f32 d;
    f32 reach; /* match: the 20 held in a local, as the original multiplies by it in that order */
    s16 turned;
    s16 ang;

    turned = 0;
    if (t->hasGoal == 1) {
        return;
    }
    if (t->unkC37 != 0) {
        return;
    }
    len = flvecCalcLength(m->vel);
    if (len <= 0.0f) {
        return;
    }
    d = 2.0f * (101.0f * m->speed);
    Vec3_Scale(dir, m->vel, d / len);
    func_003404F0(dir, dir, t->pos);
    reach = 20.0f;
    a[0] = t->pos[0] - FIELD(t, f32, ENM(0xD00)) * reach;
    a[1] = t->pos[1];
    a[2] = t->pos[2] - FIELD(t, f32, ENM(0xD08)) * reach;
    b[0] = dir[0] - FIELD(t, f32, ENM(0xD00)) * reach;
    b[1] = dir[1];
    b[2] = dir[2] - FIELD(t, f32, ENM(0xD08)) * reach;
    if (t->unkBA3 == 1 && dir[1] < FIELD(t, f32, ENM(0xD28))) {
        turned = 1;
        *(Vec3 *)dir = *(Vec3 *)t->pos;
        dir[1] -= d;
    } else if (Grid_ShortenSegment(
                   t->pos, dir, hit, nrm, -1, 0, &kind) != 0 &&
               (kind & 1) && (kind & 0x100000)) {
        Vec3_Scale(dir, nrm, -d);
        func_003404F0(dir, dir, t->pos);
        turned = 1;
    } else if (Grid_ShortenSegment(
                   b, a, hit, nrm, -1, 0, &kind) != 0 &&
               (kind & 1) && (kind & 0x100000)) {
        Vec3_Scale(dir, nrm, d);
        func_003404F0(dir, dir, t->pos);
        turned = 1;
    }
    if (turned) {
        ang = heading_to_target_aligned(t, dir) - t->rot[1];
        if (ang >= -0x1000 && ang <= 0x1000) {
            t->rot[1] += S16_ClampAbs(ang, t->turnSpeed);
        } else if (ang > -0x4000 && ang < -0x1000) {
            t->rot[1] += S16_ClampAbs(ang + 0x2000, t->turnSpeed);
        } else if (ang > 0x1000 && ang < 0x4000) {
            t->rot[1] += S16_ClampAbs(ang - 0x2000, t->turnSpeed);
        }
    }
}
#endif

#ifdef VERSION_F1
extern f32 D_00239E24;
extern f32 D_00239E28;
s16 func_346C50(f32 *a, f32 *b);

/* On a wall contact ahead, starts climbing onto the wall: turns toward the wall's face (or an eighth turn to either
   side of it when the side probe is clear), sets it just off the contact point and starts action 1, step 0xF.
   File 1 only. */
void Scissortail_StepOntoWall(Thing *t) {
    MoveView *m = (MoveView *)t;
    s32 kind;
    Vec3 hit;
    Vec3 nrm;
    Vec3 end;
    Vec3 step;
    Vec3 zero = {0};
    Vec3 dir;
    f32 len;
    f32 d;
    s16 yaw;
    s16 ang;
    s8 n;

    if (t->hasGoal == 1) {
        return;
    }
    if (t->unkC37 != 0) {
        return;
    }
    len = flvecCalcLength(m->vel);
    if (len <= 0.0f) {
        return;
    }
    d = 101.0f * m->speed;
    Vec3_Scale(&step.x, m->vel, d / len);
    func_003404F0(&end.x, &step.x, t->pos);
    if (Grid_ShortenSegment(
            t->pos, &end.x, &hit.x, &nrm.x, -1, 0, &kind) == 0) {
        return;
    }
    if (!(kind & 1)) {
        return;
    }
    if (!(kind & 0x100000)) {
        return;
    }
    yaw = func_346C50(&nrm.x, &zero.x);
    ang = yaw - t->rot[1];
    dir = nrm;
    if (ang >= -0x1000 && ang <= 0x1000) {
        t->rot[1] = yaw;
        n = 0;
        t->pos[0] = hit.x + dir.x * d;
        t->pos[1] = hit.y + dir.y * d;
        t->pos[2] = hit.z + dir.z * d;
    } else if (ang > -0x3000 && ang < -0x1000) {
        if (probe_sideways_and_turn(t, yaw, 0)) {
            return;
        }
        t->rot[1] = yaw + 0x2000;
        flvecRotY(&dir.x, D_00239E24);
        n = 10;
        t->pos[0] = hit.x + dir.x * d;
        t->pos[1] = hit.y + dir.y * d;
        t->pos[2] = hit.z + dir.z * d;
    } else if (ang > 0x1000 && ang < 0x3000) {
        if (probe_sideways_and_turn(t, yaw, 1)) {
            return;
        }
        t->rot[1] = yaw - 0x2000;
        flvecRotY(&dir.x, D_00239E28);
        n = 20;
        t->pos[0] = hit.x + dir.x * d;
        t->pos[1] = hit.y + dir.y * d;
        t->pos[2] = hit.z + dir.z * d;
    } else {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    FIELD(t, s16, ENM(0xD2C)) = FIELD(t, s16, 0x520);
    t->act[3] = t->act[1];
    t->act[1] = 0xF;
    t->act[2] = n + 2;
    FIELD(t, u16, 0x54A) |= 1;
    Scissortail_BuildMatrixAndMove(t);
    FIELD(t, u8, ENM(0xC36)) = 7;
    FIELD(t, Vec3, ENM(0xD0C)) = hit;
    FIELD(t, Vec3, ENM(0xD00)) = nrm;
}

typedef struct {
    u8 pad0[0x1C0];
    f32 mtx1C0[16];     /* 0x1C0 */
    f32 pos200[3];      /* 0x200 */
} WeaponBoneObj;

typedef struct {
    WeaponBoneObj *bone;
    u8 pad4[0x3C - 0x04];
} HeldBoneSlot3C;

extern HeldBoneSlot3C D_003967EC[];
extern f32 D_00239E94;
extern f32 D_00239CDC;
extern f32 D_006E6D30[][8];

void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 n);
void construct_positioned_dual_pool_transient(DrawObjFull *o, f32 *pos);
void Effect_SpawnContactStyle(DrawObjFull *o, f32 *m, f32 *pos, u8 style);
void Effect_StartLocalFlight(DrawObjFull *o, f32 *m, s32 style);
void Weapon_SelectMotionSet(DrawObjFull *o, s32 a);
void Shot_Fire(DrawObjFull *o, f32 *m, f32 *pos, u8 slot);
void func_0062CF10(DrawObjFull *o, u8 slot);

/* Fires the character's held firearm from its bone matrix: applies muzzle offset and per-character spread, spawns the
   shot, muzzle flash, shell ejection, sound and controller vibration, and selects motion set 0.
   File 1 only. */
void func_0062CF10(DrawObjFull *o, u8 slot) {
    f32 shotPos[3];
    f32 muzzle[3];
    f32 spread[3] = {0};
    Mat44 m2;
    Mat44 m1;
    WeaponBoneObj *bone;

    if (!(gWeapons[(u16)o->weaponKind].flags & 0x10)) {
        return;
    }
    bone = D_003967EC[slot].bone;
    if (bone == NULL) {
        return;
    }
    request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 5);
    flvecApplyMat33(muzzle, gWeapons[(u16)o->weaponKind].muzzleOfs, bone->mtx1C0);
    ((Vec3 *)muzzle)->x += bone->pos200[0];
    ((Vec3 *)muzzle)->y += bone->pos200[1];
    ((Vec3 *)muzzle)->z += bone->pos200[2];
    flmatInit((f32 *)&m1);
    flmatRotY33((f32 *)&m1, D_00239E94);
    flmatRotX33((f32 *)&m1, D_00239CDC);
    flmatMul33_2((f32 *)&m1, bone->mtx1C0);
    flmatInit((f32 *)&m2);
    flmatCopy((f32 *)&m2, (f32 *)&m1);
    shotPos[0] = muzzle[0];
    shotPos[1] = muzzle[1];
    shotPos[2] = muzzle[2];
    if (o->act[0] == 5) {
        if ((u16)o->weaponKind != 0 && (gWeapons[(u16)o->weaponKind].flags & 0x800)) {
            request_actor_sound_or_class1_remap(o, 0);
            if (!(gWeapons[(u16)o->weaponKind].flags & 0x20000)) {
                construct_positioned_dual_pool_transient(o, bone->pos200);
                Effect_SpawnContactStyle(o, (f32 *)&m1, muzzle, gWeapons[(u16)o->weaponKind].unk7);
                Effect_StartLocalFlight(o, bone->mtx1C0, (u16)o->weaponKind - 1);
            }
            Weapon_SelectMotionSet(o, 0);
        }
    } else {
        spread[2] = D_006E6D30[gWeapons[(u16)o->weaponKind].unk5][o->character];
        flvecApplyMat33_2(spread, (f32 *)&m2);
        ((Vec3 *)shotPos)->x += ((Vec3 *)spread)->x;
        ((Vec3 *)shotPos)->y += ((Vec3 *)spread)->y;
        ((Vec3 *)shotPos)->z += ((Vec3 *)spread)->z;
        Shot_Fire(o, (f32 *)&m2, shotPos, slot);
        request_actor_sound_or_class1_remap(o, 0);
        if (!(gWeapons[(u16)o->weaponKind].flags & 0x20000)) {
            construct_positioned_dual_pool_transient(o, bone->pos200);
            if ((u16)o->weaponKind != 12) {
                Effect_StartLocalFlight(o, bone->mtx1C0, (u16)o->weaponKind - 1);
            }
            if (o->act[0] == 2 && (o->act[1] == 2 || o->act[1] == 12) && o->act[3] == 0) {
                Effect_SpawnContactStyle(o, (f32 *)&m1, muzzle, gWeapons[(u16)o->weaponKind].unk7);
            }
        }
        Weapon_SelectMotionSet(o, 0);
    }
}
#endif

#ifndef VERSION_F2
f32 D_006DE6C0[12] = {
    7500.0f, 0.0f, 13964.0f, 8100.0f, 0.0f, 14064.0f, 9700.0f, 0.0f, 13964.0f, 10300.0f, 0.0f, 14064.0f,
};

u32 D_006DE7F0[16] = {
    0x00320000U, 0xFFFFFF02U, 0x00000000U, 0x41200000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006DE830[16] = {
    0x00280000U, 0xFFFFFF02U, 0x00000000U, 0x41200000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006DE870[14] = {
    0x00500000U, 0xFFFFFF02U, 0x00000000U, 0x41200000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

void *D_006DE8A8[2] = {
    D_006DE7F0, D_006DE830,
};

void *D_006DE8B0[1] = {
    D_006DE870,
};

u32 D_006DE8C0[20] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x41F00000U, 0x00000019U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42200000U, 0x00000003U, 0x00000000U, 0x00000000U, 0xC1200000U, 0x42200000U, 0x00000024U, 0x00000000U,
    0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U,
};

u32 D_006DE910[20] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x42480000U, 0x00000019U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42700000U, 0x00000003U, 0x00000000U, 0x00000000U, 0xC1200000U, 0x42700000U, 0x00000024U, 0x00000000U,
    0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U,
};

void *D_006DE960[2] = {
    D_006DE8C0, D_006DE8C0,
};

f32 D_006E6D30[13][8] = {
    [2] = { -35.0f, -40.0f, -30.0f, -30.0f, -55.0f, -40.0f, -30.0f, -40.0f },
    [3] = { -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f },
#ifdef VERSION_F2
    [7] = { -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f },
#endif
    [8] = { -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f },
#ifdef VERSION_F2
    [10] = { -36.0f, -36.0f, -36.0f, -36.0f, -36.0f, -38.0f, -38.0f, -38.0f },
#else
    [9] = { -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f },
#endif
    [11] = { 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f },
};
#endif

#ifndef VERSION_F2
#undef D_006DE9A8
u32 D_006DE9A8 = (u32)&D_006DE980;
#endif

#ifndef VERSION_F2
#undef D_006DE9AC
u32 D_006DE9AC = (u32)&D_006DE990;
#endif
