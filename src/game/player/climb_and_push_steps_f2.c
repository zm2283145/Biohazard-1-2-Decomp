// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > climb_and_push_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters and the objects of a room: climbing on and off them, pushing them, and getting up. */

#include "common.h"
#include "climb_and_push_steps_f2.h"

MotRef D_0071DF40[2] = {
    {{16, 0, 247, 247}},
    {{16, 0, 248, 248}},
};

const char D_00752EB0[] = "%08x : Box04A: nboStartOshi    PLID %02d %s\n";

const char D_00752EE0[] = "%08x : Box04A: nboEndOshi      PLID %02d %s\n";

const char D_00752F10[] = "%08x : Box04A: nboStartMove    PLID %02d %s\n";

s16 D_006E77E0[8] = {
    8244, 8245, 8246, 8247, 8248, 8246, 0, 0,
};

const char D_00752B58[] = " ";

/* Steps 0x13 and 0x47: walks to its spot at an object and climbs over the low or the high one.
   Runs as entries 19 and 71 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepClimbOnto(DrawObjFull *o) {
    f32 v[3];

    o->moveFlags |= 0xF;
    o->status |= 0x2000;
    if (o->act[1] != 0x47 || (o->status & 0x1000000)) {
        o->noHitTimer = 0xFF;
    }
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        if (o->status & 0x1000000) {
            Grid_AddStander(o->unkCB0, o->kind);
        }
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->motionPassed = 0;
        if (o->status & 0x1000000) {
            if (is_session_submode_1_or_2() == 1) {
                if (is_session_offline() == 1) {
                    if (o->kind != 0) {
                        func_0068AA90(o->unkCB0, o->kind);
                    }
                } else if (is_session_up() == 0) {
                    func_0068AA90(o->unkCB0, o->kind);
                }
            } else {
                func_0068AA90(o->unkCB0, o->kind);
            }
        }
        goal_from_spot(o);
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            stop_root(o);
            or_primary_animation_track_flags_82(o);
            if (o->flags & 2) {
                switch (o->act[1]) {
                case 0x13:
                    Char_StartMotionRef(o, 0.0f, 10.0f, D_0071DF10);
                    break;
                case 0x47:
                    Char_StartMotionRef(o, 0.0f, 10.0f, D_0071DF18);
                    break;
                }
            }
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0xB;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[1]) {
        case 0x13:
            Char_StartMotionRef(o, 0.0f, Char_GetBlendByCondition(o), D_0071DF10);
            break;
        case 0x47:
            Char_StartMotionRef(o, 0.0f, Char_GetBlendByCondition(o), D_0071DF18);
            break;
        }
        start_ease(o);
        flCalcTransVelocity(0.0f, 20.0f, v, ((FlBone **)((Slot1468 *)o->model)->blockTable)[1]);
        add_to_goal(o, v);
        break;
    case 2:
        ease_to_goal(o);
        if (o->act[1] == 0x47 && animation_event_crosses_frame_candidate_00543460(o, 0, 250.0f, 1.0f) != 0) {
            o->act[2]++;
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 3:
        o->noHitTimer = 0xFF;
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_animation_track_flags_82(o);
        stand_again(o, 10.0f);
        break;
    }
}

/* Steps 0x14, 0x3B and 0x41: walks to its spot and climbs down, one motion for each.
   Runs as entries 20, 59 and 65 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepClimbDown(DrawObjFull *o) {
    f32 v[3];

    o->moveFlags |= 0xF;
    o->status |= 0x2000;
    o->noHitTimer = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        if (Char_IsAheadClear(o)) {
            func_0068AA90(o->unkCB0, o->kind);
        }
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->motionPassed = 0;
        if (Char_IsAheadClear(o)) {
            if (is_session_submode_1_or_2() == 1) {
                if (is_session_offline() == 1) {
                    if (o->kind != 0) {
                        Grid_AddStander(o->unkCB0, o->kind);
                    }
                } else if (is_session_up() == 0) {
                    Grid_AddStander(o->unkCB0, o->kind);
                }
            } else {
                Grid_AddStander(o->unkCB0, o->kind);
            }
        }
        goal_from_spot(o);
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            stop_root(o);
            or_primary_animation_track_flags_82(o);
            if (o->flags & 2) {
                switch (o->act[1]) {
                case 0x14:
                    Char_StartMotionRef(o, 0.0f, 10.0f, D_0071DF20);
                    break;
                case 0x3B:
                    Char_StartMotionRef(o, 0.0f, 10.0f, D_0071DF28);
                    break;
                case 0x41:
                    Char_StartMotionRef(o, 0.0f, 10.0f, D_0071DF30);
                    break;
                }
            }
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0xB;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[1]) {
        case 0x14:
            Char_StartMotionRef(o, 0.0f, Char_GetBlendByCondition(o), D_0071DF20);
            break;
        case 0x3B:
            Char_StartMotionRef(o, 0.0f, Char_GetBlendByCondition(o), D_0071DF28);
            break;
        case 0x41:
            Char_StartMotionRef(o, 0.0f, Char_GetBlendByCondition(o), D_0071DF30);
            break;
        }
        start_ease(o);
        flCalcTransVelocity(0.0f, 20.0f, v, ((FlBone **)((Slot1468 *)o->model)->blockTable)[1]);
        add_to_goal(o, v);
        break;
    case 2:
        ease_to_goal(o);
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_animation_track_flags_82(o);
        stand_again(o, 10.0f);
        break;
    }
}

/* Step 0x36: walks to the object it is to climb, waits until it may when others play along, and climbs onto it; by a
   height of 100 or 200 units.
   Runs as entry 54 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepClimbOntoRoomModel(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->status &= ~0x1000000;
        if (o->act[2] < 3) {
            o->act[2] = 0;
        } else {
            o->act[2] = 3;
        }
        break;
    case 2:
        o->status &= ~0x1000000;
        stand_again(o, 0.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->motionPassed = 0;
        o->standPos[0] = o->pos[0];
        o->standPos[2] = o->pos[2];
        o->actionAskedArg = o->act[3];
        func_0068BF70(o, o->unkCB0);
        goal_from_spot(o);
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            o->timer0 = gOptions.halfRate ? 600 : 1200;
            stop_root(o);
            or_primary_animation_track_flags_82(o);
            if (o->flags & 2) {
                switch ((u32)func_0068B270(o->unkCB0)) {
                case 100:
                default:
                    Char_StartMotionRef(o, 0.0f, 10.0f, D_0071DF10);
                    break;
                case 200:
                    Char_StartMotionRef(o, 0.0f, 10.0f, D_0071DF18);
                    break;
                }
            }
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            if (is_session_submode_1_or_2() == 1) {
                o->act[2] = 1;
                o->timer0 = gOptions.halfRate ? 600 : 1200;
            } else {
                o->act[2] = 3;
            }
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, Char_GetBlendByCondition(o));
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 3:
        o->act[2]++;
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->motionPassed = 0;
        o->status |= 0x1000000;
        if (is_session_submode_1_or_2() == 1) {
            if (is_session_offline() == 1) {
                if (o->kind != 0) {
                    Grid_AddStander(o->unkCB0, o->kind);
                }
            } else if (is_session_up() == 0) {
                Grid_AddStander(o->unkCB0, o->kind);
            }
        } else {
            Grid_AddStander(o->unkCB0, o->kind);
        }
        or_primary_animation_track_flags_82(o);
        switch ((u32)func_0068B270(o->unkCB0)) {
        case 100:
        default:
            Char_StartMotion(o, 0x202B, 0.0f, 10.0f);
            break;
        case 200:
            Char_StartMotion(o, 0x2053, 0.0f, 10.0f);
            break;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        stop_root(o);
        stand_again(o, 10.0f);
        break;
    }
}

/* Step 0xB2: pushes an object, faster when someone helps; whoever comes second keeps in step with the first.
   Runs as entry 178 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepPushRoomModel(DrawObjFull *o) {
    RoomObjRec *r = &gRoomObjects[o->unkCB0 & 0x1F];
    u8 j;
    DrawObjFull *p;
    f32 speed;
    u32 i;

    o->moveFlags |= 0xD;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC388);
        activate_actor_animation_track_banks(o);
    }
    if (r->used == 0 || !(r->flags & 1) || r->unk2C == 0) {
        o->status &= ~0x20000000;
        stand_again(o, 0.0f);
        return;
    }
    if (!(r->flags & 2)) {
        o->moveFlags &= 0xFFFE;
    }
    speed = D_00729410[o->character];
    for (i = 0; i < 4; i++) {
        if (o->kind != i && (r->unk27 & (1 << i))) {
            speed = 2.0f;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 8;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->act[2]++;
        stop_root(o);
        printf(D_00752EB0, gGame.playFrames, o->kind, (o->status & 0x20000000) ? D_00752B48 : D_00752B58);
        Grid_StartPush(o->unkCB0, o);
        break;
    case 1:
        o->act[2]++;
        o->timer0 = (u16)(50.0f / (1.25f * speed));
        ((ActorF2 *)o)->unkC58 = 0;
        if (o->status & 0x20000000) {
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC388);
            activate_actor_animation_track_banks(o);
        } else {
            for (j = 0; j < D_0023BE14; j++) {
                p = &gPlayers[j];
                if ((p->status & 0x20000000) && o->unkCB0 == p->unkCB0) {
                    or_primary_animation_track_flags_82(o);
                    Char_StartMotionRef(o, ((ActorF2 *)p)->motionTracks, 10.0f, D_006DC388);
                    activate_actor_animation_track_banks(o);
                }
            }
            stop_root(o);
        }
        break;
    case 2:
    case 4:
        tick_actor_animation_tracks_candidate(o, speed);
        ((ActorF2 *)o)->unkC58 += speed;
        break;
    case 3:
        stop_root(o);
        printf(D_00752EE0, gGame.playFrames, o->kind, (o->status & 0x20000000) ? D_00752B48 : D_00752B58);
        Grid_ReleasePusher(o->unkCB0, o);
        o->act[2] = 4;
        break;
    case 5:
        if (is_locally_controlled_actor(o) == 1) {
            printf(D_00752F10, gGame.playFrames, o->kind, (o->status & 0x20000000) ? D_00752B48 : D_00752B58);
            Grid_MarkFlag80(o->unkCB0);
        }
        o->act[2] = 1;
        break;
    }
    if (!(r->flags & 2) || ((ActorF2 *)r->unk2C)->act[0] != 1) {
        stop_root(o);
    }
}

/* Steps 0x35, 0x5E and 0x63: climbs the rungs that are left, then steps off the ladder.
   match: a goto here, as the original jumps the same way.
   Runs as entries 53, 94 and 99 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepLeaveLadder(DrawObjFull *o) {
    f32 d;

    o->moveFlags |= 0xF;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        o->motion = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 2;
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        stop_root(o);
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->standPos[1];
        o->moveHeading = o->standHeading;
        if (o->doorAction == 0xE) {
            d = 50.0f + o->moveStart[1] - o->pos[1];
            o->timer0 = (u16)((20.0f + flAbs(d)) / 50.0f);
            if (o->timer0 == 0) {
                o->act[2] = 3;
                goto play;
            }
            o->act[2] = 1;
            if (d < 0.0f) {
                if (o->motion != 0x205E) {
                    or_primary_animation_track_flags_82(o);
                    Char_StartMotion(o, 0x205E, 0.0f, o->motion == 0x205C ? 0.0f : 6.0f);
                }
                activate_actor_animation_track_banks(o);
            } else {
                if (o->motion != 0x205D) {
                    or_primary_animation_track_flags_82(o);
                    Char_StartMotion(o, 0x205D, 0.0f, o->motion == 0x205C ? 0.0f : 6.0f);
                }
                activate_actor_animation_track_banks(o);
            }
            break;
        }
        goto play;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1 && --o->timer0 == 0) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        goto play;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        or_primary_animation_track_flags_82(o);
        stop_root(o);
        switch (o->act[1]) {
        case 0x35:
            stand_again(o, 10.0f);
            break;
        case 0x5E:
            stand_again(o, 10.0f);
            break;
        case 0x63:
            start_step(o, 1, 0x74);
            break;
        }
        break;
    }
    return;
play:
    if (o->act[1] == 0x5E) {
        o->pos[1] = 50.0f + o->moveStart[1];
    }
    o->motionSpeed = 1.0f;
    or_primary_animation_track_flags_82(o);
    switch (o->act[1]) {
    case 0x35:
        Char_StartMotion(o, 0x2060, 0.0f, o->motion == 0x205C ? 0.0f : 6.0f);
        break;
    case 0x5E:
        Char_StartMotion(o, 0x2061, 0.0f, 6.0f);
        break;
    case 0x63:
        Char_StartMotionRef(o, 0.0f, o->motion == 0x205C ? 0.0f : 10.0f, D_0071DCF8);
        break;
    }
}

/* Step 0x60: lies down when it does not yet, waits, and gets up to the side its head is at.
   Runs as entry 96 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepLieThenGetUp(DrawObjFull *o) {
    f32 d;

    o->moveFlags |= 0x18;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 10;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x28;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->status &= ~0x68;
        o->status |= 8;
        stop_root(o);
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
    case 1:
        o->act[2]++;
        switch (o->motion) {
        case 0x1043:
            o->act[2] = 10;
            break;
        case 0x1044:
            o->act[2] = 10;
            break;
        default:
            switch (((ActorF2 *)o)->unkBB3) {
            case 0:
            case 1:
                Char_StartMotion(o, 0x1024, 0.0f, 10.0f);
                break;
            case 2:
                Char_StartMotion(o, 0x1025, 0.0f, 10.0f);
                break;
            case 3:
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            }
            break;
        }
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        if (gOptions.halfRate != 0) {
            d = ((ActorF2 *)o)->unk1E8 / 2.0f;
        } else {
            d = ((ActorF2 *)o)->unk1E8;
        }
        o->tiltStep = 1.0f / d;
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2] = 10;
            or_primary_animation_track_flags_82(o);
            Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 10:
        o->act[2]++;
        o->motionKind = 0x28;
        o->status &= ~0x68;
        o->status |= 8;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        switch (o->motion) {
        case 0x1043:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        case 0x1044:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        default:
            or_primary_animation_track_flags_82(o);
            if ((u16)(func_00346C50(o->pos, ((BonesOfModel *)o->model)->bones[21]->m[3]) - o->rot[1] + 0x4000) <
                0x8000) {
                Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, 10.0f);
            }
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 11:
        if (o->timer0 == 0) {
            o->act[2]++;
        } else {
            o->timer0--;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 12:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 13:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        if ((u16)(func_00346C50(o->pos, ((BonesOfModel *)o->model)->bones[21]->m[3]) - o->rot[1] + 0x4000) < 0x8000) {
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071DF40);
        } else {
            o->rot[1] += -0x8000;
            Char_StartMotionRef(o, 0.0f, 0.0f, D_0071DF48);
        }
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        break;
    case 14:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        stand_again(o, 10.0f);
        break;
    }
}

/* Step 0x2E: plays one of five motions up to a frame, waits there until it is told to go on, and plays the rest.
   Runs as entry 46 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepHoldMotionUntilTold(DrawObjFull *o) {
    u8 condition = o->condition;

    if (o->status & 8) {
        condition = 3;
    }
    o->moveFlags |= 0xC;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xF0;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        if (o->act[3] > 4) {
            o->act[2] = 10;
        } else {
            or_primary_animation_track_flags_82(o);
            Char_StartMotion(o, D_006E77E0[o->act[3]], 0.0f, 10.0f);
        }
        break;
    case 1:
        if (o->motionTracks[0].frame >= D_006E76F0[(u8)o->motionGroup][condition][o->act[3]]) {
            o->act[2]++;
        }
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 2:
        if (is_session_submode_1_or_2() == 1) {
            if (o->kind == gGame.playerNo && o->unkBD0 == 0) {
                o->act[2]++;
                serialize_actor_state_message_candidate(o, 1);
            }
        } else if (o->unkBD0 == 0) {
            o->act[2]++;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[o->act[3]], D_006E76F0[(u8)o->motionGroup][condition][o->act[3]], 10.0f);
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        break;
    case 10:
        if (o->unkBD0 == 0) {
            o->act[2] = 0xFF;
        }
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 0xFF:
    default:
        stand_again(o, 10.0f);
        break;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

MotRef D_0071DF10[1] = {
    {{0x10, 0x8a00, -32222, 8738}},
};

MotRef D_0071DF18[1] = {
    {{0x10, 0x0, 567, 567}},
};

MotRef D_0071DF20[1] = {
    {{0x10, 0x9a00, -28125, 547}},
};

MotRef D_0071DF28[1] = {
    {{0x10, 0x0, 566, 566}},
};

MotRef D_0071DF30[2] = {
    {{16, 0, 763, 763}},
    {{0, 0, 0, 0}},
};
