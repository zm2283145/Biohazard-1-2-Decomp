/* NETWK.BIN: constants that differ between the two games (command ids, offsets into works that File 2 made bigger),
   written once with both values. */
#ifndef NETWK_VER_H
#define NETWK_VER_H

#ifdef VERSION_F2
#define BY_GAME(file1, file2) (file2)
#else
#define BY_GAME(file1, file2) (file1)
#endif

/* The regional builds (VERSION_F1_US, or NETFRONT_REGIONAL for File 2 US and PAL) have 8 bytes more between
 * 0x45C and 0x498, and 0x50 (File 1) or 0x70 (File 2) more between 0x982 and 0xFA6 (measured from the discs' code). */
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
#define NETFRONT_US(n) (n)
#else
#define NETFRONT_US(n) 0
#endif

/* A File 1 offset into the front work (gNetFront) as the build has it: US File 1 has 8 bytes more from 0x45D to
   0x982, 0x50 more from 0xF09 (the member id being looked up), and 0x58 more from 0xF12, where the id, 8 bytes
   longer there, ends (see NETFRONT_US). */
#ifdef VERSION_F1_US
#define NFU(o) ((o) > 0x45C && (o) <= 0x982 ? (o) + 8 : (o) >= 0xF09 && (o) < 0xF12 ? (o) + 0x50 \
    : (o) >= 0xF12 && (o) < 0xFB0 ? (o) + 0x58 : (o))
#else
#define NFU(o) (o)
#endif

/* A constant that differs in US File 1 (SLUS_207.65), written US value first. */
#ifdef VERSION_F1_US
#define US_F1(us, other) (us)
#else
#define US_F1(us, other) (other)
#endif

/* A friend row: a member id (0x10 bytes in US File 1, 8 elsewhere), a 0x10-byte name, then 0x18 bytes more.
   The list holds 0x32 rows (SLUS_207.65 0x5D7600 steps 0x38 a row). */
#define NET_ID_LEN US_F1(0x10, 8)
#define NET_FRIEND_SIZE (NET_ID_LEN + 0x28)
#define NET_FRIENDS_SIZE (0x32 * NET_FRIEND_SIZE)
/* Where a row's lookup key is, and its length: US File 1 finds rows by the field at 0x10 (SLUS_207.65 0x5DA0F0). */
#define NET_KEY_OFS US_F1(0x10, 0)
#define NET_KEY_LEN US_F1(0x10, 8)

#endif
