/* FILE 2 ONLY | include > timed_job_f2.h */
#ifndef TIMED_JOB_F2_H
#define TIMED_JOB_F2_H

#include "common.h"

/* The work of a job, as far as its timer. */
typedef struct {
    s32 unk0[6];
    u16 left;           /* 0x18: the frames that are left */
} TimedJobWork;

#endif
