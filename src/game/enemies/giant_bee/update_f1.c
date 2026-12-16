/* FILE 1 ONLY | game > enemies > giant bee > update_f1.c */
/* Per-frame update and room placement for the File 1 giant bee (type 6). */

#include "giant_bee.h"

/* Runs one frame of the giant bee: updates target tracking, answers pending hits, dispatches the current action,
   clamps wall and ceiling height limits, commits its matrix, and sends any changed action online. */
void GiantBee_Update(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    f32 y;

    bee->floorY = t->floorY;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(BeeRot4 *)t->prevRot = *(BeeRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->hitPending != 0 && GiantBee_TakeHit(t) != 0) {
        initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
    t->unkC29 = t->posture;
    t->unkC70 = *D_006F4C98[0]->src;
    t->unk1AC = t->unkC70;
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->enemyFlags &= ~0x108;
    D_006FC210[t->act[0]](t);
    if (t->unkC82 == 0) {
        transform_actor_6c_root_motion_by_alignment_and_apply_position_candidate(t);
    } else {
        memset(t->vel, 0, 0xC);
    }
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006FC1D8, bee->slots);
    if (t->posture != 0) {
        t->noFloor = 1;
    }
    if (t->act[0] == 1 && t->act[1] == 1 && t->act[2] != 0) {
        switch (t->posture) {
        case 0:
            enter_actor_6c_primary_seven_on_forward_surface_contact_candidate(t);
            break;
        case 1:
            resolve_actor_6c_aligned_surface_edges_or_restore_previous_position_candidate(t);
            break;
        case 2:
            enter_actor_6c_primary_seven_on_forward_surface_contact_candidate(t);
            break;
        }
    }
    if (t->posture == 2 && t->pos[1] > bee->ceilingY) {
        t->pos[1] = bee->ceilingY;
    }
    if (!(t->act[0] == 1 && (t->act[1] == 7 || t->act[1] == 6))) {
        if (t->posture == 1) {
            y = bee->floorY + 50.0f;
            if (t->pos[1] < y) {
                t->pos[1] = y;
            } else if (t->pos[1] > (y = bee->ceilingY - 50.0f)) {
                t->pos[1] = y;
            }
        }
        consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(t);
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}

/* Places the giant bee in the room: sets its collision sphere, floor and ceiling bounds, posture alignment on walls or
   ceilings, or dead/hidden state from its enemy set, and seeds its initial action timers. */
void GiantBee_Init(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    Vec3 drop;
    Vec3 zero = { 0.0f };
    u8 floorKind;
    s32 sub;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 0;
    t->enemyFlags |= 0x201;
    t->shadowDef = NULL;
    t->hitShape = D_0023B090[1];
    t->unkC70 = *D_006F4C98[0]->src;
    t->unk1AC = t->unkC70;
    t->enemyFlags |= 0x44;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    bee->unkCE8 = 0;
    bee->unkCFC = 0;
    if (D_003065AA[0] == 0) {
        bee->ceilingY = 400.0f;
    } else if (D_003065AA[0] == 0x29 && D_003065AA[1] == 0x46) {
        bee->ceilingY = 400.0f;
    } else if (D_003065AA[0] == 0x29 && D_003065AA[1] == 0x3F) {
        bee->ceilingY = 600.0f;
    } else {
        bee->ceilingY = D_0047092C[0];
    }
    Char_FindFloor((DrawObjFull *)t, t->pos, 0xFF);
    if (t->floorKind == 1) {
        t->floorY = Coll_GetFloorHeight(t->pos, &floorKind, 1);
    }
    bee->floorY = t->floorY;
    t->lookBone = 0x18;
    t->unk551 = 0x1D;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    bee->unkD5A = 1;
    t->posture = D_0071A030[t->set].posture;
    if (t->unk_4 == 1) {
        t->act[0] = 1;
        t->act[1] = 0xD;
        t->act[2] = 0;
        t->act[3] = 0;
        t->posture = 3;
        t->hp = D_0071A030[t->set].hp = t->maxHp;
        t->pos[1] = 400.0f + D_006FC1EC[0];
    } else if (t->hp <= 0) {
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 5;
        t->act[3] = 0;
        drop.x = 0.0f;
        drop.y = -1000.0f;
        drop.z = 0.0f;
        func_003404F0(&drop.x, &drop.x, t->pos);
        if (t->floorKind != 0xFF) {
            t->pos[1] = t->floorY;
        } else {
            t->pos[1] = -4000.0f;
        }
    } else if ((sub = t->unkC2B) != 0) {
        /* match: testing (sub = t->unkC2B) != 0 then indexing with (u8)sub keeps andi 0xFF in the delay slot. */
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, D_0023BFA0[(u8)sub], 0.0f);
        t->act[0] = 5;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        return;
    } else {
        if (t->posture == 1 || t->posture == 2) {
            if (find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate(t, (Vec3 *)bee->normal,
                                                                                        (Vec3 *)bee->point) != 0) {
                build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->posture);
                if (t->posture == 1) {
                    func_003404F0(t->pos, bee->point, bee->normal);
                    t->rot[1] = func_00346C50(bee->normal, &zero.x);
                }
                t->act[0] = 1;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->noFloor = 1;
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else {
                t->posture = 0;
            }
        } else {
            bee->normal[0] = 0.0f;
            bee->normal[1] = 1.0f;
            bee->normal[2] = 0.0f;
        }
        if (t->posture == 0) {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (t->posture == 3) {
            t->act[0] = 1;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
            t->noFloor = 1;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 48.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
    }
    initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
    t->tellOthers = 1;
}
