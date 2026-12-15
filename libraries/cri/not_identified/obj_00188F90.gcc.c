// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00188F90.gcc.c */
/* CRI Sofdec on the PS2 (SFMPVP): putting video data into the IPU's ring buffer.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00188F90.gcc.c. */
#define func_00188418 viBufBeginPut
#define func_00188508 viBufEndPut
#define func_00188FF8 sfmpvp_PutVibuf
#define func_00189390 copy2area

typedef struct SfdIpuStream SfdIpuStream;

#define UNCACHED(addr) ((char *)(((int)(addr) & 0xfffffff) | 0x20000000))

void func_00188418(SfdIpuStream *stream, char **first, int *firstSize, char **second, int *secondSize);
void func_00188508(SfdIpuStream *stream, int bytes);
int func_00189390(char *buf, int size, char *dst, int cap, char *src, int len, char *data, int dataLen);

/* Copies len bytes into the free part of the ring, past the cache; returns len, or 0 when they do not fit. */
// src: DMC3 src/lib/cri/misc/obj_00188F90.gcc.c func_00188FF8
int func_00188FF8(SfdIpuStream *stream, char *src, int len) {
    char *first;
    int firstSize;
    char *second;
    int secondSize;
    int bytes;

    func_00188418(stream, &first, &firstSize, &second, &secondSize);
    bytes = func_00189390(UNCACHED(first), firstSize, UNCACHED(second), secondSize, src, len, 0, 0);
    func_00188508(stream, bytes);
    return bytes;
}
