// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdfrm.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdfrm.c. */
#define fn_12_2D470 SFD_GetSofdecHeader
#define fn_12_32EAC SFH_IsSfdHeader
#define fn_12_330E0 SFH_Destroy
#define fn_12_3310C SFH_Create
#define mwsffrm_AnalyMaxFrmNum mwsffrm_AnalyTotalFrm
#include "cri/mwply_2.h"

typedef struct SFHHandle SFHHandle;

extern int fn_12_2D470(SfdHandle *sfd, void **data, u32 *size);
extern SFHHandle *fn_12_3310C(const void *data, u32 size);
extern void fn_12_330E0(SFHHandle *header);
extern int fn_12_32EAC(SFHHandle *header, int *result);

int mwsffrm_AnalyMaxFrmNum(SFHHandle *header);

// src: FZERO src/rel/movie_module/mwsfdfrm.c fn_12_3379C
int mwPlyGetTotalFrmNum(MwsPlayer *player) {
    u32 size;
    void *data;
    int is_header;
    int result;
    SFHHandle *header;

    if (fn_12_2D470(player->sfd, &data, &size) != 0) {
        return -1;
    }
    if (size < 0x800 || data == 0) {
        return -1;
    }
    header = fn_12_3310C(data, size);
    if (header == 0) {
        return -1;
    }
    if (fn_12_32EAC(header, &is_header) == 0 || is_header == 0) {
        fn_12_330E0(header);
        return -1;
    }
    result = mwsffrm_AnalyMaxFrmNum(header);
    fn_12_330E0(header);
    return result;
}
