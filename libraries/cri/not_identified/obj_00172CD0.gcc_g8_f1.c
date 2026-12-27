// cc: ee-gcc2.96 -O2 -G8 -fdata-sections
/* FILE 1 ONLY | libraries > cri > not identified > obj_00172CD0.gcc_g8_f1.c */
/* CRI Sofdec player: how it keeps its frames in step.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sofdec/obj_00172CD0.gcc_g8.c. */
#define func_00172D50 mwPlyGetFrmSync
#define func_00172DA0 MWSFD_GetFrmSync
#define func_00175E88 MWSFD_IsEnableHndl
#define func_001798E8 MWSFSVM_Error

extern char D_002208A0[];      /* "E2010801: mwPlyGetFrmSync: handle is invalid." */

int func_00172DA0(int ply);
int func_00175E88(int ply);
void func_001798E8(char *msg);

char D_002208A0[48] = "E2010801: mwPlyGetFrmSync: handle is invalid.";

/* The player's frame sync mode; 0, after an error report, when the handle is not valid. */
// src: DMC3 src/lib/cri/sofdec/obj_00172CD0.gcc_g8.c func_00172D50
int func_00172D50(int ply) {
    if (func_00175E88(ply) == 0) {
        func_001798E8(D_002208A0);
        return 0;
    }
    return func_00172DA0(ply);
}
