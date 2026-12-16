// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > lights > lights.c */
/* GAME.BIN: the scene's lights, fog and camera defaults. */

#include "common.h"
#include "options.h"
#include "scene.h"
#include "object.h"
#include "model.h"
#include "enemy.h"
#include "camera.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_parts.h"

/* A light of the room (0x38 bytes). */
typedef struct {
    u8 on;              /* 0x00 */
    u8 group;           /* 0x01: 0: any */
    u8 kind;            /* 0x02: (the second set) 0 point, 2 off, 3/4 ... */
    u8 pad3;
    f32 color[4];       /* 0x04 */
    f32 unk14[4];       /* 0x14 */
    f32 pos[3];         /* 0x24 */
    f32 range;          /* 0x30: its falloff (0: off) */
    f32 reach;          /* 0x34: (the second set) how far it reaches */
} RoomLight;

/* Clears n bytes (the game's inline loop). */
#define CLEAR(p, n)                                                                         \
    {                                                                                       \
        u8 *q_ = (u8 *)(p);                                                                 \
        s32 n_ = (n);                                                                       \
        if (q_ != NULL) {                                                                   \
            do {                                                                            \
                *q_++ = 0;                                                                  \
            } while (--n_ != 0);                                                            \
        }                                                                                   \
    }

/* The characters' light for drawing in room group g: the brightest at the group's point (or the
   own light set, publish_global_light_parameter_blocks). */
typedef struct {
    u8 unk0[0x2B38];
    u8 groupArg[0x18];      /* 0x2B38 */
    f32 groupPos[0x18][3];  /* 0x2B50 */
} RoomGroups;

extern s8 D_0023BF64;
extern s8 D_0023BF60;
extern RoomLight D_007131A0[64];
extern RoomLight D_007123A0[64];     /* the second set (the two strongest light the characters) */
extern u8 D_00712320[0x80];
extern Vec3 D_006EC0C8;         /* the direction lights point at angle 0 */

/* out = a + b, each component kept within 0..1 (light colours). */

extern s8 D_0048BF88[];
extern u8 D_00343340[];         /* (SUBMAIN.BIN) the blob shadow's draw callback */
extern f32 D_00239CDC;          /* pi / 2 */
extern f32 D_00239CE0;
extern s16 D_0023AE8C;          /* -1, -1 */
extern RoomGroups D_00470090;

void *memset(void *p, s32 c, u32 n);
f32 score_light_payload(f32 *l, f32 *p);
void flSetRenderState(s32 cmd, u32 arg);
void func_00340310(s32 x, s32 y, s32 z, Mat44 *m);     /* SUBMAIN.BIN: rotation from angles */
void func_00340560(Vec3 *out, Vec3 *to, Vec3 *from);    /* SUBMAIN.BIN */
void func_00347830(DrawObjFull *o);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void select_top_two_eligible_lights(f32 *p, s32 group);
void publish_global_light_parameter_blocks(void);
void *func_00680880(void);

