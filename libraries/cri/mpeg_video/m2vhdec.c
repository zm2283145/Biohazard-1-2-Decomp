// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vhdec.c */
/* CRI M2V movie decoder: values worked out from the stream's headers.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c. */
#include "cri/mpv.h"

/* How many frame centre offsets a picture display extension holds: 1, 2 or 3, by the picture's structure. */
// src: DW4 src/cri/m2vhdec.c calcNumberOfFrameCentreOffsets
void calcNumberOfFrameCentreOffsets(Mpeg2Ext *h) {
    if (h->progressive_sequence == 1 || h->picture_structure == 1 || h->picture_structure == 2) {
        h->number_of_frame_centre_offsets = 1;
    } else if (h->repeat_first_field == 1) {
        h->number_of_frame_centre_offsets = 3;
    } else {
        h->number_of_frame_centre_offsets = 2;
    }
}

/* Empty in this build. */
// src: DW4 src/cri/m2vhdec.c calcDarSar
void calcDarSar(Mpeg2Ext *h) {
}
