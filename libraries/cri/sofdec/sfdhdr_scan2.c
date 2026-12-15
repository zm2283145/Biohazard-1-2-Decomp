// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdhdr_scan2.c */
/* CRI Sofdec headers (SFHDS): reading the movie's header.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdhdr.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"

void sfhds_SetHdrSeek(SfdPly *hn);
void sfhds_SetMvInf(SfdPly *hn);

/* Reads the movie's Sofdec header, the first one only, and hands its values on. Returns whether it was read. */
// src: DW4 src/cri/sfdhdr.c sfhdr_SetHdr
int sfhdr_SetHdr(SfdPly *hn, unsigned char *data, int size) {
    int len;
    SfdHdrInf *hdr;

    hdr = &hn->hdr;
    if (hdr->valid != 0) {
        return 0;
    }
    len = size > 2048 ? 2048 : size;
    MEM_Copy(hn->hdr.data, (char *)data, len);
    hdr->size = len;
    SFHDS_ProcessHdr(hdr);
    sfhds_SetMvInf(hn);
    sfhds_SetHdrSeek(hn);
    return 1;
}
