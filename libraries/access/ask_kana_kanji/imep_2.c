/* BOTH GAMES | libraries > access > ask kana kanji > imep_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the groups of candidates the window shows.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imep.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define gun_nkh D_0023C170      /* the candidate chosen, counted in its group */
#define gun_num D_0023C174      /* the candidates in the group */
#define kwin_len D_0023C17C     /* the window's length */
#define top_kh D_0023C178       /* the group's first candidate */

typedef struct KH KH;

extern int gun_nkh, gun_num, kwin_len;
extern KH *top_kh;

KH *kh_followed();
int kh_length();
KH *take_kouho();
void init_kouho();
void disp_kouho();

/* Returns how many candidates from k on fit in the window, at most 9 and at least 1; 0 when there is none. */
// src: MH1 0x00246FD0
int inc_gun(KH *k) {
    int n;
    int width;
    int room;
    KH *p;

    if (k == 0) {
        return 0;
    }
    p = k;
    width = 0;
    n = 0;
    room = kwin_len - 0xA;
    while (n <= 8 && p != 0) {
        width += kh_length(p) + 4;
        if (width > room) {
            break;
        }
        n++;
        p = kh_followed(p);
    }
    if (n == 0) {
        return 1;
    }
    return n;
}

/* Shows the next group of candidates. After the last one, starts again at the first when wrap is set; else it stays
   and returns 0. */
// src: MH1 0x00247080
int next_gun(int disp, int wrap) {
    KH *old;
    int num;

    old = top_kh;
    top_kh = take_kouho(old, gun_num);
    num = inc_gun(top_kh);
    if (num == 0) {
        if (wrap == 0) {
            top_kh = old;
            return 0;
        }
        init_kouho(0, 0);
    } else {
        gun_num = num;
    }
    gun_nkh = 0;
    if (disp == 1) {
        disp_kouho();
    }
    return 1;
}

/* Shows the group of candidates before this one. Before the first one, goes to the last when wrap is set; else it
   stays and returns 0. */
// src: MH1 0x00247130
int back_gun(int disp, int wrap) {
    KH *old;
    int num;

    old = top_kh;
    num = gun_num;
    init_kouho(0, 0);
    if (old == top_kh) {
        if (wrap == 0) {
            top_kh = old;
            gun_num = num;
            gun_nkh = 0;
            return 0;
        }
        old = 0;
    }
    for (;;) {
        if (take_kouho(top_kh, gun_num) == old) {
            break;
        }
        next_gun(0, 1);
    }
    if (disp == 1) {
        disp_kouho();
    }
    return 1;
}
