/* BOTH GAMES | online > lobby > talking to the server > lobby_record.c */
/* NETWK.BIN: copying the player's record, as cnLBS_Read_PersonalRecord received it, into the caller's table (the
 * answer handler func_0054EBE0 passes D_00633E24). Start at func_00557500. */
#include "common.h"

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

typedef struct {
    u8 count;
    u8 unk1[3];
    NetLobbyRow rows[2][48];
} NetLobbyTable;

typedef struct {
    u8 count;
    u8 unk1[0xC - 1];
    NetLobbyRecordRow rows[2][48];
} NetLobbyRecord;

extern u8 D_0067E7C4[];

void *strncpy(void *dst, const void *src, u32 n);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Copies the player's record, as cnLBS_Read_PersonalRecord asked for it, into table: the number of entries, each
   entry's two parts (kind, values and state), then the players listed under each entry's second part. The name waits
   for its caller's owner.
   File 1 only. */
s32 func_00557500(NetLobbyTable *table) {
    NetLobbyRecord *record = (NetLobbyRecord *)D_0067E7C4;
    s32 i;
    s32 j;

    table->count = record->count;
    for (i = 0; i < record->count; i++) {
        for (j = 0; j < 2; j++) {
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
            table->rows[1][i].players.state[j] = record->rows[1][i].players.state[j];
            table->rows[1][i].players.team[j] = record->rows[1][i].players.team[j];
            strncpy(table->rows[1][i].players.ids[j], record->rows[1][i].players.ids[j], 8);
            strncpy(table->rows[1][i].players.handles[j], record->rows[1][i].players.handles[j], 0x10);
            table->rows[1][i].players.lastState[j] = record->rows[1][i].players.lastState[j];
            table->rows[1][i].players.lastTeam[j] = record->rows[1][i].players.lastTeam[j];
            strncpy(table->rows[1][i].players.lastIds[j], record->rows[1][i].players.lastIds[j], 8);
            strncpy(table->rows[1][i].players.lastHandles[j], record->rows[1][i].players.lastHandles[j], 0x10);
        }
    }
    return 0;
}
