// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > getenv_r.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/getenv_r.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#include "libc/newlib_stdio.h"
#include "cri/string_2.h"
#include "libc/newlib_env.h"

#define ENV_LOCK __env_lock(reent_ptr)
#define ENV_UNLOCK __env_unlock(reent_ptr)

#ifdef VERSION_F2
char *D_001EFAF0[] = { 0 };
char **D_001EBA74 = &D_001EFAF0[0];
#else
char *D_001EBA70[] = { 0 };
char **D_001EBA74 = &D_001EBA70[0];
#endif
char ***p_environ = &D_001EBA74;

// src: DW4 src/newlib/getenv_r.c _findenv_r
char *
_findenv_r(struct _reent *reent_ptr, register const char *name, int *offset) {
  register int len;
  register char **p;
  const char *c;

  ENV_LOCK;

  /* In some embedded systems, this does not get set.  This protects
     newlib from dereferencing a bad pointer.  */
  if (!*p_environ)
    return NULL;

  c = name;
  len = 0;
  while (*c && *c != '=')
    {
      c++;
      len++;
    }

  for (p = *p_environ; *p; ++p)
    if (!strncmp (*p, name, len))
      if (*(c = *p + len) == '=')
	{
	  *offset = p - *p_environ;
          ENV_UNLOCK;
	  return (char *) (++c);
	}
  ENV_UNLOCK;
  return NULL;
}

// src: DW4 src/newlib/getenv_r.c _getenv_r
char *_getenv_r(struct _reent *reent_ptr, const char *name) {
    int offset;

    return _findenv_r(reent_ptr, name, &offset);
}
