/* GAME.BIN: scenario changes to placed enemies and their live actors. */

#include "common.h"
#include "ver.h"
#include "game.h"
#include "thing.h"

extern EnemySet D_0071A030[0x100];
extern Thing D_003FFCA0[50];

/* Apply the script parameters to inactive type 0x35 entries and any actors already in the room. */
s32 script_op_arm_type35_records(s32 *args) {
    u8 owner;
    s16 hp;
    s32 param2;
    s32 param1;
    s32 i;
    EnemySet *entry;
    Thing *t;

    owner = args[0];
    param2 = args[1];
    hp = args[2];
    param1 = args[3];
    if (owner <= 0 || hp <= 0) {
        return 0;
    }
    for (i = 0, entry = D_0071A030; i < 0x100; i++, entry++) {
        if (entry->unk2A == owner && entry->type == 0x35 && entry->unk2F[0] == 0) {
            entry->hp = hp;
            entry->unk2F[0] = 1;
            entry->unk2F[1] = param1;
            entry->unk2F[2] = param2;
        }
    }
    for (i = 0, t = D_003FFCA0; i < 50; i++, t = (Thing *)((u8 *)t + VER(0xD90, 0xDB0))) {
        if (t->active != 0 && FIELD(t, u8, VER(0xC2B, 0xC48)) == owner && t->kind == 0x35 && t->unkBAC[0] == 0) {
            t->hp = hp;
            t->unkBAC[0] = 1;
            t->unkBAC[1] = param1;
            t->unkBAC[2] = param2;
        }
    }
    return 0;
}

/* Only the first matching entry gets the new position and heading. */
s32 script_op_update_matching_scene_record_transform(u32 *args) {
    u16 yaw;
    s16 i;
    EnemySet *entry;
    s32 x;
    u8 selector;
    s32 y;
    u8 flag;
    s32 z;

    x = args[2];
    y = args[3];
    z = args[4];
    yaw = args[5];
    flag = args[0];
    selector = args[1];
    entry = D_0071A030;
    for (i = 0; i < D_0048BF60.unkBE; i++, entry++) {
        if (entry->flag == flag) {
            if (entry->unk2D == selector) {
                entry->pos[0] = x;
                entry->pos[1] = y;
                entry->pos[2] = z;
                entry->rot[1] = yaw;
                break;
            }
        }
    }
    return 0;
}