void func_0067ED70(void);
#ifdef NON_MATCHING   /* 58 of 325 words differ: the same stores and values, but the compiler schedules the constant loads (0x4304, 0x6F9 as float) and the colour stores in a different order */
void func_0067ED70(void) {
    D_00305FA0.a[0].w[7] = 0;
    D_00305FA0.a[0].w[6] = 0;
    D_00305FA0.a[0].w[3] = 1.0f;
    D_00305FA0.a[0].w[20] = 100.0f;
    D_00305FA0.a[0].w[2] = 1.0f;
    D_00305FA0.a[0].w[1] = 1.0f;
    D_00305FA0.a[0].w[5] = 0;
    D_00305FA0.a[0].w[0] = 0;
    D_00305FA0.a[0].w[18] = 0;
    D_00305FA0.b[1].w[17] = 132.0f;
    D_00305FA0.a[0].w[17] = 0;
    D_00305FA0.b[1].w[18] = 340.0f;
    D_00305FA0.a[0].w[16] = 0;
    D_00305FA0.a[0].w[19] = 0;
    D_00305FA0.a[0].w[21] = 0;
    D_00305FA0.b[1].w[16] = 1785;
    D_00305FA0.a[1].w[7] = 0;
    D_00305FA0.a[1].w[6] = 0;
    D_00305FA0.a[1].w[5] = 0;
    D_00305FA0.a[1].w[13] = 0;
    D_00305FA0.a[1].w[14] = 0;
    D_00305FA0.a[1].w[15] = -1.0f;
    D_00305FA0.a[1].w[0] = 0;
    D_00305FA0.a[2].w[7] = 0;
    D_00305FA0.a[2].w[6] = 0;
    D_00305FA0.a[2].w[5] = 0;
    D_00305FA0.a[2].w[13] = 0;
    D_00305FA0.a[2].w[14] = 0;
    D_00305FA0.a[2].w[15] = -1.0f;
    D_00305FA0.a[2].w[0] = 0;
    D_00305FA0.enable[0] = 2;
    D_00305FA0.enable[2] = 1;
    D_00305FA0.enable[1] = 1;
    D_00305FA0.enable[3] = 1;
    D_00305FA0.b[0].w[7] = 0;
    D_00305FA0.b[0].w[6] = 0;
    D_00305FA0.b[0].w[5] = 0;
    D_00305FA0.b[0].w[13] = 0;
    D_00305FA0.b[0].w[14] = 0;
    D_00305FA0.b[0].w[15] = -1.0f;
    D_00305FA0.b[0].w[0] = 0;
    D_00305FA0.b[1].w[3] = 1.0f;
    D_00305FA0.b[1].w[2] = 1.0f;
    D_00305FA0.b[1].w[1] = 1.0f;
    D_00305FA0.b[1].w[7] = 0;
    D_00305FA0.b[1].w[6] = 0;
    D_00305FA0.b[1].w[5] = 0;
    D_00305FA0.b[1].w[13] = 0;
    D_00305FA0.b[1].w[14] = 0;
    D_00305FA0.b[1].w[15] = -1.0f;
    D_00305FA0.b[2].w[15] = -1.0f;
    D_00305FA0.b[1].w[0] = 0;
    D_00305FA0.a[1].w[19] = 0;
    D_00305FA0.a[1].w[21] = 0;
    D_00305FA0.b[2].w[11] = 0;
    D_00305FA0.b[2].w[10] = 0;
    D_00305FA0.b[2].w[9] = 0;
    D_00305FA0.b[2].w[3] = 1.0f;
    D_00305FA0.b[2].w[2] = 1.0f;
    D_00305FA0.b[2].w[1] = 1.0f;
    D_00305FA0.b[2].w[7] = 0;
    D_00305FA0.b[2].w[6] = 0;
    D_00305FA0.b[2].w[5] = 0;
    D_00305FA0.b[2].w[13] = 0;
    D_00305FA0.b[2].w[14] = 0;
    D_00305FA0.b[2].w[0] = 0;
    D_00305FA0.b[2].w[18] = 0;
    D_00305FA0.b[2].w[17] = 0;
    D_00305FA0.b[2].w[16] = 0;
    D_00305FA0.b[2].w[19] = 0;
    D_00305FA0.b[2].w[21] = 0;
    D_00305FA0.enable[5] = 2;
    D_00305FA0.enable[4] = 2;
    D_00305FA0.a[0].w[11] = 0.2f;
    D_00305FA0.a[0].w[10] = 0.2f;
    D_00305FA0.a[0].w[9] = 0.2f;
    D_00305FA0.a[1].w[11] = 0.01f;
    D_00305FA0.a[1].w[10] = 0.01f;
    D_00305FA0.a[1].w[9] = 0.01f;
    D_00305FA0.a[1].w[3] = 0.2f;
    D_00305FA0.a[1].w[2] = 0.2f;
    D_00305FA0.a[1].w[1] = 0.2f;
    D_00305FA0.a[2].w[11] = 0.01f;
    D_00305FA0.a[2].w[10] = 0.01f;
    D_00305FA0.a[2].w[9] = 0.01f;
    D_00305FA0.a[2].w[3] = 0.2f;
    D_00305FA0.a[2].w[2] = 0.2f;
    D_00305FA0.a[2].w[1] = 0.2f;
    D_00305FA0.b[0].w[11] = 0.01f;
    D_00305FA0.b[0].w[10] = 0.01f;
    D_00305FA0.b[0].w[9] = 0.01f;
    D_00305FA0.b[0].w[3] = 0.2f;
    D_00305FA0.b[0].w[2] = 0.2f;
    D_00305FA0.b[0].w[1] = 0.2f;
    D_00305FA0.b[1].w[11] = 0.1f;
    D_00305FA0.b[1].w[10] = 0.1f;
    D_00305FA0.b[1].w[9] = 0.1f;
    D_00305FA0.b[1].w[20] = 0.01f;
    D_00305FA0.b[2].w[20] = 0.01f;
    flSetRenderState(0xE, 0xFF808080);
    D_00305FA0.fogColor[0] = 0;
    D_00305FA0.unk31D = -1;
    D_00305FA0.fogNear = 100.0f;
    D_00305FA0.fogColor[1] = 0;
    D_00305FA0.fogColor[2] = 0;
    D_00305FA0.ambient[0] = 7;
    D_00305FA0.ambient[1] = 0xA;
    D_00305FA0.ambient[2] = 0x14;
    D_00305FA0.ambient[3] = 0x80;
    D_00305FA0.color1[0] = 0xFF;
    D_00305FA0.fogFar = 4300;
    D_00305FA0.color1[1] = 0xFF;
    D_00305FA0.color1[2] = 0xFF;
    D_00305FA0.color1[3] = 0xFF;
    D_00305FA0.color2[3] = 0xFF;
    D_00305FA0.color2[0] = 0x80;
    D_00305FA0.color2[1] = 0x80;
    D_00305FA0.color2[2] = 0x80;
    memset(&D_00305FA0.offset1, 0, sizeof(D_00305FA0.offset1));
    memset(&D_00305FA0.offset2, 0, sizeof(D_00305FA0.offset2));
    memset(&D_00305FA0.unk310, 0, sizeof(D_00305FA0.unk310));
    memset(&D_00305FA0.unk304, 0, sizeof(D_00305FA0.unk304));
    memset(&D_00305FA0.offset0, 0, sizeof(D_00305FA0.offset0));
    memset(D_007131A0, 0, sizeof(D_007131A0));
    D_0023BF64 = 0;
    memset(D_007123A0, 0, sizeof(D_007123A0));
    D_0023BF60 = 0;
    D_0023BF5C = 0;
    memset(D_00712320, 0, sizeof(D_00712320));
    D_00305FA0.unk328 = 0;
    D_00305FA0.unk31E = -1;
    D_00305FA0.mode = -1;
    D_00305FA0.unk32C = 1;
    D_00305FA0.unk324 = 0;
    D_00305FA0.unk320 = 0;
    D_00305FA0.flags = 0;
}
#endif

