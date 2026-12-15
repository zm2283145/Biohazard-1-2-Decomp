// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > glue_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/glue.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define open report_libc_io_error_five_and_return_minus_one_candidate

extern int *__errno(void);

/* Opening a file through the C library always fails: sets errno to 5 (EIO) and returns -1. */
// src: SOCOM2 src/lib/sdk/glue.c open
int open(const char *name, int flags, int mode)  {
	*__errno() = 5;
	return -1;
}
