// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > not identified > obj_00149650.gcc.c */
/* CRI ADXRNA (the ADX renderer): the stream header information; SFA: start-up.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00149650.gcc.c. */
#define D_00525B38 sfa_init_cnt
#define func_00149678 ADXRNA_SetStmHdInfo
#define func_00149698 SFA_Init
#define func_0015E6C0 PS2RNA_SetStmHdInfo

extern int D_00525B38;         /* how often SFA was started */

int func_0015E6C0(void *rna, char *info);

/* An empty function in the original. */
// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_0012C628
void func_0012C628() {
}

/* Hands the stream's header information to the renderer; returns 0. */
// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_00149678
int func_00149678(void *rna, char *info) {
    func_0015E6C0(rna, info);
    return 0;
}

/* Counts one more user of SFA and returns the count. */
// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_00149698
int func_00149698() {
    return ++D_00525B38;
}

#ifdef VERSION_F2
unsigned int __tbl_sfa_init_cnt_f2_0[2] __asm__("sfa_init_cnt") __attribute__((section(".data.sfa_init_cnt"))) = {
    0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_sfa_init_cnt_f1_0[2] __asm__("sfa_init_cnt") __attribute__((section(".data.sfa_init_cnt"))) = {
    0x00000000U, 0x00000000U,
};
#endif
