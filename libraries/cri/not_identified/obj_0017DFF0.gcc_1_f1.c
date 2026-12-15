// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_0017DFF0.gcc_1_f1.c */
/* CRI Sofdec buffers (SFBUF): the free space of a ring.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017DFF0.gcc.c. */
#define SFX_GetMaxAlpha SFBUF_RingGetWrite
#define func_0017E070 SFBUF_RingGetFreeSiz

typedef struct {
    int data;
    int size;
} Piece;

void SFX_GetMaxAlpha(int sfd, int bufno, Piece *pieces);

/* How many bytes of ring buffer bufno can be written: the sizes of its two free pieces together. */
// src: DMC3 src/lib/cri/misc/obj_0017DFF0.gcc.c func_0017E070
int func_0017E070(int sfd, int bufno) {
    Piece pieces[4];

    SFX_GetMaxAlpha(sfd, bufno, pieces);
    return pieces[0].size + pieces[1].size;
}
