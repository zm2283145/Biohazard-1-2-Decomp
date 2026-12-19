/* BOTH GAMES | game > enemies > enemies.c */
/* GAME.BIN: when the current actor is an enemy of type 19 (0x13), an object is put at its bone 17, with that
   bone's matrix. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"

/* The world matrix of bone 17 of p's model. */
#define BONE_17(p) (((Mat44 **)((u8 *)(p)->model + 0x820))[17])
extern DrawObjFull *D_0023BE58;
extern DrawObjFull *D_0023BF98;

/* When the current actor is a thing of kind 0x13, puts o at its bone 17, with that bone's matrix.
   Both games. */
void QueenLeech_AttachAtBone(DrawObjFull *o) {
    DrawObjFull *p;

    if ((D_0023BE58 = D_0023BF98) != NULL) {
        p = D_0023BE58;
        if (p->type == 2 && p->kind == 0x13) {
            *(Vec3 *)o->pos = *(Vec3 *)BONE_17(p)->m[3];
            *(Mat44 *)o->unk50 = *BONE_17(p);
        }
    }
}
