// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > held_by_gamma_hunter_f2.c */
#include "common.h"
/* Character action 5 steps while held by an enemy. */

#include "held_grabbed.h"

#ifdef VERSION_F2

/* BOTH GAMES | include > held_by_gamma_hunter.h */


#ifdef VERSION_F2
#define PLAY_SPLASH(o) Actor_PlayKindSound(o, 2, 0)
#else
#define PLAY_SPLASH(o) play_footstep_sound(o, 2)
#endif

/* The character's motions, six for each motion group: caught, bitten, swallowed, let go, landing, landing in water. */
/* Where it hangs in the jaws. */

#endif

/* Each step transforms one of two joint offsets into world space. */
Vec3 D_006DD8C8 = { -1.7f, 13.0f, 1.5f };

Vec3 D_006DD8D8 = { -1.7f, 13.0f, 1.5f };

Vec3 D_006DD8E8 = { -1.7f, 13.0f, 1.5f };

Vec3 D_006DD8F8 = { -1.7f, 13.0f, 1.5f };

MotRef gHeldInJawsMotions[12] = {
    { { 0x60, 0, 3, 3 } }, { { 0x60, 0, 4, 4 } },
    { { 0x60, 0, 5, 5 } }, { { 0x60, 0, 6, 6 } },
    { { 0x10, 0, 500, 500 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 53, 53 } }, { { 0x60, 0, 54, 54 } },
    { { 0x60, 0, 55, 55 } }, { { 0x60, 0, 56, 56 } },
    { { 0x10, 0, 500, 500 } }, { { 0x60, 0, 52, 52 } },
};

MotRef gHeldInLeapingJawsMotions[12] = {
    { { 0x60, 0, 7, 7 } }, { { 0x60, 0, 4, 4 } },
    { { 0x60, 0, 5, 5 } }, { { 0x60, 0, 6, 6 } },
    { { 0x10, 0, 500, 500 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 57, 57 } }, { { 0x60, 0, 54, 54 } },
    { { 0x60, 0, 55, 55 } }, { { 0x60, 0, 56, 56 } },
    { { 0x10, 0, 500, 500 } }, { { 0x60, 0, 52, 52 } },
};

/* Puts the character in the jaws (bone 19), at an offset in their space.
   File 2 only. */
static inline void hang_from_jaws(DrawObjFull *o, Enemy *by, Vec3 *at) {
    flvecApplyMat33_2(at, ACTOR_BONES(by)[19]->world);
    o->pos[0] = at->x + ACTOR_BONES(by)[19]->world[3][0];
    o->pos[1] = at->y + ACTOR_BONES(by)[19]->world[3][1];
    o->pos[2] = at->z + ACTOR_BONES(by)[19]->world[3][2];
    o->pos[0] -= ACTOR_BONES(o)[2]->local[3][0];
    o->pos[1] -= ACTOR_BONES(o)[2]->local[3][1];
    o->pos[2] -= ACTOR_BONES(o)[2]->local[3][2];
}

/* Action 5, step 19: caught by a gamma hunter from the front. It turns to the hunter, hangs in its jaws while it bites,
   and is swallowed when the hunter says so (GRAB_KILL). When it gets away it falls to the floor or into the water.
   File 2 only. */
