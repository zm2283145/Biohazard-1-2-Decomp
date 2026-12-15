// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_scan.c */
/* CRI Sofdec seeking (SFSEE): the size and the length of a movie played to the end.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfsee_GetInSjReadTot(SfdPly *hn);
int sfsee_UpdateEByteRate(SfdPly *hn);

/* Takes the movie's size and length from playing it to the end, when they are not known, and works out the byte rate
   again. */
// src: DW4 src/cri/sfdrec.c sfsee_ExecFinAnaly
void sfsee_ExecFinAnaly(SfdPly *hn) {
    SfdTimeRec *tot = &hn->tim.tot;
    SfdRecSub *seek = &hn->see.sub;
    SfdRec *record = hn->see.rec;
    int changed;
    int start;
    int total;

    if (SFCON_IsEndcodeSkip(hn) == 0) {
        changed = 0;
        if (record->default_value <= 0) {
            start = 0;
            if (seek->time != -3) {
                start = record->seekpos;
            }
            if (start >= 0) {
                total = sfsee_GetInSjReadTot(hn);
                if (total != -1) {
                    changed = 1;
                    record->default_value = start + total;
                }
            }
        }
        if (record->default_divisor <= 0 && tot->time > 0) {
            record->default_divisor = tot->time;
            changed = 1;
            record->default_scale = tot->unit;
        }
        if (changed) {
            sfsee_UpdateEByteRate(hn);
        }
    }
}
