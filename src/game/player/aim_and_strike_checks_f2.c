// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > aim_and_strike_checks_f2.c */
#define UPSTREAM_F2_PORT 1
/* What File 2's player can do from a weapon held ready: turn, step, let go, fire or strike again. */

#include "common.h"
#include "enums/character.h"
#include "enums/actor_type.h"
#include "aim_and_strike_checks_f2.h"
#include "ctrl_bits.h"

f32 D_00717600[8] = {
    30.0f, 20.0f, 0.0f, 0.0f, 0.0f, 30.0f, 0.0f, 0.0f,
};

/* Starts a step of an action.
   File 2 only. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* From a weapon held ready: an automatic one (flag 8) is lowered when its button is let go or it is empty; else what
   the weapon does next. Returns 1 when a step started.
   Runs when Char_CheckAimStep calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckReadyWeapon(DrawObjFull *o) {
    u32 flags;
    u32 pad;
    u8 kept;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    flags = gWeapons[(u16)o->weaponKind].flags;
    if (flags & 8) {
        pad = o->ctrl.cur;
        if (!(pad & CTRL_CONFIRM)) {
            start_step(o, 2, 8);
            return 1;
        }
        if (!(pad & CTRL_AIM_ANY)) {
            start_step(o, 2, 8);
            return 1;
        }
        if (gRoomItemCount[o->handItem][0] == 0) {
            start_step(o, 2, 8);
            return 1;
        }
        if ((flags & 0x200000) && (pad & CTRL_USE_ITEM) && (pad & 0xF)) {
            kept = o->act[3];
            o->act[0] = 2;
            o->act[1] = 0x32;
            o->act[2] = 0x14;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->act[3] = kept;
            Char_CheckWalkWithWeapon(o);
            return 1;
        }
    }
    if ((o->motionPassed & 0x80) && (o->ctrl.cur & 0xB3F) && Char_StepReadyWeapon(o) != 0) {
        return 1;
    }
    return 0;
}

/* While aiming and turning left: fire, step, aim at another target, reload while moving, or stop turning. Returns 1
   when a step started.
   Runs when Char_CheckAimStep calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckAimTurnLeft(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
        start_step(o, 2, 9);
        return 1;
    }
    if (o->ctrl.pressed & CTRL_CONFIRM) {
        Char_StepReadyWeapon(o);
        return 1;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && enter_character_specific_secondary_action_fourteen_to_twentyseven(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & CTRL_USE_ITEM) {
        if (!(o->ctrl.cur & CTRL_AIM)) {
            return 0;
        }
        o->target = (void *)Char_PickAimTarget(o);
        if (((ActorF2 *)o)->unkCE4 != 0xFF) {
            start_step(o, 2, 10);
            return 1;
        }
    }
    if (D_006E5945[(u16)o->weaponKind].kind != 0xC && (o->ctrl.cur & CTRL_USE_ITEM) && (o->ctrl.cur & 0xF)) {
        start_step(o, 2, 0x32);
        Char_CheckWalkWithWeapon(o);
        return 1;
    }
    ((ActorF2 *)o)->unkCE4 = 0xFF;
    if (!(o->ctrl.cur & 8)) {
        start_step(o, 2, 9);
        return 1;
    }
    return 0;
}

/* Char_CheckAimTurnLeft for turning right.
   Runs when Char_CheckAimStep calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckAimTurnRight(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
        start_step(o, 2, 9);
        return 1;
    }
    if (o->ctrl.pressed & CTRL_CONFIRM) {
        Char_StepReadyWeapon(o);
        return 1;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && enter_character_specific_secondary_action_fourteen_to_twentyseven(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & CTRL_USE_ITEM) {
        if (!(o->ctrl.cur & CTRL_AIM)) {
            return 0;
        }
        o->target = (void *)Char_PickAimTarget(o);
        if (((ActorF2 *)o)->unkCE4 != 0xFF) {
            start_step(o, 2, 10);
            return 1;
        }
    }
    if (D_006E5945[(u16)o->weaponKind].kind != 0xC && (o->ctrl.cur & CTRL_USE_ITEM) && (o->ctrl.cur & 0xF)) {
        start_step(o, 2, 0x32);
        Char_CheckWalkWithWeapon(o);
        return 1;
    }
    ((ActorF2 *)o)->unkCE4 = 0xFF;
    if (!(o->ctrl.cur & 4)) {
        start_step(o, 2, 9);
        return 1;
    }
    return 0;
}

/* After a strike: the button pressed in time makes the next one follow, pressed at another time spoils it. Returns 1
   when a step started.
   Runs when Char_CheckAimStep calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckNextStrike(DrawObjFull *o) {
    ComboTimes *t = D_007293F8[o->aimHeight];

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (((ActorF2 *)o)->motionTracks >= t->from && ((ActorF2 *)o)->motionTracks <= t->to) {
                o->act[2] = 3;
                return 1;
            }
            o->act[2] = 12;
            return 1;
        }
        break;
    case 5:
        if (o->aimHeight == 1 && (o->ctrl.pressed & CTRL_CONFIRM)) {
            if (((ActorF2 *)o)->motionTracks >= t->from2 && ((ActorF2 *)o)->motionTracks <= t->to2) {
                o->act[2] = 6;
                return 1;
            }
            o->act[2] = 13;
            return 1;
        }
        break;
    case 8:
        if (o->aimHeight == 1 && (o->ctrl.pressed & CTRL_CONFIRM)) {
            if (((ActorF2 *)o)->motionTracks >= t->from3 && ((ActorF2 *)o)->motionTracks <= t->to3) {
                o->act[2] = 9;
                return 1;
            }
            o->act[2] = 14;
            return 1;
        }
        break;
    }
    if (o->motionPassed & 0x80) {
        if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
            return 0;
        }
        if (Char_StepReadyWeapon(o) != 0) {
            return 1;
        }
    }
    return 0;
}

/* !! check_hand_item
   File 2 only. */
