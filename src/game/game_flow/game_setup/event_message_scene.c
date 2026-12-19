/* BOTH GAMES | game > game flow > game setup > event_message_scene.c */
/* The characters that a message played in a room change stages, and the node lookup for its entities. */

#include "common.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "ver.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "vu0.h"
#include "room.h"
#include "message.h"
#include "src/game/game_flow/game_setup/event_messages.h"

extern DrawObjFull *D_00360100[];
extern DrawObjFull *gNpcList;
void Char_LinkFace(DrawObjFull *o);
void reset_player_frame_and_step(DrawObjFull *o);

extern u8 D_0036010C[];         /* the staged entities (0x8C bytes each) */

/* Links the faces and runs the frame step of the 8 actors of the player actor table (D_00360100) that are in use and
   of the NPCs in use; the argument is not used.
   Both games. */
void MsgPlay_UpdateActors(u8 unused) {
    s32 i;
    DrawObjFull *p;

    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p++) {
            if (p->active != 0) {
                Char_LinkFace(p);
                reset_player_frame_and_step(p);
            }
        }
    }
    for (p = gNpcList; p != NULL; p = p->next) {
        if (p->active != 0) {
            Char_LinkFace(p);
            reset_player_frame_and_step(p);
        }
    }
}

/* Returns model node `node` of entity `idx`: with `flag` set, from the model of the thing in the pool of 0x11A0 byte
   things (gMsgWork.things), otherwise from the model of the 0x8C byte entry in D_0036010C.
   Both games. */
void *MsgPlay_GetModelNode(s32 idx, s32 node, s32 flag) {
    if (flag) {
        idx = idx * 0x11A0;
        return *(void **)(*(s32 *)(((s32 *)D_00360104)[0] + idx + 0x70) + node * 4);
    }
    return *(void **)(*(s32 *)(*(s32 *)(D_0036010C + idx * 140) + 0x34) + node * 4 + 0x820);
}

