// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_0_sfmpv_DecodeSomePic.c */
/* CRI Sofdec video: the decoding loop.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfmpv_GetActiveSize(SfdPly *player, int *size, int *code);
int sfmpv_DecodeOneUnit(SfdPly *player, int size, int code, int *more);

/* Decodes the video input unit by unit until there is nothing more to do now or a step fails. */
// src: DW4 src/cri/sfmpv.c sfmpv_DecodeSomePic
int sfmpv_DecodeSomePic(SfdPly *player) {
    int size;
    int code;
    int more;
    int status;
    do {
        status = sfmpv_GetActiveSize(player, &size, &code);
        if (status != 0) {
            break;
        }
        status = sfmpv_DecodeOneUnit(player, size, code, &more);
        if (status != 0) {
            break;
        }
    } while (more != 0);
    return status;
}