/* Whether the room's item list still has an item.
   File 2 only. */
static inline s32 item_held(u8 item) {
    return gRoomItems[item][0];
}

/* Games: File 2 only.
   Versions: Japanese. */
/* Puts away an item in hand that is gone, and looks up which weapon the character holds.
   File 2 only. */
static inline void check_hand_item(DrawObjFull *o) {
    s32 item = o->handItem;

    if (item != 0 && !item_held(item)) {
        Char_TakeOutItem(o, item);
        o->handItem = 0;
    }
    o->weaponKind = Char_GetHeldWeaponKind(o);
}

/* !! aim_at_target
   File 2 only. */
static inline void aim_at_target(DrawObjFull *o) {
    if (o->aimedAt == 0xFF) {
        o->target = (void *)Char_PickAimTarget(o);
    }
    if (f2_func_00557EC0(o)) {
        o->aimedAt = 0xFF;
    }
    if (o->aimedAt != 0xFF) {
        Vec3 at;
        s16 heading;
        DrawObjFull *to = Actor_FindByNumber(o->aimedAt);
        Mat44 **bones;
        if (to->model == NULL || (bones = ((BonesOfModel *)to->model)->bones, bones[0] == NULL)) {
            at = *(Vec3 *)to->pos;
        } else {
            at = *(Vec3 *)bones[to->unk551]->m[3];
        }
        heading = func_00346C50(o->pos, &at);
        Angle_Ease(&o->rot[1], &o->rot[1], &heading, 1.0f, 4.0f);
    }
}

/* !! raise_gun
   File 2 only. */
static inline void raise_gun(DrawObjFull *o) {
    if (gWeapons[(u16)o->weaponKind].flags & 2) {
        update_local_actor_resource_pose_pitch_candidate(o, 1);
    } else {
        update_local_actor_resource_pose_pitch_candidate(o, 0);
    }
}

