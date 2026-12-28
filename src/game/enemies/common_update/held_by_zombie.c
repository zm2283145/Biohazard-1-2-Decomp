// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > common update > held_by_zombie.c */
/* Character action 5 steps while held by an enemy. */

#include "held_grabbed.h"

/* BOTH GAMES | include > held_by_zombie.h */


/* Which of two bites comes after which: how many, then 0 or 1 for each. */
/* The character's motions, six for each motion group, held from the front and from behind: caught, two bites, breaking
   free, pushing it off, falling. */
/* On the floor, for each motion group: two bites, breaking free, pushing it off, dying. */

/* What the zombie is told (grabKind). */
enum { GRAB_KIND_FRONT = 0, GRAB_KIND_BEHIND = 1 };

s16 func_00346C50(const f32 *a, const f32 *b);



#define FLOOR_MOTIONS VER(7, 5)     /* of VER_LABEL(D_006DD2D0, D_0071E650), for each motion group */

#ifdef VERSION_F2
MotRef gZombieFrontMotions[12] = {
    { { 0x60, 4, 3, 3 } }, { { 0x60, 4, 19, 19 } },
    { { 0x60, 4, 18, 18 } }, { { 0x60, 4, 4, 4 } },
    { { 0x60, 4, 5, 5 } }, { { 0x60, 6, 6, 6 } },
    { { 0x60, 4, 53, 53 } }, { { 0x60, 4, 69, 69 } },
    { { 0x60, 4, 68, 68 } }, { { 0x60, 4, 54, 54 } },
    { { 0x60, 4, 55, 55 } }, { { 0x60, 6, 56, 56 } },
};

MotRef gZombieBehindMotions[12] = {
    { { 0x60, 5, 10, 10 } }, { { 0x60, 5, 21, 21 } },
    { { 0x60, 5, 20, 20 } }, { { 0x60, 5, 11, 11 } },
    { { 0x60, 5, 12, 12 } }, { { 0x60, 6, 13, 13 } },
    { { 0x60, 5, 60, 60 } }, { { 0x60, 5, 71, 71 } },
    { { 0x60, 5, 70, 70 } }, { { 0x60, 5, 61, 61 } },
    { { 0x60, 5, 62, 62 } }, { { 0x60, 6, 63, 63 } },
};

MotRef gZombieFloorMotions[10] = {
    { { 0x60, 6, 23, 23 } }, { { 0x60, 6, 22, 22 } },
    { { 0x60, 6, 7, 7 } }, { { 0x60, 6, 8, 8 } },
    { { 0x60, 6, 9, 9 } }, { { 0x60, 6, 73, 73 } },
    { { 0x60, 6, 72, 72 } }, { { 0x60, 6, 57, 57 } },
    { { 0x60, 6, 58, 58 } }, { { 0x60, 6, 59, 59 } },
};
#endif

/* Picks a number by whether the zombie holds the character from the front or from behind.
   Both games. */
static inline u8 by_side(DrawObjFull *o, u8 front, u8 behind) {
    return o->act[3] ? behind : front;
}

/* Action 5, step 1: a zombie has hold of the character. It waits for the zombie to reach it (GRAB_READY), is bitten by
   the pattern of VER_LABEL(D_006DD1A0, D_0071E540), and breaks free, pushes the zombie off or falls,
   to be bitten on the floor until it
   dies.
   The zombie is carried along by the character's own movement.
   Both games. */
