/* BOTH GAMES | online > lobby > accounts and records > lobby_values_for_other_parts.c */
/* NETWK.BIN: small values the lobby hands to other parts of the game: the match time limit, the lobby flags and the
   room's member data. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

#ifdef VERSION_F2
extern s32 D_0062E348[];
/* Stores the match time limit: 54,000 frames (15 minutes) in File 1; File 2 stores the value of a variable instead.
   File 2 only. */
void Lobby_GetTimeLimit(s32 *arg0) {
    *arg0 = D_0062E348[0];
}
#else
/* Stores the match time limit: 54,000 frames (15 minutes) in File 1; File 2 stores the value of a variable instead.
   File 1 only. */
void Lobby_GetTimeLimit(s32 *arg0) {
    *arg0 = 0xD2F0;
}
#endif

void func_823FD0(void);
#ifdef VERSION_F2
void func_823FF0(s8, s8, s8, u8 *, u8 *);
#else
void func_823FF0(s8, u8, s8, u8 *, u8 *);
#endif
#define MATCH(i) (((NetListedView *)w)->match[i])

/* Hands the room's member data to the match: clears netaq's entries and adds one for each member, then stores the
   room's three list settings and its rule for the match.
   Both games. */
void Match_TakeRoomMembers(u8 *w) {
    s32 i;

    func_823FD0();
    for (i = 0; i < ((NetFrontWork *)w)->unk960; i++) {
        func_823FF0(i, MATCH(i).info[200], *(s8 *)&MATCH(i).info[202], (u8 *)MATCH(i).name, (u8 *)MATCH(i).unk288);
    }
    D_008B90A8[0] = ((NetListedView *)w)->unk1AC0;
    D_008B90AA[0] = ((NetListedView *)w)->unk1AC2;
    D_008B90A7[0] = ((NetListedView *)w)->unk1AC4;
    D_008B90AB[0] = ((NetFrontWork *)w)->unk6;
}

/* Returns the second lobby flag byte when the first is set, otherwise the third.
   Both games. */
s8 func_005BE100(void) {
    if (D_0062E6C8[0] != 0) {
        return D_0062E6C9[0];
    }
    return D_0062E6CA[0];
}

#ifndef VERSION_F2
/* Returns the fourth lobby flag byte (File 1 only).
   File 1 only. */
s8 func_005BE130(void) {
    return D_0062E6CB[0];
}
#endif