/* The weapon is ready: what the character does next, by its buttons and what is near.
   Runs when Char_CheckAimStep, Char_CheckAimTurnLeft, Char_CheckAimTurnRight and 9 more call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_StepReadyWeapon(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
        start_step(o, 2, 7);
        return 1;
    }
    check_hand_item(o);
    if ((o->ctrl.pressed & CTRL_CONFIRM) &&
        Item_SelectUseAction(o) != 0) {
        return 1;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && enter_character_specific_secondary_action_fourteen_to_twentyseven(o) != 0) {
        return 1;
    }
    if ((o->ctrl.cur & CTRL_AIM) && (o->ctrl.pressed & CTRL_USE_ITEM)) {
        o->target = (void *)Char_PickAimTarget(o);
        if (o->aimedAt != 0xFF) {
            start_step(o, 2, 10);
            return 1;
        }
    }
    if ((o->ctrl.cur & CTRL_USE_ITEM) && D_006E5945[(u16)o->weaponKind].kind != 0xC) {
        if (o->ctrl.cur & 0xF) {
            start_step(o, 2, 0x32);
            Char_CheckWalkWithWeapon(o);
            return 1;
        }
        if (!(o->ctrl.cur & CTRL_AIM)) {
            return 0;
        }
        aim_at_target(o);
        raise_gun(o);
        return 0;
    }
    if (o->act[1] == 1) {
        switch (o->character) {
        case CHARACTER_KEVIN:
        case CHARACTER_MARK:
        case CHARACTER_ALYSSA:
            switch (o->act[2]) {
            case 0:
                o->timer2 = gOptions.halfRate ? D_00717600[o->character] / 2.0f : D_00717600[o->character];
                break;
            case 11:
            case 13:
                if (o->character == CHARACTER_MARK) {
                    if (!(gWeapons[(u16)o->weaponKind].flags & 0x10000)) {
                        break;
                    }
                } else {
                    if (o->aimHeight != 1) {
                        break;
                    }
                    if (!(gWeapons[(u16)o->weaponKind].flags & 0x800)) {
                        break;
                    }
                    if (gRoomItemCount[o->handItem][0] == 0) {
                        break;
                    }
                }
                if (o->timer2 <= 0) {
                    if (!(o->flags & 0x800)) {
                        o->act[2] = 14;
                    }
                } else {
                    o->timer2--;
                }
                break;
            }
            break;
        }
    }
    if (o->ctrl.cur & 8) {
        start_step(o, 2, 5);
        return 1;
    }
    if (o->ctrl.cur & 4) {
        start_step(o, 2, 6);
        return 1;
    }
    if (D_006E5945[(u16)o->weaponKind].kind == 0xC) {
        return 0;
    }
    raise_gun(o);
    return 0;
}

/* Step 0x32, walking with the weapon drawn: what the character does next, by its buttons and what is near.
   match: a goto here, as the original jumps the same way.
   Runs when Char_CheckAimStep, Char_CheckAimTurnLeft, Char_CheckAimTurnRight and 2 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_CheckWalkWithWeapon(DrawObjFull *o) {
    u32 flags;
    u8 kept;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    check_hand_item(o);
    flags = gWeapons[(u16)o->weaponKind].flags;
    o->stickHeading = Player_GetStickHeading(o);
    if (o->act[2] > 0x14) {
        if (flags & 8) {
            if (o->act[2] >= 0x15 && o->timer0 == 0) {
                if ((o->ctrl.cur & CTRL_CONFIRM) && gRoomItemCount[o->handItem][0] != 0) {
                    goto hold;
                }
                o->motionSpeed = 1.0f;
                o->act[0] = 2;
                o->act[1] = 0x32;
                o->act[2] = 10;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
                return 1;
            }
        }
        if (!(flags & 2)) {
            return 1;
        }
        if (flags & 8) {
            return 1;
        }
        if (o->act[2] >= 0x16) {
            return 1;
        }
        if (o->ctrl.released & 0xF) {
            o->act[0] = 2;
            o->act[1] = 0x32;
            o->act[2] = 0x16;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        return 1;
    }
hold:
    if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
        start_step(o, 2, 7);
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_USE_ITEM)) {
        start_step(o, 2, 1);
        serialize_actor_state_message_candidate(o, 1);
        return 1;
    }
    if (o->act[2] < 0x14) {
        func_00631CE0(o);
        if ((o->ctrl.pressed & CTRL_CONFIRM) &&
            Item_SelectUseAction(o) != 0) {
            return 1;
        }
        if ((o->ctrl.pressed & CTRL_RUN) && enter_character_specific_secondary_action_fourteen_to_twentyseven(o) != 0) {
            return 1;
        }
        if (!(o->ctrl.cur & 0xF)) {
            start_step(o, 2, 1);
            return 1;
        }
    } else {
        if (!(o->ctrl.cur & 0xF)) {
            if ((o->ctrl.cur & CTRL_CONFIRM) && (flags & 8)) {
                kept = o->act[3];
                o->act[0] = 2;
                o->act[1] = 2;
                o->act[2] = 0x1E;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->act[3] = kept;
                return 1;
            }
            start_step(o, 2, 1);
            return 1;
        }
        if (o->timer0 != 0) {
            return 1;
        }
    }
    if (!(o->ctrl.cur & CTRL_AIM)) {
        return 0;
    }
    aim_at_target(o);
    raise_gun(o);
    return 0;
}
