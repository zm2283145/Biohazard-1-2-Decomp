// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > obj_00190CA0.gcc_1.c */
/* NETHTTP.BIN: SSL-C's coding operations: the table of the reading ones.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190CA0.gcc.c. */

int op_finish();
int op_mark();
int op_label();
int op_undef();
int op_call();
int op_asn1_get();
int op_asn1_check();
int op_if();
int op_maths();
int op_load();

void *D_007184E8[16] = {
    (void *)op_finish, (void *)op_mark, (void *)op_label, (void *)op_undef, (void *)op_call, (void *)op_asn1_get,
    (void *)op_asn1_check, (void *)op_if, (void *)op_maths, (void *)op_load, (void *)op_undef, (void *)op_undef,
    (void *)op_undef, (void *)op_undef, (void *)op_undef, (void *)op_undef,
};

// src: DMC3 src/lib/cri/misc/obj_00190CA0.gcc.c func_00190CA8
void *OP_read_funcs(void) {
    return D_007184E8;
}
