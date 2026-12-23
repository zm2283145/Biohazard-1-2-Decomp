/* FILE 2 ONLY | online > game session > keeping players in step > online_f2.c */
/* Online, File 2 only: the licker's saved-pose check (Licker_CheckSavedPose, slot 0 of the per-type table), the
   reaction 0x2B step 0xB9 (Reaction2B_EnterStepB9) and the script command 0xE5, end if (Scr_EndIfF2). */

#include "common.h"
#include "actor_f2.h"
#include "thing.h"
#include "object.h"
#include "zonerec.h"
#include "vu0.h"

void Vec3_Sub(f32 *out, f32 *a, f32 *b);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 random_number(s32 n);

extern u8 D_00491291[];
extern s32 gScriptIfDepth[];

/* Reaction 0x2B: puts the character in step 0xB9 of action 1, saves where it starts, picks a random variant and
   sends its state to the other players.
   File 2 only. */
void Reaction2B_EnterStepB9(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xB9;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = (u16)random_number(1);
    serialize_actor_state_message_candidate((DrawObjFull *)t, 1);
}

/* Scr_EndIfF2: room script command end if.
   Script command 0xE5, end if: closes one level of the script's if nesting by lowering the depth counter. File 1
   raises it instead, which its skip tests tolerate.
   File 2 only. */
s32 Scr_EndIfF2(void) {
    gScriptIfDepth[D_00491291[0]] -= 1;
    return 0;
}
