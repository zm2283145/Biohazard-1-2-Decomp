// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_hang_on_enemy_f2.c */
#define UPSTREAM_F2_PORT 1
/* A File 2 character that hangs on an enemy. */

#include "common.h"
#include "char_hang_on_enemy_f2.h"

/* Puts a character where the enemy that holds it carries it: on another part, and another way from it, for each player.
   Runs when func_005A39E0 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_PlaceOnHoldingEnemy(ActorF2 *o) {
    Vec3 off;
    Vec3 root;
    ActorF2 *e;
    s32 part;
    u8 n;

    ClearBytes(&off, sizeof(off));
    n = D_00760631[((HangingActor *)o)->to].v[0];
    if (n >= 50) {
        return;
    }
    e = (ActorF2 *)&gEnemyPool[n];
    if (e == NULL || e->active == 0 || e->visible == 0) {
        return;
    }
    if (e->model == NULL) {
        return;
    }
    switch (o->kind) {
    case 0:
    default:
        part = 0x24;
        off.x = -17.0f;
        off.y = -10.0f;
        off.z = 33.0f;
        break;
    case 1:
        part = 0x25;
        off.x = 9.0f;
        off.y = 0.0f;
        off.z = 10.0f;
        break;
    case 2:
        part = 0x24;
        off.x = -6.0f;
        off.y = 20.0f;
        off.z = -25.0f;
        break;
    case 3:
        part = 0x26;
        off.x = 0.0f;
        off.y = 18.0f;
        off.z = 0.0f;
        break;
    }
    if (((Mat44 **)&((PartsModel *)e->model)->part)[part] == NULL) {
        return;
    }
    root = *(Vec3 *)((PartsModel *)o->model)->part[2][1].m[3];
    root.x *= -1.0f;
    root.y *= -1.0f;
    root.z *= -1.0f;
    root.x *= o->scaleX;
    root.y *= o->scaleY;
    root.z *= o->scaleZ;
    ((f32 *)&off)[0] += root.x;
    ((f32 *)&off)[1] += root.y;
    ((f32 *)&off)[2] += root.z;
    flvecApplyMat33_2(&off, ((Mat44 **)&((PartsModel *)e->model)->part)[part]);
    ((f32 *)&off)[0] += ((Mat44 **)&((PartsModel *)e->model)->part)[part]->m[3][0];
    ((f32 *)&off)[1] += ((Mat44 **)&((PartsModel *)e->model)->part)[part]->m[3][1];
    ((f32 *)&off)[2] += ((Mat44 **)&((PartsModel *)e->model)->part)[part]->m[3][2];
    *(Vec3 *)o->pos = off;
    *(Mat44 *)o->mtx = *((Mat44 **)&((PartsModel *)e->model)->part)[part];
}
