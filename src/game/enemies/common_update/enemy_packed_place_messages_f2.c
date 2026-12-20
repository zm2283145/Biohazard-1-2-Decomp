/* FILE 2 ONLY | game > enemies > common update > enemy_packed_place_messages_f2.c */
/* File 2's online messages that carry an enemy's position packed into bits: messages 34, 50, 53, 78 and 79. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "thing.h"
#include "enemy_update.h"

extern u8 gNetMsg[];
extern u8 D_0071A004[];
extern s16 D_0071A008[];
extern u8 D_00760610[];
u8 *decode_int_xyz(s32 *out, u8 *src, s32 mode, u8 *flag);
u8 *Enemy_FindActiveOfSet(u8 *a);

/* Message 34, write: puts the enemy's four action numbers, heading and packed position in the message.
   File 2 only. */
void Enemy_WriteActionPlaceMsg34(ActorF2 *a) {
    u16 i;
    s8 end;

    for (i = 0; i < 4; i++) {
        gNetMsg[i + 4] = a->act[i];
    }
    D_0071A008[0] = a->rot[1];
    end = 0;
    encode_float_xyz(a->pos, D_00760610, 0, &end);
}

/* Message 50, apply: copies the byte of the message into the set and into the enemy found for it. Returns the enemy or
   NULL.
   File 2 only. */
u8 *Enemy_ApplyNumberByteMsg50(u8 *a, u8 *b) {
    u8 *r;

    a[0x2A] = b[1];
    r = Enemy_FindActiveOfSet(a);
    if (r == NULL) {
        return NULL;
    }
    r[0xC48] = b[1];
    return r;
}

/* Message 53, write: puts the enemy's position in its set and the packed position in the message.
   File 2 only. */
void Enemy_WritePlaceMsg53(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->posX = (s32)a->pos[0];
    rec->posY = (s32)a->pos[1];
    rec->posZ = (s32)a->pos[2];
    end = 0;
    encode_float_xyz(a->pos, D_0071A004, 0, &end);
}

/* Message 78, apply: gives a set the packed position, health and two bytes of the message.
   File 2 only. */
s32 Enemy_ApplySetHealthMsg78(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_int_xyz(pos, src, 0, &flag);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk1C = *(s16 *)(src + 8);
    rec->unk45 = src[0xA];
    rec->unk40 = src[7];
    return 0;
}

/* Message 79, apply: gives a set the packed position and two bytes of the message.
   File 2 only. */
s32 Enemy_ApplySetBytesMsg79(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_int_xyz(pos, src, 0, &flag);
    rec->posX = pos[0];
    rec->posY = pos[1];
    rec->posZ = pos[2];
    rec->unk2A = src[7];
    rec->unk40 = src[8];
    return 0;
}
