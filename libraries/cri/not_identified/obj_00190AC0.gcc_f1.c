// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_00190AC0.gcc_f1.c */
/* CRI Sofdec (SFVOM): the standby, start and stop steps, and getting a place to write.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190AC0.gcc.c. */
#define func_00180180 sfd_ReportError
#define func_00190BA8 SFVOM_Standby
#define func_00190BB0 SFVOM_Start
#define func_00190BB8 SFVOM_Stop
#define func_00190BE8 SFVOM_GetWrite

void func_00180180(int sfd, int err);

/* Nothing to do: returns 0. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BA8
int func_00190BA8() {
    return 0;
}

/* Nothing to do: returns 0. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BB0
int func_00190BB0() {
    return 0;
}

/* Nothing to do: returns 0. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BB8
int func_00190BB8() {
    return 0;
}

/* Not supported: reports error 0xFF000701. */
// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BE8
void func_00190BE8(int sfd) {
    func_00180180(sfd, 0xff000701);
}
