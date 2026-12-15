// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00190AC0.gcc_1_f1.c */
/* CRI Sofdec (SFVOM): adding written data.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190AC0.gcc.c. */
#define func_00180180 sfd_ReportError
#define func_00190BE8 SFVOM_AddWrite

void func_00180180(int sfd, int err);

/* Not supported: reports error 0xFF000701. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BE8
void func_00190BE8(int sfd) {
    func_00180180(sfd, 0xff000701);
}
