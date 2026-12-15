/* FILE 2 ONLY | online > lobby > web pages > browser steps > waiting_for_requests_to_end_f2.c */
/* NETWK.BIN: two of the steps that wait until the requests are cancelled, then go on. File 2's own copies: the same C
   as File 1's functions, with File 2's addresses.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_at.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsSys D_0023C090
#define bs_end_type D_0023C0C4

#include "capcom/lobby_f.h"

extern BSSYS *bsSys;
extern s8 bs_end_type;
void MoveAndTransSet();
void CheckAllImages();
void To_QuitMain_Init();

// src: MH1 0x005F3BF0
void func_00562F70(void) {
    u8 a0;
    MoveAndTransSet();
    a0 = bsSys->x2E;
    switch (a0) {
    case 8:
        CheckAllImages();
        return;
    case 10:
        bs_end_type = 1;
        To_QuitMain_Init(0);
    }
}

// src: MH1 0x005F3BF0
void func_00562FD0(void) {
    u8 a0;
    MoveAndTransSet();
    a0 = bsSys->x2E;
    switch (a0) {
    case 8:
        CheckAllImages();
        return;
    case 10:
        bs_end_type = 2;
        To_QuitMain_Init(0);
    }
}
