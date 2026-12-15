// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libmc > func_00197600.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libmc/func_00197600.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define func_00197600 adddate

extern struct Date {
    unsigned char pad[5], day, month, year;
};
// src: PES6 src/overlays/ntgui2eu/sdk/libmc/func_00197600.c func_00197600
void func_00197600(struct Date *d) {
    char days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    d->day++;
    if (!(((volatile struct Date *)d)->year & 3))
        days[1] = 29;
    if (days[d->month - 1] < d->day) {
        d->day = 1;
        if (++d->month == 13) {
            if (d->year == 99)
                d->year = 0;
            else
                d->year++;
            d->month = 1;
        }
    }
}
