/* FILE 2 ONLY | game > effects > effects_6_f2.c */
/* Effects: reading where a part is, how big it is and how it is turned from its tracks. */

#include "common.h"

#ifdef NON_MATCHING   /* 96 words: the original writes out the angle conversion and the division in each case */
/* One animation channel of a track: where its keys are, how many and which quantity it drives. */
typedef struct SceneTrack {
    s32 keys; /* 0x00: offset of its keys from the data base */
    s16 count; /* 0x04 */
    s16 channel; /* 0x06: 0 to 2 scale, 3 to 5 angles, 6 to 8 position */
} SceneTrack;

/* A part's tracks: where their channels start (an offset from the data base) and how many there are. */
typedef struct SceneTrackSet {
    s32 tracks; /* 0x00 */
    u8 pad04[3];
    u8 count; /* 0x07 */
} SceneTrackSet;

/* What a part's tracks give: where it is, how big it is and how it is turned. */
typedef struct PieceChannels {
    f32 unk0[3]; /* 0x00: position (channels 6 to 8) */
    f32 unkC[3]; /* 0x0C: scale (channels 0 to 2) */
    s16 angle[3]; /* 0x18: channels 3 to 5, in 1/65536 of a turn */
} PieceChannels;

/* An effect, as the function that builds its parts reads it. */
typedef struct SceneObject {
    u8 pad000[0x10];
    s16 frame; /* 0x010 */
    u8 pad012[0x1F4 - 0x12];
    u8 *animation; /* 0x1F4: its animation block; the animation file starts at the pointer at 0x1C */
} SceneObject;

f32 Key_Interpolate(void *keys, s32 frame, s32 n);

/* Samples every channel of one part's tracks at the effect's frame into out: position and scale (the key's value over
   16) and the three angles as 16-bit turns. */
void sample_scene_track_group_into_piece_scale_translation_and_angle_channels(SceneObject *obj, PieceChannels *out,
    u32 group, s32 sub) {
    u8 *file = *(u8 **)(obj->animation + 0x1C);
    SceneTrackSet *set = (SceneTrackSet *)(file + *(s32 *)(file + (group & 0xFFFF) * 0x14) + sub * 8);
    SceneTrack *track = (SceneTrack *)(file + set->tracks);
    s32 i;

    for (i = 0; i < set->count; i++, track++) {
        u8 *keys = file + track->keys;

        switch (track->channel) {
        case 0:
            out->unkC[0] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 1:
            out->unkC[1] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 2:
            out->unkC[2] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 3:
            out->angle[0] = 0.5f + 65536.0f * (0.021972656f * Key_Interpolate(keys, obj->frame, track->count)) / 360.0f;
            break;
        case 4:
            out->angle[1] = 0.5f + 65536.0f * (0.021972656f * Key_Interpolate(keys, obj->frame, track->count)) / 360.0f;
            break;
        case 5:
            out->angle[2] = 0.5f + 65536.0f * (0.021972656f * Key_Interpolate(keys, obj->frame, track->count)) / 360.0f;
            break;
        case 6:
            out->unk0[0] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 7:
            out->unk0[1] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 8:
            out->unk0[2] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        }
    }
}
#endif
