// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > room items > room_items_3.c */
/* GAME.BIN: drawing the enemies. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "scene.h"

typedef struct Effect {
    s8 active;          /* 0x000 */
    s8 visible;
    u8 unk2[0xE - 2];
    s16 unkE;           /* 0x00E */
    u8 unk10[0x18 - 0x10];
    void (*draw)(struct Effect *e); /* 0x018 */
    struct Effect *next; /* 0x01C */
    u8 unk20[0x200 - 0x20];
    u8 unk200[0x3C];    /* 0x200 */
    u32 flags;          /* 0x23C */
    u8 owner;           /* 0x240 */
} Effect;

typedef struct {
    u8 unk0[0x28];
    u16 player;         /* 0x28: 1-4 */
    u8 unk2A[0x3C - 0x2A];
} EffectOwner;
extern s8 D_0048C02A[];
extern Effect *gLastItemObj;          /* effects in use */
extern EffectOwner gRoomItems[];
extern DrawObjFull gPlayers[8];   /* the players */
extern u8 D_003AEF74[];             /* match: an array, so it is not read through gp */

s8 func_005902F0(f32 *pos, s8 range);
u32 ItemObj_GetTypeFlags(void *o, u32 mask);   /* roomitems.c (an ItemObj) */
s32 DrawCb_AddByCameraDistance();
void render_queued_resource_instance_with_position_state_candidate(void *e);
void flSetRenderState(s32 cmd, u32 arg);
void publish_base_lighting_block(void);
void render_or_enqueue_active_resource(void);

#ifdef VERSION_F2
#define render_or_enqueue_active_resource f2_func_00564CA0
DrawObjFull *Npc_FindByModel(s32 n);   /* the characters after the four local players */
#endif

Vec3 D_006D5C00[4] = {
    { 0.0f, 0.0f, -1.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f },
    { 0.0f, -1.0f, 0.0f },
};

/* Draws the effects (0x250-byte objects): queued by distance, seen only by their owner, or lit by a
   white copy of the first light.
   Both games. */
void render_or_enqueue_active_resource(void) {
    Light l;
    Effect *e;
#ifdef VERSION_F2
    s16 p;
#else
    u16 p;
#endif
    DrawObjFull *o;

    if (D_0048C02A[0] != 0) {
        return;
    }
    memcpy(&l, &D_00305FA0.b[0], sizeof(Light));
    l.w[3] = 1.0f;
    l.w[2] = 1.0f;
    l.w[1] = 1.0f;
    l.w[11] = 1.0f;
    l.w[10] = 1.0f;
    l.w[9] = 1.0f;
    for (e = gLastItemObj; e != NULL; e = e->next) {
        if (e->active == 0 || e->visible == 0) {
            continue;
        }
        if (ItemObj_GetTypeFlags(e, 0x04000000) != 0) {
            DrawCb_AddByCameraDistance(render_queued_resource_instance_with_position_state_candidate, e, e->unk200);
        } else if (e->flags & 0x20000) {
#ifdef VERSION_F2 /* File 2 draws them only while their owner is seen, whoever it is */
            p = (s16)gRoomItems[e->owner].player - 1;
            if ((s16)p >= 0) {
                if ((s16)p < 4) {
                    o = &gPlayers[(s16)p];
                } else {
                    o = Npc_FindByModel((s16)p - 4);
                }
                if (o != NULL && o->active != 0 && (u8)o->drawn != 0) {
                    flSetRenderState(0x67, o->fadeColor);
                    e->draw(e);
                    flSetRenderState(0x67, -1);
                }
            }
#else
            p = gRoomItems[e->owner].player - 1;
            if (p < 4) {
                o = &gPlayers[p];
                if (o->kind == D_003AEF74[0] || func_005902F0(o->pos, 1) == 0) {
                    flSetRenderState(0x67, o->fadeColor);
                    e->draw(e);
                    flSetRenderState(0x67, -1);
                }
            } else {
                e->draw(e);
            }
#endif
        } else {
            if (e->flags & 0x1000) {
                memcpy(&l.w[13], &D_006D5C00[e->unkE], sizeof(Vec3));
                flSetRenderState(0x5A, (u32)&l);
            }
            e->draw(e);
            if (e->flags & 0x1000) {
                publish_base_lighting_block();
            }
        }
    }
    publish_base_lighting_block();
}
