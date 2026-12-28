// cc: ee-gcc2.96 -O2 -g2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > sofdec > func_00175E00_f2.c */
/* CRI Sofdec timer: where the audio starts.
   From a matched decomp.me scratch (decomp.me/scratch/dTob1). */
#define SFTIM_GetAudioStartSample Sofdec_convert_cached_clock118_by_sample_rate_over22500_candidate
#define sftim_a_sample D_0021174C
#define sftim_as_pts D_00211748

typedef unsigned int u32;
typedef int Sint32;
typedef float Float32;
typedef void* SFPLY;
typedef unsigned int undefined4;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ undefined4 field_0x4;
    /* 0x8  */ undefined4 field_0x8;
    /* 0xC  */ undefined4 field_0xC;
    /* 0x10 */ undefined4 field_0x10;
    /* 0x14 */ undefined4 field_0x14;
    /* 0x18 */ undefined4 field_0x18;
} SfdTimeCode;

typedef struct {
    /* 0x0  */ undefined4 field_0x0;
    /* 0x4  */ SfdTimeCode time_code;
    /* 0x20 */ undefined4 field_0x20;
    /* 0x24 */ undefined4 field_0x24;
} SfdTtu;

typedef Sint32 (*SfdTimeFunction)(SFPLY sfd, u32, u32, u32);

typedef struct {
    /* 0x0   */ SfdTimeFunction time_functions[6];
    /* 0x18  */ undefined4 is_skip_fn;
    /* 0x1C  */ SfdTtu ttu1;
    /* 0x44  */ SfdTtu ttu2;
    /* 0x6C  */ SfdTtu ttu3;
    /* 0x94  */ SfdTtu ttu4;
    /* 0xBC  */ SfdTtu ttu5;
    /* 0xE4  */ SfdTtu ttu6;
    /* 0x10C */ undefined4 start_sample;
    /* 0x110 */ undefined4 sample_frequency;
    /* 0x114 */ Sint32 field_0x114;
    /* 0x118 */ Sint32 audio_sample_presentation_timestamp;
    /* 0x11C */ undefined4 field_0x11C;
    /* 0x120 */ undefined4 field_0x120;
    /* 0x124 */ undefined4 field_0x124;
    /* 0x128 */ undefined4 field_0x128[32];
    /* 0x1A8 */ undefined4 field_0x1A8;
    /* 0x1AC */ undefined4 field_0x1AC;
    /* 0x1B0 */ undefined4 field_0x1B0;
    /* 0x1B4 */ undefined4 field_0x1B4;
    /* 0x1B8 */ undefined4 field_0x1B8[32];
    /* 0x238 */ undefined4 field_0x238;
    /* 0x23C */ undefined4 field_0x23C;
    /* 0x240 */ undefined4 field_0x240;
    /* 0x244 */ undefined4 field_0x244;
    /* 0x248 */ undefined4 field_0x248;
    /* 0x24C */ undefined4 field_0x24C;
    /* 0x250 */ undefined4 field_0x250;
    /* 0x254 */ undefined4 field_0x254;
    /* 0x258 */ undefined4 field_0x258;
    /* 0x25C */ undefined4 field_0x25C;
    /* 0x260 */ undefined4 field_0x260;
    /* 0x264 */ Sint32 field_0x264;
    /* 0x268 */ undefined4 speed;
    /* 0x26C */ undefined4 field_0x26C;
    /* 0x270 */ undefined4 field_0x270;
    /* 0x274 */ undefined4 field_0x274;
    /* 0x278 */ undefined4 field_0x278;
    /* 0x27C */ Float32 field_0x27C;
    /* 0x280 */ undefined4 field_0x280;
    /* 0x284 */ Float32 field_0x284;
    /* 0x288 */ undefined4 field_0x288;
    /* 0x28C */ undefined4 field_0x28C;
    /* 0x290 */ undefined4 ext_clock_fn;
    /* 0x294 */ undefined4 field_0x294;
    /* 0x298 */ undefined4 field_0x298;
    /* 0x29C */ undefined4 sample_rate_hz;
} SF_TIM_OBJ;

typedef SF_TIM_OBJ *SFTIM;

Sint32 sftim_a_sample = 0;
Sint32 sftim_as_pts __attribute__((aligned(8))) = 0;

/* The first audio sample: the audio's time stamp, in 22,500ths of a second, as samples at sample_frequency; both are
   left in globals. -1 when there is no time stamp. */
// src: DECOMPME dTob1.c SFTIM_GetAudioStartSample
Sint32 SFTIM_GetAudioStartSample(SFTIM sftim, Sint32 sample_frequency) {
    Sint32 audio_start_sample;

    if (sftim->audio_sample_presentation_timestamp < 0) {
        return -1;
    }
    audio_start_sample = UTY_MulDiv(sftim->audio_sample_presentation_timestamp, sample_frequency, 22500);
    sftim_as_pts = sftim->audio_sample_presentation_timestamp;
    sftim_a_sample = audio_start_sample;
    return audio_start_sample;
}
