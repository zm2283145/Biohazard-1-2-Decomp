// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* BOTH GAMES | menus > inventory map and files > files_and_map_11.c */
/* GAME.BIN: the per-player status bytes the inventory screen shows. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "uiscreen.h"

typedef struct {
    u8 pad0[0x1E2];
    u16 room;           /* 0x1E2: the room the player is in */
    u8 pad1E4[CHR_VER(0xBA0, 0xBB8) - 0x1E4];
    u32 status;         /* 0xBA0 / 0xBB8: the actor's status bits */
    u8 padBA4[CHARACTER_SIZE - CHR_VER(0xBA4, 0xBBC)];
} PlayerRecord;

extern PlayerRecord gPlayers[];
extern u8 D_00720BC9[];     /* per player: the pose icon */
extern s8 D_00720BCD[];     /* per player: the health level */
extern s8 D_00720BD1[];     /* per player: the virus level */

s8 Player_GetHealthLevel(s32 player);
s8 Player_GetVirusLevel(s32 player);

/* Sets a player's pose icon, health level and virus level from the actor's status bits.
   Both games. */
void refresh_player_ui_status_bytes(s32 player) {
    PlayerRecord *rec;
    u32 flags;
    s32 pose;
    u8 health;

    rec = &gPlayers[player];
    flags = rec->status;
    if (flags & VER(0x4A0, 0x70)) {   /* File 2 moved these bits */
        D_00720BCD[player] = 4;
        D_00720BC9[player] = 6;
    } else {
        if (flags & 2) {
            pose = 5;
            D_00720BC9[player] = pose;
        } else {
            pose = 0;
            if (flags & 1) {
                pose = 4;
                D_00720BC9[player] = pose;
            }
        }
        health = Player_GetHealthLevel(player);
        D_00720BCD[player] = health;
        if (pose == 0) {
            D_00720BC9[player] = health;
        }
    }
    D_00720BD1[player] = Player_GetVirusLevel(player);
}

extern u32 D_0023BE14;      /* how many players */
extern u8 gGamePlayerNo[];     /* our player number */
extern u16 gOptionsRoom[];    /* the current room id */

s32 get_session_mode_byte(void);
s32 test_any_room_owner_by_session_mode(s32 player);


/* Rebuilds the menu's player list: our player first, then the others who are shown, 0xFF for the rest.
   File 2 tests its own status bits (0x70).
   Both games. */
void rebuild_menu_player_list(void) {
    s32 n;
    s32 i;
    PlayerRecord *rec;

    n = 0;
    D_0023BFBC->players[n] = gGamePlayerNo[0];
    refresh_player_ui_status_bytes(gGamePlayerNo[0]);
    n++;
    for (i = 0; i < D_0023BE14; i++) {
        rec = &gPlayers[i];
        if (i == gGamePlayerNo[0]) {
            continue;
        }
        if (get_session_mode_byte() == 1) {
            if (rec->status & VER(0x4A0, 0x70)) {
                if (rec->room == gOptionsRoom[0]) {
                    D_0023BFBC->players[n] = i;
                    refresh_player_ui_status_bytes(i);
                    n++;
                }
            } else if (test_any_room_owner_by_session_mode(i) == 1) {
                D_0023BFBC->players[n] = i;
                refresh_player_ui_status_bytes(i);
                n++;
            }
        } else if (rec->room == gOptionsRoom[0]) {
            D_0023BFBC->players[n] = i;
            refresh_player_ui_status_bytes(i);
            n++;
        }
    }
    while (n < 4) {
        D_0023BFBC->players[n] = 0xFF;
        n++;
    }
}

