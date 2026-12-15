// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 2 ONLY | game > player > player_24_f2.c */
/* GAME.BIN (File 2): functions whose switch jump tables use `addi` (the trapping add), so this unit builds with
   mwcps2-3.0.3-020716 like the other addi units. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"

extern u8 D_00726F98[][0x44];
s32 is_locally_controlled_actor(ActorD *a);
s32 Char_GetHeldWeaponKind(ActorD *a);
void request_port0_vibration_gated();

/* Starts a controller vibration pattern for the local player by selector: 3 by the actor's value at 0x138 (0xC9 and
   0x2BC thresholds), 4 and 6 to 8 fixed patterns, 5 from the held weapon's row. */
/* match: the three-way pattern is one ternary chain feeding a single call, as the original does. */
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(ActorD *a, s32 selector) {
    u8 pattern;
    s32 weapon;
    s32 value;
    s32 power;

    if (is_locally_controlled_actor(a) != 0) {
        switch ((u8)selector) {
        case 3:
            value = a->unk138;
            power = value < 0xC9 ? 1 : value < 0x2BC ? 2 : 3;
            request_port0_vibration_gated(power);
            break;
        case 4:
            request_port0_vibration_gated(4);
            break;
        case 5:
            weapon = Char_GetHeldWeaponKind(a) & 0xFFFF;
            pattern = D_00726F98[weapon][0];
            if (pattern != 0) {
                request_port0_vibration_gated(pattern);
            }
            break;
        case 6:
            request_port0_vibration_gated(1);
            break;
        case 7:
            request_port0_vibration_gated(2);
            break;
        case 8:
            request_port0_vibration_gated(3);
            break;
        }
    }
}
