// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc2 > func_002B6258_1.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's
   permission): src/lib/func_002B6258.c, its sceMc2Chmod, once for each of libmc2's other synchronous calls: each
   starts its ...Async call and waits for it. Outbreak's ...Async calls take a plain int third argument (the
   donor's takes an unsigned short, which would add a 16-bit mask); everything else is the donor's. */

extern void sceMc2Sync2(int a, int b, int *result);

extern int sceMc2WriteFileAsync(int a, int b, int c, int d);

extern int sceMc2CreateFileAsync(int a, int b, int c, int d);

extern int sceMc2DeleteAsync(int a, int b, int c, int d);

extern int sceMc2RenameAsync(int a, int b, int c, int d);

extern int sceMc2MkdirAsync(int a, int b, int c, int d);

extern int sceMc2ChdirAsync(int a, int b, int c, int d);

extern int sceMc2FormatAsync(int a, int b, int c, int d);

extern int sceMc2GetDirAsync(int a, int b, int c, int d);

extern int sceMc2GetInfoAsync(int a, int b, int c, int d);

extern int sceMc2ReadFileAsync(int a, int b, int c, int d);

extern int sceMc2UnformatAsync(int a, int b, int c, int d);

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2WriteFile(int a, int b, int c, int d)  {
    int r = sceMc2WriteFileAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2CreateFile(int a, int b, int c, int d)  {
    int r = sceMc2CreateFileAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2Delete(int a, int b, int c, int d)  {
    int r = sceMc2DeleteAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2Rename(int a, int b, int c, int d)  {
    int r = sceMc2RenameAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2Mkdir(int a, int b, int c, int d)  {
    int r = sceMc2MkdirAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2Chdir(int a, int b, int c, int d)  {
    int r = sceMc2ChdirAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
/* sceMc2SearchFile: built from another file */

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
/* sceMc2GetEntSpace: built from another file */

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2Format(int a, int b, int c, int d)  {
    int r = sceMc2FormatAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2GetDir(int a, int b, int c, int d)  {
    int r = sceMc2GetDirAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2GetInfo(int a, int b, int c, int d)  {
    int r = sceMc2GetInfoAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2ReadFile(int a, int b, int c, int d)  {
    int r = sceMc2ReadFileAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}

// src: SYPHON src/lib/func_002B6258.c sceMc2Chmod
int sceMc2Unformat(int a, int b, int c, int d)  {
    int r = sceMc2UnformatAsync(a, b, c, d);
    if (r != 0)
        return r;
    sceMc2Sync2(0, 0, &r);
    return r;
}
