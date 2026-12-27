/* A step of File 1's US and PAL discs for two rooms of the scenario Hellfire. The Japanese disc has an empty function in
   its place. */
#include "common.h"
#include "options.h"
#include "game_types.h"
#include "enums/scenario.h"

extern u32 gEventFlags[];
extern u32 D_0048ADD0[];            /* the scripts' flags */
extern u32 D_0048AC10[][0x10];      /* the players' flags */
extern s16 gRoomStep;
extern SceneRec *gZoneList;

void PlayerFlag_Put(u32 n, s32 on, u8 player);

#define FLAG_WORD(flags, n) ((flags)[(n) >> 5] & (1 << ((n) & 0x1F)))

/* Switches off the zones of type 3 in room 0x1F, and in room 0x23 sets player flags 0x70 to 0x72 from the flags they
   follow. */
void update_hellfire_room_flags(void) {
    SceneRec *zone;

    if (gOptions.scenario != SCENARIO_HELLFIRE) {
        return;
    }
    if (gOptions.room == 0x1F && FLAG_WORD(D_0048ADD0, 0x1F0) && gRoomStep != 0x80) {
        for (zone = gZoneList; zone != NULL; zone = zone->next) {
            if (zone->type == 3) {
                ((u8 *)zone)[0x3C] = 0;
            }
        }
    }
    if (gOptions.room == 0x23) {
        if (FLAG_WORD(D_0048AC10[0], 0x6F)) {
            PlayerFlag_Put(0x70, 1, 0);
        }
        if (FLAG_WORD(gEventFlags, 0x12A)) {
            PlayerFlag_Put(0x71, 1, 0);
            if (FLAG_WORD(D_0048AC10[0], 0x70) && FLAG_WORD(D_0048AC10[0], 0x71)) {
                PlayerFlag_Put(0x72, 1, 0);
            }
        } else {
            PlayerFlag_Put(0x71, 0, 0);
        }
        if (!FLAG_WORD(D_0048AC10[0], 0x6F)) {
            PlayerFlag_Put(0x70, 0, 0);
        }
    }
}