void Char_HeldInJaws(DrawObjFull *o) {
    Enemy *by = NULL;
    DrawObjFull *who;
    f32 floor;
    u8 step;
    u8 ground;
    s16 turn;

    ground = 0;
    step = o->act[2];
    o->moveFlags |= VER(0x1F, 0x1B);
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
        if (o->type == 0) {
            if (by->targetIndex != o->kind) {
                switch (o->act[2]) {
                case 0:
                case 1:
                case 2:
                case 3:
                    o->act[2] = 0xFF;
                    break;
                case 4:
                    o->act[2] = 5;
                    break;
                }
            }
        }
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                o->act[2] = 5;
                break;
            }
        }
    }
    if (o->act[2] >= 5) {
        o->moveFlags &= ~1;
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
        who->grabKind = 0x18;
        turn = who->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E880[(u8)o->motionGroup * 6]);
        turn = by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        turn = by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        break;
    case 3: {
        Vec3 at;

        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &D_0071E880[(u8)o->motionGroup * 6 + 1]);
        activate_actor_animation_track_banks(o);
        o->rot[1] = by->rot[1] + 0x8000;
        at = D_006DD8C8;
        hang_from_jaws(o, by, &at);
        VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x2A);
        break;
    }
    case 4: {
        Vec3 at;

        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x2B);
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 10;
            return;
        }
        at = D_006DD8D8;
        hang_from_jaws(o, by, &at);
        break;
    }
    case 5:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E880[(u8)o->motionGroup * 6 + 3]);
        activate_actor_animation_track_banks(o);
        if (by != NULL) {
            by->grabAnswer = GRAB_ESCAPED;
            o->rot[1] = by->rot[1] + 0x8000;
        }
        break;
    case 6:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        ground = 0;
        if (o->inWater) {
            floor = Coll_GetFloorHeight(o->pos, &ground, 0xFF) - 0.1f;
            if (ground == 2 || ground == 0) {
                if (o->pos[1] + o->rootMove[1] < floor) {
                    o->act[2]++;
                    o->rootMove[1] = 0.0f;
                    o->pos[1] = floor;
                }
            } else {
                if (o->pos[1] + o->rootMove[1] < o->waterY - 220.0f) {
                    o->act[2] = 20;
                    o->rootMove[1] = 0.0f;
                    o->pos[1] = o->waterY - 220.0f;
                }
                if (o->pos[1] > o->waterY && o->pos[1] + o->rootMove[1] <= o->waterY) {
                    PLAY_SPLASH(o);
                }
            }
        } else {
            floor = Coll_GetFloorHeight(o->pos, &ground, 0xFF) - 0.1f;
            if (o->pos[1] + o->rootMove[1] < floor) {
                o->act[2]++;
                o->rootMove[1] = 0.0f;
                o->pos[1] = floor;
            }
        }
        break;
    case 7:
        o->act[2]++;
        if (!o->inWater) {
            spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        }
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E880[(u8)o->motionGroup * 6 + 4]);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            start_step(o, 3, 0x10);
        }
        return;
    case 10:
        o->act[2]++;
        o->hp = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E880[(u8)o->motionGroup * 6 + 2]);
        o->rot[1] = by->rot[1] + 0x8000;
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->status |= VER(0x120, 0x140);
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            start_step(o, 4, 8);
            o->status |= VER(0x1000, 0x400000);
            serialize_actor_state_message_candidate(o, 1);
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        if (o->motionTracks[0].frame >= 124.0f) {
            o->visible = 0;
        }
        break;
    case 20:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -32.0f, &D_0071E880[(u8)o->motionGroup * 6 + 5]);
        break;
    case 21:
        if (o->motionTracks[0].event & 0x10) {
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            o->pushLocal[1] = 60.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            start_step(o, 1, 0x4A);
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &ground, 3);
        if (ground == 3) {
            start_step(o, 1, 0x4A);
            return;
        }
        stand_again(o, 10.0f);
        break;
    }
}

/* Action 5, step 20: caught by a gamma hunter that leapt at it; otherwise as Char_HeldInJaws, but a hunter that is hurt
   before it bites lets the character go standing.
   File 2 only. */
