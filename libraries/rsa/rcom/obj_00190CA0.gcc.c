// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > obj_00190CA0.gcc.c */
/* NETHTTP.BIN: SSL-C's coding operations: a step with nothing to do, and the table of all of them.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190CA0.gcc.c. */

int op_finish();
int op_mark();
int op_asn1_encode();
int op_call();
int op_asn1_get();
int op_asn1_check();
int op_if();
int op_maths();
int op_load();
int op_push_pop();
int op_undef();

int op_label();

void *D_007184A8[16] = {
    (void *)op_finish, (void *)op_mark, (void *)op_label, (void *)op_asn1_encode, (void *)op_call,
    (void *)op_asn1_get, (void *)op_asn1_check, (void *)op_if, (void *)op_maths, (void *)op_load, (void *)op_push_pop,
    (void *)op_undef, (void *)op_undef, (void *)op_undef, (void *)op_undef, (void *)op_undef,
};

// src: DMC3 src/lib/cri/misc/obj_00190CA0.gcc.c func_00190CA0
int op_label(void) {
    return 0;
}

// src: DMC3 src/lib/cri/misc/obj_00190CA0.gcc.c func_00190CA8
void *OP_all_funcs(void) {
    return D_007184A8;
}
