// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > held_by_enemy_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters who are held (action 5): one step for each way in which an enemy holds them. Each lasts until
   the character gets free or dies. */

#include "common.h"
#include "held_by_enemy_steps_f2.h"

MotRef D_0071E560[6] = {
    { { 0x60, 0, 3, 3 } }, { { 0x60, 0, 1, 1 } },
    { { 0x60, 0, 2, 2 } }, { { 0x60, 0, 53, 53 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 52, 52 } },
};

MotRef D_0071E6A0[6] = {
    { { 0x60, 4, 14, 14 } }, { { 0x60, 4, 26, 26 } },
    { { 0x60, 4, 16, 16 } }, { { 0x60, 4, 64, 64 } },
    { { 0x60, 4, 76, 76 } }, { { 0x60, 4, 66, 66 } },
};

MotRef D_0071E750[6] = {
    { { 0x60, 0, 8, 8 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 5, 5 } }, { { 0x60, 0, 58, 58 } },
    { { 0x60, 0, 52, 52 } }, { { 0x60, 0, 55, 55 } },
};

MotRef D_0071E780[4] = {
    { { 0x60, 0, 1, 1 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 52, 52 } },
};

MotRef D_0071E810[4] = {
    { { 0x60, 0, 2, 2 } }, { { 0x60, 0, 3, 3 } },
    { { 0x60, 0, 52, 52 } }, { { 0x60, 0, 53, 53 } },
};

MotRef D_0071E830[6] = {
    { { 0x60, 0, 1, 1 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 3, 3 } }, { { 0x60, 0, 51, 51 } },
    { { 0x60, 0, 52, 52 } }, { { 0x60, 0, 53, 53 } },
};

MotRef D_0071E860[4] = {
    { { 0x60, 0, 1, 1 } }, { { 0x60, 0, 2, 2 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 52, 52 } },
};

MotRef D_0071EA00[4] = {
    { { 0x60, 0, 1, 1 } }, { { 0x60, 0, 3, 3 } },
    { { 0x60, 0, 51, 51 } }, { { 0x60, 0, 53, 53 } },
};

Vec3 D_006DD910[2] = {
    { 20.0f, 0.0f, 75.0f },
    { 50.0f, 0.0f, 70.0f },
};

