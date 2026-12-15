// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_00167A08_f2.c */
/* CRI Sofdec buffers: the room of a ring buffer.
   From a matched decomp.me scratch (decomp.me/scratch/yBF2f). */
#define SFBUF_RingGetRoomSiz func_00167A08

typedef signed char Sint8;
typedef int Sint32;

typedef struct {
	Sint8 *data;
	Sint32 len;
} SJCK;

typedef void* SFPLY;

typedef struct {
    /* 0x0  */ SJCK cur_chunk;
    /* 0x8  */ SJCK next_chunk;
    /* 0x10 */ Sint32 field_0x10;
    /* 0x14 */ Sint32 field_0x14;
    /* 0x18 */ Sint32 field_0x18;
} SfdBufRingSub;

Sint32 SFBUF_RingGetWrite(SFPLY sfd, Sint32 buf_index, SfdBufRingSub* ring_sub);

/* How many bytes can be written to a ring buffer: the two free pieces SFBUF_RingGetWrite gives, added up. */
// src: DECOMPME yBF2f.c SFBUF_RingGetDataSiz
Sint32 SFBUF_RingGetRoomSiz(SFPLY sfd, Sint32 buf_index) {
    SfdBufRingSub ring_sub;
    SFBUF_RingGetWrite(sfd, buf_index, &ring_sub);
    return ring_sub.cur_chunk.len + ring_sub.next_chunk.len;
}
