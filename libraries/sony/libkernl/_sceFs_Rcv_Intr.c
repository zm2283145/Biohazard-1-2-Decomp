// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > _sceFs_Rcv_Intr.c */
/* From Sly 2's decomp (Komasia/sly2-decomp, used with the author's permission): src/lib/_sceFs_Rcv_Intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_002C49F8 _sceFs_q
#define D_002C4A78 ee_retbuf_sel
#define D_002C4A80 _fs_rcv_bufdbl
#define D_0044B300 _rcv_data_cmd
#define func_00234A50 iSignalSema

void * func_0023320C__as_memcpy(void *, const void *, unsigned int) __asm__("memcpy");
typedef struct { char b[0x440]; } FsPkt;
typedef struct { int sema; int cmd; void *dst; int size; } RcvHdr;
typedef struct { char c[4]; } W;
typedef struct { int n1; int n2; char *dst1; char *dst2; char buf1[0x40]; char buf2[0x40]; } RdTail;
typedef struct { char b[0x144]; } Dirent;
typedef struct { int b[0x10]; } Stat;
typedef struct { int x0, x4, x8, idx; } SifCmdHdr;
extern int D_002C4A80;
extern int D_002C4A78;
extern volatile int D_002C49F8[32];
extern FsPkt D_0044B300[];
void *func_0023320C__as_memcpy(void *, const void *, unsigned int);
int func_00234A50(int);

// src: SLY2 src/lib/_sceFs_Rcv_Intr.c _sceFs_Rcv_Intr
void _sceFs_Rcv_Intr(SifCmdHdr *cmd, void *userData) {
    RcvHdr h;
    struct DP { void *dst; unsigned int size; } d;
    char *dst, *udst;
    char *p;
    RdTail *rd;
    int i, v;
    /* match: variables pinned to registers; no form without the pins has been shown to match. */
    register int idx asm("$5");
    unsigned int n;

    idx = 0;
    if (D_002C4A80)
        idx = cmd->idx;
    {
        register int stride asm("$3") = sizeof(FsPkt);
        int offset = idx * stride;
        D_002C4A78 = idx;
        {
            register FsPkt *base asm("$4") = D_0044B300;
            register unsigned int uncached asm("$5") = 0x20000000;
            p = (char *)(((unsigned int)base + offset) | uncached);
        }
    }
    *(W *)&h.sema = *(W *)(p + 0);
    *(W *)&h.cmd = *(W *)(p + 4);
    *(W *)&h.dst = *(W *)(p + 8);
    *(W *)&h.size = *(W *)(p + 12);
    if (h.sema >= 0)
        func_0023320C__as_memcpy(h.dst, p + 0x10, h.size);
    switch (h.cmd) {
    case 2:
        rd = (RdTail *)(p + 0x14);
        if (rd->n1 > 0) {
            dst = rd->dst1;
            udst = (char *)((unsigned int)dst | 0x20000000);
            for (i = 0; i < rd->n1; i++)
                dst[i] = udst[i] = rd->buf1[i];
        }
        if (rd->n2 > 0) {
            dst = rd->dst2;
            udst = (char *)((unsigned int)dst | 0x20000000);
            for (i = 0; i < rd->n2; i++)
                dst[i] = udst[i] = rd->buf2[i];
        }
        break;
    case 11:
        if (*(int *)h.dst > 0) {
            *(W *)&d.dst = *(W *)(p + 0x14);
            *(Dirent *)d.dst = *(Dirent *)(p + 0x18);
        }
        break;
    case 12:
        *(W *)&d.dst = *(W *)(p + 0x14);
        *(Stat *)d.dst = *(Stat *)(p + 0x18);
        break;
    case 23:
    case 25:
    case 26:
        *(W *)&d.dst = *(W *)(p + 0x14);
        *(W *)&d.size = *(W *)(p + 0x18);
        n = d.size;
        if (n > 0x400)
        {
            d.size = 0x400;
            n = 0x400;
        }
        func_0023320C__as_memcpy(d.dst, p + 0x1C, n);
        break;
    }
    if (h.sema < 0) {
        {
            register int released asm("$2") = -h.sema;
            h.sema = released;
            v = released;
        }
        for (i = 0; i < 32; i++) {
            if (D_002C49F8[i] == v) {
                D_002C49F8[i] = -1;
                break;
            }
        }
        return;
    }
    func_00234A50(h.sema);
}
