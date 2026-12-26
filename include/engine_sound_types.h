/* BOTH GAMES | include > engine_sound_types.h */
#ifndef ENGINE_SOUND_TYPES_H
#define ENGINE_SOUND_TYPES_H

#include "common.h"

typedef struct {
    s32 id;
    s32 a;
    s32 b;
} SdrSlot;

/* The queue's request fields, each reached from its own address. */
typedef struct {
    s8 v;
    u8 pad[11];
} SdrQueueByte;

typedef struct {
    s16 v;
    u8 pad[10];
} SdrQueueHalf;

/* One sound's settings in a bank's table (gBankSoundTable), copied from the bank's .snd file. The field names are
   their places (b0 is byte 0); what each holds is from play_bank_sound. */
typedef struct {
    u8 b0;      /* what the entry does: 0 play the sound, 1 stop it, anything else nothing */
    u8 pad1;
    s16 h2;     /* pitch, added to the middle pitch 0x2000 */
    u8 b4;      /* volume, 0 to 127 (0x7F) */
    u8 b5;      /* pan (how far left or right), 0xFF: the caller's */
    u8 b6;      /* random volume spread: up to this much louder or quieter */
    u8 b7;      /* random pitch spread, in steps of 32 pitch units */
    u8 b8;      /* the sound's number inside the driver's bank, 0 to 127 */
    u8 b9;      /* 1: add 128 to that number */
    u8 bA;
    u8 bB;      /* the next sound to play with it (a chain), 0xFF: none */
} SeInfo;               /* 0x0C */

typedef struct {
    s32 count; /* pieces */
    u8 *seqs[4]; /* each piece's sequences */
    s32 seqSize; /* sequence bytes so far */
    s32 waveSize; /* wave bytes so far */
    u8 *seqBase; /* where the sequences go */
    u8 *waveBase; /* where the waves go */
} SeMerge;

/* Sony .hd sound bank headers as Capcom's HdMerge reads them (Monster Hunter's decomp, mh1-xbox
   src/main/sound/hdmerge_nm.c, MIT licence: LICENSES/borrowed-mh1.txt; layout from the Sony SDK's .hd format, field
   names are guesses). */
typedef struct HDVERS {
    s32 creator;
    s32 type;
    u32 size;
    u16 reserved;
    u8 major;
    u8 minor;
} HDVERS;

typedef struct HDHEAD {
    s32 creator;
    s32 type;
    u32 size;
    u32 header_size;            /* 0x0C */
    u32 body_size;              /* 0x10 */
    s32 prog;                   /* 0x14 */
    s32 sset;                   /* 0x18 */
    s32 smpl;                   /* 0x1C */
    s32 vagi;                   /* 0x20 */
    s32 setb;                   /* 0x24 */
} HDHEAD;

typedef struct HDCHUNK {
    s32 creator;
    s32 type;
    u32 size;
    u32 max;
} HDCHUNK;

typedef struct HDLIST {
    s32 creator;
    s32 type;
    u32 size;
    u32 max;                    /* 0x0C highest index */
    s32 offset[1];              /* 0x10 [max + 1], -1 = unused */
} HDLIST;

typedef struct HDVAGI {
    u32 offset;
    u16 rate;
    u8 loop;
    u8 reserved;
} HDVAGI;

typedef struct HDSMPL {
    u16 vag;
    u8 vel_low;
    u8 vel_fade;
    u8 vel_high;
    s8 vel_pitch;
    u8 vel_pitch_center;
    u8 vel_pitch_curve;
    s8 vel_amp;
    u8 vel_amp_center;
    u8 vel_amp_curve;
    u8 base_note;
    s8 detune;
    s8 panpot;
    u8 group;
    u8 priority;
    u8 volume;
    u8 reserved;
    u16 adsr1;
    u16 adsr2;
    s8 key_ar;
    u8 key_ar_center;
    s8 key_dr;
    u8 key_dr_center;
    s8 key_sr;
    u8 key_sr_center;
    s8 key_rr;
    u8 key_rr_center;
    s8 key_sl;
    u8 key_sl_center;
    u16 pitch_lfo_delay;
    u16 pitch_lfo_fade;
    u16 amp_lfo_delay;
    u16 amp_lfo_fade;
    u8 pitch_lfo_depth;
    u8 amp_lfo_depth;
} HDSMPL;

typedef struct HDSSET {
    u8 vel_curve;
    u8 vel_low;
    u8 vel_high;
    u8 n;
    u16 smpl[1];
} HDSSET;

typedef struct HDPROG {
    u32 split;
    u8 n;
    u8 split_size;
    u8 volume;
    s8 panpot;
    s8 transpose;
    s8 detune;
    s8 key_pan;
    u8 key_pan_center;
    u8 attr;
    u8 reserved;
    u8 lfo_wave;
    u8 lfo_wave2;
    u8 lfo_phase;
    u8 lfo_phase2;
    u8 lfo_random;
    u8 lfo_random2;
    u16 lfo_freq;
    u16 lfo_freq2;
    s16 lfo_pitch;
    s16 lfo_pitch2;
    s16 lfo_amp;
    s16 lfo_amp2;
    s8 x20;
    s8 x21;
    s8 x22;
    s8 x23;
} HDPROG;

typedef struct HDSPLIT {
    u16 sset;
    u8 range_low;
    u8 fade;
    u8 range_high;
    u8 number;
    u16 bend_low;
    u16 bend_high;
    s8 key_pitch;
    u8 key_pitch_center;
    s8 key_amp;
    u8 key_amp_center;
    s8 key_pan;
    u8 key_pan_center;
    u8 volume;
    s8 panpot;
    s8 transpose;
    s8 detune;
} HDSPLIT;

typedef struct HDINFO {
    u8 *top;                    /* 0x00 */
    HDVERS *vers;               /* 0x04 */
    HDHEAD *head;               /* 0x08 */
    s32 setb;                   /* 0x0C */
    HDLIST *prog;               /* 0x10 */
    HDLIST *sset;               /* 0x14 */
    HDLIST *smpl;               /* 0x18 */
    HDLIST *vagi;               /* 0x1C */
} HDINFO;

#endif
