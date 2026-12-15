// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_thunks_f2.c */
/* INSDNAS.BIN (File 2): the forwarding routines of the BSAFE algorithm layer's method tables: each passes its arguments
   on to one routine of the same cipher or mode, some with a constant key length (0x10, 0x18 or 0x20) or with an input
   used as the output as well; the same code as netdnas's bsafe_thunks.c. */

#include "http/types_5.h"

extern s32 func_006D3790(u32 *p);
extern s32 func_006D5E48();
extern s32 func_006D6458();
extern s32 func_006D1808();
extern s32 func_006D4058();
extern s32 func_006D4110();
extern s32 func_006D47C0();
extern s32 func_006D4878();
extern s32 func_006D66A0();
extern s32 func_006D69B0();
extern s32 func_006D6A78();
extern s32 func_006D6090();
extern s32 func_006D6768();
extern s32 func_006D4C18();
extern s32 func_006D4CA8();
extern s32 func_006D4E70();
extern s32 func_006D4AF8();
extern s32 func_006D4B88();

s32 func_006C97A0(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D1808(a, b, c, d, e, f, g);
}

s32 func_006C97B8(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D6A78(a, b, c, d, e, f, g);
}

s32 func_006D40D8(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D4058(a, b, c, d, e, f, g);
}

s32 func_006D4158(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D4110(a, b, c, d, e, f, g);
}

s32 func_006D4840(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D47C0(a, b, c, d, e, f, g);
}

s32 func_006D48C0(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D4878(a, b, c, d, e, f, g);
}

s32 func_006D40B8(void *a, void *b, void *c) {
    return func_006D4058(a, b, b, c);
}

s32 func_006D40F0(void *a, void *b, void *c) {
    return func_006D4058(a, b, b, c);
}

s32 func_006D4820(void *a, void *b, void *c) {
    return func_006D47C0(a, b, b, c);
}

s32 func_006D4858(void *a, void *b, void *c) {
    return func_006D47C0(a, b, b, c);
}

s32 func_006D6700(void *a, void *b, void *c) {
    return func_006D66A0(a, b, b, c);
}

s32 func_006D6A10(void *a, void *b, void *c) {
    return func_006D69B0(a, b, b, c);
}

s32 func_006D62D8(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D5E48(a, b, c, d, e, 0x10);
}

s32 func_006D62F0(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D6090(a, b, c, d, e, 0x10);
}

s32 func_006D6308(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D5E48(a, b, c, d, e, 0x18);
}

s32 func_006D6320(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D6090(a, b, c, d, e, 0x18);
}

s32 func_006D6338(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D5E48(a, b, c, d, e, 0x20);
}

s32 func_006D6350(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D6090(a, b, c, d, e, 0x20);
}

s32 func_006D6640(void *a, void *b, s32 c) {
    return func_006D6458(a, b, 0x10, c);
}

s32 func_006D6660(void *a, void *b, s32 c) {
    return func_006D6458(a, b, 0x18, c);
}

s32 func_006D6680(void *a, void *b, s32 c) {
    return func_006D6458(a, b, 0x20, c);
}

s32 func_006D6950(void *a, void *b, s32 c) {
    return func_006D6768(a, b, 0x10, c);
}

s32 func_006D6970(void *a, void *b, s32 c) {
    return func_006D6768(a, b, 0x18, c);
}

s32 func_006D6990(void *a, void *b, s32 c) {
    return func_006D6768(a, b, 0x20, c);
}

s32 func_006D4D88(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_006D4C18(a, b, c, b, d, e, f);
}

s32 func_006D4DB8(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_006D4CA8(a, b, c, b, d, e, f);
}

s32 func_006D4F00(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_006D4E70(a, b, c, b, d, e, f);
}

s32 func_006D4D38(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_006D4AF8(a, b, c, b, d, e);
}

s32 func_006D4D60(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_006D4B88(a, b, c, b, d, e);
}

s32 func_006D6368(s32 a, s32 b, s32 c, s32 d) {
    return func_006D5E48(a, b, a, c, d, 0x10);
}

s32 func_006D6390(s32 a, s32 b, s32 c, s32 d) {
    return func_006D6090(a, b, a, c, d, 0x10);
}

s32 func_006D63B8(s32 a, s32 b, s32 c, s32 d) {
    return func_006D5E48(a, b, a, c, d, 0x18);
}

s32 func_006D63E0(s32 a, s32 b, s32 c, s32 d) {
    return func_006D6090(a, b, a, c, d, 0x18);
}

s32 func_006D6408(s32 a, s32 b, s32 c, s32 d) {
    return func_006D5E48(a, b, a, c, d, 0x20);
}

s32 func_006D6430(s32 a, s32 b, s32 c, s32 d) {
    return func_006D6090(a, b, a, c, d, 0x20);
}

/* Runs func_006D3790 on each of four words. */
s32 func_006D3988(u32 *p) {
    func_006D3790(p);
    func_006D3790(p + 1);
    func_006D3790(p + 2);
    func_006D3790(p + 3);
    return 0;
}
