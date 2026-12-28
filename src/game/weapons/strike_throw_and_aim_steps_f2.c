// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > weapons > strike_throw_and_aim_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters with a weapon: a row of blows, a single shot or throw, and aiming while they walk. */

#include "common.h"
#include "strike_throw_and_aim_steps_f2.h"
#include "enums/actor_type.h"

MotRef D_0071E030[2] = {
    {{32, 0, 303, 303}},
    {{32, 0, 302, 302}},
};

MotRef D_0071E040[2] = {
    {{32, 0, 304, 304}},
    {{32, 0, 305, 305}},
};

MotRef D_0071E050[2] = {
    {{32, 0, 306, 306}},
    {{32, 0, 307, 307}},
};

u32 D_00732720[8] = {
    0xC11A147BU, 0x00000000U, 0xC0B428F6U, 0x00000006U, 0xC0B428F6U, 0x00000034U, 0xC11A147BU, 0x0000003EU,
};

u32 D_00732740[8] = {
    0xBF99999AU, 0x00000000U, 0xBF99999AU, 0x00000006U, 0xBF99999AU, 0x00000034U, 0xBF99999AU, 0x0000003EU,
};

u32 D_00732760[8] = {
    0x40D51EB8U, 0x00000000U, 0xC0EAE148U, 0x00000006U, 0xC0EAE148U, 0x00000034U, 0x40D33333U, 0x0000003EU,
};

u32 D_00732780[8] = {
    0x3FA1298DU, 0x00000000U, 0xBFF0F628U, 0x00000006U, 0xBFF0F628U, 0x00000034U, 0x3FA1298DU, 0x0000003EU,
};

u8 D_007327A0[48] = {
    0x20, 0x27, 0x73, 0, 4, 0, 0, 0, 0x40, 0x27, 0x73, 0, 4, 0, 0, 0, 0x60, 0x27, 0x73, 0, 4, 0, 0, 0,
    0,    0,    0,    0, 0, 0, 0, 0, 0x80, 0x27, 0x73, 0, 4, 0, 0, 0, 0,    0,    0,    0, 0, 0, 0, 0,
};

extern u32 D_007293E0[];

