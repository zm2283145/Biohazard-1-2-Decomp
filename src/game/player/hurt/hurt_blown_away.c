// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > player > hurt > hurt_blown_away.c */
/* A character knocked off its feet: it flies, lands, slides to a stop and lies there. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "game_player_decls.h"
#include "game_player_hurt_decls.h"
#include "hurt_blown_away.h"
#include "enums/condition.h"

#define TWO_PI 6.2831855f

#ifdef VERSION_F2
Vec3 gBlownDirection = { 0.0f, 0.0f, 1.0f };
#else
FlightDef D_006D6DB0[4] = {
    { 4.0f, 250.0f, 1.5f, 0.1f, 16.0f },
    { 4.0f, 250.0f, 1.5f, 0.1f, 16.0f },
    { 4.0f, 150.0f, 2.5f, 0.1f, 16.0f },
    { 4.0f, 150.0f, 2.5f, 0.1f, 16.0f },
};

Vec3 D_006D6EF0 = {
    0.0f, 0.0f, 1.0f,
};

Vec3 D_006D6F10 = {
    0.0f, 0.0f, 1.0f,
};
#endif

#ifdef VERSION_F1
/* A character is hit: it turns to or from the hit and staggers, or for a hard hit (strength 2) falls and slides, or
   crawls when there is no room behind it. In deep water it has its own motions. Its push is kept within 10 a frame.
   File 1 only. */
