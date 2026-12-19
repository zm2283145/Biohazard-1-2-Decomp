/* FILE 1 ONLY | game > scripts > scr_if_player_count_in_room_f1.c */
/* Scripts. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "zone.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "script.h"
#include "message.h"
#include "job.h"

extern s32 gScriptIfDepth[];
extern u8 D_0048BF51[];
extern DrawObjFull gPlayers[];
extern s32 D_0023BE14;

s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);

/* Scr_IfPlayerCountInRoom: room script command if player count in room.
   Op 0x153 checks the number of characters in room args[0]. For args[1] above 6, subtract
   6 and count those out of the game. 5 means any, 6 means everyone. Room -1 tests the
   total number of characters directly.
   File 1 only. */
s32 Scr_IfPlayerCountInRoom(u32 *args) {
    u32 room;
    s32 condition;
    u32 expected;
    u32 count;
    u32 i;
    s32 inGame;
    s32 outOfGame;
    DrawObjFull *p;
    s32 result;

    room = args[0];
    expected = args[1];
    condition = args[2];
    count = 0;
    inGame = 1;
    outOfGame = 0;
    gScriptIfDepth[D_0048BF51[0]]++;
    if (room == -1) {
        if (expected == D_0023BE14) {
            count = 1;
        }
    } else {
        if (expected > 6) {
            expected -= 6;
            inGame = 0;
            outOfGame = 1;
        }
        if (expected == 6) {
            expected = D_0023BE14;
        }
        for (i = 0; i < D_0023BE14; i++) {
            p = &gPlayers[i];
            if (room == p->room) {
                if ((u8)Char_IsOutOfGame(p, 0) == 0) {
                    count += inGame;
                } else {
                    count += outOfGame;
                }
            }
        }
        if (expected != 5) {
            if (expected != count) {
                count = 0;
            } else {
                count = 1;
            }
        }
    }
    result = 0;
    if ((condition == 1 && count == 0) || (condition == 0 && count != 0)) {
        Script_SkipFalseIf();
        result = 2;
    }
    return result;
}
