// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifSetFNoDecode.c */
/* NETWK.BIN: libnetcnfif's switch that stops the settings files being decoded. */
int _f_no_decode = 0;

// src: SYPHON src/lib/func_0027C618.c sceNetcnfifSetFNoDecode
int sceNetcnfifSetFNoDecode(int flag) {
    _f_no_decode = flag;
    return 0;
}
