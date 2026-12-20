#ifndef SCENARIO_CALLBACKS_H
#define SCENARIO_CALLBACKS_H

/* The room script gives a task number to resolve_scenario_callback_pointer.
   A linked task of type 5 calls the selected handler with its own work area. */
#include "common.h"

typedef void (*ScenarioTask)(void *task);

#ifdef VERSION_F1
#include "effect.h"
#include "object.h"
#include "scenario_room_tasks.h"

typedef struct ThingTask ThingTask;

void repeat_npc_sound(Obj250L *e);
void emit_random_sound_below_height(Obj250L *e);
void tick_position_sounds(DrawObjFull *o);
void update_periodic_sound_effect(Obj250L *p);
void update_z_crossing_sound_effect(Obj250L *p);
void Eff_PlaySoundCrossHeight(Obj250L *fxIn);
void Task_PlaySoundAtFollowedPart(ThingTask *task);

#else
#include "actor_steps_f2.h"

void func_006F7A10(void *task);
void func_006F7B90(void *task);
void func_006F7F80(void *task);
void Task_StartRoomSoundA(void *task);
void func_00713770(void *task);
void func_00713A40(void *task);
void func_006FD720(void *task);
void func_006FD9D0(void *task);
void Task_StartTableEffect(ActorF2 *a);
void Task_StartRoomSoundB(void *task);
void func_0070B170(void *task);
#endif

#endif
