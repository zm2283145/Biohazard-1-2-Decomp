/* BOTH GAMES | game > combat > hit shapes > push_walls.c */
/* The wall that keeps the players behind the Queen Leech.

   The game has room for one such wall (gPushWalls) and uses it for one kind only, kind 0. The Queen Leech turns it on
   when it starts (set_push_wall) and off when it dies or leaves (clear_push_wall). While it is on, run_push_wall (once
   a frame, from the frame's update in actor_pushing.c) calls push_players_behind_wall, which moves any player with y
   below -870 whose z is past the point 200 units before the leech's z back to that point. The clear function at the end
   empties the table when a room is set up. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "hit_shapes.h"
#include "libc/string_3.h"

/* A wall the players cannot pass while it is on. */
typedef struct {
    u8 on;              /* 0x0: 1 while the wall is up */
    u8 kind;            /* 0x1: 0 is the only kind there is */
    u8 unk2[2];
    DrawObjFull *obj;   /* 0x4: the enemy it stands at (the Queen Leech) */
} PushWall;

void push_players_behind_wall(PushWall *wall);

/* match: declared as bytes; as an array of PushWall the store of `on` takes one more instruction */
extern u8 gPushWalls[0x40];
extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;          /* how many players and partners there are */

/* Turns on a wall of the given kind where actor *obj stands.
   Both games. */
void set_push_wall(s8 kind, DrawObjFull **obj) {
    PushWall *wall;

    switch (kind) {
    case 0:
        wall = (PushWall *)gPushWalls;
        wall->on = 1;
        wall->kind = kind;
        wall->obj = *obj;
        break;
    }
}

/* Turns the wall off when it is of the given kind.
   Both games. */
void clear_push_wall(s8 kind) {
    PushWall *wall;

    if ((wall = (PushWall *)gPushWalls)->on == 1 && wall->kind == kind) {
        wall->on = 0;
    }
}

/* Empties the table of walls (turns every wall off); run when a room is set up. Each game names its own copy
   differently (both are the same call), so the two are not shared.
   File 2 only. */
#ifdef VERSION_F2
void clear_push_walls(void) {
    memset(gPushWalls, 0, sizeof(gPushWalls));
}
#else
/* File 1's copy of the same call: turns every wall off.
   File 1 only. */
void clear_push_walls(void) {
    memset(gPushWalls, 0, sizeof(gPushWalls));
}
#endif

/* Holds the players back from the wall at actor wall->obj: a player with y below -870 is moved to 200 units before
   the actor's z when it has got past that point. Offline it holds back every player in the room the game is in, online
   only our own player; each one it moves is marked in unk10A9 (set to 1; what that byte is for is not known).
   Draft: the registers differ (the original keeps the address of the player's z for the store).
   Both games. */
#ifdef NON_MATCHING   /* registers; the original keeps &p->unk38[2] for the store */
void push_players_behind_wall(PushWall *wall) {
    DrawObjFull *o = wall->obj;
    DrawObjFull *p;
    u32 i;
    f32 z;
    u16 room;
    u32 n;

    if (is_session_offline() == 1) {
        room = gOptions.room;
        n = D_0023BE14;
        for (i = 0; i < n; i++) {
            p = &gPlayers[i];
            z = o->pos[2] - 200.0f;
            if (z < p->pos[2] && p->pos[1] < -870.0f && room == p->room) {
                p->pos[2] = z;
                p->unk10A9 = 1;
            }
        }
    } else {
        z = o->pos[2] - 200.0f;
        if (z < gPlayers[gGame.playerNo].pos[2] && gPlayers[gGame.playerNo].pos[1] < -870.0f) {
            gPlayers[gGame.playerNo].pos[2] = z;
            gPlayers[gGame.playerNo].unk10A9 = 1;
        }
    }
}
#endif

/* Runs the wall once a frame: keeps the players behind it while it is on.
   Both games. */
void run_push_wall(void) {
    PushWall *wall;

    if ((wall = (PushWall *)gPushWalls)->on != 0) {
        switch (wall->kind) {
        case 0:
            push_players_behind_wall(wall);
            break;
        }
    }
}
