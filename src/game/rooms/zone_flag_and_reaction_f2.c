// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > zone_flag_and_reaction_f2.c */
#define UPSTREAM_F2_PORT 1
/* Zones of File 2 that set a flag, show a line, or make a character react. */

#include "common.h"
#include "enums/actor_type.h"
#include "zone_flag_and_reaction_f2.h"

/* Sets the zone's flag when a player it is for comes in, and shows its line when it has one.

extern union {

extern union {
    u8 _non_gp[16];
    struct { u8 v[1]; } f_D_00490109;
} D_0048AEA9;
#undef D_00490109
#define D_00490109 (D_0048AEA9.f_D_00490109.v)
    u8 _non_gp[16];
    struct { u8 _pad[0x4]; u8 v[1]; } f_D_00308096;
} D_002F88D0;
#undef D_00308096
#define D_00308096 (D_002F88D0.f_D_00308096.v)
   Runs as entry 3 of the table that dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Zone_SetFlagOnEntry(void *zone) {
    DrawObjFull *who;
    FlagZoneF2 *z;
    s32 flag;
    s32 other;

    z = zone;
    who = z->who;
    if (who->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    flag = z->flag & 0x1FF;
    switch (z->whose) {
    case 0:
        break;
    case 1:
        other = who->kind != z->who50;
        if (other != z->not54) {
            return;
        }
        break;
    case 2:
        other = who->character != z->who50;
        if (other != z->not54) {
            return;
        }
        break;
    case 3:
        if (is_session_offline() == 0) {
            return;
        }
        if (is_locally_controlled_actor(who) != 0) {
            return;
        }
        break;
    case 4:
        if (is_locally_controlled_actor(who) == 0) {
            return;
        }
        break;
    }
    switch (z->how) {
    case 0:
        EvFlag_PutAsOurs(flag, 1);
        break;
    case 1:
        if (is_session_offline() == 1) {
            PlayerFlag_Put(flag, 1, who->kind);
        } else if (is_locally_controlled_actor(who) != 0) {
            PlayerFlag_Put(flag, 1, 0);
        }
        break;
    case 2:
        EvFlag_PutAsOurs(flag, 1);
        if (z->text != 0xFFFF && is_locally_controlled_actor(who) != 0) {
            TimedText_ShowMode0WithPriority(z->text, 60, 4);
        }
        break;
    case 3:
        if (is_session_offline() == 1) {
            PlayerFlag_Put(flag, 1, who->kind);
        } else if (is_locally_controlled_actor(who) != 0) {
            PlayerFlag_Put(flag, 1, 0);
        }
        if (z->text != 0xFFFF && is_locally_controlled_actor(who) != 0) {
            TimedText_ShowMode0WithPriority(z->text, 60, 4);
        }
        break;
    }
}
#endif

/* Decides how a character (a player or another character, not an enemy) that touches a room object's zone reacts; zone
   kinds 2, 4, 5 and 6 act, kind 3 does nothing. The reaction is a door action (a row of the door-animation table the
   character then plays) and a spot to go to. Row 6 of the zones' touch table D_006D6D00, run when a character touches
   the zone.
   While the character's move (what others see it doing) is 0x1A (set by the climb to a door's level; not named yet):
   - kind 2, or a player at kind 6: nothing;
   - kind 5: door action 0x10, kind 4: door action 0xF, for players and other characters alike; for a player this
     machine controls, four values not named yet are also written (at the raw addresses 0x4912D5, 0x4912D7, 0x3137C0
     and 0x3137C2), and a player gets its byte 0xABA set;
   - any other kind: door action 0xE, with the object's place as the spot (at the zone's height).
   Otherwise (kind 4 does nothing): when the character faces the object (not away from it), it gets the spot in
   front of the object and door action 0x16 (a player at kind 6), 0xD (kind 2) or 0xB (the rest).
   It also keeps the object's facing and its model slot.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Zone_StartReactionOnTouch(ReactionZone *z) {
    Vec3 away;
    Vec3 face;
    Vec3 where;
    Vec3 front;
    Vec3 ahead = D_006D6D80;
    Mat44 m;
    DrawObjFull *who = z->who;
    WaitingReaction *r;

    if (who->type != ACTOR_TYPE_PLAYER && who->type != ACTOR_TYPE_NPC) {
        return;
    }
    if (z->kind == 3) {
        return;
    }
    r = (WaitingReaction *)who;
    func_00340310(0, z->heading, 0, &m);
    flmatGetTrans(&where, &D_00470090.at[z->slot]);
    switch (who->type) {
    case ACTOR_TYPE_PLAYER:
        if (who->motionKind == 0x1A) {
            switch (z->kind) {
            case 2:
                return;
            case 6:
                return;
            case 4:
                if (is_locally_controlled_actor(who) != 0) {
                    D_004912D5[0] = z->spot | 0x80;
                    D_004912D7[0] = 4;
                    D_003137C0[0] = gOptions.scenario;
                    D_003137C2[0] = z->room;
                }
                r->action = 0xF;
                r->atDoor = 1;
                r->pending = 1;
                return;
            case 5:
                if (is_locally_controlled_actor(who) != 0) {
                    D_004912D5[0] = z->spot;
                    D_004912D7[0] = 4;
                    D_003137C0[0] = gOptions.scenario;
                    D_003137C2[0] = z->room;
                }
                r->action = 0x10;
                r->atDoor = 1;
                r->pending = 1;
                return;
            default:
                r->action = 0xE;
                flvecCopy(r->to, &where);
                r->to[1] = z->top;
                break;
            }
        } else {
            if (z->kind == 4) {
                return;
            }
            switch (z->kind) {
            case 2:
                flvecApplyMat33(&away, &D_006D77B8, &m);
                break;
            case 6:
                flvecApplyMat33(&away, &D_006D77D0, &m);
                break;
            default:
                flvecApplyMat33(&away, &D_006D77A0, &m);
                break;
            }
            func_003404F0(&front, &where, &away);
            flvecNormalize(&away);
            func_00340310(0, who->rot[1], 0, &m);
            flvecApplyMat33(&face, &ahead, &m);
            if (!(flvecInnerProduct(&away, &face) <= 0.0f)) {
                return;
            }
            flvecCopy(r->to, &front);
            switch (z->kind) {
            case 2:
                r->action = 0xD;
                break;
            case 6:
                r->action = 0x16;
                break;
            default:
                r->action = 0xB;
                break;
            }
        }
        break;
    case ACTOR_TYPE_NPC:
        if (who->motionKind == 0x1A) {
            if (z->kind == 2) {
                return;
            }
            switch (z->kind) {
            case 2:
                return;
            case 4:
                r->action = 0xF;
                r->pending = 1;
                return;
            case 5:
                r->action = 0x10;
                r->pending = 1;
                return;
            default:
                r->action = 0xE;
                flvecCopy(r->to, &where);
                r->to[1] = z->top;
                break;
            }
        } else {
            if (z->kind == 4) {
                return;
            }
            if (z->kind != 2) {
                flvecApplyMat33(&away, &D_006D77A0, &m);
            } else {
                flvecApplyMat33(&away, &D_006D77B8, &m);
            }
            func_003404F0(&front, &where, &away);
            flvecNormalize(&away);
            func_00340310(0, who->rot[1], 0, &m);
            flvecApplyMat33(&face, &ahead, &m);
            if (!(flvecInnerProduct(&away, &face) <= 0.0f)) {
                return;
            }
            flvecCopy(r->to, &front);
            if (z->kind != 2) {
                r->action = 0xB;
            } else {
                r->action = 0xD;
            }
        }
        break;
    }
    r->pending = 1;
    r->heading = z->heading;
    r->slot = z->slot;
}
#endif

/* Shows the zone's line when a player comes in: one of two by a flag, the character's own, or the next one each time.
   Runs as entry 5 of the table that dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Zone_ShowMessageOnEntryF2(MessageZoneF2 *z) {
    DrawObjFull *o = z->who;
    u16 msg;
    u8 kind;
    s32 p;
    s32 max;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    if (is_locally_controlled_actor(o) == 0) {
        return;
    }
    kind = gPlayers[gGame.playerNo].character;
    msg = z->msg;
    if (is_session_offline() == 1) {
        p = o->kind;
    } else {
        p = 0;
    }
    if (z->flag != 0xFFFF) {
        if (z->flag & 0x8000) {
            if (Map_IsLevelShown(z->flag & 0x1FFF) != 0) {
                msg = z->msg2;
            } else {
                Map_ShowLevel(z->flag & 0x1FFF);
            }
        } else if (z->flag & 0x4000) {
            if (D_00490109[0] < 8) {
                install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(8, 8, D_00718820[0], o->kind);
                gJobs[p][8].args[0] = z->flag & 0x1FFF;
                gJobs[p][8].args[1] = (s32)z;
            } else if (D_00308096[0] != 0) {
                TimedText_ShowMode2Delayed(0x23, 0, 0x3C);
            }
            return;
        } else if (z->flag & 0x2000) {
            if (FlagBank_Test(z->flag & 0x1FFF) != 0) {
                msg = z->msg2;
            } else {
                install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(8, 11, D_0071882C[0], o->kind);
                gJobs[p][8].args[0] = z->flag & 0x1FFF;
                gJobs[p][8].args[1] = msg;
                FlagBank_Set(z->flag & 0x1FFF);
                return;
            }
        } else if (FlagBank_Test(z->flag & 0x1FFF) != 0) {
            msg = z->msg2;
        } else {
            install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(8, 7, D_0071881C[0], o->kind);
            gJobs[p][8].args[0] = z->flag & 0x1FFF;
            gJobs[p][8].args[1] = msg;
            FlagBank_Set(z->flag & 0x1FFF);
            return;
        }
    }
    if (z->mask != 0) {
        if (!(z->mask & (1 << kind))) {
            return;
        }
        msg = z->msgBy[kind];
    }
    if (z->mode != -1 && z->count >= z->max) {
        if (z->mode == 0) {
            EvFlag_PutAsOurs(z->val, 1);
        } else if (z->mode == 1) {
            if (is_session_offline() == 1) {
                PlayerFlag_Put(z->val, 1, o->kind);
            } else {
                PlayerFlag_Put(z->val, 1, 0);
            }
        }
    }
    max = z->max;
    if (max != 0) {
        msg += z->count;
        if (z->count < (s16)max) {
            z->count++;
        } else {
            z->count = z->max;
        }
    }
    if (z->flag != 0xFFFF) {
        TimedText_ShowMode0WithPriority(msg, 0x3C, 2);
    } else {
        TimedText_ShowMode0WithPriority(msg, 0x3C, 4);
    }
    if (z->snd != 0xFF) {
        publish_selected_notification_ID_duration_and_active_record_candidate(z->snd, z->arg);
    }
    if (z->once != 0) {
        z->on = 0;
    }
}

void Item_RunTextTask();
void func_0058F690();
void func_0058FA30();
void Job_RunClaimSteps();
void func_00590440();

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

void (*D_0071881C[1])() = {
    func_0058F690,
};

void (*D_00718820[4])() = {
    Item_RunTextTask, func_0058FA30, Job_RunClaimSteps, func_00590440,
};