void Char_HeldByZombie(DrawObjFull *o) {
    Enemy *by = NULL;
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
            if (!VER_LABEL(Enemy_SavesActionInSet, Enemy_HasActionTwoFlag)(by) || o->grabSignal == GRAB_ENEMY_HURT) {
                freed = 1;
            }
            if (o->type == 0 && by->targetIndex != o->kind && o->act[2] > 1) {
                freed = 1;
            }
        }
        if (freed) {
            switch (o->act[2]) {
            case 1:
                if (is_session_offline() == 1) {
                    o->act[2] = 0xFF;
                }
                break;
            case 11:
            case 21:
            case 30:
            case 31:
            case 32:
            case 35:
            case 36:
            case 37:
            case 38:
            case 50:
            case 51:
            case 52:
                break;
            case 33:
            case 34:
                if (o->grabSignal != GRAB_DEAD) {
                    start_step(o, 3, 0x10);
                    serialize_actor_state_message_candidate(o, 1);
                    return;
                }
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
        o->rot[1] = (o->act[3] ? 0x8000 : 0) + func_00346C50(o->pos, by->pos);
        by->hitWhere = o->act[3];
        by->grabKind = o->act[3] ? GRAB_KIND_BEHIND : GRAB_KIND_FRONT;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->rot[1] = (o->act[3] ? 0x8000 : 0) + func_00346C50(o->pos, by->pos);
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
        } else {
            o->timer0--;
            if (o->grabSignal == GRAB_READY) {
                o->act[2]++;
                o->grabSignal = 0;
                if (o->act[3] == 0) {
                    Char_StartMotionRef(o, 0.0f, 10.0f, &VER_LABEL(D_006DD210, D_0071E590)[(u8)o->motionGroup * 6]);
                } else {
                    Char_StartMotionRef(o, 0.0f, 10.0f, &VER_LABEL(D_006DD270, D_0071E5F0)[(u8)o->motionGroup * 6]);
                }
                activate_actor_animation_track_banks(o);
            } else {
                tick_actor_animation_tracks_candidate(o, 1.0f);
                o->rootMove[0] = 0.0f;
                o->rootMove[1] = 0.0f;
                o->rootMove[2] = 0.0f;
            }
        }
        break;
    case 2:
        o->rot[1] = (o->act[3] ? 0x8000 : 0) + func_00346C50(o->pos, by->pos);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->timer1 = VER_LABEL(D_006DD1A0, D_0071E540)[0];
            o->timer2 = 1;
        }
        break;
    case 3:
    case 5:
        o->act[2]++;
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 0.0f,
                                &VER_LABEL(D_006DD210, D_0071E590)[
                                    (VER_LABEL(D_006DD1A0, D_0071E540)[o->timer2] ? 2 : 1) + (u8)o->motionGroup * 6]);
        } else {
            Char_StartMotionRef(o, 0.0f, 0.0f,
                                &VER_LABEL(D_006DD270, D_0071E5F0)[
                                    (VER_LABEL(D_006DD1A0, D_0071E540)[o->timer2] ? 2 : 1) + (u8)o->motionGroup * 6]);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        o->act[2] = 6;
        VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, by_side(o, 4, 6));
    case 6:
        if (o->hp <= 1) {
            o->act[2] = 30;
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            if (o->hp > 1) {
                o->act[2] = 10;
            } else {
                o->act[2] = 30;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->timer2++;
            o->act[2] = 5;
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, by_side(o, 5, 7));
        }
        if (is_session_submode_1_or_2() == 1) {
            switch (o->act[2]) {
            case 10:
            case 30:
                if (o->type == 1) {
                    #ifdef VERSION_F2
                    o->status |= 0x80000;
#else
                    o->status |= 0x10000000;
#endif
                    serialize_actor_state_message_candidate(o, 1);
                    #ifdef VERSION_F2
                    o->status &= ~0x80000;
#else
                    o->status &= ~0x10000000;
#endif
                } else {
                    serialize_actor_state_message_candidate(o, 1);
                }
                break;
            }
        }
        break;
    case 10:
        o->act[2]++;
        by->grabAnswer = GRAB_ESCAPED;
        if (o->character == 1 && (o->hitFlags & 1)) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &VER_LABEL(D_006DC460, D_0071DFA0)[0]);
        } else if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &VER_LABEL(D_006DD210, D_0071E590)[(u8)o->motionGroup * 6 + 3]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &VER_LABEL(D_006DD270, D_0071E5F0)[(u8)o->motionGroup * 6 + 3]);
        }
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 20:
        o->act[2]++;
        by->grabAnswer = GRAB_KICKED_OFF;
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &VER_LABEL(D_006DD210, D_0071E590)[(u8)o->motionGroup * 6 + 4]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &VER_LABEL(D_006DD270, D_0071E5F0)[(u8)o->motionGroup * 6 + 4]);
        }
        break;
    case 21:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 30:
        o->act[2]++;
        if (by != NULL) {
            by->grabAnswer = GRAB_DOWN;
        }
#ifdef VERSION_F1
        o->moveFlags |= 4;
#endif
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 0.0f, &VER_LABEL(D_006DD210, D_0071E590)[(u8)o->motionGroup * 6 + 5]);
        } else {
            Char_StartMotionRef(o, 0.0f, 0.0f, &VER_LABEL(D_006DD270, D_0071E5F0)[(u8)o->motionGroup * 6 + 5]);
        }
        break;
    case 31:
#ifdef VERSION_F1
        o->moveFlags |= 4;
