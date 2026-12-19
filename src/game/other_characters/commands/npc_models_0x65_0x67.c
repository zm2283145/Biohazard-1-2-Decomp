/* BOTH GAMES | game > other characters > commands > npc_models_0x65_0x67.c */
/* Two people no one plays, picked out by their NPC model number (player_8.c gives each model its update function):
   model 0x67 (Npc67_) and model 0x65 (Npc65_). Who they are is not known. Each is run by an update function that
   switches on the NPC's state (n->state) and then runs the common updates:
     0 Init (here)                  4 Dead: the NPC died (does nothing)
     1 Start: shows the NPC         5 RestoreSavedPose
     2 UpdateNormal: runs its room script while it lives (Npc67_RunRoomScript, Npc65_RunScenarioScript)
     3 Hurt: looks for a change of command   6 EndRoute      7 RetrySequence
   Both games share the functions here; the rest of the two NPCs' code is in npc_models_0x65_0x67_f1.c and
   npc_models_0x65_0x67_f2.c, because File 1 and File 2 lay out the NPC differently. Npc67_AdvancePhase (the step
   counter of the room script) is in npc_model_0x67_phase.c: it was built with another compiler. Npc67's room script,
   when the NPC is in room 0x16: wait for event flag 0x79, walk to a fixed spot, set event flag 0x7A, then stand. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "game.h"
#include "thing.h"
#include "job.h"
#include "camera.h"
#include "zone.h"
#include "vu0.h"
#include "gamedecl.h"

void EvFlag_PutAsOurs(s32 id, s32 on);
void Npc67_AdvancePhase(Npc *n);
void Npc67_SaveToRecord(); /* match: declared without arguments, as the original's caller saw it */

/* The NPCs' records, D_003614F0 (0x78 bytes each); only the members read here are named. */
typedef struct {
    u8 unk0;
    s8 room;                /* 0x01 */
    u8 unk2[6];
    Vec3 pos;               /* 0x08 */
    s16 yaw;                /* 0x14 */
    u8 unk16[0x22 - 0x16];
    u16 flags;              /* 0x22 */
    u8 unk24[0x28 - 0x24];
    s32 phase;              /* 0x28: n->phase */
    u8 unk2C[0x78 - 0x2C];
} NpcRecord;

extern NpcRecord D_003614F0[];


/* State 0 of Npc67: flags the NPC's record, clears its script bytes, puts it in action 0, goes to state 1 and,
   unless its status says otherwise, shows it.
   Both games. */
void Npc67_Init(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    r->flags |= 9;
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
    if (!(n->status & VER(0x80000, 0x8000000))) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1;
    }
}

/* State 0 of Npc65: flags the NPC's record, clears its script bytes, puts it in action 0 and goes to state 1.
   Both games. */
void Npc65_Init(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    r->flags |= 9;
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
}

/* Phase 2 of Npc67's room script: when its scripted action has ended (scriptKind is 0) it sets event flag 0x7A, goes
   on to the next phase and saves where it stands.
   Both games. */
void Npc67_FinishRoomScript(Npc *n) {
    if (n->scriptKind == 0) {
        EvFlag_PutAsOurs(0x7A, 1);
        Npc67_AdvancePhase(n);
        Npc67_SaveToRecord();
    }
}

/* Saves the NPC's position, heading, room and phase in its record.
   Both games. */
void Npc67_SaveToRecord(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    r->pos = *(Vec3 *)n->pos;
    r->yaw = n->unk92;
    r->room = n->room;
    r->phase = n->phase;
}
