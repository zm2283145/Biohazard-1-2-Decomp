// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_18_moves_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 18: how it moves by its motion, and how it falls and lands in a jump. */

#include "common.h"
#include "enemy_type_18_moves_f2.h"

/* Its value as it is: the original adds two of the three sums in the other order.
   File 2 only. */
static inline f32 Identity_F32(f32 x) {
    return x;
}

/* Moves it by its motion, turned as it stands: how high the motion lifts it depends on its step and its size, and a
   lean is taken in while it holds on.
   Runs when Enemy18_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy18_MoveByMotion(ActorF2 *o) {
    ThreeSizes high;
    Mat44 turn;
    Mat44 lean;
    Mat44 scale;

    flmatInit(&turn);
    func_00340310(o->rot[0], o->rot[1], o->rot[2], &turn);
    if (o->act[0] == 5 && o->act[1] == 1 && o->act[2] != 0) {
        flQuatCnv((f32 *)&o->padD44[0], &lean);
        flmatMul33_2(&turn, &lean);
    }
    if (o->act[0] == 1 && (o->act[1] == 2 || o->act[1] == 4 || o->act[1] == 7)) {
        high = D_00720268;
        flmatMakeScale(&scale, 0.0f, high.v[o->unk5], 0.0f);
        flmatMul33_2(&turn, &scale);
    } else if ((o->act[0] == 2 && o->act[1] == 0) || (o->act[0] == 5 && o->act[1] == 4)) {
        flmatMakeScale(&scale, 0.0f, 1.2f, 0.0f);
        flmatMul33_2(&turn, &scale);
    } else if (!(o->moveFlags & 8)) {
        flmatMakeScale(&scale, o->scaleX, o->scaleY, o->scaleZ);
        flmatMul33_2(&turn, &scale);
    }
    o->moveFlags &= ~8;
    flvecApplyMat33(o->velocity, o->rootMove, &turn);
    o->velocity[0] *= o->moveScale;
    o->velocity[1] *= o->moveScale;
    o->velocity[2] *= o->moveScale;
    o->pos[0] += o->velocity[0];
    o->pos[1] = Identity_F32(o->pos[1] + o->velocity[1]);
    o->pos[2] = Identity_F32(o->pos[2] + o->velocity[2]);
}
