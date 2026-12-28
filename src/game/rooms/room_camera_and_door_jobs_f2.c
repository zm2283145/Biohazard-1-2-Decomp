// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > room_camera_and_door_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's jobs that hold a camera and then show a line, the light that follows a character, a door put back as its
   switch says, five flares, and a character's step out of the game. */

#include "common.h"
#include "enums/actor_type.h"
#include "room_camera_and_door_jobs_f2.h"

LightColour D_00719920[1] = {
    {{0xCD, 0xCC, 0xCC, 0x3E}, 0.4f, 0.4f, 1.0f},
};

LightColour D_00719930[1] = {
    {{0, 0, 0, 0}, 0.0f, 0.0f, 1.0f},
};

/* Once flag 0x04000000 is set, the job holds the camera it names, then shows its line for 110 frames. A player who is

extern union {

extern union {
    u8 _non_gp[16];
    struct { DoorByte v[1]; } f_D_0047972B;
} D_47972B;
#undef D_0047972B
#define D_0047972B (D_47972B.f_D_0047972B.v)
    u8 _non_gp[16];
    struct { u8 _pad[0x4]; RoomDoorBits v[1]; } f_D_00490218;
} D_0048AFB4;
#undef D_00490218
#define D_00490218 (D_0048AFB4.f_D_00490218.v)
   out ends it, and the camera goes back to normal.
   File 2 only. */
void Job_HoldCameraFlag26(Job *job) {
    s32 *args = job->args;

    if (D_47C8E8[gGame.playerNo].flags & 0x04000000) {
        job->step = 3;
    }
    job->unk3 = 3;
    switch (job->step) {
    case 0:
        if (D_0048AC10.flags[0] & 0x04000000) {
            job->step++;
            if (job->args[2] != 0xFF) {
                publish_selected_notification_ID_duration_and_active_record_candidate(args[2], 0xFFFF);
            }
            args[5] = 40;
        }
        break;
    case 1:
        if (--args[5] == 0) {
            job->step++;
            args[5] = 110;
            if (args[3] != 0xFF) {
                display_indexed_task_message_without_extra_parameter_candidate(args[3], 0x3C);
            }
        }
        break;
    case 2:
        if (--args[5] == 0) {
            job->step++;
        }
        break;
    case 3:
        if (gRoomCamerasCurrent[0] == args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].v = 0;
        }
        Job_Clear(job);
        break;
    }
}

/* Once flag 0x08000000 is set, the job holds the camera it names, then shows its line for 110 frames. A player who is
   out ends it, and the camera goes back to normal.
   File 2 only. */
void Job_HoldCameraFlag27(Job *job) {
    s32 *args = job->args;

    if (D_47C8E8[gGame.playerNo].flags & 0x04000000) {
        job->step = 3;
    }
    job->unk3 = 3;
    switch (job->step) {
    case 0:
        if (D_0048AC10.flags[0] & 0x08000000) {
            job->step++;
            if (job->args[2] != 0xFF) {
                publish_selected_notification_ID_duration_and_active_record_candidate(args[2], 0xFFFF);
            }
            args[5] = 40;
        }
        break;
    case 1:
        if (--args[5] == 0) {
            job->step++;
            args[5] = 110;
            if (args[3] != 0xFF) {
                display_indexed_task_message_without_extra_parameter_candidate(args[3], 0x3C);
            }
        }
        break;
    case 2:
        if (--args[5] == 0) {
            job->step++;
        }
        break;
    case 3:
        if (gRoomCamerasCurrent[0] == args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].v = 0;
        }
        Job_Clear(job);
        break;
    }
}

/* Once flag 0x20000000 is set, the job holds the camera it names, then shows its line for 140 frames. A player who is
   out ends it, and the camera goes back to normal.
   File 2 only. */
