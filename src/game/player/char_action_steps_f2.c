// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_action_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's steps of a character's actions: at a door, hit from behind, stunned, and in a scripted motion. */

#include "common.h"
#include "char_action_steps_f2.h"

MotionPair D_00718F70[2] = {
    {{{{144, 0, 3, 3}}, {{144, 0, 4, 4}}}},
    {{{{144, 0, 53, 53}}, {{144, 0, 54, 54}}}},
};

MotRef D_00719060[8] = {
    { { 96, 0, 2, 2 } },
    { { 96, 0, 3, 3 } },
    { { 96, 0, 4, 4 } },
    { { 96, 0, 8, 8 } },
    { { 96, 0, 52, 52 } },
    { { 96, 0, 53, 53 } },
    { { 96, 0, 54, 54 } },
    { { 96, 0, 58, 58 } },
};

/* Lets the character stand again, its motion blended in over so many frames. grabbed.h has the same, but declares
   tick_actor_animation_tracks_candidate with an s8 result, and the steps here test the whole word.
   File 2 only. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    ActorF2 *a = (ActorF2 *)o;

    a->motionKind = 0;
    o->actionFlags &= ~1;
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 1;
    a->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    activate_actor_animation_track_banks(o);
}

/* Motion kind 0x90: hit, the character turns its back to who hit it and staggers.
   Runs when func_0059CC00 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepHitTurned(DrawObjFull *o) {
    ActorF2 *a = (ActorF2 *)o;
    ActorF2 *by;

    a->moveFlags |= 8;
    a->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->motionKind = 0x90;
        a->unkD14 = 1;
        Char_SaveStart(o);
        by = Char_Get(a->hitterType, a->hitterIndex);
        if (by == NULL) {
            stand_again(o, 10.0f);
        } else {
            a->rot[1] = func_00346C50(a->pos, by->pos) + 0x8000;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, D_00718F70[a->unkBB1].m);
            request_random_actor_sound_variant(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((ActorF2 *)o, 1.0f) != 0) {
            a->act[2]++;
        }
        break;
    case 2:
        Char_KnockDownF2(o, 0);
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        break;
    }
}

/* Motion kind 0x45: stunned for a time, longer by the low bits of its fourth action byte, then it falls the way the top
   bit says.
   Runs as entry 185 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepStunned(DrawObjFull *c) {
    ActorF2 *o = (ActorF2 *)c;

    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x45;
        o->unkD14 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        o->timer0 = gOptionsHalfRate[0] ? ((o->act[3] & 0xF) * 10 + 60) / 2 : (o->act[3] & 0xF) * 10 + 60;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(c, (o->act[3] & 0x80) ? 0x103F : 0x1041, 0.0f, 0.0f);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 2:
        if (o->timer0 == 0) {
            o->act[2]++;
        } else {
            o->timer0--;
        }
        break;
    case 3:
        o->act[0] = 3;
        o->act[1] = (o->act[3] & 0x80) ? 0x11 : 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Motion kind 0x46: the character puts its item away and plays the motion of its group until something else starts.
   Runs as entry 186 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepScriptedStand(DrawObjFull *o) {
    ActorF2 *a = (ActorF2 *)o;

    a->moveFlags |= 0x1F;
    a->noHitTimer = 0xFF;
    a->unkBB8 |= 0x800;
    a->unkBB8 |= 0x8000;
    a->castsShadow = 0;
    if (Char_TakeMotionChange(o) != 0) {
        a->motionKind = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->motionKind = 0x46;
        a->unkD14 = 1;
        Char_SaveStart(o);
        a->rootMove[0] = 0.0f;
        a->rootMove[1] = 0.0f;
        a->rootMove[2] = 0.0f;
        if (o->handItem != 0) {
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        a->unkCE5 = 40;
        a->visible = 1;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_00719060[a->kind + a->unkBB1 * 4]);
        activate_actor_animation_track_banks(o);
        break;
    case 10:
        a->act[2] = 1;
        func_0060F7C0(o);
    case 1:
        tick_actor_animation_tracks_candidate((ActorF2 *)o, 1.0f);
        break;
    }
}
