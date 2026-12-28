// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > common update > held_by_leechman.c */
/* Character action 5 steps while held by an enemy. */

#include "held_grabbed.h"

/* BOTH GAMES | include > held_by_leechman.h */


/* The character's motions, four for each motion group, held from the front and from behind: caught, held, let go,
   falling. */
/* Where the character stands from the Leechman: when it is caught, and when it falls. */




#define TWO_PI 6.2831855f
#define PLACE_FRAMES (gOptions.halfRate ? 8 : 16)   /* it is pulled into place over these */

#ifndef VERSION_F2
MotRef D_006DD390[8] = {
    { { 0x60, 0, 31, 31 } }, { { 0x60, 0, 32, 32 } },
    { { 0x60, 0, 34, 34 } }, { { 0x60, 0, 33, 33 } },
    { { 0x60, 0, 81, 81 } }, { { 0x60, 0, 82, 82 } },
    { { 0x60, 0, 84, 84 } }, { { 0x60, 0, 83, 83 } },
};

MotRef D_006DD3D0[8] = {
    { { 0x60, 5, 29, 29 } }, { { 0x60, 0, 30, 30 } },
    { { 0x60, 0, 35, 35 } }, { { 0x60, 0, 27, 27 } },
    { { 0x60, 5, 79, 79 } }, { { 0x60, 0, 80, 80 } },
    { { 0x60, 0, 85, 85 } }, { { 0x60, 0, 77, 77 } },
};
#endif

/* The two branches each rotate their own forward offset about Y. */
Vec3 D_006DD8A8 = { 0.0f, 0.0f, 35.0f };

Vec3 D_006DD8B8 = { 0.0f, 0.0f, 35.0f };

#ifdef VERSION_F2
MotRef gLeechmanFrontMotions[8] = {
    { { 0x60, 0, 31, 31 } }, { { 0x60, 0, 32, 32 } },
    { { 0x60, 0, 34, 34 } }, { { 0x60, 0, 33, 33 } },
    { { 0x60, 0, 81, 81 } }, { { 0x60, 0, 82, 82 } },
    { { 0x60, 0, 84, 84 } }, { { 0x60, 0, 83, 83 } },
};

MotRef gLeechmanBehindMotions[8] = {
    { { 0x60, 5, 29, 29 } }, { { 0x60, 0, 30, 30 } },
    { { 0x60, 0, 35, 35 } }, { { 0x60, 0, 27, 27 } },
    { { 0x60, 5, 79, 79 } }, { { 0x60, 0, 80, 80 } },
    { { 0x60, 0, 85, 85 } }, { { 0x60, 0, 77, 77 } },
};
#endif

/* Action 5, step 11: a Leechman has hold of the character: it is pulled into place, squeezed, and lets itself go or
   falls dead.
   Both games. */