void Char_StepStruck(DrawObjFull *o) {
    Vec3 dir = D_006D6EF0;
    u8 kind;
    u8 ground;
    DrawObjFull *by;
    FlightDef *d;
    f32 frames;
    f32 floor;
    s32 blocked;
    s32 back;
    u8 condition;
    s16 motion;

    o->moveFlags |= 8;
    if (o->hitStrength) {
        o->noHitTimer = 0xFF;
    }
    if (o->hitFlags & 1) {
        o->noHitTimer = 0;
    }
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        if (o->hitStrength == 0) {
            o->noHitTimer = gOptions.halfRate ? 5 : 10;
        }
        if (o->hitFlags & 1) {
            request_class0_actor_sound(o, random_number(1) % 2 + 8);
        } else {
            request_random_actor_sound_variant(o);
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        switch (o->hitterType) {
        case 9:
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
            switch (o->hitterOwnerType) {    /* SLES_515.89 looks up who owns the thing that hit, as File 2 does */
            case 0:
            case 1:
                by = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
                break;
            default:
                by = o->partner;
                break;
            }
#else
            by = o->partner;
#endif
            break;
        default:
            by = Char_Get(o->hitterType, o->hitterIndex);
            break;
        }
        if (by == NULL) {
            dir = *(Vec3 *)o->hitDir;
            if (!(flAbs(dir.y) < 1.0f)) {
                dir = *(Vec3 *)o->forward;
            }
        } else if (o->unk14C == 0) {
            dir.x = o->pos[0] - by->pos[0];
            dir.y = o->pos[1] - by->pos[1];
            dir.z = o->pos[2] - by->pos[2];
            flvecNormalize(&dir.x);
        } else {
            flvecRotY(&dir.x, TWO_PI * (s32)(u16)(by->rot[1] + ((s16)o->unk14C << 8)) / 65536.0f);
        }
        o->act[3] = (flvecInnerProduct(o->forward, &dir.x) < 0.0f) ^ 1;
        blocked = Char_ProbeAhead(o, 0x1FFFF, 0, o->act[3] ? 60.0f : -60.0f) != 0;
        if (blocked) {
            blocked = lookup_actor_current_descriptor_motion_variant_entry_candidate(o, 0x1FF) != 0;
        }
        if (dir.x == 0.0f) {
            dir.x = 0.0001f;
        }
        o->rot[1] = flConvertRtoS(flArcTan2(dir.x, dir.z));
        if (o->act[3] == 0) {
            o->rot[1] += 0x8000;
        }
        if (o->inWater) {
            ground = 0;
            Coll_GetFloorHeight(o->pos, &ground, 0xFF);
            if (ground == 3) {
                if (o->act[3]) {
                    o->rot[1] += 0x8000;
                }
                o->act[3] = 0;
                switch (o->hitStrength) {
                case 0:
                    Char_StartMotion(o, 0x1045, 0.0f, 10.0f);
                    break;
                case 1:
                case 2:
                default:
                    Char_StartMotion(o, 0x1046, 0.0f, 10.0f);
                    break;
                }
                break;
            }
        }
        if (blocked) {
            Char_StartMotion(o, o->act[3] ? (s16)0x1022 : (s16)0x1021, 0.0f, 10.0f);
        } else {
            if (o->act[1] == 0x4A) {
                o->act[3] = random_number(1) & 1;
            }
            o->unk_C32 = select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class(o, o->act[3] != 0);
            motion = o->unk_C32;
            if (o->act[1] != 0x40 && o->hitStrength == 0) {
                condition = o->condition;
                o->condition = CONDITION_FINE;
                Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
                o->condition = condition;
            }
            Char_StartMotion(o, motion, 0.0f, 10.0f);
            if (o->hitStrength == 2) {
                o->act[2] = 3;
                activate_actor_animation_track_banks(o);
            }
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->motionTracks[1].event & 0x40) {
            o->act[2]++;
        }
        break;
    case 2:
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
    case 3:
        o->act[2]++;
        d = &D_006D6DB0[o->act[3]];
        frames = o->motionTracks[0].unk8;
        if (frames == 0.0f) {
            frames = o->motionTracks[0].endFrame;
        }
        frames = FRAMES(frames);
        o->vel[0] = 0.0f;
        o->vel[2] = d->distance / frames;
        o->vel[1] = 0.0f;
        o->accel[2] = d->brake / FRAME_STEPS;
    case 4:
        d = &D_006D6DB0[o->act[3]];
        o->moveFlags |= 0xA;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->motionTracks[0].frame < 4.0f)) {
            *(Vec3 *)o->pushLocal = *(Vec3 *)o->vel;
            o->pushLocal[2] *= o->act[3] ? 1.0f : -1.0f;
            o->vel[1] -= d->gravity / FRAME_STEPS;
            o->vel[2] -= o->accel[2];
            if (o->vel[2] < 0.0f) {
                o->vel[2] = 0.0f;
                o->accel[2] = 0.0f;
            }
        }
        floor = Coll_GetFloorHeight(o->pos, &kind, 0xFF) - 0.1f;
        if (o->pos[1] + o->vel[1] < floor) {
            o->moveFlags &= ~2;
            if (!(o->motionTracks[0].frame < o->motionTracks[0].unk8)) {
                o->act[2]++;
                break;
            }
        }
        back = (o->act[3] != 0) ^ 1;
        if (o->motionTracks[0].frame <= (back ? 16.0f : 14.0f)) {
            blocked = Char_ProbeAhead(o, 0x1FFFF, 0, back ? -60.0f : 60.0f) != 0;
            if (blocked) {
                blocked = lookup_actor_current_descriptor_motion_variant_entry_candidate(o, 0x1FF) != 0;
            }
            if (blocked) {
                o->act[2] = 1;
                Char_StartMotion(o, o->act[3] ? (s16)0x1022 : (s16)0x1021, 0.0f, 10.0f);
            }
        }
        break;
    case 5:
        o->act[2]++;
        d = &D_006D6DB0[o->act[3]];
        Char_StartMotion(o, o->act[3] ? 0x1040 : 0x1042, 0.0f, 10.0f);
        o->timer0 = FRAMES(d->slideFrames);
        o->accel[2] = o->vel[2] / o->timer0;
        o->vel[2] -= o->accel[2];
        o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        o->timer0--;
        o->unk548 |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / FRAMES(o->motionTracks[0].endFrame);
        spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        if (o->timer0 != 0) {
            o->vel[2] -= --o->timer0 != 0 ? o->accel[2] : o->vel[2];
            o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        }
        break;
    case 0xFF:
        Char_KnockDown(o);
        break;
    }
    if (o->pushLocal[2] > 10.0f) {
        o->pushLocal[2] = 10.0f;
    }
    if (o->pushLocal[2] < -10.0f) {
        o->pushLocal[2] = -10.0f;
        /* match: an early return keeps the slots after the branches above empty. */
        return;
    }
}
#endif

/* A character is knocked off its feet: it turns to or from the hit, flies by D_006D6DB0 (its rows 2 and 3), lands and
   slides until it lies there. When something is in the way it crawls instead.
   Both games. */
