/* BOTH GAMES | game > effects > pool > pool_free_part_and_update.c */
/* The pool of effects: freeing a part, and running the effects of both lists. */

#include "common.h"
#include "gamedecl.h"
#include "effect_pool.h"

void cScriptBase_sm_printf(const char *fmt, ...);
extern char D_0070B570[];   /* the warning */

char D_0070B570[32] = "Illegal Matrix Work!!";

/* Frees an effect part and counts the free ones; prints a warning when there are more than 256.
   Both games. */
void Effect_FreePart(s8 *part) {
    if (part != NULL && *part != 0) {
        *part = 0;
        D_0023BDBC++;
        if (D_0023BDBC > 0x100) {
            cScriptBase_sm_printf(D_0070B570);
        }
    }
}

/* Runs the updates of the effects in lists 0 and 1.
   Both games. */
void Effect_UpdateAll(void) {
    Effect_UpdateList(0);
    Effect_UpdateList(1);
}
