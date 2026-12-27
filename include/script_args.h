/* BOTH GAMES | include > script_args.h */
#ifndef SCRIPT_ARGS_H
#define SCRIPT_ARGS_H
/* How a handler reads the words of its argument list, when it reads them once each and in order.
   The PAL build of File 2 (VERSION_F2_PAL) steps through the list (its code moves the list pointer on two words at
   a time and reads each pair at 0 and 4 from it); the other builds read every word at its own offset from the
   start (SLES_533.19 0x70AD10 against SLPM_656.92 Scr_PlaceNpc).
   SCR_NEXT(p, n): the list's word n, which must be the next one after the last read. */
#ifdef VERSION_F2_PAL
#define SCR_NEXT(p, n) (*(p)++)
#else
#define SCR_NEXT(p, n) (p)[n]
#endif

#endif
