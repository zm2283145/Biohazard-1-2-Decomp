// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfdply.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdply.c. */
#define fn_12_39CA4 mwPlyGetInputSj
#define fn_12_3A36C MWSFD_IsEnableHndl
#define fn_8004F818 ADXF_GetFnameRangeEx
#include "cri/mwply_2.h"

extern int fn_8004F818(int partition, int file, char *filename, int *offset, int *length, int *end_position);
extern SJ *fn_12_39CA4(MwsPlayer *player);

void MWSFPLY_ReqStartAfs(MwsPlayer *player, int partition, int file);

/* mwPlyStartAfs */

char D_00220EA8[48] = "E1122638: mwPlyStartAfs: handle is invalid.";

char D_00220F00[40] = "E211151: ADXF_GetFnameRangeEx() faild.";

// src: FZERO src/rel/movie_module/mwsfdply.c fn_12_38E24
void mwPlyStartAfs(MwsPlayer *player, int partition, int file) {
    if (fn_12_3A36C(player) == 0) {
        MWSFSVM_Error(D_00220EA8 /* "E1122638: mwPlyStartAfs: handle is invalid." */);
        return;
    }
    player->interface->start_sj(player, fn_12_39CA4(player));
    MWSFPLY_ReqStartAfs(player, partition, file);
    player->start_requested = 1;
}

extern char D_00220F00[];
// src: FZERO src/rel/movie_module/mwsfdply.c mwsfply_RecordAfs
void MWSFPLY_ReqStartAfs(MwsPlayer *player, int partition, int file) {
    int length;
    int end_position;
    int offset;

    if (fn_8004F818(partition, file, player->filename, &offset, &length, &end_position) == 0) {
        player->file_offset = offset;
        player->file_length = length;
        player->file_end_position = end_position;
        player->start_requested = 1;
    } else {
        MWSFSVM_Error(D_00220F00 /* "E211151: ADXF_GetFnameRangeEx() faild." */);
    }
}
