// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmpeg > _sceMpegError_f2.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libmpeg/func_0010BD90.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define _dispatchMpegCallback _sceMpegDispatchMpegCallback
#define func_0010BD90 _sceMpegError
extern int _dispatchMpegCallback(void *o, int *id);
extern int _ErrMessage(const char *msg);

/* Reports a decoder error: hands the message to the decoder's callback when there is one, otherwise prints it. */
// src: SYPHON src/lib/libmpeg/func_0010BD90.c func_0010BD90
int func_0010BD90(char *o, const char *msg) {
    void *t = *(void **)(o + 0x870);
    if (t != 0 && o != 0 && *(int *)(o + 0xC) != 0) {
        int cb[2];
        cb[1] = (int)msg;
        cb[0] = 0;
        return _dispatchMpegCallback(t, cb);
    }
    return _ErrMessage(msg);
}
