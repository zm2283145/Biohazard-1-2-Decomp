// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_shots_from_above_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy that fires from above: the nav points and the player it picks, its shots, and a part that hangs on a
   target. */

#include "common.h"
#include "enemy_shots_from_above_f2.h"

Vec3 D_00715CC0 = {
    -10.08f,
    -2.25f,
    -10.5f,
};

/* On the machine that runs the room, picks three nav points to fire at and, one time in three, a player who is in the

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x1532]; PlayerPlace v[1]; } f_D_47AC68;
} D_00479736;
#undef D_47AC68
#define D_47AC68 (D_00479736.f_D_47AC68.v)
   room.
   Runs when Enemy_TakeHitAndMarkDead and Enemy_TickWaitAsRoomOwner call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
/* match: Char_IsOutOfGame has no prototype here: the original takes its result as a full int. */
void Enemy_PickShotSpots(ActorF2 *o) {
    s32 who[4];
    u32 i;
    s32 used = 0;
    s32 count;
    DrawObjFull *p;
    u32 n = 0;
    u16 k;

    if (gGame.playerNo != get_first_room_owner(o->room)) {
        return;
    }
    switch (o->act[1]) {
    case 0:
        break;
    default:
        return;
    }
    if (gNavNodeCount < 3) {
        return;
    }
    o->act[1] = 3;
    do {
        k = random_number(1) % gNavNodeCount;
        if (!(used & (1 << k))) {
            if (n == 0) {
                o->timer0 = k;
            } else if (n == 1) {
                o->timer1 = k;
            } else if (n == 2) {
                o->act[2] = k;
            }
            used |= 1 << k;
            n++;
        }
    } while (n < 3);
    if (random_number(1) % 3 == 0) {
        count = 0;
        p = gPlayers;
        for (i = 0; i < (u32)D_0023BE14; i++, p++) {
            if (p->active != 0 && p->visible != 0 && ((ActorF2 *)p)->room == gOptionsScenario[1] &&
                !(((ActorF2 *)p)->unkBB8 & 0x8DC8) && Char_IsOutOfGame(p, 0) == 0) {
                who[count++] = i;
            }
        }
        if (count > 0) {
            o->act[3] = who[random_number(1) % count] + 1;
        } else {
            o->act[3] = 0;
        }
    } else {
        o->act[3] = 0;
    }
}

/* Every 10 frames fires at the next of its three spots; when a player was picked the last two go to where the player
   stood.
   Runs when Enemy_StepOrDieByHealth and Enemy_TickWaitAsRoomOwner call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_FireAtShotSpots(ActorF2 *o) {
    Vec3 at;
    u8 kind;
    s32 n;
    f32 y;

    if (o->act[1] > 0 && gNavNodeCount > 0 && --o->timer3 < 0) {
        o->act[1]--;
        n = -1;
        switch (3 - o->act[1]) {
        case 1:
            n = (s8)o->timer0;
            break;
        case 2:
            n = (s8)o->timer1;
            break;
        case 3:
            n = (s8)o->act[2];
            break;
        }
        n = (s8)n;
        if (n >= 0) {
            if (o->act[1] == 1 && o->act[3] != 0) {
                at = D_00394F24[n].at;
                *(Vec3 *)o->unkC60 = D_47AC68[o->act[3]].v;
            } else if (o->act[1] == 0 && o->act[3] != 0) {
                at = *(Vec3 *)o->unkC60;
            } else {
                at = D_00394F24[n].at;
            }
            y = Coll_GetFloorHeight(&at, &kind, 0xFF);
            at.y = 424.0f + y;
            o->contactFlags &= 0xFE;
            if (o->unk4 != 0) {
                o->pos[0] = at.x;
                o->pos[1] = y;
                o->pos[2] = at.z;
            }
            Shot_Create(o, o->mtx, &at, o->rot, 10, 0);
        }
        if (o->act[1] > 0) {
            o->timer3 = 10;
        }
    }
}

/* Keeps the ends of an enemy's arm at its target's chest while it holds on, then lets go and ends.
   Enemy35_StepGrab hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Task_HoldPartsAtChest(ActorF2 *t) {
    Vec3 off = D_00715CC0;
    ActorF2 *who = t->owner;
    ActorF2 *by = who->target;

    if (who->unk1F2 != 0x15F && who->unk1F2 != 0x160) {
        who->unkC55 = 1;
        t->act[0] = 0xFF;
    }
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        ((DrawObjFull *)who)->partShown[1] = 1;
    case 1:
        ((BonePlace **)((ModelPartsHere *)who->model)->parts)[t->kind]->pos = ((PartsOfModel *)by->model)->chest->pos;
        ((BonePlace **)((ModelPartsNext *)who->model)->parts)[t->kind]->pos = ((PartsOfModel *)by->model)->chest->pos;
        ((BonePlace **)((ModelPartsLast *)who->model)->parts)[t->kind]->pos = ((PartsOfModel *)by->model)->chest->pos;
        flvecRotY(&off, D_00239D30 * (f32)(s32)(u16)who->rot[1] / 65536.0f);
        ((BonePlace **)((ModelPartsLast *)who->model)->parts)[t->kind]->pos.x += off.x;
        ((BonePlace **)((ModelPartsLast *)who->model)->parts)[t->kind]->pos.y += off.y;
        ((BonePlace **)((ModelPartsLast *)who->model)->parts)[t->kind]->pos.z += off.z;
        if (who->unkC55 != 0) {
            t->act[0] = 0xFF;
        }
        break;
    default:
        ((DrawObjFull *)who)->partShown[1] = 0;
        Task_Free(t);
        break;
    }
}
