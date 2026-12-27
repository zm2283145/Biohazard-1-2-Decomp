/* BOTH GAMES | engine > models and animation > thingdef.c */
/* Two getters over a thing's entry in its kind's table (thing definition), then most of the file: the room's sounds
   and reverb. They are set up from the room data, run once a frame, and ended when the player leaves the room. The
   file name covers only the two getters; the sound code sits here because it follows them in the program. */
#include "common.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"

/* The room's sounds (up to 4, from the room data) and its reverb. */
typedef struct {
    u8 used;            /* 0x00 */
    u8 unk1;            /* 0x01 */
    u16 unk2;           /* 0x02: 0x8000 loops */
    u16 unk4;           /* 0x04: & 0xF its kind */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u8 unk14[0x1C - 0x14];
} RoomSoundDef;         /* 0x1C */

typedef struct RoomSound {
    s8 active;          /* 0x00 */
    s8 loop;            /* 0x01 */
    s8 unk2;            /* 0x02 */
    s8 kind;            /* 0x03 */
    s8 unk4[4];         /* 0x04 */
    u8 unk8[0x24 - 8];
    RoomSoundDef *def;  /* 0x24 */
    void (*fn)(struct RoomSound *s); /* 0x28: per kind */
    f32 pos[3];         /* 0x2C */
    s16 unk38;          /* 0x38 */
    u8 unk3A[2];
} RoomSound;            /* 0x3C */

extern RoomSound gRoomSounds[4];

/* The sound work (pools.c's Work3941A0): the room's sounds and reverb. */
typedef struct {
    u8 unk0[0xD00];
    RoomSoundDef amb[4];    /* 0xD00 */
    u8 unkD70[3];
    u8 reverbDelay;         /* 0xD73 */
    s32 reverbDepth;        /* 0xD74: 0: 0x300 */
    u8 reverbFeedback;      /* 0xD78 */
} SoundWork;

extern SoundWork D_003941A0;
#ifdef VERSION_F2   /* File 2's names: the sound work is inside D_395890 */
#define D_003941A0 (*(SoundWork *)D_395890)
#define init_room_sound_records_and_cue func_001B8E30
#define D_002170D0 D_0021C9A0
extern u8 D_395890[];
#endif
extern void (*D_002170D0[])(RoomSound *s);
s32 flSndSetRev(u32 core, u32 mode, s32 depth, s32 delay, s32 feedback);
void attenuate_spatial_sound_and_request(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag);
s32 copy_sound_source_position(void *obj, f32 *pos);

#ifdef VERSION_F2
void f2_func_001B9240();
#endif

#ifdef VERSION_F2
void func_001B9520();

void update_following_room_sound();
#else
void service_room_sound_following_actor();

void service_room_sound_retrigger();

void service_room_sound_spatial();
#endif

#ifdef VERSION_F2
void (*D_0021C9A0[18])(RoomSound *s) = {
    (void (*)(RoomSound *s))f2_func_001B9240,
    (void (*)(RoomSound *s))func_001B9520,
    (void (*)(RoomSound *s))update_following_room_sound,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};
#else
void (*D_002170D0[18])(RoomSound *s) = {
    (void (*)(RoomSound *s))service_room_sound_spatial,
    (void (*)(RoomSound *s))service_room_sound_retrigger,
    (void (*)(RoomSound *s))service_room_sound_following_actor,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};
#endif

/* Tells whether byte 6 of the actor's resource definition is set.
   Both games. */
s32 test_thing_def_flag_nonzero(Thing *t) {
    return gThingKinds[t->kind].defs[t->def].unk6 != 0;
}

/* Returns the variant byte of the actor's resource definition.
   Both games. */
s8 read_thing_variant_signed(Thing *t) {
    return gThingKinds[t->kind].defs[t->def].variant;
}

/* Sets the room's up to four sounds up from the room data, and the reverb; hangs when a sound's kind has no function.
   Returns 0.
   Both games. */
s32 init_room_sound_records_and_cue(void) {
    RoomSound *s;
    RoomSoundDef *d;
    s32 depth;
    s32 i;

    for (i = 0; i < 4; i++) {
        s = &gRoomSounds[i];
        d = &D_003941A0.amb[i];
        s->active = 0;
        s->unk4[3] = 0;
        s->unk4[2] = 0;
        s->unk4[1] = 0;
        s->unk4[0] = 0;
#ifdef VERSION_F2   /* File 2 leaves out the sounds whose 0x8000 bit is set */
        if (!(d->unk2 & 0x8000) && d->used != 0) {
#else
        if (d->used != 0) {
#endif
            s->active = 1;
            s->loop = (d->unk2 & 0x8000) != 0;
            s->unk2 = d->unk2;
            s->kind = d->unk4 & 0xF;
            s->def = d;
            s->fn = D_002170D0[s->kind];
            s->unk38 = d->unk1;
            *(Vec3 *)s->pos = *(Vec3 *)d->pos;
            if (s->fn == NULL) {
                for (;;) {
                }
            }
        }
    }
    depth = D_003941A0.reverbDepth;
    if (depth == 0) {
        depth = 0x300;
    }
    flSndSetRev(1, 4, depth, D_003941A0.reverbDelay, D_003941A0.reverbFeedback);
    return 0;
}

/* Once a frame: runs the function of each of the room's sounds.
   Both games. */
void service_active_room_sounds(void) {
    RoomSound *s;
    s32 i;

    for (s = gRoomSounds, i = 0; i < 4; i++, s++) {
        if (s->active != 0) {
            s->fn(s);
        }
    }
}

/* Clears one 0x3C-byte room sound work record.
   Both games. */
void clear_one_room_sound_work_record(void *p) {
    memset(p, 0, sizeof(RoomSound));
}

/* Leaving the room: the sounds that don't loop play their end, then all are cleared.
   File 1 only. */
void end_room_sounds_and_clear(void) {
    f32 pos[4];
    s32 i;
    RoomSound *s;
    s32 k;

    for (i = 0; i < 4; i++) {
        s = &gRoomSounds[i];
        if (s->active != 0 && s->loop == 0) {
            k = s->kind;
            if (k == 0) {
                if (s->def != NULL) {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, s->def->pos, 1, 0, 0);
                } else {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, s->pos, 1, 0, 0);
                }
            } else if ((s8)k == 2) {
                if (copy_sound_source_position(s->def, pos) != 0) {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, pos, 1, 0, 0);
                } else {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, NULL, 1, 0, 0);
                }
            }
        }
    }
    memset(gRoomSounds, 0, sizeof(gRoomSounds));
}

/* Where an object is, by its type: the position of types 0-3 and 9, type 5's at 0x70; 0 (and zeros) for the rest.
   Both games. */
s32 copy_sound_source_position(void *obj, f32 *pos) {
    DrawObjFull *o = obj;
    s32 found = 1;

    switch (o->type) {
    case 0:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        break;
    case 1:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        break;
    case 2:
    case 3:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        break;
    case 5:
        *(Vec3 *)pos = *(Vec3 *)((u8 *)o + 0x70);
        break;
    case 9:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        break;
    case 4:
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    default:
        pos[2] = 0.0f;
        pos[1] = 0.0f;
        pos[0] = 0.0f;
        found = 0;
        break;
    }
    return found;
}
