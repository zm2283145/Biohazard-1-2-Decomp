// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > not identified > getPicRate_f2.c */
/* CRI Sofdec movies: the picture rate codes of a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/3LhVc). */

typedef int Sint32;

/* The picture rate of a code 1 to 8, in thousandths of a picture per second; 0 for any other code. */
// src: DECOMPME 3LhVc.c getPicRate
Sint32 getPicRate(Sint32 pic_rate_type) {
    switch (pic_rate_type) {
    case 1:
        return 23976;
    case 2:
        return 24000;
    case 3:
        return 25000;
    case 4:
        return 29970;
    case 5:
        return 30000;
    case 6:
        return 50000;
    case 7:
        return 59940;
    case 8:
        return 60000;
    default:
        return 0;
    }
}
