// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 2 ONLY | game > effects > effect_part_track_readers_f2.c */
/* Effects: reading where a part is, how big it is and how it is turned from its tracks. */

#include "common.h"

/* What a part's tracks give: where it is, how big it is and how it is turned. */
typedef struct {
    f32 translation[3];
    f32 scale[3];
    s16 angle[4];
} PieceChannels;

/* An effect, as the function that builds its parts reads it. */
typedef struct {
    u8 pad0[4];
    u8 flags;               /* 0x004: bit 7 makes the piece follow its own angles instead of the camera */
    u8 pad5[0x10 - 5];
    s16 frame;              /* 0x010: the frame of the program's tracks */
    u8 pad12[0x44 - 0x12];
    f32 pos[3];             /* 0x044 */
    u8 pad50[0x80 - 0x50];
    f32 camOffset[3];       /* 0x080 */
    u8 pad8C[0x94 - 0x8C];
    s16 spin;               /* 0x094 */
    u8 pad96[0x1F0 - 0x96];
    f32 *matrix;            /* 0x1F0: the matrix its offset is rotated by (0: none) */
    u8 **tracks;            /* 0x1F4: its track data (a pointer to the data's base at 0x1C) */
    u8 pad1F8[0x206 - 0x1F8];
    u16 trackGroup;         /* 0x206 */
    f32 color[3];           /* 0x208 */
} JointProgram;

/* One animation channel of a track: where its keys are, how many and which quantity it drives. */
typedef struct {
    s32 keys;               /* 0x00: offset of its keys from the data base */
    s16 count;              /* 0x04 */
    s16 kind;               /* 0x06: 0 to 2 scale, 3 to 5 angles, 6 to 8 position */
} TrackChannel;

f32 Key_Interpolate(void *keys, s32 frame, s32 n);
void Effect_SampleTrackPose(JointProgram *p, PieceChannels *out, u16 group, s32 index);

/* Samples every channel of one part's tracks at the effect's frame into out: position and scale (the key's value over
   16) and the three angles as 16-bit turns.
   File 2 only. */
void Effect_SampleTrackPose(JointProgram *p, PieceChannels *out, u16 group, s32 index) {
    u8 *base = (u8 *)p->tracks[28 / 4];
    u8 *track = base + *(s32 *)(base + group * 20);
    TrackChannel *ch;
    u8 *keys;
    s32 i;

    track += index * 8;
    ch = (TrackChannel *)(base + *(s32 *)track);
    for (i = 0; i < track[7]; i++, ch++) {
        keys = base + ch->keys;
        switch (ch->kind) {
        case 0:
            out->scale[0] = Key_Interpolate(keys, p->frame, ch->count) / 16.0f;
            break;
        case 1:
            out->scale[1] = Key_Interpolate(keys, p->frame, ch->count) / 16.0f;
            break;
        case 2:
            out->scale[2] = Key_Interpolate(keys, p->frame, ch->count) / 16.0f;
            break;
        case 3:
            out->angle[0] =
                (u32)(0.5f + 65536.0f * (0.02197265625f * Key_Interpolate(keys, p->frame, ch->count)) / 360.0f);
            break;
        case 4:
            out->angle[1] =
                (u32)(0.5f + 65536.0f * (0.02197265625f * Key_Interpolate(keys, p->frame, ch->count)) / 360.0f);
            break;
        case 5:
            out->angle[2] =
                (u32)(0.5f + 65536.0f * (0.02197265625f * Key_Interpolate(keys, p->frame, ch->count)) / 360.0f);
            break;
        case 6:
            out->translation[0] = Key_Interpolate(keys, p->frame, ch->count) / 16.0f;
            break;
        case 7:
            out->translation[1] = Key_Interpolate(keys, p->frame, ch->count) / 16.0f;
            break;
        case 8:
            out->translation[2] = Key_Interpolate(keys, p->frame, ch->count) / 16.0f;
            break;
        }
    }
}
