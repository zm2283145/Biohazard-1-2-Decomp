/* BOTH GAMES | game > effects > pool > pool_3.c */
/* The pool of effects: freeing a part, and running the effects of both lists. */

#include "common.h"
#include "gamedecl.h"

void cScriptBase_sm_printf(const char *fmt, ...);
extern char D_0070B570[];   /* the warning */
void func_006206F0(u8 list);

/* Frees an effect part and counts the free ones; prints a warning when there are more than 256. */
void func_00620670(s8 *part) {
    if (part != NULL && *part != 0) {
        *part = 0;
        D_0023BDBC++;
        if (D_0023BDBC > 0x100) {
            cScriptBase_sm_printf(D_0070B570);
        }
    }
}

/* Runs the updates of the effects in lists 0 and 1. The name is a sound function's whose two calls have the same shape;
   it does not fit what the code does. */
void CpSnd_pause_on(void) {
    func_006206F0(0);
    func_006206F0(1);
}
