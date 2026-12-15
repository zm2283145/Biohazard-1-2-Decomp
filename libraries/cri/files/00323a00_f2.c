// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > files > 00323a00_f2.c */
/* CRI HTCI host files: the server that runs the open files.
   From God Hand's decomp (god-hand-decomp, MIT): src/cod/00323a00.c. */

typedef struct HtCiFile {
    signed char used;       /* 0x00 */
    signed char cached;     /* 0x01 */
    signed char state;      /* 0x02 */
    char pad3[0x2D];
} HtCiFile;                 /* 0x30 bytes */

extern HtCiFile htg_ci_obj[13];
extern int htci_execserver_enter_flg;

int SVM_TestAndSet(int *flag);
void htCiExecHndl(HtCiFile *file);

/* Runs one step of every open file. Does nothing when it is called again while it runs. */
// src: GODHAND src/cod/00323a00.c htCiExecServer
void htCiExecServer(void) {
    HtCiFile *file;
    int i;

    if (SVM_TestAndSet(&htci_execserver_enter_flg) != 0) {
        file = htg_ci_obj;
        for (i = 0; i < 13; i++) {
            if (file->used == 1) {
                htCiExecHndl(file);
            }
            file++;
        }
        htci_execserver_enter_flg = 0;
    }
}
