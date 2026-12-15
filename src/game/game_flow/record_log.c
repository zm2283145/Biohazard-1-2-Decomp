/* BOTH GAMES | game > game flow > record_log.c */
/* SUBMAIN.BIN: clearing the record log and counting the scenario's item kinds. */
#include "common.h"
#include "options.h"
#include "recordlog.h"

extern RecordNode D_0035D470[RECORD_POOL_SIZE];
extern s8 D_0023BD2C;
#ifdef VERSION_F2
extern u8 D_00389650[0x5C];
#else
extern u8 D_00389650[0xE8];
#endif
extern u8 D_003896A4[];         /* (inside D_00389650) kinds of item in the scenario */
extern u8 D_0035D430[0x40];
extern u8 D_0035D3F0[0x40];
extern s8 D_00359AC0[];         /* by scenario: which lists */
extern RoomEvent *D_00359AF0[][2];

/* Empties the record log: clears every node and puts all of them back on the free list. */
void clear_record_log(void) {
    u8 i;

    memset(D_0035D470, 0, sizeof(D_0035D470));
    D_0023BD34 = NULL;
    D_0023BD30 = RECORD_POOL_SIZE;
    D_0023BD38 = NULL;
    D_0023BD2C = 0;
    for (i = 0; i < RECORD_POOL_SIZE; i++) {
        D_0035E070[i] = &D_0035D470[i];
    }
}

/* Clears the scenario's records and counts its item kinds: the distinct ids over both of its event tables. */
/* match: optimization level 4; at the default level 10 instructions differ. */
#pragma push
#pragma optimization_level 4
void func_0034B100(void) {
    u32 seen[2];
    RoomEvent *e;
    s32 scenario;

    memset(D_00389650, 0, sizeof(D_00389650));
    clear_record_log();
    memset(D_0035D430, 0, sizeof(D_0035D430));
    memset(D_0035D3F0, 0, sizeof(D_0035D3F0));
    seen[1] = 0;
    seen[0] = 0;
    scenario = D_00359AC0[D_00306590.scenario];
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
