/* FILE 2 ONLY | game > rooms > scenario_room_tasks_f2.c */
/* Room tasks of File 2: the camera offset of a room, the sounds of four rooms, and the step that sets an enemy set up
   for its next walk along its route (the twin of File 1's scenario_room_tasks_f1.c).

   In the game's order:
   - set_room_offset_from_camera puts the room at the offset its current camera needs;
   - advance_enemy_set_route sets an enemy set up for its next walk (it sits here because the original compiled it with
     another declaration of the door lookup than the route functions in enemy_set_routes_f2.c);
   - start_room_scenario_sound is a task that, in four rooms, hands the room's table to func_005AAE20 and ends. */

#include "common.h"
#include "enemy_set_routes_wide.h"
#include "enemy_set_routes_f2.h"
#include "actor_steps_f2.h"
#include "gamedecl.h"
#include "enemy.h"

/* A camera's entry in the room's camera table is 0x198 bytes; kinds 0 to 11 have an offset. */
#define ROOM_CAMERA_ENTRY_SIZE 0x198
#define ROOM_CAMERA_KINDS 12

f32 D_007177D0[24] = {
    0.0f, 0.0f,    2000.0f, 0.0f,    4000.0f, 0.0f,    1000.0f, 1500.0f, 3000.0f, 1500.0f, 5000.0f, 1500.0f,
    0.0f, 3000.0f, 2000.0f, 3000.0f, 4000.0f, 3000.0f, 6000.0f, 3000.0f, 1000.0f, 4500.0f, 3000.0f, 4500.0f,
};

u8 D_00750EE0[48] = {
    0, 2, 94, 0, 0, 128, 132, 195, 0, 3, 94, 0, 0, 0, 160, 194, 0,   4, 94, 0, 0, 128, 137, 195,
    0, 5, 94, 0, 0, 0,   140, 195, 0, 6, 94, 0, 0, 0, 140, 195, 255, 0, 0,  0, 0, 0,   0,   0,
};

u8 D_00750F10[32] = {
    0, 0, 94, 0, 0, 0, 32, 196, 0, 1, 94, 0, 0, 0, 32, 196, 0, 2, 94, 0, 0, 0, 32, 196, 255, 0, 0, 0, 0, 0, 0, 0,
};

u8 D_00750F30[32] = {
    4, 0, 151, 1, 0, 0, 128, 63, 4, 3, 151, 1, 0, 0, 128, 63, 4, 4, 151, 1, 0, 0, 128, 63, 255, 0, 0, 0, 0, 0, 0, 0,
};

u8 D_00750F50[48] = {
    4, 0, 151, 1, 0, 0, 128, 63, 4,   1, 151, 1, 0, 0, 128, 63, 4, 2, 151, 1, 0, 0, 128, 63,
    4, 3, 151, 1, 0, 0, 128, 63, 255, 0, 0,   0, 0, 0, 0,   0,  0, 0, 0,   0, 0, 0, 0,   0,
};

/* Puts the room at the x and z offset its current camera needs, taken from a table by the camera's kind; a camera of

extern union {

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x4]; f32 v[1]; } f_D_007177D4;
} D_007177D0;
#undef D_007177D4
#define D_007177D4 (D_007177D0.f_D_007177D4.v)
    u8 _non_gp[16];
    struct { u8 _pad[0x194]; u8 v[1]; } f_D_3B3394;
} D_003AEF84;
#undef D_3B3394
#define D_3B3394 (D_003AEF84.f_D_3B3394.v)
   kind 12 or more has no entry, and the room goes back to offset 0.
   File 2 only. */
void set_room_offset_from_camera(void) {
    u32 k = *(u16 *)(D_3B3394 + gRoomCameras[3] * ROOM_CAMERA_ENTRY_SIZE);

    if (k < ROOM_CAMERA_KINDS) {
        D_00470090.offset[0] = D_007177D0[k * 2];
        D_00470090.offset[2] = D_007177D4[k * 2];
    } else {
        D_00470090.offset[0] = 0.0f;
        D_00470090.offset[2] = 0.0f;
    }
}

/* Sets an enemy set up for its next walk along its route, toward room `to`: steps the route cursor, picks the route
   points to walk to (the first, then a jittered end point), restarts its wait and tells the other players what it is
   about to do. The set does not change room here. Answers 0 when the route has no door to `to`.
   File 2 only. */
s32 advance_enemy_set_route(EnemySet *rec, EnemySetRouteWork *place, ROUTE_TARGET_TYPE to, s8 *seq) {
    u8 edge;
    f32 pos[3];
    s8 from;
    s8 a;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec->room, to, (s8 *)&edge) < 0) {
        return 0;
    }
    advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(rec, seq);
    a = seq[rec->routeNode + 1];
    from = rec->room;
    if (a < 0) {
        a = seq[0];
    }
    place->endPoint = Enemy_PickRoutePoint(pos, to, from);
    if (place->endPoint >= 0) {
        place->nearestPoint = Route_FindNearestLinkPoint(pos, to, a, from);
        place->endPoint = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(
            pos, to, a, from, (s8)place->nearestPoint);
    }
    seed_record_route_work_timer(rec, place);
    Npc_SendRouteArrivePacket(rec, (u8)to, edge, random_number(1) & 7);
    write_record40_and_optionally_send_type39_event_candidate(rec, rec->routeNode);
    return 1;
}

/* Task: in rooms 0x19, 0x1D, 0x1F and 0x20 hands that room's table to func_005AAE20, then frees its own task. What the
   table holds is a weak guess (a table of scenario sounds), so the name is weak.
   File 2 only. */
void start_room_scenario_sound(Thing *t) {
    switch (gOptions.room) {
    case 0x19:
        func_005AAE20(D_00750EE0);
        break;
    case 0x1D:
        func_005AAE20(D_00750F10);
        break;
    case 0x1F:
        func_005AAE20(D_00750F30);
        break;
    case 0x20:
        func_005AAE20(D_00750F50);
        break;
    }
    Task_Free(t);
}