/* Adds a value to a colour component and clamps the result to 0 to 255. */
static inline s16 clamp_color(s16 c, s16 add) {
    s16 v;

    v = c + add;
    return v < 0 ? 0 : v > 0xFF ? 0xFF : v;
}

static void add_rgb_vectors(Vec3 *out, Vec3 *v, Vec3 *a);

/* Mode 0: three lights from angles (the third may follow the camera), ambient and fog. */
void publish_primary_scene_light_directions(void) {
    Mat44 m;
    f32 v[3];
    s32 i;
    s16 r;
    s16 g;
    s16 b;
    s16 a;
    f32 far;

    for (i = 0; i < 3; i++) {
        if (D_00305FA0.enable[i] == 1) {
            func_00340310(D_00305FA0.angA[i].x, D_00305FA0.angA[i].y, D_00305FA0.angA[i].z, &m);
            flvecApplyMat33((Vec3 *)v, &D_006EC0C8, &m);
            D_00305FA0.a[i].w[13] = v[0];
            D_00305FA0.a[i].w[14] = v[1];
            D_00305FA0.a[i].w[15] = v[2];
        }
        if (D_00305FA0.enable[i + 3] == 1) {
            if ((D_00305FA0.flags & 1) && D_0048BF60.unk28 == 0) {
                func_00340560((Vec3 *)v, &D_00306320.target, &D_00306320.pos);
                flvecNormalize((Vec3 *)v);
            } else {
                func_00340310(D_00305FA0.angB[i].x, D_00305FA0.angB[i].y, D_00305FA0.angB[i].z, &m);
                flvecApplyMat33((Vec3 *)v, &D_006EC0C8, &m);
            }
            D_00305FA0.b[i].w[13] = v[0];
            D_00305FA0.b[i].w[14] = v[1];
            D_00305FA0.b[i].w[15] = v[2];
        }
    }
    r = clamp_color(D_00305FA0.ambient[0], D_00305FA0.offset0[0]);
    g = clamp_color(D_00305FA0.ambient[1], D_00305FA0.offset0[1]);
    b = clamp_color(D_00305FA0.ambient[2], D_00305FA0.offset0[2]);
    a = clamp_color(D_00305FA0.ambient[3], D_00305FA0.offset0[3]);
    flSetRenderState(0xF, b | (g << 8 | (a << 24 | r << 16)));
    flSetRenderState(0x10, *(u32 *)&D_00305FA0.fogNear);
    far = D_00305FA0.fogFar;
    if (D_00305FA0.fogNear == far) {
        far += 1.0f;
    }
    flSetRenderState(0x11, *(u32 *)&far);
    flSetRenderState(0x67, -1);
    flSetRenderState(0x14, D_00305FA0.fogColor[2] |
                               ((D_00305FA0.fogColor[0] << 16) | 0xFF000000 | (D_00305FA0.fogColor[1] << 8)));
}

