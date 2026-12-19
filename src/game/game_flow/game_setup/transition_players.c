/* BOTH GAMES | game > game flow > game setup > transition_players.c */
/* What the players and NPCs get while a room change is under way. */

#include "common.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "shot.h"
#include "savedtarget.h"
#include "motion.h"
#include "model.h"
#include "relation.h"
#include "room.h"

extern DrawObjFull *D_00360100[];
extern DrawObjFull *gNpcList;
void func_0064A530(DrawObjFull *o);
void Char_UpdateFace(DrawObjFull *o);
void Character_PoseSkeleton(DrawObjFull *o);

/* Runs Character_PoseSkeleton on each active one of the 8 pool players.
   Both games. */
void Players_RunTransition(void) {
    s32 i;
    DrawObjFull *p;

    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p++) {
            if (p->active != 0) {
                Character_PoseSkeleton(p);
            }
        }
    }
}

/* Finishes the head turn and the face of every visible player and NPC.
   Both games. */
void Players_FinishFaces(void) {
    s32 i;
    DrawObjFull *p;

    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p++) {
            if (p->active != 0 && p->visible != 0) {
                func_0064A530(p);
                Char_UpdateFace(p);
            }
        }
    }
    p = gNpcList;
    while (p != NULL) {
        if (p->active == 0 || p->visible == 0) {
            p = p->next;
        } else {
            func_0064A530(p);
            Char_UpdateFace(p);
            p = p->next;
        }
    }
}
