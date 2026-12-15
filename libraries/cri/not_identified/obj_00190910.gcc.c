// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00190910.gcc.c */
/* CRI Sofdec user output (SFUO): getting a place to write.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190910.gcc.c. */
#define func_00180180 sfd_ReportError
#define func_00190950 SFUO_GetWrite

int func_00180180(void *sfd, int err);

/* Not supported: reports error 0xFF000601. */
// src: DMC3 src/lib/cri/misc/obj_00190910.gcc.c func_00190950
int func_00190950(void *sfd) {
    return func_00180180(sfd, 0xff000601);
}
