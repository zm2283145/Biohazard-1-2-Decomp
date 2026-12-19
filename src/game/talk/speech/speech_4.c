/* BOTH GAMES | game > talk > speech > speech_4.c */
/* GAME.BIN: small functions of the actors and the text bank. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"

typedef struct {
    s32 v[7];
} TextBankParams;

s32 *draw_text_bank_entries(TextBankParams *p, s32 f);
void apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(s32 mode, s32 n);

/* Queues an entry of the text bank with its lines 0x16 apart, then applies its extra commands.
   Both games. */
void adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    TextBankParams p;

    p.v[5] = 0x18;
    p.v[2] = c;
    p.v[3] = d;
    p.v[4] = e;
    p.v[6] = 0x16;
    p.v[0] = a;
    p.v[1] = b;
    draw_text_bank_entries(&p, f);
    apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(a, b);
}
