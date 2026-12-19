/* BOTH GAMES | game > game flow > record_log.c */
/* SUBMAIN.BIN: clearing the record log and counting the scenario's events. */
#include "common.h"
#include "options.h"
#include "recordlog.h"

extern RecordNode D_0035D470[RECORD_POOL_SIZE];
extern s8 D_0023BD2C;
#ifdef VERSION_F2
extern u8 gScoreRecords[0x5C];
#else
extern u8 gScoreRecords[0xE8];
#endif
extern u8 D_003896A4[];         /* (inside gScoreRecords) kinds of item in the scenario */
extern u8 D_0035D430[0x40];
extern u8 D_0035D3F0[0x40];
extern s8 D_00359AC0[];         /* by scenario: which lists */
extern RoomEvent *D_00359AF0[][2];

/* Empties the record log: clears every node and puts all of them back on the free list.
   Both games. */
void clear_record_log(void) {
    u8 i;

    memset(D_0035D470, 0, sizeof(D_0035D470));
    D_0023BD34 = NULL;
    gRecordFreeCount = RECORD_POOL_SIZE;
    gRecordFirst = NULL;
    D_0023BD2C = 0;
    for (i = 0; i < RECORD_POOL_SIZE; i++) {
        gRecordFreeStack[i] = &D_0035D470[i];
    }
}

/* Clears the scenario's records and counts its events: the distinct ids over both of its event tables.
   Both games. */
#pragma push
#pragma optimization_level 4
/* match: optimization level 4; at the default level 10 instructions differ. */
void Records_ClearForScenario(void) {
    u32 seen[2];
    RoomEvent *e;
    s32 scenario;

    memset(gScoreRecords, 0, sizeof(gScoreRecords));
    clear_record_log();
    memset(D_0035D430, 0, sizeof(D_0035D430));
    memset(D_0035D3F0, 0, sizeof(D_0035D3F0));
    seen[1] = 0;
    seen[0] = 0;
    scenario = D_00359AC0[gOptions.scenario];
    /* match: one loop per table; a loop over the two compiles to 21 instructions fewer than the original. */
    for (e = D_00359AF0[scenario][0]; e->cond[0] != EVENT_LIST_END; e++) {
        if (!(seen[e->id >> 5] & (1 << (e->id & 0x1F)))) {
            seen[e->id >> 5] |= 1 << (e->id & 0x1F);
            D_003896A4[0]++;
        }
    }
    for (e = D_00359AF0[scenario][1]; e->cond[0] != EVENT_LIST_END; e++) {
        if (!(seen[e->id >> 5] & (1 << (e->id & 0x1F)))) {
            seen[e->id >> 5] |= 1 << (e->id & 0x1F);
            D_003896A4[0]++;
        }
    }
}
#pragma pop
