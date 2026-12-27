/* BOTH GAMES | game > scripts > scripts_5.c */
/* Scripts. */

#include "common.h"
#include "script_args.h"
#include "script.h"
#include "ver.h"
#include "effect.h"
#include "uiscreen.h"
#include "zone.h"
#include "sgl.h"

extern u32 D_0048AC10[];
extern u32 D_0048ACD0[];

void Script_SkipFalseIf(void);

extern s32 gScriptCounters[];
extern u16 D_0048AFBA[][6];

extern s32 gScriptRoom; /* the id of the player the script runs as */
extern s32 gScriptOwner; /* 0: ours, 1: another player's */

/* Script condition: skips the following block unless a bit of the flag bank is set (or clear, if negated); returns
   2 when it skips.
   Both games. */
s32 script_op_condition_flag_bank_4b9a80(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (((1 << (n & 0x1F)) & D_0048AC10[n >> 5]) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((1 << (n & 0x1F)) & D_0048AC10[n >> 5]) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* script_op_condition_byte_index_flag_bank: room script command, condition byte index flag bank.
   Script condition: skips the following block unless a bit of the flag bank is set (or clear, if negated); returns
   2 when it skips.
   Both games. */
s32 script_op_condition_byte_index_flag_bank(u32 *args) {
    u8 n = args[0];
    u8 v = args[1];
    s32 k;
    u32 *w;

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        k = n;
        w = &D_0048ACD0[k >> 5];
        if ((*w & (1 << (k & 0x1F))) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        k = n;
        w = &D_0048ACD0[k >> 5];
        if (*w & (1 << (k & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* script_op_clear_strided_halfword_bank: room script command, clear strided halfword bank.
   Script command: clears one bit of a row of the strided halfword bank.
   Both games. */
s32 script_op_clear_strided_halfword_bank(u32 *args) {
    s32 row = args[0];
    s32 bit = args[1];

    D_0048AFBA[row][0] &= ~(1 << bit);
    return 0;
}

/* script_op_enable_typed_linked_records: room script command, enable typed linked records.
   Arms the zones of kind args[0] picked by id args[1] (and args[2] for kinds 2 and 3).
   Both games. */
s32 script_op_enable_typed_linked_records(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;

    kind = SCR_NEXT(args, 0);
    id = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (kind != z->kind) {
            z = z->next;
        } else {
            switch (z->kind) {
            case 0:
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 1:
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            /* match: the original re-tests the kind in case 2 and then leaves the switch */
            case 2:
                if (z->kind == 2) {
                    if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                }
                z = z->next;
                break;
            case 3:
                if (z->u.id == id && (z->unk44 & 1) == id2) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 4:
                if (z->unk44 == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 6:
                if (FIELD(z, s32, 0x54) == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 7:
                if (FIELD(z, s32, 0x70) == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 11:
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 13:
                if (z->unk44 == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            default:
                z = z->next;
                break;
            }
        }
    }
    return 0;
}

/* script_op_disable_typed_linked_records: room script command, disable typed linked records.
   Disarms the zones of kind args[0] picked by id args[1] (and args[2] for kinds 2 and 3).
   Both games. */
s32 script_op_disable_typed_linked_records(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;

    kind = SCR_NEXT(args, 0);
    id = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (kind != z->kind) {
            z = z->next;
        } else {
            switch (z->kind) {
            case 0:
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 1:
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            /* match: the original re-tests the kind in case 2 and falls through into case 3 */
            case 2:
                if (z->kind == 2) {
                    if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                }
                z = z->next;
            case 3:
                if (z->u.id == id && (z->unk44 & 1) == id2) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 4:
                if (z->unk44 == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 6:
                if (FIELD(z, s32, 0x54) == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 7:
                if (FIELD(z, s32, 0x70) == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 11:
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 13:
                if (z->unk44 == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            default:
                z = z->next;
                break;
            }
        }
    }
    return 0;
}

/* script_op_add_counter_four: room script command, add counter four.
   Script command: adds a value to one of four (File 2: eight) counters; returns 0.
   Both games. */
s32 script_op_add_counter_four(u32 *args) {
    u32 i = args[0];
    s32 v = args[1];

    if (i > VER(3, 7)) {
        return 0;
    }
    gScriptCounters[i] += v;
    return 0;
}

/* script_op_subtract_counter_four: room script command, subtract counter four.
   Script command: subtracts a value from one of four (File 2: eight) counters; returns 0.
   Both games. */
s32 script_op_subtract_counter_four(u32 *args) {
    u32 i = args[0];
    s32 v = args[1];

    if (i > VER(3, 7)) {
        return 0;
    }
    gScriptCounters[i] -= v;
    return 0;
}

/* script_op_set_zone_value: room script command, set zone value.
   Online: sets the value args[1] and the byte args[2] of the kind-0 zones with id args[0], and the value of the
   matching offline switches that are on.
   Both games. */
s32 script_op_set_zone_value(u32 *args) {
    s32 id;
    s32 v;
    u8 w;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = SCR_NEXT(args, 0);
    v = SCR_NEXT(args, 1);
    w = SCR_NEXT(args, 2);
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->unk6C = v;
                    z->unk72 = w;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->on != 0 && e->kind == 0 && e->id == id) {
            e->val = v;
        }
    }
    return 0;
}

/* Op 0x59 online: disarms the kind-3 zones (sub-kinds 1 and 3) and the kind-4 zones (0x64 1) with id args[0], and the
   matching offline switches.
   Both games. */
s32 script_op_disarm_switch_zones_b(u32 *args) {
    s32 id;
    Zone *z;
    SglSwitch *e;
    s32 i;

    id = args[0];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 1 || z->unk44 == 3)) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 1) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 1 || e->id2 == 3)) {
            e->on = 0;
        }
    }
    return 0;
}

/* script_op_arm_zones_1: room script command, arm zones 1.
   Online: arms the kind-1 zones with id args[0] and the matching offline switches.
   Both games. */
s32 script_op_arm_zones_1(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 1) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 1 && e->id == id) {
            e->on = 1;
        }
    }
    return 0;
}

/* script_op_disarm_zones_1: room script command, disarm zones 1.
   Online: disarms the kind-1 zones with id args[0] and the matching offline switches.
   Both games. */
s32 script_op_disarm_zones_1(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 1) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 1 && e->id == id) {
            e->on = 0;
        }
    }
    return 0;
}

/* script_op_arm_zones_0_2: room script command, arm zones 0 2.
   Online: arms the kind-0 and kind-2 zones with id args[0] and the matching offline switches.
   Both games. */
s32 script_op_arm_zones_0_2(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else if (z->kind == 2) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if ((e->kind == 0 || e->kind == 2) && e->id == id) {
            e->on = 1;
        }
    }
    return 0;
}

/* script_op_disarm_zones_0_2: room script command, disarm zones 0 2.
   Online: disarms the kind-0 and kind-2 zones with id args[0] and the matching offline switches.
   Both games. */
s32 script_op_disarm_zones_0_2(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else if (z->kind == 2) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if ((e->kind == 0 || e->kind == 2) && e->id == id) {
            e->on = 0;
        }
    }
    return 0;
}
