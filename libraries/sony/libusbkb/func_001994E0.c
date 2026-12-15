// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > func_001994E0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_001994E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00198EB8 sceVu0Normalize
#define func_00198EF8 sceVu0TransposeMatrix
#define func_00199060 sceVu0ScaleVector
#define func_001994E0 sceVu0NormalLightMatrix

extern void func_00198EF8(void *dst, void *src);
extern void func_00198EB8(void *dst, void *src);
extern void func_00199060(void *dst, void *src, float scale);


// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_001994E0.c func_001994E0
void func_001994E0(void *m, void *l0, void *l1, void *l2) {
    float buf[4];
    func_00199060(buf, l0, -1.0f);
    func_00198EB8(m, buf);
    func_00199060(buf, l1, -1.0f);
    func_00198EB8(((char *)m) + 0x10, buf);
    func_00199060(buf, l2, -1.0f);
    func_00198EB8(((char *)m) + 0x20, buf);
    {
        float fzero = 0.0f;
        *((float *)(((char *)m) + 0x38)) = fzero;
        *((float *)(((char *)m) + 0x3C)) = 1.0f;
        *((float *)(((char *)m) + 0x34)) = fzero;
        *((float *)(((char *)m) + 0x30)) = fzero;
    }
    func_00198EF8(m, m);
}
