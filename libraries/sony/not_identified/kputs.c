// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > kputs.c */
/* From Sly 2's decomp (sly2-decomp, used with the author's permission): src/lib/kputs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

int Deci2Call(int, void *);

// src: SLY2 src/lib/kputs.c kputs
void kputs(char *s) {
    char *a[1];
    a[0] = s;
    Deci2Call(0x10, a);
}
