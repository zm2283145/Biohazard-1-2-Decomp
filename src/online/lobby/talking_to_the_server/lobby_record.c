/* BOTH GAMES | online > lobby > talking to the server > lobby_record.c */
/* NETWK.BIN: copying the player's record, as cnLBS_Read_PersonalRecord received it, into the caller's table (the
 * answer handler PersonalRecord_OnAnswer passes D_00633E24). Start at LobbyRecord_CopyPersonal. */
#include "common.h"
#include "netwk_ver.h"
#include "open_source_newlib_decls.h"
#include "lobby_record_decls.h"

/* The three players listed under a row: who they are now and who they were. */
typedef struct {
    u8 state[3];
    u8 team[3];
    char ids[3][8];
    char handles[3][0x11];
    u8 lastState[3];
    u8 lastTeam[3];
    char lastIds[3][8];
    char lastHandles[3][0x11];
} NetLobbyPlayers;

/* One row as the screen keeps it (0xC4 bytes). */
typedef struct {
    u8 kind;                        /* 0x00 */
    u8 unk1;                        /* 0x01 */
    u8 unk2;                        /* 0x02 */
    u8 unk3;
    s32 values[7];                  /* 0x04 */
    NetLobbyPlayers players;        /* 0x20 */
    u8 unkC2[2];
} NetLobbyRow;

/* One row as the server's record holds it (0x118 bytes). */
typedef struct {
    u8 kind;                        /* 0x00 */
    u8 unk1;                        /* 0x01 */
    u8 unk2[0xC - 2];
    u8 state;                       /* 0x0C */
    u8 unkD[0x10 - 0xD];
    s32 values[7];                  /* 0x10 */
    u8 unk2C_2[0x73 - 0x2C];
    NetLobbyPlayers players;        /* 0x73 */
    u8 unk115[3];
} NetLobbyRecordRow;

/* File 1's rows have two parts; File 2 keeps one. */
#define LOBBY_ROW_PARTS BY_GAME(2, 1)
#define LOBBY_LAST_PART (LOBBY_ROW_PARTS - 1)

typedef struct {
    u8 count;
    u8 unk1[3];
    NetLobbyRow rows[LOBBY_ROW_PARTS][48];
} NetLobbyTable;

typedef struct {
    u8 count;
    u8 unk1[BY_GAME(0xC, 4) - 1];
    NetLobbyRecordRow rows[LOBBY_ROW_PARTS][48];
} NetLobbyRecord;

/* Copies the player's record, as cnLBS_Read_PersonalRecord asked for it, into table: the number of entries, each
   entry's parts (kind, values and state; two in File 1, one in File 2), then the players listed under the last part.
   File 1 JP/US + File 2 only.
   Both games. */
s32 LobbyRecord_CopyPersonal(NetLobbyTable *table) {
    NetLobbyRecord *record = (NetLobbyRecord *)D_0067E7C4;
    s32 i;
    s32 j;

    table->count = record->count;
    for (i = 0; i < record->count; i++) {
        for (j = 0; j < LOBBY_ROW_PARTS; j++) {
            table->rows[j][i].kind = record->rows[j][i].kind;
            table->rows[j][i].unk1 = record->rows[j][i].unk1;
            table->rows[j][i].unk2 = record->rows[j][i].state;
            table->rows[j][i].values[0] = record->rows[j][i].values[0];
            table->rows[j][i].values[1] = record->rows[j][i].values[1];
            table->rows[j][i].values[2] = record->rows[j][i].values[2];
            table->rows[j][i].values[3] = record->rows[j][i].values[3];
            table->rows[j][i].values[4] = record->rows[j][i].values[4];
            table->rows[j][i].values[5] = record->rows[j][i].values[5];
            table->rows[j][i].values[6] = record->rows[j][i].values[6];
        }
    }
    for (i = 0; i < record->count; i++) {
        for (j = 0; j < 3; j++) {
            table->rows[LOBBY_LAST_PART][i].players.state[j] = record->rows[LOBBY_LAST_PART][i].players.state[j];
            table->rows[LOBBY_LAST_PART][i].players.team[j] = record->rows[LOBBY_LAST_PART][i].players.team[j];
            strncpy(table->rows[LOBBY_LAST_PART][i].players.ids[j], record->rows[LOBBY_LAST_PART][i].players.ids[j], 8);
            strncpy(table->rows[LOBBY_LAST_PART][i].players.handles[j],
                    record->rows[LOBBY_LAST_PART][i].players.handles[j], 0x10);
            table->rows[LOBBY_LAST_PART][i].players.lastState[j] =
                record->rows[LOBBY_LAST_PART][i].players.lastState[j];
            table->rows[LOBBY_LAST_PART][i].players.lastTeam[j] = record->rows[LOBBY_LAST_PART][i].players.lastTeam[j];
            strncpy(table->rows[LOBBY_LAST_PART][i].players.lastIds[j],
                    record->rows[LOBBY_LAST_PART][i].players.lastIds[j], 8);
            strncpy(table->rows[LOBBY_LAST_PART][i].players.lastHandles[j],
                    record->rows[LOBBY_LAST_PART][i].players.lastHandles[j], 0x10);
        }
    }
    return 0;
}