void Job_HoldCameraFlag29(Job *job) {
    s32 *args = job->args;

    if (D_47C8E8[gGame.playerNo].flags & 0x04000000) {
        job->step = 3;
    }
    job->unk3 = 3;
    switch (job->step) {
    case 0:
        if (D_0048AC10.flags[0] & 0x20000000) {
            job->step++;
            if (job->args[2] != 0xFF) {
                publish_selected_notification_ID_duration_and_active_record_candidate(args[2], 0xFFFF);
            }
            args[5] = 10;
        }
        break;
    case 1:
        if (--args[5] == 0) {
            job->step++;
            args[5] = 140;
            if (args[3] != 0xFF) {
                display_indexed_task_message_without_extra_parameter_candidate(args[3], 0x6E);
            }
        }
        break;
    case 2:
        if (--args[5] == 0) {
            job->step++;
        }
        break;
    case 3:
        if (gRoomCamerasCurrent[0] == args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].v = 0;
        }
        Job_Clear(job);
        break;
    }
}

/* Points the room's light the way a player faces, or against it; off, it gives the room's light back and ends.
   File 2 only. */
void Task_LightFollowPlayer(ActorF2 *task) {
    DrawObjFull *o = &gPlayers[D_3B31F4[0]];
    u8 way = D_3B31F5[0];
    s32 yaw;

    if (way == 0) {
        D_3134CD[0] = -1;
        RoomLight_SetCurrent(D_3B3203[D_3B31D3[0]].v);
        Task_Free(task);
        return;
    }
    switch (task->act[0]) {
    case 0:
        if (o != NULL) {
            yaw = o->rot[1];
            if (way == 1) {
                yaw = yaw + 0x7FFF + 1;
            }
            D_003060DC[0] = D_00719920[0];
            D_003060FC[0] = D_00719930[0];
            D_313460[0] = yaw;
            D_313304[0] = 0;
            D_313300[0] = 0;
            D_3132FC[0] = 0;
            D_31345C[0] = D_0024B0C4;
        }
        task->act[0]++;
    case 1:
        break;
    }
}

/* Mends door n of the room we are in and moves its switch to where the room's door bits say.
   File 2 only. */
void Door_MendAndMoveSwitch(u8 room, u8 n) {
    if (n < 16) {
        /* match: the bits in a variable; tested in place the two sides of the and change places. */
        u16 bits = D_00490218[room].bits;

        if (bits & (1 << n)) {
            if (room == gOptions.room) {
                D_0047972B[n].v = 0;
                D_00479736[n].v = 0;
                start_switch_anim_1d(n);
            }
        } else if (room == gOptions.room) {
            D_0047972B[n].v = 0;
            D_00479736[n].v = 0;
            start_switch_anim_c(n);
        }
    }
}

/* Starts five flares for an owner at a place: effect 0x15 at a place of kind 4, else 0x14.
   File 2 only. */
void Effect_StartFiveFlares(void *owner, FlarePlace *at) {
    s32 i;
    u16 id;
    FlareEffect *e;

    if (at != NULL) {
        id = at->kind == 4 ? 0x15 : 0x14;
        for (i = 0; i < 5; i++) {
            e = (FlareEffect *)Effect_AllocForId(id);
            if (e != NULL) {
                e->on = 1;
                e->type = 6;
                e->id = id;
                e->model = D_00363950;
                e->kind = 0x37;
                e->number = i;
                e->update = Effect_UpdateFallingFlare;
                e->draw = func_00341EB0;
                e->owner = owner;
                e->target = at;
                e->follow = e->mtx;
                e->flags = 0x8193;
                e->timer1 = 0xF;
                e->timer2 = 0x3C;
            }
        }
    }
}

/* Motion kind 0xA0: a character that is out of the game. Our own player is counted as out and the others are told; then
   its motion plays on with the head held.
   File 2 only. */
void Char_StepLeaveGame(ActorF2 *o) {
    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->unkBB8 |= 0x140;
        o->unkD14 = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        if (o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        if (is_locally_controlled_actor(o) == 1) {
            D_0048C007[0] = 1;
        }
        o->visible = 1;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef((DrawObjFull *)o, 0.0f, 0.0f, &D_00719060[o->kind + o->unkBB1 * 4]);
        Char_StartMotionRef((DrawObjFull *)o, o->unk1EC, 0.0f, &D_00719060[o->kind + o->unkBB1 * 4]);
        activate_actor_animation_track_banks(o);
        set_head_node_height_by_mode(o, 3);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        set_head_node_height_by_mode(o, 3);
        break;
    }
}
