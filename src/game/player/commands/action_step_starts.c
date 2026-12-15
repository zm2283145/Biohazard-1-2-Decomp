/* BOTH GAMES | game > player > commands > action_step_starts.c */
/* GAME.BIN: the starts of single action steps, status and zone helpers, the button-mash control of action 5 and
   functions that only pass their arguments on. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
extern u8 D_0048C01D[];
extern u8 D_0048C00E[];
extern u8 D_0048C00C[];
extern u8 D_0048C00D[];
void func_006AB4E0(s32 a);

/* Clears D_0048C00C, D_0048C00D, D_0048C00E and D_0048C01D and loads the map display's files for the files screen
   again. */
void clear_control_gates_and_tail_cleanup_candidate(void) {
    D_0048C01D[0] = 0;
    D_0048C00E[0] = 0;
    D_0048C00C[0] = 0;
    D_0048C00D[0] = 0;
    func_006AB4E0(0);
}
