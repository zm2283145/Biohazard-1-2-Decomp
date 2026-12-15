// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifcmd_0__sceSifSendCmd.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifcmd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define _data_table D_0023D498
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"
#define SIF_CMD_M_INTR 0x1
#define SIF_CMD_M_WBDC 0x4
#define SIF_CMD_PACKET_MIN 16
#define SIF_CMD_PACKET_MAX 112
#define SIF_DMA_PACKET 0x44

extern sceSifCmdState _data_table;

unsigned int isceSifSetDma(sceSifDmaData *transfers, int count);

// src: DW4 src/sony/libkernl/sifcmd.c _sceSifSendCmd
unsigned int _sceSifSendCmd(unsigned int cid, int mode, void *packet, int size, void *src,
                                   void *dest, int len)  {
    sceSifDmaData transfers[2];
    sceSifCmdHdr *hdr = packet;
    int count;

    if (size < SIF_CMD_PACKET_MIN || size > SIF_CMD_PACKET_MAX) {
        return 0;
    }
    count = 0;
    if (len > 0) {
        hdr->dsize = len;
        transfers[0].data = (unsigned int)src;
        transfers[0].addr = (unsigned int)dest;
        hdr->dest = (unsigned int)dest;
        transfers[0].size = len;
        transfers[0].mode = 0;
        count = 1;
        if (mode & SIF_CMD_M_WBDC) {
            sceSifWriteBackDCache(src, len);
        }
    } else {
        hdr->dsize = 0;
        hdr->dest = 0;
    }
    transfers[count].data = (unsigned int)packet;
    transfers[count].addr = (unsigned int)_data_table.iopbuf;
    transfers[count].size = size;
    hdr->cid = cid;
    hdr->psize = size;
    transfers[count].mode = SIF_DMA_PACKET;
    sceSifWriteBackDCache(packet, size);
    count++;
    if (mode & SIF_CMD_M_INTR) {
        return isceSifSetDma(transfers, count);
    }
    return sceSifSetDma(transfers, count);
}

void sceSifWriteBackDCache(void *ptr, int size);
