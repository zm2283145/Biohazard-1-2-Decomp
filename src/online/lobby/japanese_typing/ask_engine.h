#ifndef ASK_ENGINE_H
#define ASK_ENGINE_H

#include "common.h"

/* ACCESS's ASK kana-to-kanji conversion engine (libraries/access/ask_kana_kanji), as the on-screen keyboard calls it.
   The engine keeps a cursor over the candidates of the clause being converted; the numbers in the names are the
   engine's own order. The two buffers most calls take are the clause (text in, text out) and the text after it. The
   result is the engine's value for the candidate (0 when the candidates have come round to the first), or the number
   of candidates. The library's own C (imed.c) declares these with int parameters and no result, so the two that give
   no result are declared without a parameter list here. */
s32 apiask_19_Henkan(void *kana, void *clause, void *clauseAfter);
s32 apiask_20_PrevKouho(void *clause, void *clauseAfter);
s32 apiask_21_NextKouho(void *clause, void *clauseAfter);
s32 apiask_33_LongerKouho(void *clause, void *clauseAfter);
s32 apiask_34_ShorterKouho(void *clause, void *clauseAfter);
s32 apiask_25_FirstKakutei(s32 value, void *settled, void *clause, void *clauseAfter, void *outCount);
s32 apiask_35_PrevBunsetu(void *clause, void *clauseAfter);
s32 apiask_36_NextBunsetu(void *clause, void *clauseAfter);
void apiask_37_FirstHenkanToKata();  /* (clause, clauseAfter) */
void apiask_38_FirstHenkanToHira();  /* (clause, clauseAfter) */

#endif