u32 D_007293E0[12] = {
    0x41600000U, 0x41D00000U, 0x41400000U, 0x41C00000U, 0x41F00000U, 0x42200000U, 0x00249E40U,
    (u32)D_007293E0, 0x00249E48U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00732850[4] = {
    0x30033077U, 0x30053079U, 0x307A3078U, 0x307C307AU,
};

u32 D_006F17C0[100] = {
    0x20032003U, 0x00000000U, 0x00000000U, 0x302D0000U, 0x30033001U, 0x30053004U, 0x30063002U, 0x30083007U,
    0x20032003U, 0x00000000U, 0x00000000U, 0x302D0000U, 0x3010300EU, 0x30123011U, 0x3013300FU, 0x30153014U,
    0x30173016U, 0x00000000U, 0x30180000U, 0x00000000U, 0x301B3019U, 0x301D301CU, 0x301E301AU, 0x3020301FU,
    0x30223021U, 0x00000000U, 0x00000000U, 0x00000000U, 0x30253023U, 0x30273026U, 0x30283024U, 0x302A3029U,
    0x302C302BU, 0x00000000U, 0x00000000U, 0x302D0000U, 0x30333031U, 0x30353034U, 0x30363032U, 0x30383037U,
    0x303A3039U, 0x00000000U, 0x00000000U, 0x303B0000U, 0x3041303FU, 0x30433042U, 0x30443040U, 0x30463045U,
    0x20032003U, 0x30483047U, 0x00003049U, 0x00000000U, 0x3010300EU, 0x30123011U, 0x304B300FU, 0x304D304CU,
    0x30173016U, 0x00000000U, 0x30180000U, 0x00000000U, 0x3050304EU, 0x30523051U, 0x3053304FU, 0x30553054U,
    0x30573056U, 0x00000000U, 0x30580000U, 0x00000000U, 0x30643062U, 0x30663065U, 0x30673063U, 0x30693068U,
    0x20032003U, 0x306B306AU, 0x0000306CU, 0x00000000U, 0x3050304EU, 0x30523051U, 0x305F304FU, 0x30613060U,
    0x30573056U, 0x00000000U, 0x30580000U, 0x00000000U, 0x306F306DU, 0x30713070U, 0x3072306EU, 0x30743073U,
    0x30763075U, 0x00000000U, 0x00000000U, 0x00000000U, 0x307F307DU, 0x307F307FU, 0x3080307EU, 0x30803080U,
    0x307F307FU, 0x00000000U, 0x00000000U, 0x00000000U,
};

/* Whether it aims up (0), ahead (1) or down (2).
   File 2 only. */
static inline void pick_aim_height(DrawObjFull *o) {
    if (flAbs(o->aimPitch) <= 0x1555) {
        o->aimHeight = 1;
    } else if (o->aimPitch > 0) {
        o->aimHeight = 0;
    } else {
        o->aimHeight = 2;
    }
}

/* Counts a blow of our own character.
   File 2 only. */
static inline void count_own_shot(DrawObjFull *o) {
    if (is_locally_controlled_actor(o) == 1) {
        D_00389695[0] = 1;
        D_00389658[0]++;
    }
}

/* Strikes up to three times, each blow from its own frame on, high, ahead or low as it aims; a blow that hits a wall
   ends the row.
   Runs as entry 13 of the table that Char_StepWeaponAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepRowOfBlows(DrawObjFull *o) {
    u16 style = D_006E5945[(u16)o->weaponKind].kind;
    BlowTimes *times;
    s32 event;

    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
    pick_aim_height(o);
    times = D_007293F8[o->aimHeight];
    if (o->act[2] >= 2 && o->act[2] < 0x14) {
        event = o->touched;
        if (event != 0) {
            o->touched = 0;
            if (o->touch1Type == 0xFF && o->touch1Index == 0xFF && o->touch2Type == 0xFF && o->touch2Index == 0xFF) {
                switch ((u8)event) {
                case 1:
                    o->act[2] = 0x14;
                    o->contactFlags |= 1;
                    request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 5);
                    break;
                case 2:
                    break;
                }
            }
        }
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 1;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->fired = 1;
    case 1:
        o->act[2]++;
        switch (o->aimHeight) {
        case 1:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E028);
            break;
        case 0:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E048);
            break;
        case 2:
            Char_StartMotion(o, D_0073285E[style].v, 0.0f, 10.0f);
            break;
        }
        o->act[3] = 0;
        o->timer0 = 0;
        count_own_shot(o);
        break;
    case 2:
    case 12:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            func_00557680(o);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (!(((ActorF2 *)o)->motionTracks < times->second)) {
            o->act[2] = 4;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 4:
        o->act[2]++;
        o->contactFlags |= 1;
        switch (o->aimHeight) {
        case 1:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E030);
            break;
        case 0:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E050);
            break;
        case 2:
            Char_StartMotionRef(o, 0.0f, 16.0f, D_0071E058);
            break;
        }
        count_own_shot(o);
        break;
    case 5:
    case 13:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            func_00557680(o);
        }
        if (o->aimHeight == 2) {
            o->actionFlags |= 2;
            evaluate_curve_matrix(D_003967EC[o->handItem].model, (CurveRef *)D_007327A0, ((SecondMotion *)o)->at);
        }
        break;
    case 6:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (!(((ActorF2 *)o)->motionTracks < times->third)) {
            o->act[2] = 7;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 7:
        o->act[2]++;
        o->contactFlags |= 1;
        switch (o->aimHeight) {
        case 1:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E038);
            break;
        case 0:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E058);
            break;
        case 2:
            Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4E0);
            break;
        }
        count_own_shot(o);
        break;
    case 8:
    case 14:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            func_00557680(o);
        }
        break;
    case 9:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (!(((ActorF2 *)o)->motionTracks < times->fourth)) {
            o->act[2] = 10;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 10:
        o->act[2]++;
        o->contactFlags |= 1;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E040);
        count_own_shot(o);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            func_00557680(o);
        }
        break;
    case 20:
        o->act[2]++;
        Char_StartMotion(o, o->aimHeight + 0x300B, 0.0f, 6.0f);
        break;
    case 21:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_00557680(o);
        }
        break;
    }
}

/* Fires or throws once, then puts the weapon in place again; with empty hands it stands.
   Runs as entries 11 and 18 of the table that Char_StepWeaponAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepSingleShot(DrawObjFull *o) {
    u8 ended;
    u8 event;
    u8 row;

    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    pick_aim_height(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 20;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->timer0 = gOptions.halfRate ? 60 : 120;
        o->timer1 = 0;
        o->act[3] = 0;
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_0038ADE4[0]++;
        }
    case 20:
        o->fired = 1;
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, D_006F17BA[D_006E5945[(u16)o->weaponKind].kind][o->aimHeight], 0.0f, 4.0f);
        activate_actor_animation_track_banks(o);
        o->act[2]++;
        break;
    case 21:
        ended = tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        event = 0;
        if (o->touched) {
            event = o->touched;
            o->touched = 0;
            if (o->touch1Type == 0xFF && o->touch1Index == 0xFF && o->touch2Type == 0xFF && o->touch2Index == 0xFF) {
                event++;
            } else {
                event = 1;
            }
        }
        switch (D_006E5945[(u16)o->weaponKind].kind) {
        case 6:
        default:
            if (ended == 1) {
                o->act[2]++;
                if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGame.playerNo) {
                    o->status |= 0x80000000;
                    func_00631C50(o);
                }
            }
            break;
        case 9:
            switch (event) {
            case 1:
            case 2:
                if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGame.playerNo && gRoomItemId[o->handItem][0] != 0x6C) {
                    o->status |= 0x80000000;
                    func_00631C50(o);
                }
                break;
            case 3:
                break;
            }
            break;
        }
        break;
    case 22:
        o->act[2]++;
        o->contactFlags |= 1;
        row = o->act[1] == 0xB ? 6 : 9;
        Char_StartMotion(o, D_006F17C4[row][o->aimHeight], 0.0f, 10.0f);
        break;
    case 23:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            if ((u16)o->weaponKind == 0) {
                o->act[2]++;
            } else if (o->kind == gGame.playerNo) {
                start_step(o, 2, 1);
            } else {
                o->act[0] = 2;
                *(u8 *)&o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
        }
        break;
    case 24:
        o->act[2]++;
        row = o->act[1] == 0xB ? 6 : 9;
        Char_StartMotion(o, D_006F17B8[row][0], 0.0f, 10.0f);
        break;
    case 25:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            stand_again(o, 10.0f);
        }
        break;
    }
}

/* Step 0x32: walks with the weapon drawn, follows the target with it, and fires, again and again with a weapon that
   can.
   match: a goto here, as the original jumps the same way.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepAimWhileWalking(DrawObjFull *o) {
    f32 speed;
    u32 flags;
    u16 style;
    u8 height;
    u32 tracked;
    u8 ended;

    switch ((u8)Char_TakeMotionChange(o)) {
    case 1:
        o->act[2] = 0;
        break;
    case 2:
        stand_again(o, 0.0f);
        serialize_actor_state_message_candidate(o, 1);
        return;
    }
    o->weaponKind = Char_GetHeldWeaponKind(o);
    style = D_006E5945[(u16)o->weaponKind].kind;
    flags = gWeapons[(u16)o->weaponKind].flags;
    tracked = flags & 2;
    height = o->aimHeight;
    if (tracked) {
        if (o->aimPitch == 0) {
            o->aimHeight = 1;
        } else if (o->aimPitch > 0) {
            o->aimHeight = 0;
        } else {
            o->aimHeight = 2;
        }
    } else {
        pick_aim_height(o);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 10;
        o->motionKind = 0x80;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        o->flags &= ~0x800;
        o->motion = 0;
    case 10:
        or_primary_animation_track_flags_82(o);
        if (tracked) {
            func_005A7750(o, 2);
            if (func_005A8320(o)) {
                advance_actor_animation_track_and_extract_motion_candidate(o, 0, 1.0f);
            }
        } else {
            Char_StartMotion(o, D_006F17B2[style][o->aimHeight], 0.0f, 10.0f);
        }
        activate_actor_animation_track_banks(o);
        o->act[2]++;
        o->act[3] = 0;
        break;
    case 11:
        if (tracked) {
            Char_AdvanceWithAimTrack((TrackedCharF2 *)o, 1.0f);
            advance_actor_animation_track_and_extract_motion_candidate(o, 0, 1.0f);
        } else {
            tick_actor_animation_tracks_candidate(o, 1.0f);
        }
        Char_TurnRootMoveToStick(o);
        func_005A8320(o);
        Char_StopAtTarget(o);
        Room_ClearUnusedScratch(o);
        if (o->aimHeight != height) {
            o->act[2] = 10;
        }
        break;
    case 20:
        if (gRoomItemCount[o->handItem][0] == 0 && (o->kind == gGame.playerNo || o->type == ACTOR_TYPE_NPC)) {
            request_actor_sound_or_class1_remap(o, 1);
            o->act[2] = 10;
            return;
        }
        o->unkD10[0] = 4;
        if (tracked) {
            func_005A7750(o, 1);
            if (flags & 8) {
                activate_actor_animation_track_banks(o);
            }
            advance_actor_animation_track_and_extract_motion_candidate(o, 0, 1.0f);
        } else {
            Char_StartMotion(o, D_006F17B2[style][o->aimHeight], 0.0f, 10.0f);
        }
        o->status |= 0x80000000;
        func_00631C50(o);
        o->timer0 = 0;
        o->act[2]++;
        break;
    case 21:
        if (tracked) {
            speed = 1.0f;
            ended = Char_AdvanceWithAimTrack((TrackedCharF2 *)o, speed);
            advance_actor_animation_track_and_extract_motion_candidate(o, 0, 1.0f);
        } else {
            speed = 1.0f;
            ended = tick_actor_animation_tracks_candidate(o, speed);
        }
        Char_TurnRootMoveToStick(o);
        func_005A8320(o);
        Char_StopAtTarget(o);
        Room_ClearUnusedScratch(o);
        goto fire;
    case 22:
        o->act[2]++;
        Char_StartWeaponKindMotion(o, 1);
        speed = 1.0f;
        ended = Char_AdvanceWithAimTrack((TrackedCharF2 *)o, speed);
        goto fire;
    case 23:
        speed = 1.0f;
        ended = Char_AdvanceWithAimTrack((TrackedCharF2 *)o, speed);
        advance_actor_animation_track_and_extract_motion_candidate(o, 0, 1.0f);
        goto fire;
    }
    return;
fire:
    if (!(flags & 8)) {
        if (ended == 1) {
            o->motionSpeed = speed;
            o->act[2] = 10;
        }
    } else {
        if (ended == 1) {
            switch (D_006E5945[(u16)o->weaponKind].kind) {
            case 8:
                func_005A7750(o, 1);
                break;
            default:
                break;
            }
            o->act[2] = 21;
        }
        if (o->timer0++ >= 3) {
            o->status |= 0x80000000;
            func_00631C50(o);
            if (o->act[3] < 0xFF) {
                o->act[3]++;
            }
            o->timer0 = 0;
        }
    }
}
