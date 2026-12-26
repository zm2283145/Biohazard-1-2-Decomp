// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > talk > speech > talk_choice_conditions_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's check of whether a line of talk may be said now. */

#include "common.h"
#include "enums/actor_type.h"
#include "talk_choice_conditions_f2.h"

/* Joins the six conditions of a line of talk with and / or, and notes the line for its slot when it may be said: not
   one that is used up or was answered too often.
   Runs when Talk_Answer, Talk_AnswerOrStart, Talk_ScanIdleEntries and 1 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Talk_CheckEntryConditions(DrawObjFull *o, TalkConditions *c) {
    TalkRef *e;
    s32 i;
    s32 ok;
    s8 join;

    for (i = 0; i < 6; i++) {
        c->ok[i] = TalkCond_CheckF2(c->cond[i], o);
    }
    ok = c->ok[0];
    for (i = 0; i < 5; i++) {
        join = c->join[i];
        if (!join) {
            ok &= c->ok[i + 1];
        } else if (join > 0) {
            ok |= c->ok[i + 1];
        }
    }
    if (((ActorF2 *)o)->type == ACTOR_TYPE_PLAYER) {
        e = Talk_GetEntryF2(((ActorF2 *)o)->kind, c->text, 1);
    } else {
        e = Talk_GetEntryF2(8, c->text, 1);
    }
    if (e != NULL) {
        if (e->used != 0) {
            ok = 0;
        }
        if (read_selected_active_spk_metadata(o) <= e->limit) {
            ok = 0;
        }
    }
    if (c->unk3 == 1 && c->step >= 3) {
        ok = 0;
    }
    if (ok == 0) {
        D_0075FB84[c->slot] = 0;
    } else {
        D_0075FB84[c->slot] = c->text + 1;
    }
}
