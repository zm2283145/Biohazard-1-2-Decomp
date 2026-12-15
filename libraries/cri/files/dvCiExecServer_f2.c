// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > dvCiExecServer_f2.c */
/* CRI DVCI disc files: the server.
   From a matched decomp.me scratch (decomp.me/scratch/Uip4u). */
#define dvCiExecHndl dvci_update_handle_from_request_state
#define DVG_CI_MAX_OBJ 40

typedef int s32;
typedef char Sint8;
typedef signed int Sint32;

typedef struct { /* 0x48 bytes */
    Sint8 used;
    char pad1[0x47];
} DVG_CI_OBJ;

typedef DVG_CI_OBJ* DVG_CI;

extern s32 dvci_execserver_enter_flg;
extern DVG_CI_OBJ dvg_ci_obj[DVG_CI_MAX_OBJ];

s32 SVM_TestAndSet(s32*);
void dvCiExecHndl(DVG_CI);

/* Runs the step of every open file. Does nothing when it is already running. */
// src: DECOMPME Uip4u.c dvCiExecServer
void dvCiExecServer() {
    DVG_CI dvg_ci;
    Sint32 i;

    if (SVM_TestAndSet(&dvci_execserver_enter_flg) == 0) {
        return;
    }

    for (i = 0; i < DVG_CI_MAX_OBJ; i++) {
        dvg_ci = &dvg_ci_obj[i];

        if (dvg_ci->used == 1) {
            dvCiExecHndl(dvg_ci);
        }
    }

    dvci_execserver_enter_flg = 0;
}
