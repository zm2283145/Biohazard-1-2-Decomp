// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > held_and_taken_away_f2.c */
#include "common.h"
/* Character action 5 steps while held by an enemy. */

#include "held_grabbed.h"

#ifdef VERSION_F2

#include "game.h"
/* FILE 2 ONLY | include > held_and_taken_away_f2.h */


/* The character's motions, four for each motion group: caught, two of being hurt, let go. */

/* Where a character that is taken away is drawn to, from the enemy. */

void func_00639CF0(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);

#endif


/* So many frames, or half of them when the game runs at half rate.
   File 2 only. */
#define FRAMES_60(n) (gOptions.halfRate ? (n) / 2 : (n))

/* Keeps a number between two others.
   File 2 only. */
#define KEEP_BETWEEN(n, low, high) (n) = (n) > (high) ? (high) : (n) < (low) ? (low) : (n)

/* Where an enemy's matrix puts it. match: as a Vec3, for the order of the loads.
   File 2 only. */
#define SPOT(t) ((Vec3 *)&(t)->mtx[12])

/* One of the two motions of being hurt.
   File 2 only. */
#define EITHER_HURT_MOTION(o) (((u16)random_number(1) & 1) + 1 + (u8)(o)->motionGroup * 4)

MotRef gHeldAndTakenMotions[8] = {
    { { 0x60, 0, 1, 1 } }, { { 0x60, 0, 5, 5 } },
    { { 0x60, 0, 6, 6 } }, { { 0x60, 0, 7, 7 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 55, 55 } },
    { { 0x60, 0, 56, 56 } }, { { 0x60, 0, 57, 57 } },
};

Vec3 gTakenAwaySpot = { -50.0f, 0.0f, 400.0f };

/* Action 5, step 22: the character stands in front of the enemy until it is reached, then is hurt over and over; it is
   let go, or taken: drawn to the enemy, hidden, and put into action 1, step 186.
   File 2 only. */
void Char_HeldAndTakenAway(DrawObjFull *o) {
    Vec3 from;
    Vec3 to;
    Enemy *by = NULL;
    Enemy *who;
    u8 step = o->act[2];

    o->moveFlags |= 0x1B;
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
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            switch (o->act[2]) {
            case 1:
                if (is_session_offline() == 1) {
                    o->act[2] = 0xFF;
                }
                break;
            case 2:
            case 3:
                o->act[2] = 10;
                break;
            }
        }
        if (o->type == 0 && by->targetIndex != o->kind) {
            switch (o->act[2]) {
            case 2:
            case 3:
                o->act[2] = 10;
                break;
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
        by = (Enemy *)Char_Get(o->hitterType, o->hitterIndex);
        who = by;
        if (by == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = (DrawObjFull *)who;
        o->grabPartner = who->set;
        who->grabHeld = 1;
        who->grabAnswer = GRAB_CAUGHT;
        who->foundIndex = o->kind;
        who->found = o;
        o->rot[1] = who->rot[1] + 0x8000;
        o->timer0 = FRAMES_60(60);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E9C0[(u8)o->motionGroup * 4]);
        from.x = ((Vec3 *)o->pos)->x - ((Vec3 *)who->pos)->x;
        from.y = ((Vec3 *)o->pos)->y - ((Vec3 *)who->pos)->y;
        from.z = ((Vec3 *)o->pos)->z - ((Vec3 *)who->pos)->z;
        from.y = 0.0f;
        flvecRotY((f32 *)&from, -(D_00239CB0 * (f32)(s32)(u16)who->rot[1] / 65536.0f));
        from.x = -50.0f;
        from.y = 0.0f;
        KEEP_BETWEEN(((f32 *)&from)[2], 440.0f, 440.0f);   /* match: through the array */
        flvecRotY((f32 *)&from, D_00239CB0 * (f32)(s32)(u16)who->rot[1] / 65536.0f);
        ((Vec3 *)o->pos)->x = from.x + SPOT(who)->x;
        ((Vec3 *)o->pos)->y = from.y + SPOT(who)->y;
        ((Vec3 *)o->pos)->z = from.z + SPOT(who)->z;
        o->moveFlags &= ~1;
        return;
    case 1:
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
            return;
        }
        o->timer0--;
        if (o->grabSignal == GRAB_READY) {
            o->act[2] = 3;
            o->grabSignal = 0;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E9C0[EITHER_HURT_MOTION(o)]);
            activate_actor_animation_track_banks(o);
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x30);
        } else {
            tick_actor_animation_tracks_candidate(o, 1.0f);
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E9C0[EITHER_HURT_MOTION(o)]);
        activate_actor_animation_track_banks(o);
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x31);
            request_random_actor_sound_variant(o);
            o->act[2] = 2;
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            if (o->kind == gGame.playerNo) {
                o->act[2] = 20;
                serialize_actor_state_message_candidate(o, 1);
            }
        }
        return;
    case 10:
        o->act[2]++;
        by->grabAnswer = GRAB_ESCAPED;
        o->timer3 = FRAMES_60(16);
    case 11:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer3 <= 0) {
            o->act[2]++;
        }
        break;
    case 12:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E9C0[(u8)o->motionGroup * 4 + 3]);
        return;
    case 13:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 20:
        o->act[2]++;
        o->timer3 = FRAMES_60(10);
        by->grabAnswer = GRAB_READY;
        o->hp = 1;
    case 21:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer3 <= 0) {
            o->act[2]++;
        }
        break;
    case 22:
        o->act[2]++;
        request_class0_actor_sound(o, 5);
        to = D_0071EB00;
        flvecApplyMat33_2(&to, by->mtx);
        to.x += by->mtx[12];
        to.y += by->mtx[13];
        to.z += by->mtx[14];
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        *(Vec3 *)o->moveStart = to;
        o->timer3 = FRAMES_60(30);
    case 23:
        request_class0_actor_sound(o, (u16)random_number(1) & 1 ? 12 : 13);
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_00639CF0(o->pos, o->moveSum, o->moveStart, FRAMES_60(30) - o->timer3, FRAMES_60(30));
        if (--o->timer3 <= 0) {
            o->act[2]++;
        }
        break;
    case 24:
        o->act[2]++;
        o->timer3 = FRAMES_60(46);
    case 25:
        o->visible = 0;
        if (--o->timer3 <= 0) {
            o->act[2] = 30;
        }
        break;
    case 30:
        o->visible = 0;
        start_step(o, 1, 186);
        serialize_actor_state_message_candidate(o, 1);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        return;
    case 0xFF:
        o->noHitTimer = FRAMES_60(60);
        stand_again(o, 15.0f);
        break;
    }
}