void Char_HeldInLeapingJaws(DrawObjFull *o) {
    Enemy *by = NULL;
    DrawObjFull *who;
    f32 floor;
    u8 step;
    u8 ground;
    s16 turn;

    ground = 0;
    step = o->act[2];
    o->moveFlags |= VER(0x1F, 0x1B);
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        start_step(o, 1, 0x4A);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (by->targetIndex != o->kind) {
                switch (o->act[2]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                    o->act[2] = 5;
                    break;
                }
            }
        }
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 2:
            case 3:
                o->act[2] = 0xFF;
                break;
            case 4:
                o->act[2] = 5;
                break;
            }
        }
    }
    if (o->act[2] >= 5) {
        o->moveFlags &= ~1;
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
            start_step(o, 1, 0x4A);
            return;
        }
        o->unkB24 = who;
        o->grabPartner = who->character;
        who->grabHeld = 1;
        who->grabSignal = GRAB_CAUGHT;
        who->grabPartner = o->kind;
        who->unkB24 = o;
        who->grabKind = 0x19;
        turn = who->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E8E0[(u8)o->motionGroup * 6]);
        turn = by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        turn = by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &turn, 1.0f, 2.0f);
        break;
    case 3: {
        Vec3 at;

        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -8.0f, &D_0071E8E0[(u8)o->motionGroup * 6 + 1]);
        activate_actor_animation_track_banks(o);
        o->rot[1] = by->rot[1] + 0x8000;
        at = D_006DD8E8;
        hang_from_jaws(o, by, &at);
        VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x2C);
        break;
    }
    case 4: {
        Vec3 at;

        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            VER_LABEL(Char_TakeHitByKind, func_0063BEF0)(o, 0x2D);
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 10;
            return;
        }
        at = D_006DD8F8;
        hang_from_jaws(o, by, &at);
        break;
    }
    case 5:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E8E0[(u8)o->motionGroup * 6 + 3]);
        activate_actor_animation_track_banks(o);
        if (by != NULL) {
            by->grabAnswer = GRAB_ESCAPED;
            o->rot[1] = by->rot[1] + 0x8000;
        }
        break;
    case 6:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        ground = 0;
        if (o->inWater) {
            floor = Coll_GetFloorHeight(o->pos, &ground, 0xFF) - 0.1f;
            if (ground == 2 || ground == 0) {
                if (o->pos[1] + o->rootMove[1] < floor) {
                    o->act[2]++;
                    o->rootMove[1] = 0.0f;
                    o->pos[1] = floor;
                }
            } else {
                if (o->pos[1] + o->rootMove[1] < o->waterY - 220.0f) {
                    o->act[2] = 20;
                    o->rootMove[1] = 0.0f;
                    o->pos[1] = o->waterY - 220.0f;
                }
                if (o->pos[1] > o->waterY && o->pos[1] + o->rootMove[1] <= o->waterY) {
                    PLAY_SPLASH(o);
                }
            }
        } else {
            floor = Coll_GetFloorHeight(o->pos, &ground, 0xFF) - 0.1f;
            if (o->pos[1] + o->rootMove[1] < floor) {
                o->act[2]++;
                o->rootMove[1] = 0.0f;
                o->pos[1] = floor;
            }
        }
        break;
    case 7:
        o->act[2]++;
        if (!o->inWater) {
            spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        }
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E8E0[(u8)o->motionGroup * 6 + 4]);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            start_step(o, 3, 0x10);
        }
        return;
    case 10:
        o->act[2]++;
        o->hp = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E8E0[(u8)o->motionGroup * 6 + 2]);
        o->rot[1] = by->rot[1] + 0x8000;
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->status |= VER(0x120, 0x140);
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            start_step(o, 4, 8);
            o->status |= VER(0x1000, 0x400000);
            serialize_actor_state_message_candidate(o, 1);
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        if (o->motionTracks[0].frame >= 124.0f) {
            o->visible = 0;
        }
        break;
    case 20:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -32.0f, &D_0071E8E0[(u8)o->motionGroup * 6 + 5]);
        break;
    case 21:
        if (o->motionTracks[0].event & 0x10) {
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            o->pushLocal[1] = 60.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            start_step(o, 1, 0x4A);
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &ground, 3);
        if (ground == 3) {
            start_step(o, 1, 0x4A);
            return;
        }
        stand_again(o, 10.0f);
        break;
    }
}