void Char_HeldByLeechman(DrawObjFull *o) {
    s16 heading;
    Vec3 at;
    Vec3 fallAt;
    Enemy *by = NULL;
    u8 step = o->act[2];

    o->moveFlags |= VER(0xF, 0xB);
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
        if (!VER_LABEL(Enemy_SavesActionInSet, Enemy_HasActionTwoFlag)(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            switch (o->act[2]) {
            case 1:
                if (is_session_offline() == 1) {
                    o->act[2] = 0xFF;
                }
                break;
            case 10:
            case 11:
            case 30:
            case 31:
            case 50:
                break;
            default:
                o->act[2] = 0xFF;
                break;
            }
        }
        if (o->type == 0 && by->targetIndex != o->kind) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 10:
            case 11:
            case 30:
            case 31:
            case 50:
                break;
            default:
                o->act[2] = 0xFF;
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
        by = Char_Get(o->hitterType, o->hitterIndex);
        if (by == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = (DrawObjFull *)by;
        o->grabPartner = by->set;
        by->grabHeld = 1;
        by->grabAnswer = GRAB_CAUGHT;
        by->foundIndex = o->kind;
        by->found = o;
        by->carryMove[0] = 0.0f;
        by->carryMove[1] = 0.0f;
        by->carryMove[2] = 0.0f;
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)by, 0) != 0;
        by->hitWhere = o->act[3];
        by->grabKind = 13;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
        } else {
            o->timer0--;
            if (o->grabSignal == GRAB_READY) {
                o->act[2]++;
                o->grabSignal = 0;
                if (o->act[3] == 0) {
                    Char_StartMotionRef(o, 0.0f, 0.0f, &VER_LABEL(D_006DD390, D_0071E6D0)[(u8)o->motionGroup * 4]);
                } else {
                    Char_StartMotionRef(o, 0.0f, 0.0f, &VER_LABEL(D_006DD3D0, D_0071E710)[(u8)o->motionGroup * 4]);
                }
                o->rootMove[0] = 0.0f;
                o->rootMove[1] = 0.0f;
                o->rootMove[2] = 0.0f;
                at = D_006DD8A8;
                flvecRotY(&at.x, TWO_PI * (s32)(u16)by->rot[1] / 65536.0f);
                o->moveStart[0] = by->pos[0] + at.x;
                o->moveStart[1] = by->pos[1] + at.y;
                o->moveStart[2] = by->pos[2] + at.z;
                *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
                o->timer2 = PLACE_FRAMES;
            } else {
                tick_actor_animation_tracks_candidate(o, 1.0f);
                o->rootMove[0] = 0.0f;
                o->rootMove[1] = 0.0f;
                o->rootMove[2] = 0.0f;
            }
        }
        break;
    case 2:
        if (o->timer2 != 0) {
            o->timer2--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, PLACE_FRAMES - o->timer2, PLACE_FRAMES);
        }
        heading = o->act[3] ? by->rot[1] : by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &heading, 1.0f, 2.0f);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            if (o->act[3] == 0) {
                Char_StartMotionRef(o, 0.0f, 0.0f, &VER_LABEL(D_006DD390, D_0071E6D0)[(u8)o->motionGroup * 4 + 1]);
            } else {
                Char_StartMotionRef(o, 0.0f, 0.0f, &VER_LABEL(D_006DD3D0, D_0071E710)[(u8)o->motionGroup * 4 + 1]);
            }
            activate_actor_animation_track_banks(o);
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 10);
        }
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 3:
        heading = o->act[3] ? by->rot[1] : by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &heading, 1.0f, 2.0f);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 11);
        }
        if (o->hp <= 1) {
            o->act[2] = 30;
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 30;
        }
        break;
    case 10:
        o->act[2]++;
        by->grabAnswer = GRAB_ESCAPED;
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 36.0f, 10.0f, &VER_LABEL(D_006DD390, D_0071E6D0)[(u8)o->motionGroup * 4 + 2]);
        } else {
            Char_StartMotionRef(o, 36.0f, 10.0f, &VER_LABEL(D_006DD3D0, D_0071E710)[(u8)o->motionGroup * 4 + 2]);
        }
        o->moveFlags &= ~1;
        break;
    case 11:
        o->moveFlags &= ~1;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 30:
        o->act[2]++;
        o->status |= VER(0x40000, 0x100000);
        by->grabAnswer = GRAB_DOWN;
        fallAt = D_006DD8B8;
        flvecRotY(&fallAt.x, TWO_PI * (s32)(u16)by->rot[1] / 65536.0f);
        o->moveStart[0] = by->pos[0] + fallAt.x;
        o->moveStart[1] = by->pos[1] + fallAt.y;
        o->moveStart[2] = by->pos[2] + fallAt.z;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        if (o->act[3] == 0) {
            o->rot[1] = by->rot[1] + 0x8000;
        } else {
            o->rot[1] = by->rot[1];
        }
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &VER_LABEL(D_006DD390, D_0071E6D0)[(u8)o->motionGroup * 4 + 3]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &VER_LABEL(D_006DD3D0, D_0071E710)[(u8)o->motionGroup * 4 + 3]);
        }
        break;
    case 31:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0 || o->grabSignal == GRAB_DEAD) {
            o->grabSignal = 0;
            o->hp = 0;
            o->act[2] = 50;
        }
        break;
    case 50:
        o->status |= VER(0x120, 0x140);
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        start_step(o, 4, 6);
        o->status |= VER(0x1000, 0x400000);
        serialize_actor_state_message_candidate(o, 1);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 15.0f);
        break;
    }
}
