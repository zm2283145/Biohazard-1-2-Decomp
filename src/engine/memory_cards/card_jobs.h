#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | engine > memory cards > card_jobs.h */
/* The memory card jobs' own data and helpers (card_jobs.c). What starts a job, runs it and reads its result is in
   include/mcjob.h. */
#ifndef CARD_JOBS_H
#define CARD_JOBS_H

#include "common.h"
#include "mcjob.h"

/* One step of the current job, run once a frame. */
typedef void (*McStep)(McJob *mc);

extern McStep mc_act_jmp[];             /* the jobs' step functions, by job number */

s32 compute_card_clusters_needed(s32 *pack);
void fill_card_icon_sys(McJob *mc);

/* The job's data. */
extern McInfo gCardInfo;
extern McDirEntry gCardDirEntry;
extern char gCardPathFmt[];             /* "%s/%s" */
extern char gCardDirPatternFmt[];       /* the pattern: "%s", a slash and a star */
extern char gCardDirPattern[];          /* a file name being deleted */
extern char gStringFmt[];               /* "%s" */
extern char gTwoTextsFmt[];             /* "%s%s" */
extern f32 gIconLightDirs[3][4], gIconLightColours[3][4], gIconAmbient[4];      /* icon.sys lights, layout 0 */
extern s32 gIconBgColours2[4][4];
extern f32 gIconLightDirs2[3][4], gIconLightColours2[3][4], gIconAmbient2[4];   /* layout 1 */

/* The low 16 bits of a memory card command's result (McJob.mcResult). The first two are the C library's error numbers
   (ENOENT and EEXIST); the other three are named for what the code does with them (guesses). */
#define MC2_NO_ENTRY        2       /* no such file */
#define MC2_EXISTS          0x11    /* the file or directory is already there */
#define MC2_UNFORMATTED     0x2F    /* guess: retried, then the card counts as unformatted */
#define MC2_NO_DIR          0x9002  /* guess: the save's directory is missing */
#define MC2_NEW_CARD        0x9003  /* guess: a card was put in since the last check */
#define MC2_CARD_CLUSTERS   8000    /* the free clusters an empty 8 MB card has */

/* Sony's memory card library and the sound library's lock, as card_jobs.c calls them. */
void sceMc2End(void);
s32 sceMc2DeleteSocket(s32 socket);
void adxm_lock_counted(void);
void adxm_unlock_counted(void);

#endif

#else
/* The memory card jobs' own data and helpers (card_jobs.c). What starts a job, runs it and reads its result is in
   include/mcjob.h. */
#ifndef CARD_JOBS_H
#define CARD_JOBS_H

#include "common.h"
#include "mcjob.h"

/* One step of the current job, run once a frame. */
typedef void (*McStep)(McJob *mc);

extern McStep mc_act_jmp[];             /* the jobs' step functions, by job number */

s32 compute_card_clusters_needed(s32 *pack);
void fill_card_icon_sys(McJob *mc);

/* The job's data. */
extern McInfo gCardInfo;
extern McDirEntry gCardDirEntry;
extern char gCardPathFmt[];             /* "%s/%s" */
extern char gCardDirPatternFmt[];       /* the pattern: "%s", a slash and a star */
extern char gCardDirPattern[];          /* a file name being deleted */
extern char gStringFmt[];               /* "%s" */
extern char gTwoTextsFmt[];             /* "%s%s" */
extern f32 gIconLightDirs[3][4], gIconLightColours[3][4], gIconAmbient[4];      /* icon.sys lights, layout 0 */
extern s32 gIconBgColours2[4][4];
extern f32 gIconLightDirs2[3][4], gIconLightColours2[3][4], gIconAmbient2[4];   /* layout 1 */

/* The low 16 bits of a memory card command's result (McJob.mcResult). The first two are the C library's error numbers
   (ENOENT and EEXIST); the other three are named for what the code does with them (guesses). */
#define MC2_NO_ENTRY        2       /* no such file */
#define MC2_EXISTS          0x11    /* the file or directory is already there */
#define MC2_UNFORMATTED     0x2F    /* guess: retried, then the card counts as unformatted */
#define MC2_NO_DIR          0x9002  /* guess: the save's directory is missing */
#define MC2_NEW_CARD        0x9003  /* guess: a card was put in since the last check */
#define MC2_CARD_CLUSTERS   8000    /* the free clusters an empty 8 MB card has */

/* Sony's memory card library and the sound library's lock, as card_jobs.c calls them. */
void sceMc2End(void);
s32 sceMc2DeleteSocket(s32 socket);
void adxm_lock_counted(void);
void adxm_unlock_counted(void);

#endif

#endif
