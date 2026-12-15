/* BOTH GAMES | game > game flow > game setup > game_setup_5.c */
/* Starting a game, loading and releasing models, messages. */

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

extern DrawObjFull D_00476DD0[];
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 mode, s32 id, DrawObjFull *o);
extern DrawObjFull *D_00360100[];
extern DrawObjFull *D_0023BE04;
void Char_LinkFace(DrawObjFull *o);
void reset_player_frame_and_step(DrawObjFull *o);

/* The model node pointer of scene entity idx: from the scene pool D_00360104 (flag set) or from the model of the entity in D_0036010C
   (0x8C bytes each), node at 0x820 + node * 4. */
extern s32 D_00360104[];
extern u8 D_0036010C[];

/* Carries out our player's pending door request (GameState.unk37 is its mode, unk35 the door) and clears it. While a
   room is being set up the request is always door 0 with mode 1. */
void apply_pending_actor_bound_scene_transition_control_candidate(void) {
    DrawObjFull *p;

    if (D_0048BF60.unk2B != 0 && D_0048BF60.state != 4) {
        p = &D_00476DD0[D_0048BF60.unk1D];
        if (D_0048BF60.unk64 != 0) {
            D_0048BF60.unk35 = 0;
            D_0048BF60.unk37 = 1;
        }
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(D_0048BF60.unk37, D_0048BF60.unk35, p);
        D_0048BF60.unk37 = 0;
    }
}

/* Links the faces and runs the frame step of the eight actors at D_00360100 and of the NPCs in use. */
void update_active_transition_actors_in_fixed_and_linked_sets_candidate(void) {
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
    for (p = D_0023BE04; p != NULL; p = p->next) {
        if (p->active != 0) {
            Char_LinkFace(p);
            reset_player_frame_and_step(p);
        }
    }
}

void *get_scene_entity_model_node_candidate(s32 idx, s32 node, s32 flag) {
    if (flag) {
        idx = idx * 0x11A0;
        return *(void **)(*(s32 *)(D_00360104[0] + idx + 0x70) + node * 4);
    }
    return *(void **)(*(s32 *)(*(s32 *)(D_0036010C + idx * 140) + 0x34) + node * 4 + 0x820);
}
