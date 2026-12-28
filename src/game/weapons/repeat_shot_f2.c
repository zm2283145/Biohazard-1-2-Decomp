// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > weapons > repeat_shot_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's weapon that fires six times, and the wait for a touch. */

#include "common.h"
#include "enums/actor_type.h"
#include "repeat_shot_f2.h"

u8 D_0071DFF0[16] = {
    0x20, 0, 0, 0, 0x2F, 1, 0x2F, 1, 0x20, 0, 0, 0, 0x30, 1, 0x30, 1,
};

u8 D_0071E090[16] = {
    0x20, 0, 0, 0, 0x30, 1, 0x30, 1, 0x20, 0, 0, 0, 0x31, 1, 0x31, 1,
};

/* Has the character stand again with its weapon down.

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x8]; u8 v[1]; } f_D_0071E090;
    struct { u8 _pad[0x10]; u8 v[1]; } f_D_0071E098;
} D_0071E088;
#undef D_0071E090
#define D_0071E090 (D_0071E088.f_D_0071E090.v)
#undef D_0071E098
#define D_0071E098 (D_0071E088.f_D_0071E098.v)
   File 2 only. */
static inline void Char_LowerWeapon(DrawObjFull *o, s16 idle, f32 blend) {
    o->motionKind = 0;
    o->actionFlags &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, idle, 0.0f, blend);
    activate_actor_animation_track_banks(o);
}

/* Picks the row of motions for the aim's height: up, level or down.
   File 2 only. */
static inline void Char_PickAimHeight(DrawObjFull *o) {
    if (flAbs(o->aimPitch) <= 0x1555) {
        o->aimHeight = 1;
    } else if (o->aimPitch > 0) {
        o->aimHeight = 0;
    } else {
        o->aimHeight = 2;
    }
}

/* The frame at which the motion before the last one may end.
   File 2 only. */
static inline f32 Char_GetLastFrame(DrawObjFull *o) {
    if (D_006E5945[(u16)o->weaponKind * 0x44] == 5) {
        switch (o->act[3]) {
        case 6:
            return 66.0f;
        }
    }
    return 40.0f;
}

/* Action 2: fires again and again, up to six times, with a motion between two shots, and stops when the weapon meets
   something or the last one is out.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepSixShotsF2(DrawObjFull *o) {
    f32 end;

    if (Char_TakeMotionChange(o)) {
        Char_LowerWeapon(o, 0x2050, 10.0f);
        return;
    }
    if (o->status & 0x80000000) {
        return;
    }
    Char_PickAimHeight(o);
    if (o->act[2] > 0 && o->act[2] < 0xD) {
        if (o->touched != 0) {
            s32 event = o->touched;
            o->touched = 0;
            if (o->touch1Type == 0xFF && o->touch1Index == 0xFF && o->touch2Type == 0xFF && o->touch2Index == 0xFF) {
                switch ((u8)event) {
                case 1:
                    o->act[2] = 0x14;
                    o->contactFlags |= 1;
                    if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGame.playerNo) {
                        o->status |= 0x80000000;
                        func_00631C50(o);
                    }
                    break;
                case 2:
                    break;
                }
            } else if (o->type == ACTOR_TYPE_PLAYER && o->kind == gGame.playerNo) {
                o->status |= 0x80000000;
                func_00631C50(o);
            }
        }
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 1;
        o->motionKind = 0x80;
        o->startingMotion = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->fired = 1;
        o->act[3] = 6;
        o->timer0 = 0;
    case 1:
        o->act[2]++;
        o->contactFlags |= 1;
        switch (o->aimHeight) {
        case 0:
        case 1:
        case 2:
            if (o->act[3] != 6) {
                Char_StartMotionRef(o, 14.0f, 10.0f, (MotRef *)D_0071DFE8);
            } else if (D_006E5945[(u16)o->weaponKind * 0x44] == 4) {
                Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_0071DFE8);
            } else {
                Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_0071E008);
            }
            break;
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_00389658[0]++;
        }
        break;
    case 2:
    case 5:
    case 0xC:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            o->contactFlags |= 1;
            func_00557680(o);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (o->unk1E4 >= 40.0f) {
            o->act[2] = 4;
            if (o->act[3] != 0) {
                o->act[3]--;
            }
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 4:
        o->act[2]++;
        o->contactFlags |= 1;
        switch (o->aimHeight) {
        case 0:
        case 1:
        case 2:
            Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_0071DFF0);
            break;
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_00389695[0] = 1;
            D_00389658[0]++;
        }
        break;
    case 6:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (o->unk1E4 >= 28.0f) {
            o->act[2] = 1;
            if (o->act[3] != 0) {
                o->act[3]--;
            }
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 0xA:
    case 0xB:
        switch (o->act[2]) {
        case 0xA:
            end = Char_GetLastFrame(o);
            break;
        case 0xB:
        default:
            end = 28.0f;
            break;
        }
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (o->unk1E4 >= end) {
            o->act[2] = 0xC;
            o->contactFlags |= 1;
            switch (o->aimHeight) {
            case 0:
            case 1:
            case 2:
                Char_StartMotionRef(o, 0.0f, -20.0f, (MotRef *)D_0071DFF8);
                break;
            }
        }
        break;
    case 0x14:
        o->act[2]++;
        o->contactFlags |= 1;
        Char_StartMotion(o, 0x302F, 0.0f, 6.0f);
        break;
    case 0x15:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_00557680(o);
        }
        break;
    }
}

/* Action 1: holds a pose until something touches the character; then it goes to action 2, step 0x24, or, when that is
   too early, plays one more motion and stands again.
   Runs as entry 19 of the table that Char_StepWeaponAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_StepWaitForTouchF2(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        Char_LowerWeapon(o, 0x2050, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x80;
        o->startingMotion = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->fired = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        o->aimPitch = 0;
        o->act[2] = 1;
    case 1:
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, -10.0f, (MotRef *)D_0071E090);
        if (o->kind == gGame.playerNo) {
            o->act[2]++;
        }
        break;
    case 2:
    case 3:
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            Char_LowerWeapon(o, 0x2050, 10.0f);
        }
        if (o->touched != 0) {
            s32 event = o->touched;
            o->touched = 0;
            if (o->touch1Type == 0xFF && o->touch1Index == 0xFF && o->touch2Type == 0xFF && o->touch2Index == 0xFF) {
                switch ((u8)event) {
                case 1:
                    o->contactFlags |= 1;
                    if (o->act[2] < 4) {
                        o->act[2] = 0xA;
                    } else {
                        o->act[0] = 2;
                        o->act[1] = 0x24;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        Char_SaveStart(o);
                        o->act[3] = 1;
                        serialize_actor_state_message_candidate(o, 1);
                    }
                    break;
                case 2:
                    break;
                }
            } else if ((s32)o->act[2] < 4) {
                o->act[2] = 0xA;
            } else {
                o->act[0] = 2;
                o->act[1] = 0x24;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->act[3] = 1;
                serialize_actor_state_message_candidate(o, 1);
            }
        }
        break;
    case 4:
        o->act[2] = 5;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 4.0f, (MotRef *)D_0071E088);
        break;
    case 0xA:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)D_0071E098);
        break;
    case 0xB:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            Char_LowerWeapon(o, 0x2050, 10.0f);
        }
        break;
    }
}
