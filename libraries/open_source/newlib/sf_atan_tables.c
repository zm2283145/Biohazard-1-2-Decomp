// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > sf_atan_tables.c */
/* The tables for newlib's atanf, recovered from the Japanese retail executables.
   The single-precision routine in func_00120F38.c reduces the argument around
   1/2, 1, 3/2 or infinity. Each reference angle is split into two parts.
   Keep the last decimal digits. This EE compiler truncates float literals. */

/* newlib calls these one and huge. */
const float atanf_one = 1.0f;
const float atanf_huge = 1.0e30f;
