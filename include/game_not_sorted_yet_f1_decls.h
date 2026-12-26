/* BOTH GAMES | include > game_not_sorted_yet_f1_decls.h */
#ifndef GAME_NOT_SORTED_YET_F1_DECLS_H
#define GAME_NOT_SORTED_YET_F1_DECLS_H

#include "common.h"
#include "scenario_room_tasks.h"

s8 flGetHierarchySI(const f32 *pos, s8 group);
/* One of the leech effects on a leech man: its effect id, the bone of the model it rides on and where on the bone. */
typedef struct {
    s16 id;
    s16 bone;
    f32 at[3];
} LeechPartRow;

extern LeechPartRow D_006D4D10[];
extern u16 gOptionsScenario[];
void Effect_RunOwnerParticleBursts(Obj250L *p);
void Effect_RunStepOrEndIfTargetGone(Obj250L *e);
extern f32 D_00239D5C;
extern f32 D_00476E08[];
void Shot_Create();
extern u32 gEventFlags[]; /* the event flags */
extern u8 D_006D6570[][4]; /* the codes */
extern Vec3 D_006D5380;
extern u32 gGlobalFlags[];
extern u8 D_3AEF84[];
extern u8 D_4778A4[];
void patch_selected_color_markup(s32 msg, s32 sel, s32 tags);
extern u8 D_006D4D00[]; /* pairs: resource id, variant */
void task_slide_door_slot_in_two_moves();
void *create_callback_task(void *owner, void *fn);
void func_00829640(f32 *out, void *ch);
extern Vec3 D_006D7D98;
extern PosPair D_007083E0;
extern PosPair D_00708400;
void Crow_StartAction();
void Actor_BuildRotationFromTurns();
extern u32 D_0048AC18[];

#endif
