// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00157780.gcc.c */
/* CRI's disc device (DVCI): its debug level; Sofdec: the memory start-up and the demultiplexer's error function.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c. */
#define D_0052BCB8 dvg_ci_dbg_out_lv
#define func_001578F8 dvCiSetOutputDebugLevel
#define func_00157948 sfd_ReportError
#define func_00157A10 SFMEM_Create
#define func_00157A18 sfmps_ErrFn

extern int D_0052BCB8;

int func_00157948(void *sfd, int err);

/* Sets how much debug text the disc device prints. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_001578F8
void func_001578F8(int level) {
    D_0052BCB8 = level;
}

/* Nothing to do: returns 0. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A10
int func_00157A10() {
    return 0;
}

/* Reports an error of the MPS demultiplexer as an error of the player. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A18
void func_00157A18(void *sfd, int err) {
    func_00157948(sfd, err);
}
