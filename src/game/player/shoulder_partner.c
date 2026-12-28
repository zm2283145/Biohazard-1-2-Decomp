// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > shoulder_partner.c */
/* A character taking a partner on its shoulder: the two step together and turn, before they walk on as a pair. */

#include "grabbed.h"
#include "shoulder_partner.h"
#include "enums/actor_type.h"
#include "enums/condition.h"

#define TWO_PI 6.2831855f
#define TOGETHER_FRAMES (gOptions.halfRate ? 10 : 20)

#ifdef VERSION_F2
Vec3 gShoulderOffset = {-33.21f, 0.0f, 10.11f};
#else
u16 D_006DC500[96] = {
    7, 6, 0, 0, 0xD70A, 0xC204, 0,  0, 0xC28F, 0x4121, 0, 0, 0, 0, 0, 0,      0,  20, 0xFF0B, 0xFFFF,
    0, 0, 0, 0, 0,      0,      0,  0, 0,      0,      0, 0, 0, 0, 0, 0,      0,  0,  0,      0,
    0, 0, 0, 0, 0,      0,      0,  0, 0,      0,      0, 0, 0, 0, 0, 0x41F0, 11, 0,  0,      0,
    0, 0, 0, 0, 0,      0x41F0, 11, 0, 0,      0,      0, 0, 0, 0, 0, 0x41F0, 11, 0,  0,      0,
    0, 0, 0, 0, 0,      0xBF80, 0,  0, 0,      0,      0, 0, 0, 0, 0, 0x41F0,
};
#endif

/* Action 1, step 0x97: waits for the partner, steps beside it while both turn, plays the motions that put its arm over
   the character's shoulder, and goes on to step 0x98.
   Both games. */
void Char_ShoulderPartner(DrawObjFull *o) {
    DrawObjFull *partner = Char_GetLinked(o);
    Vec3 beside;
    f32 frames;
    u16 own;
    u16 theirs;

    o->moveFlags |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] >= 2 && partner == NULL) {
        stand_again(o, 0.0f);
        return;
    }
    if (partner != NULL && partner->type == ACTOR_TYPE_NPC) {
        if (o->kind == gGamePlayerNo[0] && (u32)(((Npc *)partner)->state - 1) > 1) {
            o->status &= ~STATUS_PAIRED;
            partner->status &= ~STATUS_PAIRED;
            start_step(o, 1, 0);
            serialize_actor_state_message_candidate(o, 1);
            stand_again(o, 10.0f);
            return;
        }
        if (partner->hp == 0) {
            o->status &= ~STATUS_PAIRED;
            partner->status &= ~STATUS_PAIRED;
            stand_again(o, 10.0f);
            return;
        }
    }
    o->moveFlags |= 0x4000;
    o->status |= STATUS_PAIRED;
    if (o->act[2] >= 3) {
        partner->status |= STATUS_PAIRED;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x16;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        o->timer0 = gOptions.halfRate ? 150 : 300;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->timer0 != 0) {
            o->timer0--;
        } else {
            o->status &= ~STATUS_PAIRED;
            stand_again(o, 10.0f);
        }
        break;
    case 2:
        partner->status |= STATUS_PAIRED;
        o->noHitTimer = gOptions.halfRate ? 60 : 120;
        if (is_locally_controlled_actor(o) == 1 && partner->type == ACTOR_TYPE_PLAYER) {
            Log_EventRecordWithValues(5, LOG_WHO(partner), 0);
        }
        o->act[2]++;
        o->motionKind = 0x16;
        o->unk_D10 = 1;
        o->moveHeading = func_00346C50(o->pos, partner->pos);
        beside = D_006DC508;
        flvecRotY(&beside.x, TWO_PI * (s32)(u16)(o->moveHeading - 0x4000) / 65536.0f);
        o->moveStart[0] = partner->pos[0] + beside.x;
        o->moveStart[1] = partner->pos[1] + beside.y;
        o->moveStart[2] = partner->pos[2] + beside.z;
        o->moveStart[1] = partner->pos[1];
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        partner->unk_C4E = partner->rot[1];
        partner->moveHeading = o->moveHeading - 0x4000;
        if (partner->condition == CONDITION_DANGER) {
            PARTNER_STEP(o, partner) = 2;
            o->timer3 = TOGETHER_FRAMES;
        } else {
            PARTNER_STEP(o, partner) = 3;
            o->timer3 = TOGETHER_FRAMES;
        }
        or_primary_animation_track_flags_82(o);
        or_primary_animation_track_flags_82(partner);
        own = OWN_FIRST_MOTION(partner, (partner->status & 8) ? 1 : 0);
        theirs = PARTNER_FIRST_MOTION((partner->status & 8) ? 1 : 0);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_006DC2D0[own]);
        Char_StartMotionRef(partner, 0.0f, 10.0f, &D_006DC320[theirs]);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        partner->rootMove[0] = 0.0f;
        partner->rootMove[1] = 0.0f;
        partner->rootMove[2] = 0.0f;
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        tick_actor_animation_tracks_candidate(partner, 1.0f);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        partner->rootMove[0] = 0.0f;
        partner->rootMove[1] = 0.0f;
        partner->rootMove[2] = 0.0f;
        if (o->timer3 != 0) {
            if (PARTNER_STEP(o, partner) == 2) {
                frames = TOGETHER_FRAMES;
            } else {
                frames = TOGETHER_FRAMES;
            }
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, frames - o->timer3, frames);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, frames - o->timer3, frames);
            Angle_Ease(&partner->rot[1], &partner->unk_C4E, &partner->moveHeading, frames - o->timer3, frames);
        } else {
            o->act[2]++;
            o->timer0 = gOptions.halfRate ? 30 : 60;
            *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
            o->rot[1] = o->moveHeading;
            partner->rot[1] = partner->moveHeading;
        }
        break;
    case 4:
        o->act[2]++;
        o->pos[1] = partner->pos[1];
        o->rot[0] = partner->rot[0];
        o->rot[2] = partner->rot[2];
        Char_PosePairNode13(o);
        break;
    case 5:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (tick_actor_animation_tracks_candidate(partner, 1.0f) > 0) {
            o->act[2]++;
        }
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        partner->rootMove[0] = 0.0f;
        partner->rootMove[1] = 0.0f;
        partner->rootMove[2] = 0.0f;
        Char_PosePairNode13(o);
        break;
    case 6:
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DC2D0[0]);
        Char_StartMotionRef(partner, 0.0f, 0.0f, &D_006DC320[0]);
        activate_actor_animation_track_banks(o);
        activate_actor_animation_track_banks(partner);
        o->rot[1] -= 0x4000;
        o->act[2] = 0xFF;
        Char_PosePairNode13(o);
        break;
    case 0xFF:
        start_step(o, 1, 0x98);
        if (o->kind != gGamePlayerNo[0]) {
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_006DC2D0[0]);
            activate_actor_animation_track_banks(o);
            Char_PosePairNode13(o);
        }
        break;
    }
}
