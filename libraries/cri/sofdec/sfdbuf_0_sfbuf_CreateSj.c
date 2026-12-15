// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdbuf_0_sfbuf_CreateSj.c */
/* CRI Sofdec buffers (SFBUF): making a ring buffer's stream joint.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdbuf.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Makes the stream joint of a ring buffer, the last extra bytes of the memory being its copy of the start. 0 when there
   is no room or no joint. */
// src: DW4 src/cri/sfdbuf.c sfbuf_CreateSj
int sfbuf_CreateSj(SfdBufInf *inf, char *data, int size, int extra) {
    int len;
    SfdSj *sj;
    len = size - extra;
    inf->data = 0;
    inf->buf = data;
    inf->size = len;
    if (len <= 0) {
        return 0;
    }
    inf->xsize = extra;
    inf->p0 = 0;
    sj = SJRBF_Create(data, len, extra);
    inf->sj = sj;
    return (int)sj;
}
