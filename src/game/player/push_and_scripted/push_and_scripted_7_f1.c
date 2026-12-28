// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_7_f1.c */
/* GAME.BIN: action states of two characters acting together (the paired states), built with the older compiler. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"

DrawObjFull *Char_GetLinked(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void Char_TurnLinkedPush(DrawObjFull *o);
void Char_PosePairNode13(DrawObjFull *o);
extern u8 gGamePlayerNo[];
extern u8 D_006DC2D0[];
extern u8 D_006DC320[];
extern f32 D_00239DDC;

typedef struct {
    u8 pad00[CHR(0xFCF)];
    s8 unkFCF;
} PartnerView;

/* Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions.
   File 1 only. */
void func_005FBF80(DrawObjFull *o) {
    u16 selfRow;
    u16 partnerRow;
    DrawObjFull *partner;
    f32 speed;

    partner = Char_GetLinked(o);
    o->moveFlags |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (partner == NULL) {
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
    switch (partner->type) {
    /* match: explicit case 0 gives the player block two incoming switch edges before empty-branch folding */
    case 0:
    default:
        switch (partner->act[0]) {
        default:
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        case 1:
            break;
        }
        switch (partner->act[1]) {
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0xAC:
            break;
        case 0xAD:
            o->act[0] = 1;
            o->act[1] = 0xA2;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return;
        default:
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        break;
    case 1:
        if (o->kind == gGamePlayerNo[0] && (u32)(((PartnerView *)partner)->unkFCF - 1) > 1) {
            o->status &= ~0x80000;
            partner->status &= ~0x80000;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        if (partner->hp == 0) {
            o->status &= ~0x80000;
            partner->status &= ~0x80000;
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        if (partner->act[0] == 1) {
            switch (partner->act[1]) {
            case 0:
            case 0xAD:
                partner->act[1] = 0xA3;
                partner->act[2] = 0;
                partner->act[3] = 0;
                break;
            }
        }
    }
    o->status |= 0x80000;
    partner->status |= 0x80000;
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x16;
        partner->motionKind = 0x3B;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->act[2]++;
        /* fall through */
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x98:
            selfRow = 0;
            partnerRow = 0;
            break;
        case 0x99:
            partnerRow = selfRow = 4;
            break;
        case 0x9A:
            partnerRow = selfRow = 5;
            break;
        case 0x9B:
            partnerRow = selfRow = 2;
            break;
        case 0x9C:
            partnerRow = selfRow = 2;
            break;
        case 0x9D:
            partnerRow = selfRow = 2;
            break;
        case 0x9E:
            partnerRow = selfRow = 3;
            break;
        case 0x9F:
            partnerRow = selfRow = 3;
            break;
        case 0xA0:
            partnerRow = selfRow = 3;
            break;
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        tick_actor_animation_tracks_candidate(partner, 0.0f);
        or_primary_animation_track_flags_82(o);
        or_primary_animation_track_flags_82(partner);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC2D0 + selfRow * 8);
        Char_StartMotionRef(partner, 0.0f, 10.0f, D_006DC320 + partnerRow * 8);
        activate_actor_animation_track_banks(o);
        activate_actor_animation_track_banks(partner);
        break;
    case 2:
        switch (o->act[1]) {
        case 0x98:
            speed = 1.0f;
            break;
        case 0x99:
            speed = 1.0f;
            break;
        case 0x9A:
            speed = 1.0f;
            break;
        case 0x9B:
            speed = D_00239DDC;
            break;
        case 0x9C:
            speed = D_00239DDC;
            break;
        case 0x9D:
            speed = D_00239DDC;
            break;
        case 0x9E:
            speed = 1.0f;
            break;
        case 0x9F:
            speed = 1.0f;
            break;
        case 0xA0:
            speed = 1.0f;
            break;
        }
        tick_actor_animation_tracks_candidate(partner, speed);
        tick_actor_animation_tracks_candidate(o, speed);
        break;
    }
    switch (o->act[1]) {
    case 0x99:
    case 0x9A:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        partner->unk4E4[0] = 0;
        partner->unk4E4[1] = 0;
        partner->unk4E4[2] = 0;
        break;
    }
    Char_TurnLinkedPush(o);
    Char_PosePairNode13(o);
}

#undef D_006DC2D0
u8 D_006DC2D0[8] = { 0x10, 0x00, 0x07, 0x00, 0xAB, 0x00, 0xAB, 0x00 };

#undef D_006DC320
u8 D_006DC320[8] = { 0x10, 0x00, 0x07, 0x00, 0xBB, 0x00, 0xBB, 0x00 };
