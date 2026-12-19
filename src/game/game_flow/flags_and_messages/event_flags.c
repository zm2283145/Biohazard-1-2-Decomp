/* BOTH GAMES | game > game flow > flags and messages > event_flags.c */
/* The game's flag bits. Three sets live here:
   - gEventFlags, one bit per event flag of the scenario (EvFlag_Set, EvFlag_Clear). EvFlag_PutAsOurs and
     EvFlag_PutAsScenario also tell the other players (send_or_apply_scenario_flag_owner_byte).
   - the per-player flag blocks at the start of D_0048AC10, 512 flags (0x10 words) for each player, written with
     PlayerFlag_Set and PlayerFlag_Clear. Online, every player uses block 0; offline each player has a block.
     File 2 ignores a flag number of 512 or more; File 1 does not check.
   - FlagBank_Test and FlagBank_Set: a bank of 128 flags (D_0048AE10), and Map_IsLevelShown and Map_ShowLevel: the
     16 map levels the player has been shown (D_0048BDE0).
   The flag words of rooms and doors (FlagWord_Set and the like) are in door_flags.c. */

#include "common.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"

extern u32 gEventFlags[];
extern u32 D_0048AC10[][0x10];
extern u8 D_0048AE10[];         /* 128 flags, a bit each */
extern u16 D_0048BDE0[];        /* the map levels shown, a bit each */

void send_or_apply_scenario_flag_owner_byte(s32 id, s32 on, s32 player);

/* Sets event flag n.
   Both games. */
void EvFlag_Set(u32 n) {
#ifdef VERSION_F2
    if (n >= 0x200) {
        return;
    }
#endif
    gEventFlags[n >> 5] |= 1 << (n & 0x1F);
}

/* Clears event flag n.
   Both games. */
void EvFlag_Clear(u32 n) {
#ifdef VERSION_F2
    if (n >= 0x200) {
        return;
    }
#endif
    gEventFlags[n >> 5] &= ~(1 << (n & 0x1F));
}

/* Sets (on) or clears an event flag and tells the other players it was our player who did.
   Both games. */
void EvFlag_PutAsOurs(s32 id, s32 on) {
    if (on != 0) {
        EvFlag_Set(id);
    } else {
        EvFlag_Clear(id);
    }
    send_or_apply_scenario_flag_owner_byte(id, on, (u8)(gGame.playerNo + 1));
}

/* Sets (on) or clears an event flag and tells the other players it came from the scenario, not from a player.
   Both games. */
void EvFlag_PutAsScenario(s32 id, s32 on) {
    if (on != 0) {
        EvFlag_Set(id);
    } else {
        EvFlag_Clear(id);
    }
    send_or_apply_scenario_flag_owner_byte(id, on, 0);
}

/* Sets flag n in the flag block of a player (offline) or in block 0 (online).
   Both games. */
void PlayerFlag_Set(u32 n, u8 player) {
#ifdef VERSION_F2
    if (n >= 0x200) {
        return;
    }
#endif
    if (is_session_offline() == 1) {
        D_0048AC10[player][n >> 5] |= 1 << (n & 0x1F);
    } else {
        D_0048AC10[0][n >> 5] |= 1 << (n & 0x1F);
    }
}

/* Clears flag n in the flag block of a player (offline) or in block 0 (online).
   Both games. */
void PlayerFlag_Clear(u32 n, u8 player) {
#ifdef VERSION_F2
    if (n >= 0x200) {
        return;
    }
#endif
    if (is_session_offline() == 1) {
        D_0048AC10[player][n >> 5] &= ~(1 << (n & 0x1F));
    } else {
        D_0048AC10[0][n >> 5] &= ~(1 << (n & 0x1F));
    }
}

/* Sets (on) or clears flag n of a player.
   Both games. */
void PlayerFlag_Put(u32 n, s32 on, u8 player) {
    if (on != 0) {
        PlayerFlag_Set(n, player);
    } else {
        PlayerFlag_Clear(n, player);
    }
}

/* Whether flag n of the 128-flag bank D_0048AE10 is set. The caller must keep n below 128.
   Both games. */
s32 FlagBank_Test(u32 n) {
    return (D_0048AE10[n >> 3] & (1 << (n & 7))) != 0;
}

/* Sets flag n of the 128-flag bank D_0048AE10; a number of 128 or more is ignored.
   Both games. */
void FlagBank_Set(u32 n) {
    if (n < 0x80) {
        D_0048AE10[n >> 3] |= 1 << (n & 7);
    }
}

/* Whether the map shows level n (the low 4 bits of n pick one of 16).
   Both games. */
s32 Map_IsLevelShown(s32 n) {
    return (D_0048BDE0[0] & (1 << (n & 0xF))) != 0;
}

/* Makes the map show level n (0 to 15); a larger number is ignored.
   Both games. */
void Map_ShowLevel(u32 n) {
    if (n < 0x10) {
        D_0048BDE0[0] |= 1 << n;
    }
}
