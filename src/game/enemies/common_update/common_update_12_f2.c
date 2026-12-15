/* FILE 2 ONLY | game > enemies > common update > common_update_12_f2.c */
/* Turning, timers and which machine runs an enemy online. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "thing.h"

extern u8 D_0071A000[];
extern u8 D_0071A004[];
extern s16 D_0071A008[];
extern u8 D_00760610[];
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end);
u8 *decode_three_signed18bit_xyz_fields_to_integer_words_candidate(s32 *out, u8 *src, s32 mode, u8 *flag);
u8 *func_006EFE00(u8 *a);

/* Writes the actor's four action bytes, heading and encoded position into the shared message. */
void func_006EBDD0(ActorF2 *a) {
    u16 i;
    s8 end;

    for (i = 0; i < 4; i++) {
        D_0071A000[i + 4] = a->act[i];
    }
    D_0071A008[0] = a->rot[1];
    end = 0;
    encode_float_xyz(a->pos, D_00760610, 0, &end);
}

/* Copies a byte into a record and into the record found for it; returns the record, or NULL when none is found. */
u8 *func_006ED5A0(u8 *a, u8 *b) {
    u8 *r;

    a[0x2A] = b[1];
    r = func_006EFE00(a);
    if (r == NULL) {
        return NULL;
    }
    r[0xC48] = b[1];
    return r;
}

/* Copies the actor's position as integers into a network record and encodes it into the shared message. */
void func_006ED740(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    end = 0;
    encode_float_xyz(a->pos, D_0071A004, 0, &end);
}

/* Decodes a network record's position from the stream and takes its byte 0x40, health (0x1C) and byte 0x45 from stream
   bytes 7 to 0xA. */
s32 func_006EF880(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src, 0, &flag);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk1C = *(s16 *)(src + 8);
    rec->unk45 = src[0xA];
    rec->unk40 = src[7];
    return 0;
}

/* Decodes a network record's position from the stream and takes its bytes 0x2A and 0x40 from stream bytes 7 and 8. */
s32 func_006EF900(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src, 0, &flag);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk2A = src[7];
    rec->unk40 = src[8];
    return 0;
}
