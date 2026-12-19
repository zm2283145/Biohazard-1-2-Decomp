// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > player_15.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "enemy.h"
#include "scene.h"

extern u32 D_0023BE14;          /* players */
extern DrawObjFull gPlayers[];
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void);
void reset_active_actor_progression_and_temporary_modifiers_from_runtime_category_table_candidate(DrawObjFull *obj);
void bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree(u8 *j);

#ifdef VERSION_F2
void func_0063F970(DrawObjFull *obj);
#endif

typedef struct {
    u8 unk0[0x14];
} AnimEntry;

extern DrawObjFull *gNpcList;     /* enemies in use */
extern u8 D_0048AEA3[];
extern s8 D_003B9490[][0x824];      /* what each enemy holds */
extern AnimEntry D_00355A40[];      /* (SUBMAIN.BIN) */

s8 func_005902F0(f32 *pos, s8 range);
void Character_QueueHeldItemParts(s8 *held, void *tbl, void *obj);

/* A job: step 0 sets its matrix (0x30) to identity and goes on as step 1, bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree; step
   2 idles.
   Both games. */
void initialize_category_ten_work_matrix_then_service_state_one_model_update(u8 *j) {
    switch (j[4]) {
    case 0:
        j[4]++;
        flmatInit((f32 *)(j + 0x30));
    case 1:
        bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree(j);
        break;
    case 2:
        break;
    }
}

/* Both games. */
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void) {
    u32 i;

    for (i = 0; i < D_0023BE14; i++) {
#ifdef VERSION_F2
        func_0063F970(&gPlayers[i]);
#else
        reset_active_actor_progression_and_temporary_modifiers_from_runtime_category_table_candidate(&gPlayers[i]);
#endif
    }
}

/* Draws each visible auxiliary actor that is within range, with its held object, and marks the others as not
   drawn.
   Both games. */
void draw_visible_auxiliary_actor_callbacks(void) {
    DrawObjFull *o;
    s8 *held;

    for (o = gNpcList; o != NULL; o = o->next) {
        if (o->active != 0 && o->visible != 0 && func_005902F0(o->pos, 1) == 0 && D_0048AEA3[0] == 0) {
            o->draw(o);
            o->drawn = 1;
            if (o->held != 0xFF) {
                held = D_003B9490[o->held];
                if (held[0] != 0) {
                    Character_QueueHeldItemParts(held, &D_00355A40[o->npcModel], o);
                }
            }
        } else {
            o->drawn = 0;
        }
    }
}
