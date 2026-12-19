/* FILE 2 ONLY | engine > starting up > task_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/engine/starting_up/task.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "sce.h"
#include "task.h"

void D_00594220(Task *t);
s32 get_session_mode_byte(void);
void replace_resident_callback_slot(void (*fn)(Task *), s16 slot);
void request_overlays(s8 ovl, s8 ovl2);

/* Replaces the task in slot 4 and requests overlays 3 and 9.
   File 2 only. */
void func_001B7A10(void) {
    get_session_mode_byte();
    replace_resident_callback_slot(D_00594220, 4);
    request_overlays(3, 9);
}