/* Step 0: turned the way a licker stands; free again, it staggers and stands, or falls when its health is gone.
   Runs as entry 0 of the table that Actor_RunActionFiveF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_HeldByLicker(DrawObjFull *o) {
    Enemy *by = NULL;
    DrawObjFull *who;
    u8 step = o->act[2];
    s32 left;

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
        if (!Enemy_HasActionTwoFlag(by)) {
            if (o->act[2] < 5) {
                o->act[2] = 5;
            }
        }
        if (o->grabSignal == GRAB_ENEMY_HURT && o->act[2] == 4 &&
            !(o->motionTracks[0].frame < o->motionTracks[0].unk8)) {
            o->act[2] = 5;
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
        who->grabKind = 3;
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
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E560[(u8)o->motionGroup * 3]);
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        *(Vec3 *)o->moveStart = *(Vec3 *)o->pos;
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        o->act[2]++;
        Char_TakeHitByKind(o, 2);
    case 4:
        left = o->timer2;
        if (left != 0) {
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, 8 - (s16)left, 8.0f);
            o->timer2--;
        }
        if (o->timer1 != 0) {
            o->timer1--;
            o->rot[1] += o->easeHeading;
            if (o->timer1 == 0) {
                o->rot[1] = Licker_GetFacingAngle(by);
            }
        } else if (animation_event_crosses_frame_candidate_00543460(o, 0, 12.0f, 1.0f)) {
            o->timer1 = gOptions.halfRate ? 5 : 10;
            o->easeHeading = (s16)((u16)Licker_GetFacingAngle(by) - (u16)o->rot[1]) / o->timer1;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 3);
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
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E560[(u8)o->motionGroup * 3 + 1]);
        break;
    case 6:
        if (o->hp > 1 && animation_event_crosses_frame_candidate_00543460(o, 0, 21.0f, 1.0f)) {
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E560[(u8)o->motionGroup * 3 + 2]);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 8;
        }
        break;
    case 7:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++;
        set_head_node_height_by_mode(o, 0);
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->status &= ~0x100000;
            if (o->type == ACTOR_TYPE_NPC) {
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
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        return;
    }
}

/* Step 2: turned to the enemy, who is told once the character is in place, and what its last movement was.
   Runs as entry 2 of the table that Actor_RunActionFiveF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_HeldFacingEnemy(DrawObjFull *o) {
    Enemy *by = NULL;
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
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            if (o->act[2] != 11) {
                o->act[2] = 0xFF;
            }
        }
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (by->targetIndex != o->kind) {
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
        by = (Enemy *)Char_Get(o->hitterType, o->hitterIndex);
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
        o->act[3] = Char_IsInFrontOf(o, by, 0) != 0;
        o->rot[1] = func_00346C50(o->pos, by->pos);
        by->hitWhere = o->act[3];
        by->grabKind = 2;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        o->rot[1] = func_00346C50(o->pos, by->pos);
        if (o->grabSignal == 0x62) {
            o->act[2]++;
            o->grabSignal = 0;
            Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E6A0[(u8)o->motionGroup * 3]);
            activate_actor_animation_track_banks(o);
        } else {
            tick_actor_animation_tracks_candidate(o, 1.0f);
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 2:
        o->rot[1] = func_00346C50(o->pos, by->pos);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E6A0[(u8)o->motionGroup * 3 + 1]);
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        o->act[2]++;
        Char_TakeHitByKind(o, 8);
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 5:
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 10;
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 9);
        }
        break;
    case 10:
        o->act[2]++;
        by->grabAnswer = GRAB_ESCAPED;
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E6A0[(u8)o->motionGroup * 3 + 2]);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 15.0f);
        return;
    }
    if (by != NULL) {
        *(Vec3 *)by->carryMove = *(Vec3 *)o->lastMove;
        return;
    }
}

/* Step 6: held where it stands, bitten at each end of its motion.
   Runs as entry 6 of the table that Actor_RunActionFiveF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_HeldWhereItStands(DrawObjFull *o) {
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
        who->grabKind = 7;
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
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E780[(u8)o->motionGroup * 2]);
        activate_actor_animation_track_banks(o);
        Char_TakeHitByKind(o, 0xE);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0xE);
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0xF);
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 6;
        }
        break;
    case 5:
        by->grabAnswer = GRAB_ESCAPED;
        or_primary_animation_track_flags_82(o);
        o->act[2] = 6;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 7:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E780[(u8)o->motionGroup * 2 + 1]);
        break;
    case 8:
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

/* Step 7: eased round to face the enemy, bitten, then pushes it away.
   Runs as entry 7 of the table that Actor_RunActionFiveF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_HeldFaceToFace(DrawObjFull *o) {
    Enemy *by = NULL;
    DrawObjFull *who;
    u8 step = o->act[2];
    f32 nf;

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
            if (o->act[2] < 3) {
                o->act[2] = 0xFF;
            } else if (o->act[2] < 5) {
                o->act[2] = 5;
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
        who->grabKind = 8;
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
        Char_StartMotionRef(o, 24.0f, 10.0f, &D_0071E750[(u8)o->motionGroup * 3]);
        activate_actor_animation_track_banks(o);
        *(Vec3 *)o->moveStart = *(Vec3 *)o->pos;
        o->moveHeading = by->rot[1] + 0x7FFF + 1;
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        o->timer3 = gOptions.halfRate ? 5.0f : 10.0f;
        break;
    case 3:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 5.0f : 10.0f;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0xC);
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0xD);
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
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E750[(u8)o->motionGroup * 3 + 1]);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 10:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        by->grabAnswer = 5;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E750[(u8)o->motionGroup * 3 + 2]);
        break;
    case 11:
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

/* Step 14: held in the water; after four bites it is dead.
   Runs as entry 14 of the table that Actor_RunActionFiveF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_HeldInWater(DrawObjFull *o) {
    u8 floor = 0;
    Enemy *by = NULL;
    DrawObjFull *who;
    u8 step = o->act[2];

    o->moveFlags |= 0x1B;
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
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (by->targetIndex != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            o->act[2] = 0xFF;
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
            start_step(o, 1, 0x4A);
            return;
        }
        o->unkB24 = who;
        o->grabPartner = who->character;
        who->grabHeld = 1;
        who->grabSignal = GRAB_CAUGHT;
        who->grabPartner = o->kind;
        who->unkB24 = o;
        who->grabKind = 19;
        o->act[3] = Char_IsInFrontOf(o, who, 0) != 0;
        o->timer0 = 3;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->rot[1] = (o->act[3] ? 0x8000 : 0) + (s16)func_00346C50(o->pos, by->pos);
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E810[(u8)o->motionGroup * 2]);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        o->act[2]++;
        Char_TakeHitByKind(o, 0x20);
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x21);
            if (o->timer0 != 0) {
                o->timer0--;
            } else {
                o->grabSignal = 0;
                if (o->hp > 1) {
                    o->act[2] = 5;
                } else {
                    o->act[2] = 6;
                }
            }
        }
        break;
    case 5:
        o->act[2] = 0xFF;
        by->grabAnswer = GRAB_ESCAPED;
        or_primary_animation_track_flags_82(o);
        break;
    case 6:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071E810[(u8)o->motionGroup * 2 + 1]);
        break;
    case 7:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->hp = 0;
            o->status |= 0x140;
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            start_step(o, 4, 8);
            o->status |= 0x400000;
            serialize_actor_state_message_candidate(o, 1);
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &floor, 3);
        if (floor == 3) {
            start_step(o, 1, 0x4A);
        } else {
            stand_again(o, 10.0f);
        }
        return;
    }
}

/* Step 15: kept at a bone of the enemy, and thrown back at the end.
   Runs as entry 15 of the table that Actor_RunActionFiveF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_HeldAtBoneThenThrown(DrawObjFull *o) {
    s16 heading;
    f32 spot[3];
    Vec3 gap;
    s32 left;
    f32 far;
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
        if (!Enemy_HasActionTwoFlag(by)) {
            if (o->act[2] < 5) {
                o->act[2] = 5;
            }
        }
        if (o->grabSignal == GRAB_ENEMY_HURT && o->act[2] == 4 &&
            !(o->motionTracks[0].frame < o->motionTracks[0].unk8)) {
            o->act[2] = 5;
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
        who->grabKind = 18;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->timer1 = 0;
        or_primary_animation_track_flags_82(o);
        gap.x = by->pos[0] - o->pos[0];
        gap.y = by->pos[1] - o->pos[1];
        gap.z = by->pos[2] - o->pos[2];
        ((f32 *)&gap)[1] = 0.0f;
        far = flAbs(flvecCalcLength(&gap)) / 150.0f;
        far = far > 1.0f ? 1.0f : far;
        flvecNormalize(&gap);
        Char_BlendTwoMotions(o, &D_0071E830[(u8)o->motionGroup * 3], &D_0071E830[(u8)o->motionGroup * 3 + 1],
                             1.0f - far);
        activate_actor_animation_track_banks(o);
        spot[0] = ((BonesOfModel *)by->model)->bones[29]->m[3][0];
        spot[2] = ((BonesOfModel *)by->model)->bones[29]->m[3][2];
        spot[1] = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, spot, 1.0f, 2.0f);
        heading = by->rot[1] + 0x7FFF + 1;
        Angle_Ease(&o->rot[1], &o->rot[1], &heading, 1.0f, 2.0f);
        break;
    case 3:
        o->act[2]++;
        advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(o, 1.0f, o->motionTracks[0].weight);
        Char_TakeHitByKind(o, 0x22);
        spot[0] = ((BonesOfModel *)by->model)->bones[29]->m[3][0];
        spot[2] = ((BonesOfModel *)by->model)->bones[29]->m[3][2];
        spot[1] = o->pos[1];
        interpolate_position_smooth(o->pos, o->pos, spot, 1.0f, 2.0f);
        heading = by->rot[1] + 0x7FFF + 1;
        Angle_Ease(&o->rot[1], &o->rot[1], &heading, 1.0f, 2.0f);
        break;
    case 4:
        if ((u8)advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(o, 1.0f, o->motionTracks[0].weight) == 2) {
            Char_TakeHitByKind(o, 0x23);
        }
        o->pos[0] = ((BonesOfModel *)by->model)->bones[29]->m[3][0];
        o->pos[2] = ((BonesOfModel *)by->model)->bones[29]->m[3][2];
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2]++;
        }
        heading = by->rot[1] + 0x7FFF + 1;
        Angle_Ease(&o->rot[1], &o->rot[1], &heading, 1.0f, 2.0f);
        break;
    case 5:
        by->grabAnswer = GRAB_ESCAPED;
        or_primary_animation_track_flags_82(o);
        o->act[2]++;
        o->rot[1] = by->rot[1] + 0x7FFF + 1;
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E830[(u8)o->motionGroup * 3 + 2]);
        o->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)o, 0xCB, 0);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 7:
        o->act[2]++;
        Char_StartMotion(o, 0x1042, 0.0f, 10.0f);
        o->contactFlags |= 1;
        o->timer0 = gOptions.halfRate ? 20 : 40;
        o->vel[2] = -16.0f;
        o->accel[2] = o->vel[2] / (f32)o->timer0;
        o->pushLocal[2] = o->vel[2] = o->vel[2] - o->accel[2];
        o->timer0--;
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? o->motionTracks[0].endFrame / 2.0f : o->motionTracks[0].endFrame);
        spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        if (o->timer0 != 0) {
            left = o->timer0 - 1;
            o->timer0 = left;
            o->pushLocal[2] = o->vel[2] = o->vel[2] - ((s16)left != 0 ? o->accel[2] : o->vel[2]);
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        Char_KnockDownF2(o, 0);
        break;
    }
}

/* Step 17: eased to a spot before the enemy or behind it, and turned as that one stands.
   Runs as entry 17 of the table that Actor_RunActionFiveF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_HeldAtSpotOfEnemy(DrawObjFull *o) {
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
        who->grabKind = 23;
        o->act[3] = Char_IsInFrontOf(o, who, 0) != 0;
        who->unkB1F = o->act[3];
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
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071EA00[(u8)o->motionGroup * 2 + 1]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071EA00[(u8)o->motionGroup * 2]);
        }
        spot = D_006DD910[o->act[3] & 1];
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
            if (o->act[3] == 0) {
                o->easeHeading = (s16)((u16)(by->rot[1] + 0x8000) - (u16)o->rot[1]) / o->timer1;
            } else {
                o->easeHeading = (s16)((u16)by->rot[1] - (u16)o->rot[1]) / o->timer1;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x28);
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x29);
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2]++;
        }
        break;
    case 5:
        by->grabAnswer = 4;
        or_primary_animation_track_flags_82(o);
        o->act[2] = 0xFF;
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        return;
    }
}

/* Step 18: held as the enemy stands, then dropped into the water.
   Runs as entry 18 of the table that Actor_RunActionFiveF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_HeldThenDroppedInWater(DrawObjFull *o) {
    u8 floor = 0;
    Enemy *by = NULL;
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
        if (o->type == ACTOR_TYPE_PLAYER) {
            if (by->targetIndex != o->kind) {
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
        by = (Enemy *)Char_Get(o->hitterType, o->hitterIndex);
        if (by == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = (DrawObjFull *)by;
        o->grabPartner = ((DrawObjFull *)by)->character;
        ((DrawObjFull *)by)->grabHeld = 1;
        ((DrawObjFull *)by)->grabSignal = GRAB_CAUGHT;
        ((DrawObjFull *)by)->grabPartner = o->kind;
        ((DrawObjFull *)by)->unkB24 = o;
        ((DrawObjFull *)by)->grabKind = 21;
        o->rot[1] = ((DrawObjFull *)by)->rot[1];
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0071E860[(u8)o->motionGroup * 2]);
        o->rot[1] = by->rot[1];
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        o->act[2]++;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        o->pos[1] = o->waterY - 160.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -32.0f, &D_0071E860[(u8)o->motionGroup * 2 + 1]);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            start_step(o, 1, 0x4A);
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        Coll_GetFloorHeight(o->pos, &floor, 3);
        if (floor == 3) {
            start_step(o, 1, 0x4A);
        } else {
            stand_again(o, 10.0f);
        }
        return;
    }
}
