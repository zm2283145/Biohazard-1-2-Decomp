// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > held_at_bone_f2.c */
#include "common.h"
/* Character action 5 steps while held by an enemy. */

#include "held_grabbed.h"

#ifdef VERSION_F2

/* BOTH GAMES | include > held_at_bone.h */


#ifdef VERSION_F2
/* The bone of an enemy that a held character hangs from. */
#define HOLD_BONE 20
/* Whether the character's motion has come to frame 21. */
#define IS_AT_RISING_FRAME(o) (!((o)->motionTracks[0].frame < 21.0f))
#else
/* The bone of an enemy that a held character hangs from. */
#define HOLD_BONE gHoldBone
#define IS_AT_RISING_FRAME(o) animation_event_crosses_frame_candidate_00543460(o, 0, 21.0f, 1.0f)
#endif

/* The character's motions, four for each motion group: held from near and from afar, let go, getting up. */

#endif

MotRef gHeldAtBoneMotions[8] = {
    { { 0x60, 0, 4, 4 } }, { { 0x60, 0, 1, 1 } },
    { { 0x60, 0, 2, 2 } }, { { 0x60, 0, 3, 3 } },
    { { 0x60, 0, 54, 54 } }, { { 0x60, 0, 51, 51 } },
    { { 0x60, 0, 52, 52 } }, { { 0x60, 0, 53, 53 } },
};

/* Action 5, step 4: the character is drawn under bone HOLD_BONE of the enemy over a few frames, blending in by how far
   it was, and hurt there; when the enemy says so or is hurt it is let go, gets up, or lies down and dies.
   File 2 only. */
void Char_HeldAtBoneF2(DrawObjFull *o) {
    Vec3 to;
    Vec3 dir;
    Enemy *by = NULL;
    DrawObjFull *who;
    f32 near;
    u8 step = o->act[2];

    o->moveFlags |= VER(0xC, 8);
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (by->targetIndex != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (!Enemy_HasActionTwoFlag(by) && o->act[2] < 5) {
            o->act[2] = 5;
        }
        if (o->grabSignal == GRAB_ENEMY_HURT && o->act[2] == 4 &&
            !(o->motionTracks[0].frame < o->motionTracks[0].unk8)) {
            o->act[2] = 5;
        }
    }
    if (o->act[2] != step) {
        serialize_actor_state_message_candidate(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xB0;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        who = Char_Get(o->hitterType, o->hitterIndex);
        if (who == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = who;
        o->grabPartner = who->character;
        who->grabHeld = 1;
        who->grabSignal = GRAB_CAUGHT;
        who->grabPartner = o->kind;
        who->unkB24 = o;
        who->grabKind = 5;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        o->timer2 = 0;
        or_primary_animation_track_flags_82(o);
        dir.x = by->pos[0] - o->pos[0];
        dir.y = by->pos[1] - o->pos[1];
        dir.z = by->pos[2] - o->pos[2];
        ((f32 *)&dir)[1] = 0.0f;   /* match: through the array: keeps the vector in place */
        near = flAbs(flvecCalcLength((f32 *)&dir)) / 150.0f;
        near = near > 1.0f ? 1.0f : near;
        flvecNormalize((f32 *)&dir);
        Char_BlendTwoMotions(o, &D_0071E7A0[(u8)o->motionGroup * 4],
                             &D_0071E7A0[(u8)o->motionGroup * 4 + 1], 1.0f - near);
        to.x = ACTOR_BONES(by)[HOLD_BONE]->world[3][0];
        to.z = ACTOR_BONES(by)[HOLD_BONE]->world[3][2];
        to.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, (f32 *)&to, 1.0f, 2.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        o->act[2]++;
        advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(
            o, 1.0f, o->motionTracks[0].weight);
        to.x = ACTOR_BONES(by)[HOLD_BONE]->world[3][0];
        to.z = ACTOR_BONES(by)[HOLD_BONE]->world[3][2];
        to.y = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, (f32 *)&to, 1.0f, 2.0f);
        VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x10);
#ifdef VERSION_F2
        request_class0_actor_sound(o, 24);
#endif
        break;
    case 4:
        if ((u8)advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(
                o, 1.0f, o->motionTracks[0].weight) == 2) {
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x11);
#ifdef VERSION_F2
            request_class0_actor_sound(o, 24);
#endif
        }
        o->pos[0] = ACTOR_BONES(by)[HOLD_BONE]->world[3][0];
        o->pos[2] = ACTOR_BONES(by)[HOLD_BONE]->world[3][2];
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        by->grabAnswer = GRAB_ESCAPED;
        or_primary_animation_track_flags_82(o);
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E7A0[(u8)o->motionGroup * 4 + 2]);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 8;
            return;
        }
        if (o->hp > 1 && IS_AT_RISING_FRAME(o)) {
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E7A0[(u8)o->motionGroup * 4 + 3]);
        }
        return;
    case 7:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++;
        set_head_node_height_by_mode(o, 0);
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            #ifdef VERSION_F2
        o->status &= ~0x100000;
#else
        o->status &= ~0x40000;
#endif
            if (o->type == 1) {
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
            } else {
                Char_PickEndAction(o, 10);
            }
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        break;
    }
}