/* Mode 1: ambient and the first light as it is. */

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Sends the scene's primary colour, clamped with its offsets, to the render state, and its second colour when
   enabled. */
void publish_scene_primary_color_adjustment(void) {
    s16 r;
    s16 g;
    s16 b;
    s16 a;

    r = clamp_color(D_00305FA0.color1[0], D_00305FA0.offset1[0]);
    g = clamp_color(D_00305FA0.color1[1], D_00305FA0.offset1[1]);
    b = clamp_color(D_00305FA0.color1[2], D_00305FA0.offset1[2]);
    a = clamp_color(D_00305FA0.color1[3], D_00305FA0.offset1[3]);
    flSetRenderState(0xE, b | (g << 8 | (a << 24 | r << 16)));
    if (D_00305FA0.enable[0] != 0) {
        flSetRenderState(0x5A, (u32)&D_00305FA0.a[0]);
    }
}

/* Mode 2: ambient and the second set of lights, the first moved by unk304. */
void publish_scene_secondary_color_adjusted(void) {
    Light l;
    s16 r;
    s16 g;
    s16 b;
    s16 a;

    r = clamp_color(D_00305FA0.color2[0], D_00305FA0.offset2[0]);
    g = clamp_color(D_00305FA0.color2[1], D_00305FA0.offset2[1]);
    b = clamp_color(D_00305FA0.color2[2], D_00305FA0.offset2[2]);
    a = clamp_color(D_00305FA0.color2[3], D_00305FA0.offset2[3]);
    flSetRenderState(0xE, b | (g << 8 | (a << 24 | r << 16)));
    if (D_00305FA0.enable[3] != 0) {
        memcpy(&l, &D_00305FA0.b[0], sizeof(Light));
        add_rgb_vectors((Vec3 *)&l.w[1], (Vec3 *)&D_00305FA0.b[0].w[1], &D_00305FA0.unk304);
        add_rgb_vectors((Vec3 *)&l.w[9], (Vec3 *)&D_00305FA0.b[0].w[9], &D_00305FA0.unk304);
        flSetRenderState(0x5A, (u32)&l);
    }
    if (D_00305FA0.enable[4] != 0) {
        flSetRenderState(0x5B, (u32)&D_00305FA0.b[1]);
    }
    if (D_00305FA0.enable[5] != 0) {
        flSetRenderState(0x5C, (u32)&D_00305FA0.b[2]);
    }
}