#endif
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->timer1 = VER_LABEL(D_006DD1A0, D_0071E540)[0];
            o->timer2 = 1;
        }
        break;
    case 32:
        o->act[2]++;
        if (o->act[3] != 0) {
            o->rot[1] += 0x8000;
        }
    case 33:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 0.0f,
                            &VER_LABEL(D_006DD2D0, D_0071E650)[(VER_LABEL(D_006DD1A0, D_0071E540)[o->timer2] != 0) +
                                                 (u8)o->motionGroup * FLOOR_MOTIONS]);
        activate_actor_animation_track_banks(o);
        break;
    case 34:
        if (o->grabSignal == GRAB_DEAD) {
            o->grabSignal = 0;
            o->hp = 0;
            o->act[2] = 50;
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->timer2++;
            if (--o->timer1 == 0) {
                o->timer1 = VER_LABEL(D_006DD1A0, D_0071E540)[0];
                o->timer2 = 1;
            }
            o->act[2] = 33;
        }
        break;
    case 35:
        o->act[2]++;
        if (by != NULL) {
            by->grabAnswer = GRAB_ESCAPED;
        }
        Char_StartMotionRef(o, 0.0f, 0.0f, &VER_LABEL(D_006DD2D0, D_0071E650)[(u8)o->motionGroup * FLOOR_MOTIONS + 2]);
        break;
    case 36:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 37:
        o->act[2]++;
        if (by != NULL) {
            by->grabAnswer = GRAB_KICKED_OFF;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, &VER_LABEL(D_006DD2D0, D_0071E650)[(u8)o->motionGroup * FLOOR_MOTIONS + 3]);
        break;
    case 38:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 50:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 0.0f, &VER_LABEL(D_006DD2D0, D_0071E650)[(u8)o->motionGroup * FLOOR_MOTIONS + 4]);
        break;
    case 51:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 52:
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
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        if (o->character == 1 && (o->hitFlags & 1) && o->kind == gGamePlayerNo[0] &&
            (o->ctrl.cur & 0x10) &&
            (o->ctrl.cur & 0x440)) {
            o->act[0] = 2;
            o->act[1] = VER(0x15, 0x1F);
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o);
            return;
        }
        stand_again(o, 15.0f);
        return;
    }
    if (by != NULL) {
        *(Vec3 *)by->carryMove = *(Vec3 *)o->lastMove;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
MotRef gKickOffMotions[1] = {
    { { 0x20, 0x0, 304, 304 } },
};

u8 gZombieBiteOrder[24] = {
    6, 0, 1, 0, 1, 0, 1, 0xFF, 6, 0, 1, 0, 1, 0, 1, 0xFF, 6, 0, 1, 0, 1, 0, 1, 0xFF,
};
#else
MotRef D_006DC460[1] = {
    { { 0x20, 0x0, 304, 304 } },
};

u8 D_006DD1A0[24] = {
    6, 0, 1, 0, 1, 0, 1, 0xFF, 6, 0, 1, 0, 1, 0, 1, 0xFF, 6, 0, 1, 0, 1, 0, 1, 0xFF,
};

MotRef D_006DD210[12] = {
    { { 0x60, 4, 3, 3 } }, { { 0x60, 4, 19, 19 } },
    { { 0x60, 4, 18, 18 } }, { { 0x60, 4, 4, 4 } },
    { { 0x60, 4, 5, 5 } }, { { 0x60, 6, 6, 6 } },
    { { 0x60, 4, 53, 53 } }, { { 0x60, 4, 69, 69 } },
    { { 0x60, 4, 68, 68 } }, { { 0x60, 4, 54, 54 } },
    { { 0x60, 4, 55, 55 } }, { { 0x60, 6, 56, 56 } },
};

MotRef D_006DD270[12] = {
    { { 0x60, 5, 10, 10 } }, { { 0x60, 5, 21, 21 } },
    { { 0x60, 5, 20, 20 } }, { { 0x60, 5, 11, 11 } },
    { { 0x60, 5, 12, 12 } }, { { 0x60, 6, 13, 13 } },
    { { 0x60, 5, 60, 60 } }, { { 0x60, 5, 71, 71 } },
    { { 0x60, 5, 70, 70 } }, { { 0x60, 5, 61, 61 } },
    { { 0x60, 5, 62, 62 } }, { { 0x60, 6, 63, 63 } },
};

MotRef D_006DD2D0[14] = {
    { { 0x60, 6, 23, 23 } }, { { 0x60, 6, 22, 22 } },
    { { 0x60, 6, 7, 7 } }, { { 0x60, 6, 8, 8 } },
    { { 0x60, 6, 9, 9 } }, { { 0x60, 6, 25, 25 } },
    { { 0x60, 6, 24, 24 } }, { { 0x60, 6, 73, 73 } },
    { { 0x60, 6, 72, 72 } }, { { 0x60, 6, 57, 57 } },
    { { 0x60, 6, 58, 58 } }, { { 0x60, 6, 59, 59 } },
    { { 0x60, 6, 75, 75 } }, { { 0x60, 6, 74, 74 } },
};
#endif
