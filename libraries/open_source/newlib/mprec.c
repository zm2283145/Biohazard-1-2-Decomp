// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > mprec.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/mprec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. The file's other functions are built from newlib's own source,
   lib/newlib/libc/stdlib/mprec.c. */

#include "libc/newlib_mprec.h"

// src: DW4 src/newlib/mprec.c _ulp
double
_ulp(double _x)  {
  union double_union x, a;
  register __Long L;

  x.d = _x;

  L = (word0 (x) & Exp_mask) - (P - 1) * Exp_msk1;
#ifndef Sudden_Underflow
  if (L > 0)
    {
#endif
#ifdef IBM
      L |= Exp_msk1 >> 4;
#endif
      word0 (a) = L;
      word1 (a) = 0;

#ifndef Sudden_Underflow
    }
  else
    {
      L = -L >> Exp_shift;
      if (L < Exp_shift)
	{
	  word0 (a) = 0x80000 >> L;
	  word1 (a) = 0;
	}
      else
	{
	  word0 (a) = 0;
	  L -= Exp_shift;
         word1 (a) = L >= 31 ? 1 : 1 << (31 - L);
	}
    }
#endif
  return a.d;
}
