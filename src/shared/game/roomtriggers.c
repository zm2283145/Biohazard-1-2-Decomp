/* GAME.BIN: scenario commands for type 5 zones and scene flags. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "zone.h"

extern s32 D_0048BEE8[];
extern u8 D_0048BF51[];
extern u32 D_0048ACD0[];

void reset_collision_proxy_type_five_contact_status_fields_candidate(Zone *z);
void Script_SkipFalseIf(void);

/* Restart every matching zone with a message, sound and argument. */
s32 script_op_restart_type_five_byte_parameter_candidate(u32 *args) {
    Zone *z;
    s32 id;
    u8 sound;
    u16 argument;
    u16 message;

    id = args[0];
    message = args[1];
    sound = args[2];
    argument = args[3];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk50 = message;
                FIELD(z, u8, VER(0x58, 0x6C)) = sound;
                FIELD(z, u16, 0x56) = argument;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Restart the message sequence at the first entry and set the flag mode. */
s32 func_00660F70(u32 *args) {
    Zone *z;
    s32 id;
    s32 mode;
    u16 message;
    s16 limit;
    s32 value;
    u16 flag;

    id = args[0];
    mode = args[1];
    flag = args[2];
    message = args[3];
    limit = args[4];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    value = flag;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk50 = message;
                FIELD(z, s16, VER(0x6A, 0x68)) = limit;
                FIELD(z, s16, VER(0x6C, 0x6A)) = 0;
                z->unk74 = mode;
                FIELD(z, s32, 0x70) = value;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* The condition passes when the first bank has the bit and the second does not.
   A zero argument asks for the inverse. */
s32 script_op_condition_alternate_flag_transition_pair(u32 *args) {
    u32 flag;
    s32 expected;
    u32 other;

    flag = args[0];
    expected = args[1];
    D_0048BEE8[D_0048BF51[0]]++;
    if (expected != 0) {
        if ((1U << (flag & 0x1F)) & ((u32 *)&D_0048AC10)[flag >> 5]) {
            other = D_0048ACD0[flag >> 5];
            if (other & (1U << (flag & 0x1F))) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((1U << (flag & 0x1F)) & ((u32 *)&D_0048AC10)[flag >> 5]) {
            other = D_0048ACD0[flag >> 5];
            if ((other & (1U << (flag & 0x1F))) == 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
    }
    return 0;
}