/* Sets the lighting mode (0-2) unless it is already set. */
void select_cached_render_pipeline_mode(s32 mode) {
    if (D_00305FA0.mode != mode) {
        switch (mode) {
        case 0:
            publish_primary_scene_light_directions();
            break;
        case 1:
            publish_scene_primary_color_adjustment();
            break;
        case 2:
            publish_scene_secondary_color_adjusted();
            break;
        }
        D_00305FA0.mode = mode;
    }
}
void rebuild_actor_horizontal_collision(DrawObjFull *o);

#ifdef VERSION_F2
extern u8 func_00343340[];
#endif
/* A blob shadow under o, on the floor below its shadow point when that is close under it. */
void queue_ground_projected_effect(DrawObjFull *o) {
    f32 p[3];
    u8 kind;

    if (o->unk1A8 != 0 && (f32)((s16 *)o->unk1A8)[1] > 0.0f && D_0048BF88[0] == 0) {
        rebuild_actor_horizontal_collision(o);
        p[0] = o->unk19C;
        p[2] = o->unk1A0;
        p[1] = 50.0f + o->unk38[1];
        p[1] = Coll_GetFloorHeight(p, &kind, 0xFF);
        if (p[1] < 10.0f + o->unk38[1]) {
            p[1] += 3.0f;
#ifdef VERSION_F2
            enqueue_callback_work_by_camera_distance(func_00343340, o, p);
#else
            enqueue_callback_work_by_camera_distance(D_00343340, o, p);
#endif
        }
    }
}

/* Draws o's shadow as the scene says for its kind: the model's own (func_00347830, needing its
   character data) or a blob (queue_ground_projected_effect). */
