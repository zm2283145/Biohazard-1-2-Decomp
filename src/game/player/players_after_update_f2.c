// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > players_after_update_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's players, after they have been updated. */

#include "common.h"
#include "enums/actor_type.h"
#include "players_after_update_f2.h"

/* After the players' update: what they hold, their zones, head look and face, and the numbers of the score of our own.
   Runs when Game_UpdateFrame and Room_FinishLoading call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Players_AfterUpdate(void) {
    DrawObjFull *p;
    f32 h;
    f32 d;
    u32 i;

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active == 0) {
            continue;
        }
        if (is_session_offline() == 1) {
            gGamePlayerNo[0] = p->kind;
        }
        p->flags &= ~0x80;
        if (p->status & 0x80000000) {
            update_held_item(p);
        }
        if (p->room != gOptionsRoom[0]) {
            continue;
        }
        Zone_CheckFloorSwitches(p);
        remap_actor_substate_after_surface_type_change_candidate(p);
        if (p->kind == gGamePlayerNo[0]) {
            Zone_Trigger(50.0f, p->pos, p, 1);
        }
        if (p->type == ACTOR_TYPE_PLAYER) {
            if (p->act[0] == 1 && !(p->status & 0x20)) {
                switch (p->motionKind) {
                case 0:
                    if (p->act[1] != 0) {
                        Char_ResetHeadLook(p, 1);
                    } else {
                        Char_UpdateHeadLook(p, 1);
                    }
                    break;
                case 1:
                case 3:
                    Char_UpdateHeadLook(p, 1);
                    break;
                case 2:
                    switch (p->motion) {
                    case 0x2011:
                    case 0x2014:
                        Char_ResetHeadLook(p);
                        break;
                    default:
                        Char_UpdateHeadLook(p, 1);
                        break;
                    }
                    break;
                default:
                    Char_ResetHeadLook(p);
                    break;
                }
            } else {
                Char_ResetHeadLook(p);
            }
        }
        Char_UpdateFace(p);
        if (is_locally_controlled_actor(p) == 1 && !(p->status & 0x200)) {
            d = flvecCalcLength(((ActorF2 *)p)->rootMove);
            if (!(d < 20.0f)) {
                d = 20.0f;
            }
            D_0038ADD0[0] += d;
            if (p->status & 1) {
                D_0038ADF4[0]++;
            } else if (p->status & 2) {
                D_0038ADF8[0]++;
            } else {
                h = (f32)p->hp / (f32)(p->maxHp >= p->hp ? p->maxHp : p->hp);
                if (h >= 0.75f) {
                    D_0038ADE8[0]++;
                } else if (h >= 0.5f) {
                    D_0038ADEC[0]++;
                } else if (h >= 0.25f) {
                    D_0038ADEC[0]++;
                } else {
                    D_0038ADF0[0]++;
                }
            }
        }
    }
    if (is_session_offline() == 1) {
        gGamePlayerNo[0] = 0;
    }
}
