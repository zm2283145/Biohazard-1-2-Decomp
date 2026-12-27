// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > bn_num_bits_word.c */
/* NETHTTP.BIN: RCOM's bignum library: the number of bits of a word, from a table of the bits of a nibble. */

const char D_0071B438[16] = {
    0, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4,
};

/* bits of 0..15 */
int BN_num_bits_word(unsigned long l) {
    int shift;

    if (l & 0xffffffff00000000UL) {
        if (l & 0xffff000000000000UL) {
            shift = (l & 0xff00000000000000UL) ? 56 : 48;
        } else {
            shift = (l & 0x0000ff0000000000UL) ? 40 : 32;
        }
    } else {
        if (l & 0x00000000ffff0000UL) {
            shift = (l & 0x00000000ff000000UL) ? 24 : 16;
        } else {
            shift = (l & 0x000000000000ff00UL) ? 8 : 0;
        }
    }
    l >>= shift;
    if (l & 0xf0) {
        return D_0071B438[(int)(l >> 4)] + shift + 4;
    }
    return D_0071B438[(int)l] + shift;
}
