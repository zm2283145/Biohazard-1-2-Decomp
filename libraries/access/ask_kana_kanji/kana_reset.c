/* BOTH GAMES | libraries > access > ask kana kanji > kana_reset.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the kana-kanji engine's reset.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "common.h"

extern s32 dic_fd;
extern s32 D_0023B7C0;
extern s32 dic_rw;
extern s32 D_0023B7A0;
extern s32 D_0023B7B4;
extern s32 D_0023B7BC;
extern s32 D_0023C1B0;
extern s32 D_0023C1B4;
extern s32 D_0023C1B8;
extern s32 D_0023C0F0;
extern s32 D_0023C0F4;
extern s32 D_0023C0F8;
extern s32 D_0023C0FC;
extern s32 D_0023C100;
extern s32 D_0023C104;
extern s32 D_0023C114;
extern s32 D_0023C128;
extern s32 D_0023C12C;
extern s32 D_0023C130;
extern s32 D_0023C160;
extern s32 D_0023C164;
extern s32 D_0023C124;
extern s32 D_0023C120;
extern s32 D_0023C11C;
extern s32 D_0023C118;
extern s32 D_0023C148;
extern s32 D_0023C144;
extern s32 D_0023C140;
extern s32 D_0023C15C;
extern s32 D_0023C158;
extern s32 D_0023C154;
extern s32 D_0023C150;
extern s8 D_0023C14C;
extern s32 D_0023C168;
extern s32 D_0023C17C;
extern s32 D_0023C178;
extern s32 D_0023C174;
extern s32 D_0023C170;
extern s32 D_0023C180;
extern s32 pinpc_buf;
extern s32 qinpc_buf;
extern s32 cinpc_buf;
extern s32 D_0023C1A0;
extern s32 pkana_buf;
extern s32 ekana_buf;
extern s32 D_0023C194;
extern s32 D_0023C190;
extern s32 D_0023C18C;
extern s32 D_0023C188;
extern s32 D_0023C184;
extern s32 D_0023C13C;
extern s32 D_0023C138;
extern s32 D_0023C134;
extern u8 D_0023C108[2];
extern u8 D_00693CC0[];
extern u8 D_00694580[];
extern u8 D_006A6C60[];
extern u8 D_006A6C90[];
extern u8 D_006A6DD0[];
extern u8 hchar[];
extern u8 header[];
extern u8 inpc_buf[];
extern u8 kana_buf[];
extern u8 kana_ustr[];
extern u8 mainindex[];
extern u8 meanbuf[];
extern u8 mem[];
extern u8 node_tab[];
extern u8 outbuf[];
extern u8 page_tab[];
extern u8 tango_buf[];
extern u8 temp_pages[];
extern u8 wdsbuf[];
extern u8 yomi_buf[];
extern u8 D_006907CE[];
extern void *hash_tab[80];

void *memset(void *, int, u32);

/* Clears the engine's state, work buffers and dictionary tables before it is set up.
   match: two words that have no name of their own are set through the variable before them: the word after
   entry2code (D_0023B7A0) and the 16-bit word after roman_japan (D_0023B7B4). The compiler keeps two stores in
   source order only when they go through one name and reach past its declared size; the game keeps exactly these
   stores in order (A0, A0 + 4; B4 + 4, B4) and moves the others. With a name for each word the compiler moves the
   two stores of 1 up (6 instructions differ). Monster Hunter's copy of this library has no symbol at
   entry2code + 4 either, and nothing else in the program reads or writes the two words.
   A declared type that spans the words does not keep the order: with entry2code as an array of two, a struct, a
   union, a bit-field or a wider object, and the same for roman_japan (20 forms tried on a cut-down copy), the
   compiler knows the two stores cannot overlap and moves the 1 up again. Only an access past the name's declared
   size is kept in place, so that is what the original wrote: most likely a reset routine reaching another file's
   static variable through its neighbour. */
#ifdef VERSION_F1_US    /* in US File 1 the words after D_0023B7A0 and D_0023B7B4 are variables of their own */
extern s32 D_us_006100F0;
extern s16 D_us_00610248;
#endif
void func_0059A980(void) {
    s32 i;

#ifdef VERSION_F1_US    /* US File 1 sets the two the other way round */
    D_0023B7C0 = 1;
    dic_fd = -1;
#else
    dic_fd = -1;
    D_0023B7C0 = 1;
#endif
    dic_rw = 0x8002;
    D_0023B7A0 = (s32)D_006907CE;
#ifndef VERSION_F1_US
    (&D_0023B7A0)[1] = 1;
#endif
#ifdef VERSION_F1_US
    D_us_00610248 = 0x4000;
#else
    *(s16 *)(&D_0023B7B4 + 1) = 0x4000;
#endif
#ifndef VERSION_F1_US
    D_0023B7B4 = 1;
#endif
    D_0023B7BC = 0x24;
    D_0023C1B0 = 0;
    D_0023C1B4 = 0;
    D_0023C1B8 = 0;
    D_0023C0F0 = 0;
    D_0023C0F4 = 0;
    D_0023C0F8 = 0;
    D_0023C0FC = 0;
    D_0023C100 = 0;
    D_0023C104 = 0;
    D_0023C114 = 0;
    D_0023C128 = 0;
    D_0023C12C = 0;
    D_0023C130 = 0;
    D_0023C160 = 0;
#ifdef VERSION_F1_US    /* US File 1 sets these two after the zeroes */
    D_us_006100F0 = 1;
    D_0023B7B4 = 1;
#endif
    D_0023C164 = 0;
    memset(yomi_buf, 0, 80);
    memset(D_0023C108, 0, 2);
    memset(tango_buf, 0, 80);
    D_0023C124 = 0;
    D_0023C120 = 0;
    D_0023C11C = 0;
    D_0023C118 = 0;
    memset(header, 0, 0x400);
    D_0023C148 = 0;
    D_0023C144 = 0;
    memset(mainindex, 0, 0x1000);
    memset(page_tab, 0, 0x2878);
    D_0023C140 = 0;
    memset(node_tab, 0, 0x1000);
    D_0023C15C = 0;
    for (i = 79; i >= 0; i--) {
        hash_tab[i] = 0;
    }
    D_0023C158 = 0;
    D_0023C154 = 0;
    D_0023C150 = 0;
    D_0023C14C = 0;
    memset(temp_pages, 0, 0x2000);
    memset(hchar, 0, 0x8C0);
    memset(D_00694580, 0, 0xD8);
    memset(D_00693CC0, 0, 0x8C0);
    D_0023C168 = 0;
    memset(wdsbuf, 0, 0x400);
    D_0023C17C = 0;
    D_0023C178 = 0;
    D_0023C174 = 0;
    D_0023C170 = 0;
    memset(mem, 0, 72000);
    D_0023C180 = 0;
    memset(inpc_buf, 0, 200);
    pinpc_buf = 0;
    qinpc_buf = 0;
    cinpc_buf = 0;
    D_0023C1A0 = 0;
    memset(kana_buf, 0, 0x138);
    pkana_buf = 0;
    ekana_buf = 0;
    D_0023C194 = 0;
    memset(kana_ustr, 0, 0x27);
    D_0023C190 = 0;
    D_0023C18C = 0;
    memset(meanbuf, 0, 0x130);
    memset(outbuf, 0, 0x98);
    memset(D_006A6DD0, 0, 0x64);
    D_0023C188 = 0;
    memset(D_006A6C90, 0, 0x138);
    memset(D_006A6C60, 0, 0x27);
    D_0023C184 = 0;
    D_0023C13C = 0;
    D_0023C138 = 0;
    D_0023C134 = 0;
}
