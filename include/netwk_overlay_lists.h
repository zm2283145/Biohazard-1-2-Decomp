#ifndef NETWK_OVERLAY_LISTS_H
#define NETWK_OVERLAY_LISTS_H

/* The four lobby rectangle lists stored as words in lobby_table_data_f1.c
   and lobby_table_data_f2.c. The overlay renderer reads them as 20-byte entries. */
#include "common.h"

#ifdef VERSION_F2
extern u32 D_005D5600[], D_005D5640[], D_005D5680[], D_005D5AA0[];
#else
extern u32 D_005D7500[], D_005D7540[], D_005D7580[], D_005D7840[];
#endif

#endif
