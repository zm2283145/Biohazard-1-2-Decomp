/* FILE 1 ONLY | game > scripts > scripts_8_f1.c */
/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool gNpcPool, placed
   from the 64 NPC records D_003614F0. */

#define D_0023AE88_IS_ARRAY
#define ROOM_ENTITY_ID_IS_INT
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"

typedef struct {
    u8 active;          /* 0x00 */
    u8 scenario;        /* 0x01 */
    u8 unk2[2];
    u16 model;          /* 0x04: its NPC model (gNpcModelTable) */
    u8 mark;            /* 0x06: put a map mark on it */
    u8 flags;           /* 0x07: 1 placed, 8 ..., 0x10 ... */
    f32 pos[3];         /* 0x08 */
    u16 heading;        /* 0x14 */
    u16 hp;             /* 0x16 */
    u8 unk18[0x1E - 0x18];
    u8 state;           /* 0x1E: 1, 2 ... */
    s8 only;            /* 0x1F: only in this random variant (+1; 0: always) */
    u8 unk20;
    u8 unk21;           /* 0x21 */
    u16 flags2;         /* 0x22: 0x10 ..., 0x20 ... */
    s8 unk24;           /* 0x24 */
    u8 unk25[3];
    s32 unk28;          /* 0x28 */
    u8 unk2C[4];
    s32 unk30;          /* 0x30 */
    s8 variant;         /* 0x34 */
    u8 unk35[3];
    s32 unk38[3];       /* 0x38 */
    u8 unk44[4];
    u8 unk48[4];        /* 0x48 */
    u8 unk4C[4];        /* 0x4C */
    u8 item;            /* 0x50: the item it holds */
    u8 unk51[0x78 - 0x51];
} NpcRecord;            /* 0x78 */

extern NpcRecord D_003614F0[0x40];

/* script_op_select_object_resource_candidate: room script command, select object resource.
   Script op: the NPCs of model args[0] hold item args[1] (if they carry it).
   File 1 only. */
s32 script_op_select_object_resource_candidate(u32 *args) {
    s8 model = *(s8 *)&args[0];
    s32 i;
    s32 k;
    u8 s;
    s16 id = *(s16 *)&args[1];
    NpcRecord *r;

    if (model < 0 || id < 0) {
        return 0;
    }
    for (r = D_003614F0, i = 0; i < 64; i++, r++) {
        if (r->active != 0 && r->model == model) {
            for (k = 0; k < 4; k++) {
                s = r->unk4C[k];
                if (s != 0 && id == gRoomItems[s].itemId) {
                    r->item = s;
                    return 0;
                }
            }
        }
    }
    return 0;
}
