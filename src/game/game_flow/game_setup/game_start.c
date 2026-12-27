/* BOTH GAMES | game > game flow > game setup > game_start.c */
/* Starting a game: the players from the boot information, the session's first reset and the scenario's data files. */

#include "common.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "shot.h"
#include "savedtarget.h"
#include "motion.h"
#include "model.h"
#include "relation.h"
#include "room.h"

/* A label the code reads by its absolute address. */
extern u8 D_00308073[];
extern u8 D_003137BA[];
extern u8 D_00490104[];
extern u8 D_004912D6[];

extern DrawObjFull gPlayers[8];   /* the players */
extern s8 D_0023BB28;
extern u8 D_0048AEA4[];
extern s8 D_0023BD84;
extern s8 D_0023BD85;
void func_001AB970(u16 scenario);
void load_scenario_common_sound_bank_slot1(u16 scenario);
void load_scenario_env_archive(s32 scenario);
void load_scenario_movie_archive(void);
void Records_ClearForScenario(void);
void func_00685280(void);
void initialize_claim_owner_arrays(void);
#ifdef VERSION_F2
void func_00692AA0(void);
void func_0065FDB0(void);
extern u8 D_24AF3C[3];
#endif

/* Sets up the players from the table the menus filled in: their characters, costumes and NPC models, and which are
   NPCs.
   File 1 only. */
#ifdef VERSION_F2
s32 func_0034E530(s32 scenario);
#endif
void Players_SetUpFromBootInfo(void) {
#ifdef VERSION_F1_PAL
    Options *opt;
    GameState *g;
    u8 *sel;
#else
    Options *opt = &gOptions;
    GameState *g = &gGame;
    u8 *sel = gBootInfo;
#endif
    DrawObjFull *o;
    s32 i;

#ifdef VERSION_F1_PAL
    if (get_session_mode_byte() == 1) {    /* SLES_515.89 leaves an online game's players as they are */
        return;
    }
    opt = &gOptions;
    g = &gGame;
    sel = gBootInfo;
#endif
#ifdef VERSION_F2
    gGame.unkC6 = 0;
    if (get_session_mode_byte() == 0) {
        g->unk62 = 1;
        if (func_0034E530(sel[3]) == 1) {
            g->unkC6 |= 4;
            sel[5] = 0;
        }
    } else if (get_session_mode_byte() == 1) {
        g->unkC6 = sel[1];
    }
    if (sel[0x20] != 0) {
        g->unkC6 |= 1;
    }
    if (sel[0x21] != 0) {
        g->unkC6 |= 8;
    }
    o = gPlayers;
#else
    if (get_session_mode_byte() == 0) {
        g->unk62 = 1;
    }
    o = gPlayers;
    g->unkC6 = sel[1];
#endif
    opt->scenario = sel[3];
    for (i = 0; i < sel[4]; i++, o++) {
        o->character = sel[8 + i];
        o->costume = sel[0xC + i];
        o->npcModel = ((s16 *)sel)[8 + i];
        o->isNpc = 0;
    }
    for (i = 0; i < sel[5]; i++, o++) {
        o->character = sel[0x18 + i];
        o->costume = sel[0x1A + i];
        o->npcModel = ((s16 *)sel)[0xE + i];
        o->isNpc = 1;
    }
    D_0023BE14 = sel[4] + sel[5];
    gGame.unkBF = D_0023BE14;
    g->difficulty = sel[2];
    D_0023BB28 = random_number(3) & 3;
}

/* Starts a session by clearing everything first (Game_ClearAllSubsystems), then:
   File 1: sets up the players from the boot information (Players_SetUpFromBootInfo), sets gGame.unk36 and resets the
   claim owner arrays.
   File 2: does not set up the players here. It calls three functions that have no name yet (func_005BEBF0,
   func_00692AA0, func_0065FDB0), clears three bytes (D_24AF3C) and writes three values at addresses that have no
   name yet: the byte 0x4912D6 is set to 1, the byte 0x490104 to 0xFF, and the half-word 0x3137BA gets the byte at
   0x308073.
   Both games. */
#ifdef VERSION_F2
void Game_InitSession(void) {
    s32 i;

    Game_ClearAllSubsystems();
    Players_SetUpFromBootInfo();
    func_00692AA0();
    for (i = 2; i >= 0; i--) {
        D_24AF3C[i] = 0;
    }
    (*(u8 *)D_004912D6) = 1;
    (*(u8 *)D_00490104) = 0xFF;
    func_0065FDB0();
    (*(u16 *)D_003137BA) = (*(u8 *)D_00308073);
}
#elif defined(VERSION_F1_PAL)
/* SLES_515.89: as File 1's, and then, in a game of the kind that is_session_submode_1_or_2 answers for, the scenario
   is taken from the start table of the game's mode (gStartRoomsByPlayer: four bytes for each player, the first is
   the scenario). */
extern u8 *gStartRoomsByPlayer[];
void Game_InitSession(void) {
    s32 mode;
    u8 *ids;

    Game_ClearAllSubsystems();
    Players_SetUpFromBootInfo();
    func_00685280();
    D_0023BD84 = 0;
    gGame.unk36 = 1;
    D_0023BD85 = 0;
    mode = gGame.unk20[gGame.unk27];
    D_0048AEA4[0] = 0xFF;
    initialize_claim_owner_arrays();
    if (get_session_mode_byte() != 0 && is_session_submode_1_or_2() != 0) {
        get_session_mode_byte();
        ids = gStartRoomsByPlayer[mode];
        ids += gGame.playerNo * 4;
        gOptions.scenario = *ids;
    }
}
#else
void Game_InitSession(void) {
    Game_ClearAllSubsystems();
    Players_SetUpFromBootInfo();
    func_00685280();
    gGame.unk36 = 1;
    D_0048AEA4[0] = 0xFF;
    D_0023BD84 = 0;
    D_0023BD85 = 0;
    initialize_claim_owner_arrays();
    is_session_submode_1_or_2();
}
#endif

/* Loads a scenario's data: sound bank, archive names, NPC set, enemy list, room script and single-player script.
   Both games. */
void Scenario_LoadData(void) {
    func_001AB970(gOptions.scenario);
    load_scenario_common_sound_bank_slot1(gOptions.scenario);
    load_scenario_env_archive(gOptions.scenario);
    load_scenario_movie_archive();
    decode_npc_set_file_to_spawns();
    load_scenario_emd_records_and_expand_selected_spawn_group_candidate();
    load_room_script();
    Records_ClearForScenario();
    if (disabled_feature_query_zero(0x58) == 0) {
        load_single_player_script();
    }
}
