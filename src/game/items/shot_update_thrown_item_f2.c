// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > shot_update_thrown_item_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* A thrown item in File 2. */

#include "common.h"
#include "shot_update_thrown_item_f2.h"

ThrownEnd D_00717500[10] = {
    {0x72, 0x69, 0x12}, {0x9C, 0x65, 0x12}, {0x9F, 0x64, 0x12}, {0x9D, 0, 0x12}, {0x9E, 0, 0x12},
    {0x9B, 0, 0x12},    {0, 0, 0},          {0, 0, 0},          {0, 0, 0},       {0, 0, 0},
};

/* Lets a thrown item fly, turn and bounce; one that breaks makes its sound and shot when it lands.
   File 2 only. */
void Shot_UpdateThrownItem(ItemShot *w) {
    Vec3 at;
    Vec3 out;
    u8 floor;
    u8 what;
    s32 i;
    f32 high;
    ThrownItem *item = gRoomItems[w->item].obj;
    ShotTouch *t;

    if (item == NULL || (item->flags & 0x20000)) {
        w->step = 0xFF;
    }
    t = &w->touch;
    switch (w->step) {
    case 0:
        w->step++;
        w->visible = 0;
        w->timer = 60;
        w->vel = item->vel;
        *(ShortVec4 *)w->spin = *(ShortVec4 *)item->spin;
        item->rot[1] += w->rot[1];
    case 1:
        w->timer -= (s16)(1 << gOptions.halfRate);
        if (w->timer < 0) {
            w->step++;
        } else if ((what = w->touch.what) != 0) {
            switch (item->id) {
            case 0x72:
                at = w->pos;
                at.y = 3.0f + Coll_GetFloorHeight(&at, &floor, 0xFF);
                if (floor != 0xFF) {
                    create_shot(w->owner, 0, 0x14, 0x6A, 0, &at, 2);
                    Light_SpawnFollowFlash(w->owner, &at);
                }
            case 0x9C:
            case 0x9F:
            case 0x9D:
            case 0x9E:
            case 0x9B:
                for (i = 0; i < 6; i++) {
                    if (item->id == D_00717500[i].id) {
                        if (t->who[0] == 0xFF && t->who[1] == 0xFF && t->who[2] == 0xFF && t->who[3] == 0xFF &&
                            (t->what == 1 || t->what == 2)) {
                            route_packed_sound_byte(w, D_00717500[i].sound);
                        }
                        if (*(u8 *)D_00717501[i] != 0) {
                            w->touch.flags &= ~1;
                            Sound_StartFromBank(w, *(u8 *)D_00717501[i], 0);
                        }
                        break;
                    }
                }
                w->step++;
                break;
            default:
                if (w->touch.who[0] == 0xFF && w->touch.who[1] == 0xFF && w->touch.who[2] == 0xFF &&
                    w->touch.who[3] == 0xFF) {
                    if (what == 1) {
                        flvecOuterProduct(&out, &w->side, &w->vel);
                        Vec3_Scale((f32 *)&out, (f32 *)&out, 2.0f);
                        flvecOuterProduct(&out, &out, &w->side);
                        Vec3_Sub((f32 *)&out, (f32 *)&out, (f32 *)&w->vel);
                        w->vel.x = 0.3f * out.x;
                        w->vel.z = 0.3f * out.z;
                    } else {
                        w->step++;
                    }
                } else {
                    w->vel.x *= -0.3f;
                    w->vel.z *= -0.3f;
                }
                break;
            }
            w->touch.what = 0;
        }
        high = Coll_GetFloorHeight(&w->pos, &floor, 0xFF);
        if (w->vel.y < 0.0f && floor != 0xFF && w->pos.y < high && item != NULL) {
            item->flags |= 0x40000000;
        }
        w->vel.y -= gOptions.halfRate ? 2.0f : 1.0f;
        Vec3_Add((f32 *)&w->pos, (f32 *)&w->pos, (f32 *)&w->vel);
        item->pos = w->pos;
        item->rot[0] += w->spin[0];
        item->rot[1] += w->spin[1];
        item->rot[2] += w->spin[2];
        return;
    case 2:
        if (item != NULL) {
            item->flags |= 0x40000000;
        }
        break;
    }
    w->touch.flags |= 1;
    w->life = 1;
}