void Char_StepBlownAway(DrawObjFull *o) {
    Vec3 dir = D_006D6F10;
    u8 kind;
    DrawObjFull *by;
    FlightDef *d;
    f32 facing;
    f32 frames;
    f32 floor;
    s32 blocked;
    s32 back;

    o->moveFlags |= 8;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->hitStrength = 2;
        request_random_actor_sound_variant(o);
        emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        switch (o->hitterType) {
        case 9:
#ifdef VERSION_F2
            switch (o->hitterOwnerType) {
            case 0:
            case 1:
                by = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
                break;
            default:
                by = o->partner;
                break;
            }
#else
            by = o->partner;
#endif
            break;
        default:
            by = Char_Get(o->hitterType, o->hitterIndex);
            break;
        }
        if (by == NULL) {
            dir = *(Vec3 *)o->hitDir;
            if (!(flAbs(dir.y) < 1.0f)) {
                dir = *(Vec3 *)o->forward;
            }
        } else {
            flvecRotY(&dir.x, TWO_PI * (s32)(u16)(by->rot[1] + ((s16)o->unk14C << 8)) / 65536.0f);
        }
        facing = flvecInnerProduct(o->forward, &dir.x);
        blocked = Char_ProbeAhead(o, 0x1FFFF, 0, facing < 0.0f ? -60.0f : 60.0f) != 0;
        if (blocked) {
            blocked = lookup_actor_current_descriptor_motion_variant_entry_candidate(o, 0x1FF) != 0;
        }
        if (dir.x == 0.0f) {
            dir.x = 0.0001f;
        }
        o->rot[1] = flConvertRtoS(flArcTan2(dir.x, dir.z));
        if (facing < 0.0f) {
            o->rot[1] += 0x8000;
        }
        if (blocked) {
            Char_StartMotion(o, facing < 0.0f ? (s16)0x1021 : (s16)0x1022, 0.0f, 10.0f);
            return;
        }
        o->unk_C32 = select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class(o, (facing < 0.0f) ^ 1);
        Char_StartMotion(o, o->unk_C32, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        o->act[3] = (facing < 0.0f) ^ 1;
        break;
    case 1:
        o->act[2]++;
        d = &D_006D6DB0[o->act[3] + 2];
        frames = o->motionTracks[0].unk8;
        if (frames == 0.0f) {
            frames = o->motionTracks[0].endFrame;
        }
        frames -= d->lead;
        frames = FRAMES(frames);
        o->vel[0] = 0.0f;
        o->vel[2] = d->distance / frames;
        o->vel[1] = frames / 2.0f * d->gravity;
        o->accel[2] = d->brake / FRAME_STEPS;
    case 2:
        d = &D_006D6DB0[o->act[3] + 2];
        o->moveFlags |= 0xA;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->motionTracks[0].frame < 4.0f)) {
            *(Vec3 *)o->pushLocal = *(Vec3 *)o->vel;
            o->pushLocal[2] *= o->act[3] ? 1.0f : -1.0f;
            o->vel[1] -= d->gravity / FRAME_STEPS;
            o->vel[2] -= o->accel[2];
            if (o->vel[2] < 0.0f) {
                o->vel[2] = 0.0f;
                o->accel[2] = 0.0f;
            }
        }
        floor = Coll_GetFloorHeight(o->pos, &kind, 0xFF) - 0.1f;
        if (o->pos[1] + o->vel[1] < floor) {
            o->moveFlags &= ~2;
            if (!(o->motionTracks[0].frame < o->motionTracks[0].unk8)) {
                o->act[2]++;
                return;
            }
        }
        back = (o->act[3] != 0) ^ 1;
        if (o->motionTracks[0].frame <= (back ? 16.0f : 14.0f)) {
            blocked = Char_ProbeAhead(o, 0x1FFFF, 0, back ? -60.0f : 60.0f) != 0;
            if (blocked) {
                blocked = lookup_actor_current_descriptor_motion_variant_entry_candidate(o, 0x1FF) != 0;
            }
            if (blocked) {
                o->act[2] = 1;
                Char_StartMotion(o, o->act[3] ? (s16)0x1022 : (s16)0x1021, 0.0f, 10.0f);
            }
        }
        return;
    case 3:
        o->act[2]++;
        d = &D_006D6DB0[o->act[3] + 2];
        Char_StartMotion(o, o->act[3] ? 0x1040 : 0x1042, 0.0f, 10.0f);
        o->timer0 = FRAMES(d->slideFrames);
        o->accel[2] = o->vel[2] / o->timer0;
        o->vel[2] -= o->accel[2];
        o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        o->timer0--;
        o->unk548 |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / FRAMES(o->motionTracks[0].endFrame);
        spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        if (o->timer0 != 0) {
            o->vel[2] -= --o->timer0 != 0 ? o->accel[2] : o->vel[2];
            o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        }
        break;
    case 5:
#ifdef VERSION_F2
        Char_KnockDownF2(o, 0);
#else
        Char_KnockDown(o);
#endif
        break;
    }
}
