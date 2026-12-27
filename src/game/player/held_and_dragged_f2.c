// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > held_and_dragged_f2.c */
#define UPSTREAM_F2_PORT 1
/* A character pulled in front of the enemy that caught it (action 5, step 13 of File 2).

   Games: File 2 only.
   Versions: Japanese. */

#include "grabbed.h"
#include "held_and_dragged_f2.h"
#include "enums/actor_type.h"
#include "held_and_dragged_f2_names.h"

MotRef D_0071E940[4] = {
    {{0x60, 0, 1, 1}},
    {{0x60, 0, 2, 2}},
    {{0x60, 0, 51, 51}},
    {{0x60, 0, 52, 52}},
};

/* The character is pulled to a spot in front of the enemy and turned round to face it, hurt there again and again,
   and when the enemy finishes with it either gets up or dies where it is.
   Runs every frame while the character is in action 5, step 13 (entry 13 of File 2's paired-motion table
   D_0071EA20, the table File 2 runs for a character held by an enemy); you see it dragged to the enemy and
   attacked. It starts when an enemy grabs with grab kind 17; which enemy that is, is not traced yet. In: o, the
   character. Out: nothing. The holder is kept in unkB24; unkB9D[2] is a byte of the grab's own (not named yet)
   that starts at 0.
   Name: worked out from what it does.

   Pieces (act[2]):
     0      takes the enemy that hit it as its holder and tells it "caught"
     1, 2   starts the held animation and the slide to gHeldAndDraggedSpot in front of the enemy (8 frames)
     3      slides there, turns to face the enemy over 10 frames, the first hit (hit kind 0x1E, the number of this
            grab's first hurt in the game's table of hits)
     4      hurt (hit kind 0x1F, the grab's repeated hurt, at each mark of the animation) until the enemy sends
            GRAB_KILL
     5, 6   gets up (more than 1 health point left)
     7, 8   dies at gHeldAndDraggedDeathSpot (1 point left)
     0xFF   stands

   Animations (gHeldAndDraggedMotions, three per motion set, motionGroup), by where this code uses them: 0 held, 1
   dying, 2 getting up. Spots are in game units measured from the enemy and turned with it (its matrix, mtx: the
   numbers that hold its place and turn); 0x8000 is half a turn;
   frames at 30 a second (the turn's count is in sixtieths
   of a second, halved under gOptions.halfRate).

   How the games differ: File 1's table has Char_StepPairedGrab17 at step 13.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Char_HeldAndDragged(DrawObjFull *o) {
    Vec3 spot;
    Vec3 to;
    Enemy *by = NULL;
    DrawObjFull *who;
    u8 step = o->act[2];

    /* For this frame: walls do not stop it, its animation moves it its own distance, movement mark 0x10 (not known
       yet). */
    o->moveFlags |= 0x19;
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* Something outside the step asked for a new animation: stand up at once, blending over 10 frames. */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        /* Before the end (pieces under 5): stand when the enemy is gone, let go (it left its holding action or was
           hurt), or, for a player, targets someone else. */
        if (o->act[2] < 5) {
            if (o->type == ACTOR_TYPE_PLAYER) {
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
        serialize_actor_state_message_candidate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    /* Piece 0: find the enemy from the hit record and pair the two (its grab kind 17). */
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        who = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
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
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    /* Pieces 1 and 2: start the held animation (blend 20 frames) and the slide from where it stands to the spot in
       front of the enemy, over 8 frames (timer2). */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* runs on into piece 2 */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->timer1 = 0;
        o->timer2 = 0;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, &gHeldAndDraggedMotions[(u8)o->motionGroup * 3]);
        spot = gHeldAndDraggedSpot;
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
        activate_actor_animation_track_banks(o); /* mark every animation layer to start over */
        break;
    /* Piece 3: keep sliding; when the animation passes its frame 0, turn to face the enemy in equal parts over 10
       frames (timer1, easeHeading the turn per frame); at the animation's first mark, the first hit. */
    case 3:
        interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, 8 - o->timer2, 8.0f);
        if (o->timer2 != 0) {
            o->timer2--;
        }
        if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += o->easeHeading;
        } else if (animation_event_crosses_frame_candidate_00543460(o, 0, 0.0f, 1.0f)) {
            o->timer1 = gOptions.halfRate ? 5 : 10;
            o->easeHeading = (s16)((u16)(by->rot[1] + 0x8000) - (u16)o->rot[1]) / o->timer1;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x1E);
            o->act[2]++; /* on to the next piece */
        }
        break;
    /* Piece 4: another hit at each mark. When the enemy sends GRAB_KILL (99): with more than 1 health point, get up
       (piece 5); with 1, the dying animation starts at once, at the death spot, facing the enemy, with a cry. */
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x1F);
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            if (o->hp > 1) {
                o->act[2] = 5;
            } else {
                o->act[2] = 7;
                o->moveFlags |= 2; /* for this frame: it keeps its floor */
                /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                or_primary_animation_track_flags_82(o);
                Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldAndDraggedMotions[(u8)o->motionGroup * 3 + 1]);
                request_random_actor_sound_variant(o); /* one of two sounds, at random */
                to = gHeldAndDraggedDeathSpot;
                flvecApplyMat33_2(&to, by->mtx);
                o->pos[0] = to.x + by->mtx[12];
                o->pos[1] = to.y + by->mtx[13];
                o->pos[2] = to.z + by->mtx[14];
                o->rot[1] = by->rot[1] + 0x8000;
            }
        }
        break;
    /* Pieces 5 and 6: tell the enemy "I got away", play the getting-up animation, then stand. */
    case 5:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_ESCAPED;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldAndDraggedMotions[(u8)o->motionGroup * 3 + 2]);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            stand_again(o, 10.0f);
        }
        break;
    /* Piece 7: the dying animation plays to its end. */
    case 7:
        o->moveFlags |= 2; /* for this frame: it keeps its floor */
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    /* Piece 8: health 0, drop what it holds, start dying (action 4, step 8). It gets the dead marks (status bits
       0x140; File 1 uses 0x120) and the dying-here mark (0x400000; File 1 0x1000), as every hold's death does. */
    case 8:
        o->moveFlags |= 2; /* for this frame: it keeps its floor */
        o->hp = 0; /* no health left */
        o->status |= 0x140;
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        start_step(o, 4, 8);
        o->status |= 0x400000;
        serialize_actor_state_message_candidate(o, 1); /* (online) send its new step to the other players' machines */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 0xFF:
        stand_again(o, 10.0f);
        break;
    }
}
#endif

