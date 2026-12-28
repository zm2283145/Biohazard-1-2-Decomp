// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_shoot_at_player_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How an enemy of File 2 shoots at a player. */

#include "common.h"
#include "enemy_shoot_at_player_f2.h"

ShooterAim D_0073E790[2][4] = {
    {{200.0f, 16384}, {100.0f, -16384}, {100.0f, 0}, {50.0f, 0}},
    {{200.0f, -16384}, {100.0f, 16384}, {100.0f, 0}, {50.0f, 0}},
};

/* Shoots three times close by the player it aims at, each shot a little off, and then hits. Waits when the way is not
   clear.
   File 2 only. */
void Enemy_StepShootAtPlayer(Shooter *o) {
    Vec3 way;
    Vec3 at;
    Vec3 kept;
    ShotTurn turn;
    Vec3 kept2;
    DrawObjFull *p;
    f32 *chest;
    s32 row;

    p = &gPlayers[o->targetIndex];
    if ((u8)Char_IsAvailableToEnemy(p) == 0) {
        o->act[2] = 5;
    }
    switch (o->act[2]) {
    case 0:
        Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], &o->mtx);
        o->act[2]++;
        row = random_number(1) & 1;
        for (D_0024B220 = 0; D_0024B220 < 4; D_0024B220++) {
            o->aimFar[D_0024B220] = D_0073E790[row][D_0024B220].far;
            o->aimTurn[D_0024B220] = D_0073E790[row][D_0024B220].turn;
        }
    case 1:
    case 2:
    case 3:
        if (--o->wait > 0) {
            break;
        }
        if (Actor_IsPlayerInClearLine(o, o->targetIndex)) {
            o->wait = 60 / D_0024B1D0;
            Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], &o->mtx);
            at.x = 0.0f;
            at.y = 50.0f;
            at.z = 0.0f;
            func_005AF2E0(o, &o->mtx, &at, 0);
            request_spatial_actor_sound_bank12(o, 0, 0);
            way.x = 0.0f;
            way.y = 0.0f;
            way.z = o->aimFar[o->act[2] - 1];
            Geom_PitchAndHeadingTo(turn.v, p->pos, o->pos);
            turn.v[1] += o->aimTurn[o->act[2] - 1];
            Vec_RotateByAngles(turn, &way, &at);
            Effect_StartThreeGroundEffects(p, &at);
            kept = *(Vec3 *)o->pos;
            o->pos[0] = p->pos[0] + at.x;
            o->pos[1] = p->pos[1] + at.y;
            o->pos[2] = p->pos[2] + at.z;
            request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 1, 0);
            *(Vec3 *)o->pos = kept;
            o->act[2]++;
        } else {
            o->act[2] = 5;
        }
        break;
    case 4:
        if (--o->wait > 0) {
            break;
        }
        if (Actor_IsPlayerInClearLine(o, o->targetIndex)) {
            o->wait = 60 / D_0024B1D0;
            Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], &o->mtx);
            request_spatial_actor_sound_bank12(o, 0, 0);
            kept2 = *(Vec3 *)o->pos;
            *(Vec3 *)o->pos = *(Vec3 *)p->pos;
            request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 3, 0);
            *(Vec3 *)o->pos = kept2;
            at.x = 0.0f;
            at.y = 50.0f;
            at.z = 0.0f;
            func_005AF2E0(o, &o->mtx, &at, 0);
            way.x = 0.0f;
            way.y = 0.0f;
            way.z = o->aimFar[o->act[2] - 1];
            chest = ((ShooterModel *)p->model)->chest->m[3];
            Geom_PitchAndHeadingTo(turn.v, chest, o->pos);
            turn.v[1] += o->aimTurn[o->act[2] - 1];
            Vec_RotateByAngles(turn, &way, &at);
            way.x = chest[0] + at.x;
            way.y = chest[1];
            way.z = chest[2] + at.z;
            Shot_Create(o, &o->mtx, &way.x, turn.v, 4, 0);
            o->act[2]++;
        } else {
            o->act[2] = 5;
        }
        break;
    case 5:
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->timer0 = 150 / D_0024B1D0;
        break;
    }
}
