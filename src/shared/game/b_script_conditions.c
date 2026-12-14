/* GAME.BIN: script condition ops that test a bit bank */

#include "common.h"
#include "script.h"

extern u32 D_0048AC10[];
extern u32 D_0048ACD0[];

void Script_SkipFalseIf(void);

/* Script condition: skips the following block unless a bit of the flag bank is set (or clear, if negated); returns
   2 when it skips. */
s32 script_op_condition_flag_bank_4b9a80(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[(u8)D_0048BE70.cur]++;
    if (v != 0) {
        if (((1 << (n & 0x1F)) & D_0048AC10[n >> 5]) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((1 << (n & 0x1F)) & D_0048AC10[n >> 5]) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block unless a bit of the flag bank is set (or clear, if negated); returns
   2 when it skips. */
s32 script_op_condition_byte_index_flag_bank(u32 *args) {
    u8 n = args[0];
    u8 v = args[1];
    s32 k;
    u32 *w;

    D_0048BE70.unk78[(u8)D_0048BE70.cur]++;
    if (v != 0) {
        k = n;
        w = (u32 *)((u8 *)D_0048ACD0 + (k >> 5) * 4);
        if ((*w & (1 << (k & 0x1F))) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        k = n;
        w = (u32 *)((u8 *)D_0048ACD0 + (k >> 5) * 4);
        if (*w & (1 << (k & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}
