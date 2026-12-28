// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > not identified > obj_001804F0.gcc.c */
/* CRI Sofdec: the memory part (SFMEM) and the start-up of the demultiplexer part (SFMPS).
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001804F0.gcc.c. */
#define D_0053F078 sfmps_short_writes
#define D_006410A0 sfmps_libwork
#define func_0016C9E8 MPS_Init
#define func_00180180 sfd_ReportError
#define func_00180518 SFMEM_AddRead
#define func_00180640 SFMPS_Init

extern int D_0053F078;
extern char D_006410A0[];      /* the work area of 8 MPS handles */

int func_0016C9E8(int nhn, void *work);
int func_00180180(void *sfd, int err);
int scePad2GetSide() __asm__("sfmps_ChkFatal");

/* Not supported: reports error 0xFF000501. */
// src: DMC3 src/lib/cri/misc/obj_001804F0.gcc.c func_00180518
int func_00180518(void *sfd) {
    return func_00180180(sfd, 0xff000501);
}

/* Starts the MPS library with 8 handles; stops for good if sfmps_ChkFatal finds a fault. */
// src: DMC3 src/lib/cri/misc/obj_001804F0.gcc.c func_00180640
int func_00180640() {
    int err;

    if (scePad2GetSide() != 0) {
        for (;;) {
        }
    }
    err = func_0016C9E8(8, D_006410A0);
    if (err != 0) {
        return func_00180180(0, 0xff000d01);
    }
    D_0053F078 = 0;
    return err;
}

/* No fault to find: returns 0. */
// src: DMC3 src/lib/cri/misc/obj_001804F0.gcc.c scePad2GetSide
int scePad2GetSide() {
    return 0;
}

#ifdef VERSION_F2
unsigned int __tbl_sfmps_short_writes_f2_0[2] __asm__("sfmps_short_writes") __attribute__((section(".data.sfmps_short_writes"))) = {
    0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl_sfmps_short_writes_f1_0[2] __asm__("sfmps_short_writes") __attribute__((section(".data.sfmps_short_writes"))) = {
    0x00000000U, 0x00000000U,
};
#endif
