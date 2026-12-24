/* BOTH GAMES | include > netwk_list_name.h */
#ifndef NETWK_LIST_NAME_H
#define NETWK_LIST_NAME_H
/* NETWK.BIN: a row of a name list (the friends, the block list) and the search for a name in one. */
#include "common.h"
#include "netwk_ver.h"

typedef struct { s8 name[NET_FRIEND_SIZE]; } NetListName;
s32 find_first_name_row(NetListName *, u8, char *);

#endif
