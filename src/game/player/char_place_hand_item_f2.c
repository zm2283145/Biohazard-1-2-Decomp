// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_place_hand_item_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Where File 2 puts the item in the hand. */

#include "common.h"
#include "char_place_hand_item_f2.h"

HeldSpecial D_007283A0[3] = {
    {{{0.0f, 20.0f, 0.0f}, {0.0f, 20.0f, 0.0f}}, {{0, 0, 0, 0}, {0, 0, 0, 0}}, 0x15, {0, 0, 0}},
    {
        {{-0.748f, -7.396f, -18.974f}, {2.617f, -7.569f, -22.431f}},
        {{0xEBE6, 0x293A, 0x964F, 0}, {0xECB3, 0x2F17, 0x9D96, 0}},
        0x0F,
        {0, 0, 0},
    },
    {
        {{-4.147f, -6.357f, -19.793f}, {-0.153f, -10.66f, -25.535f}},
        {{0x57B2, 0x5771, 2296, 0}, {0xEF1E, 0x2E74, 0xA0A7, 0}},
        0x0F,
        {0, 0, 0},
    },
};

/* Places the item in the hand: at the hand's bone, with the turn and offset of the weapon and the character's size.
   File 2 only. */
void Char_PlaceHandItem(HandChar *o, u8 item, s32 which) {
    f32 **list;
    f32 p[3];
    f32 m[16];
    HandItemModel *it;
    u8 bone = which;
    f32 **b;
    HeldWeapon *e;
    u16 *r;
    s32 special;
    s32 group;

    if (item == 0) {
        return;
    }
    it = D_003967EC[item].model;
    if (it == NULL) {
        return;
    }
    if (o->model == NULL) {
        return;
    }
    list = o->model->bones;
    special = o->special;
    if (special != 0) {
        bone = D_007283C8[(u8)special].bone;
    }
    b = &list[bone];
    if (*b == NULL) {
        return;
    }
    flmatInit(m);
    *(Mat44 *)it->mat = *(Mat44 *)*b;
    flvecNormalize(&it->mat[0]);
    flvecNormalize(&it->mat[4]);
    flvecNormalize(&it->mat[8]);
    e = &gWeapons[(u16)Item_GetWeaponKind(item)];
    if (e == NULL) {
        return;
    }
    group = o->motionGroup;
    *(Vec3 *)p = e->ofs[group];
    r = e->rot[group];
    special = o->special;
    if (special != 0) {
        *(Vec3 *)p = *(Vec3 *)D_007283A0[(u8)special].ofs[group];
        r = D_007283A0[(u8)special].rot[group];
    }
    p[0] *= o->scale[0];
    p[1] *= o->scale[1];
    p[2] *= o->scale[2];
    if (special == 0 && bone == 15) {
        p[0] *= -1.0f;
    }
    if (o->unk544 & 2) {
        flmatMul(it->mat, it->grip, it->mat);
        flmatGetTrans(it->pos, it->mat);
        return;
    }
    if (o->motionKind == 0x80 && D_006E5945[o->weaponKind].kind == 0xC) {
        flmatSetXYZ33(m, -0.22048745f, -0.9082519f, 0.21052162f);
        m[12] = -6.246f;
        m[13] = -6.902f;
        m[14] = 6.086f;
        if (bone == 15) {
            m[0] *= -1.0f;
            m[4] *= -1.0f;
            m[8] *= -1.0f;
        }
        flmatMul(it->mat, m, it->mat);
        flmatGetTrans(it->pos, it->mat);
        return;
    }
    flmatSetXYZ33(m, 6.2831855f * (s32)r[0] / 65536.0f, 6.2831855f * (s32)r[1] / 65536.0f,
                  6.2831855f * (s32)r[2] / 65536.0f);
    m[12] = p[0];
    m[13] = p[1];
    m[14] = p[2];
    if (o->special == 0 && bone == 15) {
        m[0] *= -1.0f;
        m[4] *= -1.0f;
        m[8] *= -1.0f;
    }
    flmatMul(it->mat, m, it->mat);
    flmatGetTrans(it->pos, it->mat);
}
