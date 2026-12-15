/* FILE 2 ONLY | game > player > movement > movement_f2.c */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
void Char_SaveStart(DrawObjFull *o);
typedef struct {
    u16 s[12];
} StepSet;
extern StepSet D_006DD930[];
s32 serialize_actor_state_message_candidate(void *, s32);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
s32 Char_TouchZones(DrawObjFull *o, s32 a, s32 b);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(void *p, s32 a, u8 b);

/* Puts the actor in its walk action when the forward control is held; returns 1 if it did. */
s32 Char_CheckWalk(DrawObjFull *o, u8 set) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[3];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Puts the actor in its run action when run and forward are held; returns 1 if it did. */
s32 Char_CheckRun(DrawObjFull *o, u8 set) {
    u32 c;

    if (o->unkBA0 & 0x28) {
        return 0;
    }
    c = o->ctrl.cur;
    if ((c & 0x10) && (c & 1)) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[6];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Puts the actor in its back-away action when the back control is held; returns 1 if it did. */
s32 Char_CheckBackAway(DrawObjFull *o, u8 set) {
    if ((o->unkBA0 & 0x20) && set == 0) {
        if (o->ctrl.cur & 2) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[5];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        return 0;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[9];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Puts the actor in the substate for a newly pressed left or right control; returns 1 if it did. */
s32 transition_directional_substate_from_f78_edge_bits_candidate(DrawObjFull *o, u8 set) {
    if (o->ctrl.pressed & 8) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[1];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->ctrl.pressed & 4) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[2];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Puts the actor in the substate for a held left or right control, when its flag is set; returns 1 if it did. */
s32 transition_directional_substate_phase_one_for_flag2000(DrawObjFull *o, u8 dir) {
    u32 f;

    if (!(o->unkBA0 & 0x800000)) {
        return 0;
    }
    f = o->ctrl.cur;
    if (f & 8) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[dir].s[1];
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (f & 4) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[dir].s[2];
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* The controls of a character that turns on the spot: 8 turns left and 4 right (action 1's step from the floor's
   step set), neither ends it; with forward held and run let go it walks (step 3). Returns 1 when something started
   or ended. */
s32 Char_CheckStopTurn(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & 1)) {
        switch (o->unk54F) {
        case 3:
        case 1:
        case 2:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        } else {
            o->act[2] = 0xFF;
            return 1;
        }
    } else if (!(c & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 3;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* The controls of a character that walks, once forward is let go: turns on the spot left (8) or right (4) unless the
   stick is out (status 0x800000; a player then goes through Char_CheckTurn), otherwise ends the walk. Returns 1 when it
   did either. */
s32 Char_CheckWalkTurn(DrawObjFull *o) {
    u8 k;
    u32 c = o->ctrl.cur;

    if (!(c & 1)) {
        switch (o->unk54F) {
        case 3:
        case 1:
        case 2:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (!(o->unkBA0 & 0x800000)) {
            if (c & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[k].s[1];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (c & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[k].s[2];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        } else if (o->type == 0 && Char_CheckTurn(o, 0)) {
            return 1;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* What a character does where it stands: starts a pending reaction or zone (unkAB8), the item and pick-up checks
   (Char_DoZoneAction) or, after 20 or 40 frames of unkBBD in motions 1 and 3, the idle step 0xAE for 15 or 30 seconds.
   Returns 1 when an action started. */
s32 Char_CheckZonesAndIdle(DrawObjFull *o) {
    u8 old = o->unkBBD;

    Char_TouchZones(o, 3, 7);
    Char_TouchZones(o, 3, 8);
    if (o->unkAD4) {
        o->unkAB8 = 0;
        return 1;
    }
    if (o->unkAB8) {
        if (o->type == 0 && !o->isNpc) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
        }
        switch (o->unk54F) {
        case 0x16:
            o->unkAB8 = 0;
            if (!o->unkAB9) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0xDD;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if (Char_DoZoneAction(o, 0)) {
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    if (o->unkBBD == old) {
        o->unkBBD = 0;
    }
    if (!(o->unkBA0 & 0x28) && o->unkBBD >= (D_00306590.unkC ? 20 : 40)) {
        switch (o->unk54F) {
        case 1:
        case 3:
            o->unkC = D_00306590.unkC ? 900 : 1800;
            o->act[0] = 1;
            o->act[1] = 0xAE;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 3, o->unkCB0);
            return 1;
        }
    }
    return 0;
}
