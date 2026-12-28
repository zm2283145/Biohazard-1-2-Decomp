// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > held_and_dragged_f2.c */
#include "common.h"
/* Character action 5 steps while held by an enemy. */

#include "held_grabbed.h"

#ifdef VERSION_F2

/* FILE 2 ONLY | include > held_and_dragged_f2.h */


/* The character's motions, three for each motion group: held, dying, let go. */

/* Where the character is held, and where it dies, from the enemy. */


#endif

MotRef gHeldAndDraggedMotions[6] = {
    { { 0x60, 0, 4, 4 } }, { { 0x60, 0, 5, 5 } },
    { { 0x60, 0, 6, 6 } }, { { 0x60, 0, 54, 54 } },
    { { 0x60, 0, 55, 55 } }, { { 0x60, 0, 56, 56 } },
};

Vec3 gHeldAndDraggedSpot = { 35.708f, 140.272f, 226.071f };

Vec3 gHeldAndDraggedDeathSpot = { 35.708f, 140.272f, 226.071f };

/* Action 5, step 13: the character is drawn to a spot in front of the enemy and turned round to face it, hurt there
   again and again, and when the enemy finishes with it either gets up or dies where it is.
   File 2 only. */
void Char_HeldAndDragged(DrawObjFull *o) {
    Vec3 spot;
    Vec3 to;
    Enemy *by = NULL;
    DrawObjFull *who;
    u8 step = o->act[2];

    o->moveFlags |= 0x19;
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
        if (o->act[2] < 5) {
            if (o->type == 0) {
                if (by->targetIndex != o->kind) {
                    o->act[2] = 0xFF;
                }
            }
            if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
                o->act[2] = 0xFF;
            }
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
        who->grabKind = 17;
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
        Char_StartMotionRef(o, 0.0f, 20.0f, &D_0071E7E0[(u8)o->motionGroup * 3]);
        spot = D_0071EAA0;
        flvecApplyMat33_2(&spot, by->mtx);
        spot.x += by->mtx[12];
        spot.y += by->mtx[13];
        spot.z += by->mtx[14];
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        *(Vec3 *)o->moveStart = spot;
        o->timer2 = 8;
        interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, 8 - o->timer2, 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, 8 - o->timer2, 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += o->unk_C4E;
        } else if (animation_event_crosses_frame_candidate_00543460(o, 0, 0.0f, 1.0f)) {
            o->timer1 = gOptions.halfRate ? 5 : 10;
            o->unk_C4E = (s16)((u16)(by->rot[1] + 0x8000) - (u16)o->rot[1]) / o->timer1;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x1E);
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x1F);
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            if (o->hp > 1) {
                o->act[2] = 5;
            } else {
                o->act[2] = 7;
                o->moveFlags |= 2;
                or_primary_animation_track_flags_82(o);
                Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E7E0[(u8)o->motionGroup * 3 + 1]);
                request_random_actor_sound_variant(o);
                to = D_0071EAB0;
                flvecApplyMat33_2(&to, by->mtx);
                o->pos[0] = to.x + by->mtx[12];
                o->pos[1] = to.y + by->mtx[13];
                o->pos[2] = to.z + by->mtx[14];
                o->rot[1] = by->rot[1] + 0x8000;
            }
        }
        break;
    case 5:
        o->act[2]++;
        by->grabAnswer = GRAB_ESCAPED;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E7E0[(u8)o->motionGroup * 3 + 2]);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            stand_again(o, 10.0f);
        }
        break;
    case 7:
        o->moveFlags |= 2;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 8:
        o->moveFlags |= 2;
        o->hp = 0;
        o->status |= 0x140;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        start_step(o, 4, 8);
        o->status |= 0x400000;
        serialize_actor_state_message_candidate(o, 1);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 0xFF:
        stand_again(o, 10.0f);
        break;
    }
}