void choose_actor_auxiliary_geometry(DrawObjFull *o) {
    s32 m;

    switch (o->type) {
    case 0:
        if (o->unkBB4 != 0) {
            m = D_00305FA0.shadows & 3;
            if (m == 0 || m == 2) {
                queue_ground_projected_effect(o);
            }
        } else if (o->kind == D_0048BF60.unk1D) {
            m = D_00305FA0.shadows & 3;
            if (m == 0) {
                if (((Slot1468 *)o->model)->unk1460 != NULL) {
                    func_00347830(o);
                }
            } else if (m == 2) {
                queue_ground_projected_effect(o);
            }
        } else {
            m = (D_00305FA0.shadows & 0xC) >> 2;
            if (m == 0) {
                if (((Slot1468 *)o->model)->unk1460 != NULL) {
                    func_00347830(o);
                }
            } else if (m == 2) {
                queue_ground_projected_effect(o);
            }
        }
        break;
    case 1:
        if (((Slot1468 *)o->model)->unk1460 != NULL) {
            m = (D_00305FA0.shadows & 0x30) >> 4;
            if (m == 0) {
                func_00347830(o);
            } else if (m == 2) {
                queue_ground_projected_effect(o);
            }
        }
        break;
    case 2:
        m = (D_00305FA0.shadows & 0xC0) >> 6;
        if (m == 0) {
#ifdef VERSION_F2
            if (D_00357500[o->kind].defs[FIELD(o, u16, 0xBD2)].hasData == 0 || ((Slot1468 *)o->model)->unk1460 == NULL) {
#else
            if (D_00357500[o->kind].defs[o->unkBBA].hasData == 0 || ((Slot1468 *)o->model)->unk1460 == NULL) {
#endif
                queue_ground_projected_effect(o);
            } else {
                func_00347830(o);
            }
        } else if (m == 2) {
            queue_ground_projected_effect(o);
        }
        break;
    }
}

/* Makes room light i (out of range or off: none) the characters' light. */
void publish_selected_auxiliary_light_payload(s32 i) {
    RoomLight *l;

    if (i >= 0 && i < 64) {
        l = &D_007131A0[i];
        if (l->on) {
            memcpy(&D_00305FA0.a[0].w[1], l->color, 0x10);
            memcpy(&D_00305FA0.a[0].w[9], l->unk14, 0x10);
            memcpy(&D_00305FA0.a[0].w[16], l->pos, 0xC);
            D_00305FA0.a[0].w[20] = l->range;
        } else {
            memset(&D_00305FA0.a[0], 0, 0x68);
        }
    } else {
        memset(&D_00305FA0.a[0], 0, 0x68);
    }
    if (D_00305FA0.enable[0] != 0) {
        flSetRenderState(0x5A, (u32)&D_00305FA0.a[0]);
    }
    D_00305FA0.mode = -1;
}

/* The brightest room light at p (of the group, or of any with 0) becomes the characters'. */
void scan_sixty_four_auxiliary_lights(f32 *p, s32 group) {
    RoomLight *l;
    f32 max;
    f32 v;
    s16 best;
    s16 i;

    best = -1;
    i = 0;
    max = 0.0f;
    for (; i < 64; i++) {
        l = &D_007131A0[i];
        if (l->on == 0 || l->range == 0.0f) {
            continue;
        }
        if (group != 0 && l->group != 0 && (group & 0xFF) != (l->group & 0xFF)) {
            continue;
        }
        v = score_light_payload(l->color, p);
        if (max < v) {
            max = v;
            best = i;
        }
    }
    publish_selected_auxiliary_light_payload(best);
}

/* A free light of the second set (marked on), or NULL. */
RoomLight *func_00680C30(void) {
    s32 i;
    RoomLight *l;
    RoomLight *r = NULL;

    if (D_0023BF60 >= 0x40) {
        return r;
    }
    for (i = 0; i < 64; i++) {
        l = &D_007123A0[i];
        if (l->on == 0) {
            r = l;
            l->on = 1;
            D_0023BF60++;
            break;
        }
    }
    return r;
}

/* Frees a light of the second set; 1 when it was on. */
s32 func_00680CA0(RoomLight *l) {
    if (D_0023BF60 <= 0) {
        return 0;
    }
    if (l != NULL && l->on != 0) {
        memset(l, 0, sizeof(RoomLight));
        D_0023BF60--;
        return 1;
    }
    return 0;
}

/* Adds a light of the second set from def (0x34 bytes: color on), of the group and kind. */
RoomLight *allocate_lighting_primary_record(void *def, u8 group, u8 kind) {
    RoomLight *l;

    if ((l = func_00680C30()) != NULL) {
        if (def != NULL) {
            memcpy(l->color, def, 0x34);
        }
        l->group = group;
        l->kind = kind;
    }
    return l;
}

/* How bright light l (from its colour) is at p: its brightest channel, falling off with the
   distance; -1 without either. */
f32 score_light_payload(f32 *l, f32 *p) {
    f32 k;
    f32 d;
    f32 m;

    if (l == NULL || p == NULL) {
        return -1.0f;
    }
    d = flvecCalcDistance(l + 8, p);
    if (d == 0.0f) {
        k = D_00239CA8;
    } else {
        k = 1.0f / (l[11] * d);
    }
    m = l[0];
    if (m < l[1]) {
        m = l[1];
    }
    if (m < l[2]) {
        m = l[2];
    }
    return k * m;
}

/* How bright light l (from its colour) is at p: falling off to 0 at l[12] by a quarter cosine,
   times its brightest channel; -1 without either. */
f32 evaluate_cosine_radial_light_weight(f32 *l, f32 *p) {
    f32 r = 0.0f;
    f32 d;
    f32 m;

    if (l == NULL || p == NULL) {
        return -1.0f;
    }
    if (l[12] == 0.0f) {
        return r;
    }
    d = flvecCalcDistance(l + 8, p);
    if (d <= l[12]) {
        r = flCos(D_00239CDC * (d / l[12]));
        m = l[0];
        if (m < l[1]) {
            m = l[1];
        }
        if (m < l[2]) {
            m = l[2];
        }
        r *= m;
    }
    return r;
}
/* The two strongest lights of the second set at p (of the group, or any with 0) become the
   characters' other two lights (Scene b[1], b[2]); kind 0 lights over D_00239CE0 count 0.5,
   kind 4 1, kind 2 none; the others' colours are scaled to their strength and added to the
   ambient (unk310). */
#ifdef NON_MATCHING   /* register allocation and the lights' address arithmetic */
void select_top_two_eligible_lights(f32 *p, s32 group) {
    s8 idx[2];
    f32 best[2];
    f32 c2[4];
    f32 c1[4];
    RoomLight *l;
    f32 *c;
    f32 v;
    f32 m;
    s32 i;

    CLEAR(best, 8);
    *(s16 *)idx = D_0023AE8C;
    if (p == NULL) {
        return;
    }
    for (i = 0; i < 64; i++) {
        l = &D_007123A0[i];
        if (l->on == 0 || l->range <= 0.0f) {
            continue;
        }
        if (group != 0 && l->group != 0 && (group & 0xFF) != (l->group & 0xFF)) {
            continue;
        }
        c = l->color;
        if (l->kind == 2) {
            continue;
        }
        if (l->kind == 0) {
            v = evaluate_cosine_radial_light_weight(c, p);
            if (v > 0.0f && c[11] > D_00239CE0) {
                v = 0.5f;
            }
        } else if (l->kind == 4) {
            v = 1.0f;
        } else {
            v = evaluate_cosine_radial_light_weight(c, p);
        }
        if (!(v <= best[0])) {
            best[1] = best[0];
            idx[1] = idx[0];
            best[0] = v;
            idx[0] = i;
        } else if (!(v <= best[1])) {
            best[1] = v;
            idx[1] = i;
        }
    }
    for (i = 0; i < 2; i++) {
        if (idx[i] >= 0) {
            l = &D_007123A0[idx[i]];
            c = l->color;
            if (l->kind == 0 || l->kind == 3 || l->kind == 4) {
                memcpy(&D_00305FA0.b[i + 1].w[1], c, 0x10);
                memcpy(&D_00305FA0.b[i + 1].w[9], c + 4, 0x10);
                memcpy(&D_00305FA0.b[i + 1].w[16], c + 8, 0xC);
                D_00305FA0.b[i + 1].w[20] = c[11];
            } else {
                m = c[0];
                if (m < c[1]) {
                    m = c[1];
                }
                if (m < c[2]) {
                    m = c[2];
                }
                best[i] = best[i] / m;
                c1[0] = c[0] * best[i];
                c1[1] = c[1] * best[i];
                c1[2] = c[2] * best[i];
                c2[0] = c[4] * best[i];
                c2[1] = c[5] * best[i];
                c2[2] = c[6] * best[i];
                add_rgb_vectors((Vec3 *)&D_00305FA0.b[i + 1].w[1], (Vec3 *)c1, &D_00305FA0.unk310);
                add_rgb_vectors((Vec3 *)&D_00305FA0.b[i + 1].w[9], (Vec3 *)c2, &D_00305FA0.unk310);
                memcpy(&D_00305FA0.b[i + 1].w[16], c + 8, 0xC);
                D_00305FA0.b[i + 1].w[20] = c[11];
            }
        } else {
            memset(&D_00305FA0.b[i + 1], 0, sizeof(Light));
        }
    }
    if (D_00305FA0.enable[4] != 0) {
        flSetRenderState(0x5B, (u32)&D_00305FA0.b[1]);
    }
    if (D_00305FA0.enable[5] != 0) {
        flSetRenderState(0x5C, (u32)&D_00305FA0.b[2]);
    }
    D_00305FA0.mode = -1;
}
#endif

/* Adds two colour vectors and limits each component to 0 to 1. */
static void add_rgb_vectors(Vec3 *out, Vec3 *a, Vec3 *b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    out->x = out->x < 0.0f ? 0.0f : out->x > 1.0f ? 1.0f : out->x;
    out->y = out->y < 0.0f ? 0.0f : out->y > 1.0f ? 1.0f : out->y;
    out->z = out->z < 0.0f ? 0.0f : out->z > 1.0f ? 1.0f : out->z;
}

/* Hands the renderer the enabled lights: command 0x5A gets mode 2's first light moved by unk304, 0x5B and
   0x5C get mode 0's second and third as they are; then no mode is current. */
void publish_global_light_parameter_blocks(void) {
    Light l;

    if (D_00305FA0.enable[3] != 0) {
        memcpy(&l, &D_00305FA0.b[0], sizeof(Light));
        add_rgb_vectors((Vec3 *)&l.w[1], (Vec3 *)&D_00305FA0.b[0].w[1], &D_00305FA0.unk304);
        add_rgb_vectors((Vec3 *)&l.w[9], (Vec3 *)&D_00305FA0.b[0].w[9], &D_00305FA0.unk304);
        flSetRenderState(0x5A, (u32)&l);
    }
    if (D_00305FA0.enable[1] != 0) {
        flSetRenderState(0x5B, (u32)&D_00305FA0.a[1]);
    }
    if (D_00305FA0.enable[2] != 0) {
        flSetRenderState(0x5C, (u32)&D_00305FA0.a[2]);
    }
    D_00305FA0.mode = -1;
}

/* Restores the renderer's first light (mode 2's, moved by unk304). */
void publish_base_lighting_block(void) {
    Light l;

    memcpy(&l, &D_00305FA0.b[0], sizeof(Light));
    add_rgb_vectors((Vec3 *)&l.w[1], (Vec3 *)&D_00305FA0.b[0].w[1], &D_00305FA0.unk304);
    add_rgb_vectors((Vec3 *)&l.w[9], (Vec3 *)&D_00305FA0.b[0].w[9], &D_00305FA0.unk304);
    flSetRenderState(0x5A, (u32)&l);
}

/* Publishes the global light settings, or picks the best of sixty-four auxiliary lights when the caller does not
   own the lights. */
void route_global_light_publication(u8 g, u8 own) {
    if (own == 1) {
        publish_global_light_parameter_blocks();
        return;
    }
    scan_sixty_four_auxiliary_lights(D_00470090.groupPos[g], D_00470090.groupArg[g]);
}

/* A new entry from func_00680880 with src's 0x34 bytes (when given) copied in at 4 and b at 1. */
void *allocate_lighting_auxiliary_record(void *src, s32 b) {
    u8 *e;

    if ((e = func_00680880()) != NULL) {
        if (src != NULL) {
            memcpy(e + 4, src, 0x34);
        }
        e[1] = b;
    }
    return e;
}

/* Selects the held weapon's motion channel table from the player's bank and resets its frame and flags. */
void Weapon_SelectMotionSet(DrawObjFull *o, s32 which) {
    ItemObj *w;
    s32 **hdr;

    if (o->unkC7C == 0) {
        return;
    }
    w = D_003967D0[o->unkC7C].obj;
    if (w == NULL) {
        return;
    }
    if (o->type == 0) {
        w->anim = 1;
        hdr = (s32 **)D_00713FC0[o->kind];
        w->animData = (u8 *)hdr;
    } else {
        w->anim = 0;
        return;
    }
    if (which == 0) {
        if (D_003967D0[o->unkC7C].unk24 != 0) {
            if (*(u8 *)&o->unkB99 == 0) {
                w->animTbl = hdr[0];
            } else {
                w->animTbl = hdr[1];
            }
        } else {
            if (*(u8 *)&o->unkB99 == 0) {
                w->animTbl = hdr[8];
            } else {
                w->animTbl = hdr[9];
            }
        }
    } else if (which == 1) {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[2];
        } else {
            w->animTbl = hdr[3];
        }
    } else if (which == 2) {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[4];
        } else {
            w->animTbl = hdr[5];
        }
    } else {
        if (*(u8 *)&o->unkB99 == 0) {
            w->animTbl = hdr[6];
        } else {
            w->animTbl = hdr[7];
        }
    }
    if (w->animTbl == NULL) {
        w->anim = 0;
        return;
    }
    w->frame = 0;
    w->done[0] = 0;
    w->done[1] = 0;
    w->done[2] = 0;
    w->done[3] = 0;
    w->done[4] = 0;
    w->done[5] = 0;
    w->unk3E[0] = 0;
    w->animTbl = (s32 *)((u32)w->animTbl + (u32)w->animData);
}
