// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > PS2RNA_Init_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/RKO0v): RKO0v.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define PS2RNA_InitIopSnd initialize_remote_PS2RNA_service_through_RPC_0c_candidate
#define ps2rna_sndcbf serialize_PS2RNA_group_control_deltas_into_DTX_command_block_candidate
#define PS2RNA_WORK_SIZE 0x8D0
#define NULL 0

typedef int s32;

typedef char Sint8;

typedef signed int Sint32;

typedef char Char8;

typedef void *ADXDTX;

typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
} ADXDTX_UNK;

void DTX_Init();

ADXDTX DTX_Create(Sint32, Sint32, Sint32, Sint32);

void DTX_SetRcvCbf(ADXDTX, void (*)(), void *);

void DTX_SetSndCbf(ADXDTX, void (*)(), void *);

void DTX_CallUrpc(Sint32, ADXDTX_UNK *, Sint32, Sint32, Sint32);

void SJRMT_Init();

void SJX_Init();

void scePrintf(const char *fmt, ...);

void *sceSifAllocIopHeap(unsigned int);

extern Char8 *volatile ps2rna_build;

extern Sint32 ps2rna_max_voice;

extern s32 ps2rna_psm_wksize;

extern void *ps2rna_psm_wk0;

extern Sint32 ps2rna_psm_wk;

extern Sint32 ps2rna_psm_max_voice;

extern Sint32 ps2rna_init_cnt;

extern Sint32 ps2rna_eewk;

extern void *ps2rna_iopwk0;

extern Sint32 ps2rna_iopwk;

extern ADXDTX ps2rna_dtx;

extern Sint32 ps2rna_wklen;

extern Sint8 ps2rna_ee_work[0x8D0];

void PS2RNA_InitIopSnd();

void ps2rna_rcvcbf();

void ps2rna_sndcbf();

void ps2rna_init_psj();

void *memset(void *dst, int value, unsigned int size);

extern char PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x[];

extern char D_0021F3F0[];

extern char D_0021F380[];

extern char D_0021F3C8[];

/* Starts the PS2 sound output once: the stream joint and data exchange layers, the work areas on both processors
   and the IOP's sound module. Without IOP memory or a channel it prints an error and hangs. */
// src: DECOMPME RKO0v.c PS2RNA_Init
void PS2RNA_Init()  {
    ADXDTX_UNK unk;

    *ps2rna_build; /* a read of the build text, kept by its volatile pointer */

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
                scePrintf(D_0021F380 /* "PS2RNA: E01112902: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init." */, PS2RNA_WORK_SIZE);
                while (1) {}
            }
        }

        scePrintf(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x /* "PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n" */, PS2RNA_WORK_SIZE, ps2rna_iopwk0);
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
                scePrintf(D_0021F3F0 /* "E02041101: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init." */, ps2rna_psm_wksize);
                while (1) {}
            }

            scePrintf(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x /* "PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n" */, ps2rna_psm_wksize, ps2rna_psm_wk0);
        }

        unk.unk0 = ps2rna_psm_max_voice;
        ps2rna_psm_wk = unk.unk4 = (Sint32) (ps2rna_psm_wk0 + 0x3F) & ~0x3F;
        unk.unk8 = ps2rna_psm_wksize;
        DTX_CallUrpc(10, &unk, 3, 0, 0);
    }

    ps2rna_init_cnt += 1;
}
