// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libgraph > func_001938B0_f2.c */
/* Sony's graphics library (libgraph): sending a picture to video memory.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/ntgui2eu/sdk/libdma/func_001938B0.c. */
#define D2_CHCR (*(volatile int *)0x1000A000)
#define D2_MADR (*(volatile int *)0x1000A010)
#define D2_QWC (*(volatile int *)0x1000A020)
#define CHCR_STR 0x100

extern char D_00221160[];

int scePrintf(const char *fmt, ...);

/* Sends the transfer packet that sceGsSetDefLoadImage made and then the picture itself down DMA channel 2 to the GS.
   Waits for the channel before each; -1, after a message, when it does not come free. */
// src: PES6 src/overlays/ntgui2eu/sdk/libdma/func_001938B0.c func_001938B0
int sceGsExecLoadImage(void *pkt, void *img) {
    unsigned int i = 0;

    while (D2_CHCR & CHCR_STR) {
        if (i++ > 0x1000000) {
            scePrintf(D_00221160 /* "sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n" */);
            return -1;
        }
    }

    D2_QWC = 6;
    if (((unsigned int)pkt & 0x70000000) == 0x70000000) {
        D2_MADR = ((unsigned int)pkt & 0x0FFFFFFF) | 0x80000000; /* scratchpad memory */
    } else {
        D2_MADR = (unsigned int)pkt & 0x0FFFFFFF;
    }
    D2_CHCR = 0x101;
    while (D2_CHCR & CHCR_STR) {
        if (i++ > 0x1000000) {
            scePrintf(D_00221160 /* "sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n" */);
            return -1;
        }
    }

    D2_QWC = (int)(*(long *)((char *)pkt + 0x50) & 0x7FFF); /* the packet's second GIF tag: its loop count */
    if (((unsigned int)img & 0x70000000) == 0x70000000) {
        D2_MADR = ((unsigned int)img & 0x0FFFFFFF) | 0x80000000;
    } else {
        D2_MADR = (unsigned int)img & 0x0FFFFFFF;
    }
    D2_CHCR = 0x101;
    return 0;
}
