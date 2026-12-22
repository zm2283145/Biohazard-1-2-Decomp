// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_12_f1.c */
/* GAME.BIN (File 1): a character being helped up, built with the 3.0b38 compiler (its switch on the partner's step
   subtracts with addi, and its "< 3" test lands in at; the b52 build of push_and_scripted.c gives addiu and v1). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"

DrawObjFull *Char_GetLinked(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, u16 dmg, s32 a);
extern u16 D_0038968C[];

/* Steps 0xA3 to 0xAC of a character being helped up: while the partner is in its helping steps (0x98 to 0xA1) it holds
   motion kind 0x3B, logging event 6 with the partner's character when it is ours in step 0xAC. In step 0xAC it moves
   on to step 0xA3 once the partner's help is far enough (step 0xA1 past its third phase or ended, or bit 6 of the first
   motion layer's flags). When the partner reaches step 0xA2 it goes on to step 0xAD. A dying character (status 8) is
   revived as in Char_StepGetRevived unless its partner is still mid-help in step 0xA1. With no partner it stands.
   File 1 only. */
void Char_StepBeingRevived(DrawObjFull *o) {
    DrawObjFull *link;

    link = Char_GetLinked(o);
    o->moveFlags |= 0x1F;
    o->unk548 &= ~1;
    if (link == NULL) {
        o->status &= ~0x80000;
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[1]) {
    case 0xAC:
        if (link->act[1] == 0xA1 && link->act[2] != 0xFF) {
            goto skip;
        }
    }
    {
        if (o->status & 8) {
            o->status &= ~0x18;
            o->condition = 2;
            o->prevCondition = 2;
            if (o->hp == 0) {
                gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, random_number(1) % 10 + 10, 1);
                if (is_locally_controlled_actor(o) == 1) {
                    D_0038968C[0]++;
                    if (link->type == 0) {
                        Log_EventRecordWithValues(0xE, link->character, 0);
                    }
                }
            }
        }
    }
skip:
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (link->act[1]) {
    case 0xA2:
        o->moveFlags &= ~1;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->act[0] = 1;
        o->act[1] = 0xAD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    default:
        switch (o->act[1]) {
        case 0xAC:
            o->status &= ~0x80000;
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 20.0f);
            activate_actor_animation_track_banks(o);
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0xAD;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        break;
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
    case 0x9E:
    case 0x9F:
    case 0xA0:
    case 0xA1:
        o->status |= 0x80000;
        switch (o->act[2]) {
        case 0:
            o->motionKind = 0x3B;
            o->unkD10[0] = 1;
            Char_SaveStart(o);
            o->act[2]++;
            o->unk31[1] = gOptions.halfRate ? 60 : 120;
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (is_locally_controlled_actor(o) == 1 && o->act[1] == 0xAC && link->type == 0) {
                Log_EventRecordWithValues(6, link->character, 0);
            }
            break;
        case 1:
            if (link->act[1] == 0xA1 && link->act[2] <= 2) {
                break;
            }
            switch (o->act[1]) {
            case 0xAC:
                if ((((s8 *)o)[0x1F1] & 0x40) || (link->act[1] == 0xA1 && link->act[2] == 0xFF) || link->act[1] != 0xA1) {
                    o->act[0] = 1;
                    o->act[1] = 0xA3;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
                break;
            }
            break;
        }
        break;
    }
}
