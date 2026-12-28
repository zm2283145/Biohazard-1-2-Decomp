// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > held_by_dog_f2.c */
#include "common.h"
/* Character action 5 steps while held by an enemy. */

#include "held_grabbed.h"

#ifdef VERSION_F2

/* BOTH GAMES | include > held_by_dog.h */


/* The character's motions, six for each motion group: knocked on its back, bitten, getting up, dying, kicking the dog
   off, knocked on its face. */


#endif

MotRef gHeldByDogMotions[12] = {
    { { 0x60, 0, 9, 9 } }, { { 0x60, 0, 1, 1 } },
    { { 0x60, 0, 2, 2 } }, { { 0x60, 0, 3, 3 } },
    { { 0x60, 0, 6, 6 } }, { { 0x60, 0, 5, 5 } },
    { { 0x60, 0, 59, 59 } }, { { 0x60, 0, 51, 51 } },
    { { 0x60, 0, 52, 52 } }, { { 0x60, 0, 53, 53 } },
    { { 0x60, 0, 56, 56 } }, { { 0x60, 0, 55, 55 } },
};

/* Action 5, step 8: a dog has jumped at the character: it falls on its back or its face, is bitten while it struggles
   with the dog, and gets up, kicks the dog off or dies.
   File 2 only. */
void Char_HeldByDog(DrawObjFull *o) {
    Enemy *by = NULL;
    DrawObjFull *who;
    u8 step = o->act[2];
    s32 freed;

    o->moveFlags |= VER(0xC, 8);
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        freed = 0;
        if (by == NULL) {
            freed = 1;
        } else {
            if (!by->active) {
                freed = 1;
            }
            if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
                freed = 1;
            }
            if (o->type == 0 && by->targetIndex != o->kind && o->act[2] > 1) {
                freed = 1;
            }
        }
        if (freed) {
            switch (o->act[2]) {
            case 2:
                o->act[2] = 0xFF;
                break;
            case 4:
                if (((u8)o->motionGroup == 0 && o->motionTracks[0].motion == 1) ||
                    ((u8)o->motionGroup == 1 && o->motionTracks[0].motion == 51)) {
                    start_step(o, 3, 0x10);
                    serialize_actor_state_message_candidate(o, 1);
                    return;
                }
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
        who->grabKind = 10;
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
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)by, 0) != 0;
        o->rot[1] = by->rot[1] + (o->act[3] ? 0 : 0x8000);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E960[(u8)(o->act[3] ? 5 : 0) + (u8)o->motionGroup * 6]);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (o->act[3] == 0) {
                Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E960[(u8)o->motionGroup * 6 + 1]);
            } else {
                o->rot[1] += 0x8000;
                Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E960[(u8)o->motionGroup * 6 + 1]);
            }
            activate_actor_animation_track_banks(o);
            o->act[2]++;
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x1A);
        }
        return;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x1B);
        }
        if (o->hp == 1) {
            o->grabSignal = 0;
            o->act[2] = 9;
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E960[(u8)o->motionGroup * 6 + 3]);
        } else if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        if (by != NULL) {
            by->grabAnswer = GRAB_ESCAPED;
        }
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E960[(u8)o->motionGroup * 6 + 2]);
        o->act[2]++;
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 7:
        o->act[2]++;
        if (by != NULL) {
            by->grabAnswer = GRAB_KICKED_OFF;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E960[(u8)o->motionGroup * 6 + 4]);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 9:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 10:
        #ifdef VERSION_F2
        o->status &= ~0x100000;
#else
        o->status &= ~0x40000;
#endif
        o->hp = 0;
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
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        break;
    }
}


