/* BOTH GAMES | game > scripts > enemy_zone.c */
/* A kind 12 zone watches enemies with a given scene flag. */

#include "common.h"
#include "script_args.h"
#include "enemy_zone.h"

/* Op 0x167 raises the event or scene flag for enemies with scene flag args[3].
   Mode 0 needs any one inside. Mode 1 needs at least one present and none outside.
   Both games. */
s32 Scr_SetFlagWhenEnemiesInZone(u32 *args) {
    s32 id;
    u32 flag;
    s32 scene;
    s32 sceneFlag;
    s32 all;
    Zone *z;
    Enemy *enemy;
    s32 found;

    id = SCR_NEXT(args, 0);
    scene = SCR_NEXT(args, 1);
    flag = SCR_NEXT(args, 2);
    sceneFlag = SCR_NEXT(args, 3);
    all = SCR_NEXT(args, 4);

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (z = gZoneList; z != NULL; z = z->next) {
        if (z->kind == 12 && z->u.id == 0 && z->unk44 == id) {
            z->on = 1;
            /* match: the script must name a zone in this room. Only that zone initializes found. */
            found = 0;
            for (enemy = gEnemyList; enemy != NULL; enemy = enemy->next) {
                if (enemy->active && enemy->sceneFlag == sceneFlag) {
                    if (Zone_Contains(z, enemy->pos) == 1) {
                        if (all == 0) {
                            found = 1;
                            break;
                        }
                        found = 1;
                    } else if (all == 1) {
                        return 0;
                    }
                }
            }
            break;
        }
    }
    if (found == 1) {
        if (scene == 0) {
            EvFlag_PutAsOurs(flag, 1);
        } else {
            ((u32 *)&D_0048AC10)[flag >> 5] |= 1 << (flag & 0x1F);
        }
    }
    return 0;
}
