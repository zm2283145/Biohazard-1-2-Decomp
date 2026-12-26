/* FILE 2 ONLY | game > rooms > scenario_callbacks_f2.c */
#include "common.h"
/* Room tasks for the scenarios with callback tables in GAME.BIN. */
#include "scenario_callbacks.h"

/* End of the Road */
ScenarioTask D_0074ECF0[4] = {
    func_006F7A10,
    func_006F7B90,
    func_006F7F80,
    Task_StartRoomSoundA,
};

/* Underbelly */
ScenarioTask D_00750ED0[3] = {
    (ScenarioTask)start_room_scenario_sound,
    func_00713770,
    func_00713A40,
};

/* Desperate Times */
ScenarioTask D_0074FDC0[4] = {
    func_006FD720,
    func_006FD9D0,
    (ScenarioTask)Task_StartTableEffect,
    Task_StartRoomSoundB,
};

/* Flashback */
ScenarioTask D_00750440[1] = {
    func_0070B170,
};
