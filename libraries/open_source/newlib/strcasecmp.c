// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > strcasecmp.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/strcasecmp.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#ifndef VERSION_F2
#define _ctype_ D_002193E8
#endif
#include "libc/ctype_2.h"
#ifdef VERSION_F2
/* File 2 names only _ctype_ + 1, the address the code reaches (D_002193E9, File 1's name for it) */
extern const char D_002193E9[];
#define _ctype_ (D_002193E9 - 1)
#endif
#define _U 01
#define isupper(c) ((_ctype_+1)[(unsigned)(c)]&_U)
#define tolower(c) \
	__extension__ ({ int __x = (c); isupper(__x) ? (__x - 'A' + 'a') : __x;})


// src: DW4 src/newlib/strcasecmp.c strcasecmp
int strcasecmp(const char *s1, const char *s2) {
  while (*s1 != '\0' && tolower(*s1) == tolower(*s2))
    {
      s1++;
      s2++;
    }

  return tolower(*(unsigned char *) s1) - tolower(*(unsigned char *) s2);
}
