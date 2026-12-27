// cc: ee-gcc2.96 -O2 -G0 -g2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > PS2RNA_Init.c */
/* CRI PS2RNA (the sound output through the IOP): starting the library and choosing the output mode.
   From a matched decomp.me scratch (decomp.me/scratch/RKO0v). */

#define PS2RNA_InitIopSnd initialize_remote_PS2RNA_service_through_RPC_0c_candidate
#define ps2rna_sndcbf serialize_PS2RNA_group_control_deltas_into_DTX_command_block_candidate
#define PS2RNA_WORK_SIZE 0x8D0
#define NULL 0

typedef int s32;
typedef char Sint8;
typedef signed int Sint32;
typedef char Char8;
typedef void *ADXDTX;

/* What the IOP is told about its sample memory. */
typedef struct {
    Sint32 max_voice;
    Sint32 wk;
    Sint32 wksize;
} PsmPrm;

extern Sint32 ps2rna_max_voice;
char *ps2rna_psm_wk0 = 0;
Sint32 ps2rna_psm_max_voice = 0;
Sint32 ps2rna_init_cnt = 0;
char *ps2rna_iopwk0 = 0;
ADXDTX ps2rna_dtx = NULL;
Sint32 ps2rna_wklen = 0;
Sint8 ps2rna_ee_work[2256] = {0};
extern char PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x[];

void DTX_Init();
ADXDTX DTX_Create(Sint32, Sint32, Sint32, Sint32);
void DTX_SetRcvCbf(ADXDTX, void (*)(), void *);
void DTX_SetSndCbf(ADXDTX, void (*)(), void *);
void DTX_CallUrpc(Sint32, void *, Sint32, Sint32, Sint32);
void SJRMT_Init();
void SJX_Init();
void PS2RNA_InitIopSnd();
void ps2rna_init_psj();
void ps2rna_rcvcbf();
void ps2rna_sndcbf();
void *memset(void *, int, unsigned int);
void scePrintf(const char *fmt, ...);
void *sceSifAllocIopHeap(unsigned int);

#ifdef VERSION_F2
char D_00225D30[48] = "\nPS2RNA Ver 1.21 Build:Jul 28 2003 17:50:11\n";

Char8 * volatile ps2rna_build = (Char8 *volatile)D_00225D30;
#else
char D_0021F130[48] = "\nPS2RNA Ver 1.21 Build:Jul 28 2003 17:50:11\n";

Char8 * volatile ps2rna_build = (Char8 *volatile)D_0021F130;
#endif

s32 ps2rna_psm_wksize = 0;

Sint32 ps2rna_psm_wk = 0;

Sint32 ps2rna_eewk = 0;

Sint32 ps2rna_iopwk = 0;

char D_0021F380[72] = "PS2RNA: E01112902: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init.";

char D_0021F3C8[40] = "E0100302: PS2RNA_Init can't create DTX\n";

char D_0021F3F0[64] = "E02041101: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init.";

/* Starts the library on the first call: the stream joints, the transfer to the IOP and the IOP memory for the sound
   data. Stops for good when there is no memory. */
// src: DECOMPME RKO0v.c PS2RNA_Init
void PS2RNA_Init() {
    PsmPrm prm;

    *ps2rna_build;         /* keeps the version text in the program */

    if (ps2rna_init_cnt == 0) {
        SJRMT_Init();
        SJX_Init();
        DTX_Init();
        PS2RNA_InitIopSnd();
        ps2rna_init_psj();
        memset(ps2rna_ee_work, 0, sizeof(ps2rna_ee_work));
        ps2rna_wklen = 0x880;
        ps2rna_eewk = (Sint32) (ps2rna_ee_work + 0x40) & ~0x3F;

        if (ps2rna_iopwk0 == NULL) {
            ps2rna_iopwk0 = sceSifAllocIopHeap(PS2RNA_WORK_SIZE);

            if (ps2rna_iopwk0 == NULL) {
                /* "PS2RNA: E01112902: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init." */
                scePrintf(D_0021F380, PS2RNA_WORK_SIZE);
                while (1) {}
            }
        }

        /* "PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n" */
        scePrintf(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x, PS2RNA_WORK_SIZE, ps2rna_iopwk0);
        ps2rna_iopwk = (Sint32) (ps2rna_iopwk0 + 0x40) & ~0x3F;
        ps2rna_dtx = DTX_Create(1, ps2rna_eewk, ps2rna_iopwk, ps2rna_wklen);

        if (ps2rna_dtx == NULL) {
            scePrintf(D_0021F3C8 /* "E0100302: PS2RNA_Init can't create DTX\n" */);
            while (1) {}
        }

        DTX_SetRcvCbf(ps2rna_dtx, ps2rna_rcvcbf, NULL);
        DTX_SetSndCbf(ps2rna_dtx, ps2rna_sndcbf, NULL);

        if (ps2rna_psm_wk0 == NULL) {
            ps2rna_psm_max_voice = ps2rna_max_voice;
            ps2rna_psm_wksize = (ps2rna_max_voice * 1024) + 0x40;
            ps2rna_psm_wk0 = sceSifAllocIopHeap(ps2rna_psm_wksize);

            if (ps2rna_psm_wk0 == NULL) {
                /* "E02041101: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init." */
                scePrintf(D_0021F3F0, ps2rna_psm_wksize);
                while (1) {}
            }

            scePrintf(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x, ps2rna_psm_wksize, ps2rna_psm_wk0);
        }

        prm.max_voice = ps2rna_psm_max_voice;
        ps2rna_psm_wk = prm.wk = (Sint32) (ps2rna_psm_wk0 + 0x3F) & ~0x3F;
        prm.wksize = ps2rna_psm_wksize;
        DTX_CallUrpc(10, &prm, 3, 0, 0);
    }

    ps2rna_init_cnt += 1;
}

/* Tells the IOP the output mode. */
void PS2RNA_SendOutMode(int mode) {
    int buf = mode;

    DTX_CallUrpc(0xB, &buf, 1, 0, 0);
}
