/* FILE 2 ONLY | game > player > player_become_zombie_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Takes a player out of play: releases its room ownership and held grid object, then starts its down action
   (dropping its held items), and announces the state when the player is local. */

#include "player_become_zombie_decls.h"

/* A player's virus gauge is full: the character dies and is out of play (its gauge set to the maximum). Runs from the
   item screen, the map and the online messages when that happens.
   Steps: for another machine's player, it leaves its room, drops its item claims and lets go of any push box or floor
   grid it held. Then (once: status bit 4, "out of play", stops it running again) it is set down, drops what it holds
   and starts dying (what others see it doing: 0xA0, "dying"): the dead action at its first step, step 0, when it was
   free to fall at once (in our room with flag 0x100, or elsewhere in a normal action 1 step), else the dead action's
   step 8 with status bit 0x1000 (what that bit is for is not known yet). This machine's own player tells the others.
   What the player sees: the character collapses and dies; that player is out.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Player_BecomeZombie(DrawObjFull *o) {
    u8 area;

    if (is_locally_controlled_actor(o) == 0) {
        announce_player_left_room(o->kind);
        ItemSlot_ClearReservations(o->kind);
        if (o->motionKind == 8) {
            s32 held = o->unkCB0;
            if (held != 0) {
                u8 me = gGamePlayerNo[0];
                u8 *slot = VER_LABEL(D_00477A80[me], &D_47C9F0[me].v);
                if ((u8)held == *slot) {
                    *slot = 0;
                }
                VER_LABEL(Grid_ResetRequest, Grid_ResetPush)(o->unkCB0);
                o->unkCB0 = 0;
                o->status &= ~VER(0x4000000, 0x20000000);
            }
        }
        if (o->status & VER(0x4000, 0x1000000)) {
            o->status &= ~VER(0x4000, 0x1000000);
            o->unkCB0 = 0;
            if (o->room == gOptions.room) {
                if (VER_LABEL(Grid_FindUnder, Grid_FindOccupantUnder)(&area, o->pos) != 0) {
#ifdef VERSION_F2
                    func_0068AA90(area, o->kind);
#else
                    Grid_DecrementCount(area);
#endif
                }
            }
        }
    }
    if (!(o->status & VER(4, 0x200))) {
        o->status &= ~VER(0x18, 8);
        VER_LABEL(Char_Recover, restore_actor_by_mode)(o, 5);
        o->status &= ~VER(0x80, 0x20);
        o->status |= VER(0x40000020, 0x10040);
        o->status |= VER(4, 0x200);
        o->virus = gVirusMax[o->character];
        if (is_locally_controlled_actor(o) == 0) {
            Char_DropHeldItems(o, 1);
        }
        if (o->room == gOptions.room) {
            if (o->flags & 0x100) {
                Char_DropHeldItems(o, 0); /* drop what it holds */
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
            } else {
                o->status |= VER(0x1000, 0x400000);
                Char_DropHeldItems(o, 0); /* drop what it holds */
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->status |= VER(0x1000, 0x400000);
            }
        } else {
            switch (o->act[0]) {
            case 1:
                switch (o->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 21:
                    Char_DropHeldItems(o, 0); /* drop what it holds */
                    o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
                    break;
                default:
                    o->status |= VER(0x1000, 0x400000);
                    Char_DropHeldItems(o, 0); /* drop what it holds */
                    o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                    o->act[0] = 4;
                    o->act[1] = 8;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
                    o->status |= VER(0x1000, 0x400000);
                    break;
                }
                break;
            case 4:
                break;
            default:
                o->status |= VER(0x1000, 0x400000);
                Char_DropHeldItems(o, 0); /* drop what it holds */
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->status |= VER(0x1000, 0x400000);
                break;
            }
        }
        if (is_locally_controlled_actor(o) == 1) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
            Char_SendOwnState(o, 1);
            Char_SendOwnState(o, 7);
        }
    }
}