/* Action 5, step 5: the character is drawn to a spot at the side of the enemy that caught it, hurt there again and
   again, and stands up when the enemy lets go.
   match: the last case leaves with a return.
   Runs as entry 5 of the table that Actor_RunActionFiveF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_HeldAtSideOfEnemy(DrawObjFull *o) {
    Vec3 spot;
    Enemy *by = NULL;
    DrawObjFull *who;
    u8 step = o->act[2];

    o->moveFlags |= 8;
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
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (by->targetIndex != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            if (o->act[2] < 5) {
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
        o->startingMotion = 1;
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
        who->grabKind = 6;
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
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E940[(u8)o->motionGroup * 2]);
        spot.x = 170.0f;
        spot.y = 0.0f;
        spot.z = -20.0f;
        flvecApplyMat33_2(&spot, by->mtx);
        ((f32 *)&spot)[0] += by->mtx[12];
        ((f32 *)&spot)[1] += by->mtx[13];
        ((f32 *)&spot)[2] += by->mtx[14];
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
            o->rot[1] += o->easeHeading;
        } else if (animation_event_crosses_frame_candidate_00543460(o, 0, 0.0f, 1.0f)) {
            o->timer1 = gOptions.halfRate ? 5 : 10;
            o->easeHeading = (s16)((u16)(by->rot[1] - 0x4000) - (u16)o->rot[1]) / o->timer1;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x18);
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x19);
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        by->grabAnswer = GRAB_ESCAPED;
        or_primary_animation_track_flags_82(o);
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E940[(u8)o->motionGroup * 2 + 1]);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        return;
    }
}
