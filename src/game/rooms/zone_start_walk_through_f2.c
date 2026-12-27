// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > zone_start_walk_through_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* A zone of File 2 that leads on into another room. */

#include "common.h"
#include "zone_start_walk_through_f2.h"

Vec3 D_00719660[2] = {
    {0.0f, 0.0f, -50.0f},
    {0.0f, 0.0f, -50.0f},
};

Vec3 D_00719680[2] = {
    {0.0f, 0.0f, -50.0f},
    {0.0f, 0.0f, -50.0f},
};

/* Lets the one who stepped in walk on through the way out: the door, the place to go to and the heading.
   File 2 only. */
void Zone_StartWalkThrough(WalkZone *z) {
    DrawObjFull *who = z->who;
    Vec3 v;
    Mat44 m;

    switch (who->type) {
    case ACTOR_TYPE_PLAYER:
        who->doorId = z->id + 0x10;
        who->unkAD1 = 0xFF;
        who->doorPending = 1;
        who->doorAction = D_006D6D70[z->kind];
        who->atDoor = 1;
        if (is_locally_controlled_actor(who) != 0) {
            gGame.unk35 = z->other;
            gGame.unk37 = 2;
            gOptions.unk20 = gOptions.scenario;
            gOptions.nextRoom = z->room;
        }
        break;
    case ACTOR_TYPE_NPC:
        who->doorId = z->id + 0x10;
        who->unkAD1 = 0xFF;
        who->doorPending = 1;
        who->doorAction = D_006D6D70[z->kind];
        who->atDoor = 1;
        ((Npc *)who)->nextDoorId = z->other;
        ((Npc *)who)->nextRoom = z->room;
        break;
    case ACTOR_TYPE_ENEMY:
        who->doorId = z->id;
        who->unkAD1 = 0xFF;
        who->doorPending = 1;
        who->doorAction = D_006D6D70[z->kind];
        who->atDoor = 1;
        break;
    }
    switch (z->kind) {
    case 0:
        who->unkAEA = 0;
    case 7:
        who->standHeading = z->yaw;
        *(Vec3 *)who->standPos = z->pos;
        who->walkOn = 168.0f;
        break;
    case 8:
        who->unkAEA = 0;
        who->standHeading = z->yaw;
        *(Vec3 *)who->standPos = z->pos;
        who->walkOn = 0.0f;
        break;
    case 1:
        who->standHeading = z->yaw;
        Mtx_SetAngles(0, z->yaw, 0, &m);
        flvecApplyMat33(&v, &D_00719660[((ActorF2 *)who)->unkBB1], &m);
        Vec3_Add(who->standPos, (f32 *)&z->pos, (f32 *)&v);
        break;
    case 2:
    case 4:
        who->standHeading = z->yaw;
        Mtx_SetAngles(0, z->yaw, 0, &m);
        flvecApplyMat33(&v, &D_00719680[((ActorF2 *)who)->unkBB1], &m);
        Vec3_Add(who->standPos, (f32 *)&z->pos, (f32 *)&v);
        who->walkOn = 168.0f;
        break;
    case 3:
    case 5:
        who->standHeading = z->yaw;
        Mtx_SetAngles(0, z->yaw, 0, &m);
        flvecApplyMat33(&v, &D_00719680[((ActorF2 *)who)->unkBB1], &m);
        Vec3_Add(who->standPos, (f32 *)&z->pos, (f32 *)&v);
        who->walkOn = 168.0f;
        break;
    case 9:
        who->unkAEA = 0;
        Zone_GetCentre(z, &v);
        who->standHeading = Geom_HeadingTo(who->pos, &v);
        *(Vec3 *)who->standPos = z->pos;
        who->walkOn = 0.0f;
        break;
    }
    if (who->type == ACTOR_TYPE_PLAYER && who->kind == gGame.playerNo && z->call == 1) {
        z->call = -1;
        set_missing_session_flag((z->callArg & 0xF000) >> 12, z->callArg & 0x1FF);
    }
}
