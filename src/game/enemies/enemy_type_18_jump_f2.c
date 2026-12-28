// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_18_jump_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 18: the fall of its jump. */

#include "common.h"
#include "enemy_type_18_jump_f2.h"

Vec3 D_007202C8 = {
    1.2f, 2.0f, 1.0f,
};

/* Falls once its motion reaches the end of the jump, and stops at the floor. Returns 1 as it lands; not while it hangs
   on a target.
   Runs when Enemy18_StepComeBackIn, Enemy18_StepJump, Enemy18_StepJumpAtTarget and 2 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Enemy18_FallAndLand(ActorF2 *o) {
    Vec3 at = *(Vec3 *)o->pos;
    u8 kind;
    f32 y;
    u8 class = o->unk5;
    f32 k = class == 1 ? 0.82f : 1.0f;

    if (o->motionTracks >= o->unk1EC - (f32)(u32)gFrameStep * k && o->motionTracks < o->unk1EC) {
        Vec3 rates = D_007202C8;
        o->unkD1C = o->rootMove[1] * (&rates.x)[class];
        o->unkD0 = 2.0f * (f32)(u32)gFrameStep;
    } else if (o->motionTracks >= o->unk1EC) {
        o->unkD1C -= o->unkD0;
    }
    if (o->act[0] == 5 && o->act[1] == 4) {
        return 0;
    }
    at.y += 200.0f;
    y = Coll_GetFloorHeight(&at, &kind, 0xFF);
    if (kind != 0xFF) {
        o->floorY = y;
    }
    if (o->rootMove[1] > 3.0f) {
        if (o->pos[1] < o->floorY) {
            o->prevPos[1] = o->pos[1] = o->floorY;
        }
        return 0;
    }
    if (o->pos[1] + o->unkD1C + o->rootMove[1] <= o->floorY + 70.0f * o->scaleY) {
        o->rootMove[1] = 0.0f;
        o->unkD1C = 0.0f;
        return 1;
    }
    return 0;
}
