// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > fall_and_collapse_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters who fall or die: over an edge, from a blow, or because their health or the virus ends it. */

#include "common.h"
#include "enums/condition.h"
#include "fall_and_collapse_steps_f2.h"
#include "enums/actor_type.h"

MotRef D_00718FF0[6] = {
    {{144, 0, 1, 1}}, {{144, 0, 3, 3}}, {{144, 0, 2, 2}}, {{144, 0, 51, 51}}, {{144, 0, 53, 53}}, {{144, 0, 52, 52}},
};

Vec3 D_00719130 = {
    -72.0f,
    -200.0f,
    0.0f,
};

MotRef D_0071DD50[2] = {
    {{16, 0, 930, 930}},
    {{0, 0, 0, 0}},
};

/* Falls: into water, to the floor or into a pit, and gets up, swims or is gone there.
   Runs when func_0059CC00 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Actor_StepFall(DrawObjFull *o) {
    u8 floor = 0;

    o->moveFlags |= 0x1E;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31;
        o->startingMotion = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[2]++;
        stop_root(o);
        if (o->inWater) {
            Vec3 spot = D_00719130;
            flvecRotY(&spot, kGpTwoPi * (s32)(u16)o->rot[1] / 65536.0f);
            spot.x += o->pos[0];
            spot.y += o->pos[1];
            spot.z += o->pos[2];
            Coll_GetFloorHeight((f32 *)&spot, &floor, 0x81);
            o->act[3] = floor != 0x81;
            o->act[2] = 10;
        } else {
            Vec3 spot = *(Vec3 *)o->pos;
            spot.y -= 200.0f;
            Coll_GetFloorHeight((f32 *)&spot, &floor, 0xFF);
            if (floor != 0xFF) {
                o->act[2] = 20;
            } else {
                o->act[2] = 30;
            }
        }
        request_random_actor_sound_variant(o);
        Effect_RecordHeight(o);
        or_primary_animation_track_flags_82(o);
        switch (o->act[2]) {
        case 10:
            Char_StartMotionRef(o, 0.0f, 0.0f, D_0071DD48);
            break;
        case 20:
            Char_StartMotionRef(o, 0.0f, 0.0f, D_0071DD50);
            break;
        case 30:
            Char_StartMotionRef(o, 0.0f, 0.0f, D_0071DD48);
            request_class0_actor_sound(o, 5);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 10:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            o->act[2]++;
        }
        if (o->act[3] != 0) {
            o->rootMove[0] = 0.0f;
        }
        break;
    case 11:
        o->act[2]++;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = -18.0f / (gOptions.halfRate ? 1 : 2);
        o->rootMove[2] = 0.0f;
        break;
    case 12:
        o->rootMove[1] += -5.0f / (gOptions.halfRate ? 1 : 2);
        if (o->pos[1] + o->rootMove[1] <= o->waterY) {
            stop_root(o);
            o->pos[1] = o->waterY;
            o->act[2]++;
            Actor_PlayKindSound(o, 2, 0);
        }
        break;
    case 13:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1019, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        Eff_SpawnWaterSplash(o, 1);
        break;
    case 14:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            o->act[2]++;
        }
        break;
    case 15:
        start_step(o, 1, 0x4A);
        serialize_actor_state_message_candidate(o, 1);
        break;
    case 20:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2]++;
        }
        break;
    case 21:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1042, 2.0f, 0.0f);
        spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        o->moveFlags &= ~2;
        break;
    case 22:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        o->moveFlags &= ~2;
        break;
    case 23:
        Char_KnockDownF2(o, 0);
        o->moveFlags &= ~2;
        break;
    case 30:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            FlBone *root;
            o->act[2]++;
            o->timer0 = gOptions.halfRate ? 60 : 120;
            o->accel[0] = 0.0f;
            o->accel[1] = -8.0f / (gOptions.halfRate ? 1 : 2);
            o->accel[2] = 0.0f;
            root = (FlBone *)o->model->unk828;
            root->local[3][0] += o->accel[0];
            root->local[3][1] += o->accel[1];
            root->local[3][2] += o->accel[2];
            o->accel[1] += -2.0f / (gOptions.halfRate ? 1 : 2);
        }
        break;
    case 31:
        if (--o->timer0 != 0) {
            FlBone *root = (FlBone *)o->model->unk828;
            root->local[3][0] += o->accel[0];
            root->local[3][1] += o->accel[1];
            root->local[3][2] += o->accel[2];
            o->accel[1] += -2.0f / (gOptions.halfRate ? 1 : 2);
        } else {
            stop_root(o);
            o->status |= 0x140;
            o->hp = 0;
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            start_step(o, 4, 5);
            o->status |= 0x400000;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    }
}

/* Action 4, step 4: turns to whoever hit it, staggers and dies; a blow from behind only knocks it down.
   Runs when func_0059CC00 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_DieFromBlowAhead(DrawObjFull *o) {
    o->moveFlags |= 8;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0: {
        DrawObjFull *who;
        s16 back;
        s16 yaw;
        s16 row;

        o->act[2]++;
        o->motionKind = 0x90;
        o->startingMotion = 1;
        Char_SaveStart(o);
        who = Char_Get(o->hitterType, o->hitterIndex);
        if (who == NULL) {
            stand_again(o, 10.0f);
            break;
        }
        back = !(o->unk14C & 0x80);
        yaw = func_00346C50(o->pos, who->pos);
        if (flAbs((s16)(yaw - o->rot[1])) < 16384.0f) {
            row = (s16)(back ? 0 : 1) + 1 + (u8)o->motionGroup * 3;
            o->rot[1] = yaw;
        } else {
            o->hitStrength = 2;
            o->unk14C = 0;
            start_step(o, 3, 0);
            serialize_actor_state_message_candidate(o, 1);
            o->noHitTimer = 0xFF;
            break;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_00718FF0[row]);
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        break;
    }
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        o->moveFlags |= 0x10;
        o->noHitTimer = 0xFF;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_00718FF0[(u8)o->motionGroup * 3]);
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        break;
    case 3:
        o->moveFlags |= 0x10;
        o->noHitTimer = 0xFF;
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        Char_StartMotionRef(o, o->motionTracks[0].endFrame, 10.0f, &D_00718FF0[(u8)o->motionGroup * 3]);
        o->moveFlags |= 0x10;
        o->status |= 0x140;
        o->hp = 0;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        start_step(o, 4, 4);
        serialize_actor_state_message_candidate(o, 1);
        stop_root(o);
        o->noHitTimer = 0xFF;
        break;
    }
}

/* Goes down with no health left and lies there. A partner is dead at once; a player lies until the virus makes an end
   of it, or until it is finished off.
   Runs when Char_RunDeathAction calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepCollapse(DrawObjFull *o) {
    u8 condition = o->condition;

    if (o->status & 8) {
        condition = 3;
    }
    o->moveFlags |= 0x18;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->motionKind = 0xA0;
            o->startingMotion = 1;
            o->status |= 0x40;
            Char_SaveStart(o);
            set_head_node_height_by_mode(o, 0);
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 4);
            o->hp = 0;
        case 1:
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            if (o->status & 8) {
                o->act[3] = 0;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
            } else {
                switch (o->motion) {
                case 0x1043:
                    o->act[3] = 0;
                    Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                    break;
                case 0x1044:
                    o->act[3] = 1;
                    Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                    break;
                default:
                    o->act[3] = 0;
                    switch (condition) {
                    case CONDITION_FINE:
                    case CONDITION_CAUTION:
                        Char_StartMotion(o, 0x1024, 0.0f, 10.0f);
                        break;
                    case CONDITION_DANGER:
                        Char_StartMotion(o, 0x1025, 0.0f, 10.0f);
                        break;
                    case 3:
                        Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                        break;
                    }
                    break;
                }
            }
            o->actionFlags |= 1;
            o->tilt = 0.0f;
            o->tiltStep = 1.0f / (gOptions.halfRate ? o->motionTracks[0].endFrame / 2.0f : o->motionTracks[0].endFrame);
            break;
        case 2:
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                o->act[2] = 10;
            }
            break;
        case 10:
            o->act[2]++;
            o->motionKind = 0xA0;
            o->startingMotion = 1;
            Char_SaveStart(o);
            set_head_node_height_by_mode(o, 0);
            o->status |= 0x40;
            o->hp = 0;
            or_primary_animation_track_flags_82(o);
            if ((u16)((s16)func_00346C50(o->pos, ((BonesOfModel *)o->model)->bones[21]->m[3]) - o->rot[1] + 0x4000) <
                0x8000) {
                Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
                o->act[3] = 0;
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, 10.0f);
                o->act[3] = 1;
            }
            activate_actor_animation_track_banks(o);
            o->collapseWait = (u32)(1.0f + (1.0f - Player_GetVirusPercent() / 100.0f));
            if (o->type == ACTOR_TYPE_NPC) {
                o->status |= 0xC0;
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                start_step(o, 4, 1);
            }
            if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc) {
                o->status |= 0xC0;
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                start_step(o, 4, 1);
            }
            break;
        case 11:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            if (o->status & 0x210000) {
                o->status |= 0x140;
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                start_step(o, 4, 4);
                serialize_actor_state_message_candidate(o, 1);
            } else {
                if (o->virus >= gVirusMax[o->character]) {
                    o->collapseWait = 0;
                }
                if (o->collapseWait == 0) {
                    Char_EnterDownOrDead(o, o->act[3]);
                } else {
                    o->collapseWait--;
                }
            }
            break;
        }
    }
}
