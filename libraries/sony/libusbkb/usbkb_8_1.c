// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_8_1.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/usbkb/usbkb_8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define D_0048AB18 semaid_rpc
#define D_004A4D80 D_00238E18
#define D_004F5820 cdUsbKeybd
#define D_004F5880 SDATA
#define D_004F58C0 RDATA

typedef struct { int f0; int f4; int f8; int mode; int f10; int f14; int f18; int f1c; unsigned short s20; unsigned short buf[4]; char pad2[2]; int wr; int rd; int count; } E223F80;

typedef struct { int count; E223F80* tbl; int f8; int fc; int f10; } G223F80;

extern G223F80 USBKB;

typedef struct { int f0; int f4; int f8; int mode; int f10; int f14; int f18; int f1c; unsigned short s20; unsigned short buf[4]; char pad2[2]; int wr; int rd; int count; } E223FF0;

typedef struct { unsigned int count; E223FF0* tbl; } G223FF0;

#if 0 /* merge_units */
#endif /* merge_units */
#define D_004F5780 (*(G223FF0*)&USBKB) /* merge_units: the donor's two views of USBKB */

extern int D_0048AB18;

extern unsigned char D_004F5880[];

extern char D_004F5820[];

extern char D_004F58C0[];

extern char D_004A4D80[];

extern void rpccall_end(void* p);

extern void WaitSema(int s);

extern int scePrintf(char* fmt, ...);

// src: SYPHON src/lib/usbkb/usbkb_8.c sceUsbKbClearRbuf
int sceUsbKbClearRbuf(unsigned int port)  {
    E223FF0* e;
    int r;
    if (D_0048AB18 == -1) return -1;
    if (port >= D_004F5780.count) return -11;
    D_004F5880[0] = port;
    WaitSema(D_0048AB18);
    r = sceSifCallRpc(D_004F5820, 6, 1, D_004F5880, 0x10, D_004F58C0, 0, rpccall_end, 0);
    if (r != 0) {
        scePrintf(D_004A4D80, r);
        return -2;
    }
    e = &D_004F5780.tbl[port];
    e->f10 = 0;
    e->f14 = 0;
    e->s20 = 0;
    e->wr = 0;
    e->rd = 0;
    e->count = 0;
    return 0;
}

#undef D_004F5780 /* merge_units */
