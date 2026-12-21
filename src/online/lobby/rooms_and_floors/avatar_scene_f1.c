/* FILE 1 ONLY | online > lobby > rooms and floors > avatar_scene_f1.c */
/* NETWK.BIN, File 1: the 3D lobby where eight avatars stand and walk.
   AvatarScene_StepStart sets the scene up: Avatar_LoadAll loads the eight models (Avatar_LoadModelFile), and
   AvatarScene_LoadLights and AvatarScene_LoadFog read the scene's files. Each frame Avatar_StickToButtons turns the
   stick into walking, AvatarGrid_CheckPosition says what the fifty-unit grid holds where an avatar steps (the hit
   tests are in hit_geometry_f1.c), Avatar_SetMotion changes its motion, Avatar_HoldAction keeps an action going and
   Avatar_ShowTextLines shows its text. AvatarScene_MoveDebugCamera is a developer camera on
   the pad. */
#include "common.h"
#include "capcom/types_4.h"
#include "object.h"
#include "model.h"
#include "vu0.h"

/* A scene's grid header (load_scene_grid_header_and_fixed_bitmap): the origin, the size in cells and one bit per
   cell, 96 columns of 3 words. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s16 w;
    s16 h;
    u32 blocked[96][3];             /* 0x10 */
} NetGridMap;

s32 xz_to_grid_coords(s32 *cell, f32 *pos, NetGridMap *g);

/* The cell at pos: 2 outside the grid, 1 blocked, 0 clear; -1 without a cell or position.
   File 1 only. */
s8 AvatarGrid_CheckPosition(s32 *cell, f32 *pos, NetGridMap *g) {
    s8 r = 0;

    if (cell == 0 || pos == 0) {
        return -1;
    }
    if ((s8)xz_to_grid_coords(cell, pos, g) != 0) {
        if (g->blocked[cell[0]][cell[1] >> 5] & (1 << (cell[1] & 0x1F))) {
            r = 1;
        }
    } else {
        r = 2;
    }
    return r;
}

typedef struct {
    s32 type;
    s32 count;
    s32 offset;
} NetSceneFogHead;

typedef struct {
    s32 pad0;
    f32 color[4];       /* 0x4 */
    f32 pad14[8];
    f32 dir[3];         /* 0x34 */
    f32 pad40[11];
} NetFogState;

extern Vec3 D_005DE368;
extern char D_005F2800[];
extern char D_005F2808[];
extern NetSceneFogHead *gOptionsWorkMemory[];

s32 sprintf(char *buf, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void flSetRenderState(s32 cmd, u32 arg);

/* Loads a scene's fog file and applies its first record to the render state.
   File 1 only. */
void AvatarScene_LoadFog(s32 scene);
#ifdef NON_MATCHING   /* 9 words: the original tests the type with bne and the record count with bnez then b (as AvatarScene_LoadLights does), and loads the offset before the base */
void AvatarScene_LoadFog(s32 scene) {
    Vec3 axis = D_005DE368;
    char name[64];
    NetSceneFogHead *head = gOptionsWorkMemory[0];
    f32 mat[16];
    NetFogState fog;
    u8 *rec;

    sprintf(name, D_005F2800, D_005F2808, scene);
    if (gfx_decode_image_dispatch(name, head, 0x10001, 0) != 0) {
        switch (head->type) {
        case 2:
            if (head->count == 0) {
                return;
            }
            {
                u8 *data = (u8 *)gOptionsWorkMemory[0] + head->offset;

                memset(&fog, 0, 0x68);
                rec = data + 0x24;
            }
            memcpy(fog.color, rec, 0x10);
            func_00340310(*(s32 *)(rec + 0x30), *(s32 *)(rec + 0x34), 0, mat);
            flvecApplyMat33(fog.dir, &axis.x, mat);
            flSetRenderState(0x5A, (u32)&fog);
            break;
        }
    }
}
#endif

/* The avatar scene's step state: the step at 0x11 and the delay counter at 0x16. */
typedef struct {
    u8 pad0[0x11];
    s8 step;
    u8 pad12[4];
    s16 delay;
} AvatarSceneStep;

void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
void clear_overlay_callback_pool(void);
void func_34AAE0(void);
void stop_music(void);
extern s8 D_008B90A3[];
void fade_screen_in(s32 a, s32 b);
void fade_screen_out(s32 a, s32 b);
void Loading_DrawPictureThrice(void);
void Avatar_LoadAll(void);

/* One step of the avatar scene start-up: audio ramp, short delays, sprites and models; 1 once the last step ran.
   File 1 only. */
s32 AvatarScene_StepStart(AvatarSceneStep *s) {
    switch (s->step) {
    case 0:
        /* D_008B90A3 already set: the scene start-up reports done at once. */
        if (D_008B90A3[0] == 0) {
            s->delay = 10;
            s->step++;
            configure_stream_channel_level_ramp(0, 0, 10);
            break;
        }
        return 1;
    case 1:
        if (--s->delay < 0) {
            clear_overlay_callback_pool();
            s->step++;
            func_34AAE0();
            stop_music();
            s->delay = 0; /* stored again at once, as in the original */
            s->delay = 10;
        }
        break;
    case 2:
        if (--s->delay < 0) {
            fade_screen_in(0, 1);
            s->step++;
        }
        break;
    case 3:
        Loading_DrawPictureThrice();
        s->step++;
        break;
    case 4:
        Avatar_LoadAll();
        fade_screen_out(0, 1);
        return 1;
    }
    return 0;
}

extern s32 D_003065F4[];

/* Returns where a lobby avatar's record is (the eight records are 4,320 bytes each).
   File 1 only. */
s32 Avatar_Get(s32 slot) {
    s32 record = D_003065F4[0];
    record += slot * 0x10E0;
    return record;
}
typedef struct {
    f32 a[4];           /* 0x0 */
    f32 b[4];           /* 0x10 */
    f32 c[3];           /* 0x20 */
    f32 d;              /* 0x2C */
    f32 e;              /* 0x30 */
} NetSceneLightRec;

typedef struct {
    s32 type;
    s32 count;
    s32 offset;
    u8 pad[0x68];
    NetSceneLightRec recs[1];   /* 0x74 */
} NetSceneLightHead;

extern s8 D_0023C044;
void *func_00549BA0(void *src, u8 a, u8 b, void *pool);

/* Loads a scene's light file and adds each of its records to the pool of eight.
   File 1 only. */
void AvatarScene_LoadLights(void *pool, s32 scene);
#ifdef NON_MATCHING   /* 21 words, same size: the type test is a beq where the original has bne then bnez/nop/b on the record count, and the saved registers of the loop rotate */
void AvatarScene_LoadLights(void *pool, s32 scene) {
    NetSceneLightHead *head;
    char name[64];
    NetSceneLightRec rec;
    f32 *pb;
    f32 *pc;
    f32 *pd;
    f32 *pe;
    NetSceneLightRec *src;
    u32 i;
    NetSceneLightHead *base;

    memset(pool, 0, 0x1C0);
    head = (NetSceneLightHead *)gOptionsWorkMemory[0];
    D_0023C044 = 0;
    sprintf(name, D_005F2800, D_005F2808, scene);
    if (gfx_decode_image_dispatch(name, head, 0x10001, 0) != 0) {
        switch (head->type) {
        case 4:
            if (head->count == 0) {
                return;
            }
            base = (NetSceneLightHead *)((u8 *)gOptionsWorkMemory[0] + head->offset);
            i = 0;
            pb = rec.b;
            pd = &rec.d;
            pe = &rec.e;
            pc = rec.c;
            for (; i < base->count; i++) {
                src = &base->recs[i];
                memcpy(rec.a, src->a, 0x10);
                memcpy(pb, src->b, 0x10);
                memcpy(pc, src->c, 0xC);
                *pd = src->d;
                *pe = src->e;
                func_00549BA0(&rec, 0, 1, pool);
            }
            break;
        }
    }
}
#endif

extern s32 D_008B90EC[];
void load_avatar_model_resources(u8 *w);
void load_mp80_motion_table(u8 *w);
/* Adds two numbers; Avatar_LoadAll uses it to keep the original's order of address sums.
   File 1 only. */
static inline s32 Sum(s32 a, s32 b) {
    return a + b;
}

/* Sets up the lobby's eight avatars once: loads each model and motion table and places them in a row.
   File 1 only. */
void Avatar_LoadAll(void) {
    s32 i;
    s32 j;
    DrawObjFull *o;
    Slot1468 *m;

    if (D_008B90EC[0] == 0) {
        o = (DrawObjFull *)D_003065F4[0];
        for (i = 0; i < 8; i++, o = (DrawObjFull *)((u8 *)o + 0x10E0)) {
            load_avatar_model_resources((u8 *)o);
            load_mp80_motion_table((u8 *)o);
            /* The model slots follow the eight avatars.
               match: Sum keeps the address arithmetic in the original's registers. */
            m = &((Slot1468 *)Sum(D_003065F4[0], 8 * 0x10E0))[((u8 *)o)[3]];
            o->model = (ObjModel *)m;
            o->unk30 = o->character;
            for (j = 0; j < ((Slot1468 *)o->model)->nparts; j++) {
                o->unkF4[j] = 1;
            }
            o->scale[2] = 1.0f;
            o->scale[1] = 1.0f;
            o->scale[0] = 1.0f;
            flmatInit(o->mtx);
            o->pos[0] = -400.0f + 100.0f * i;
            o->moveScale = 1.0f;
        }
        D_008B90EC[0] = 1;
    }
}

typedef struct {
    s32 unk0;
    s32 tex;            /* 0x04: offset of the textures ({size, LZ data}...) */
    s32 unk8;
    s32 ntex;           /* 0x0C */
    s32 unk10;
    s32 model;          /* 0x14 */
    s32 unk18[3];
    s32 motion;         /* 0x24 */
    s32 unk28[22];
} NbdHeader;

extern char D_005ED840[];   /* "%sPL\\HP%02d.NBD" */
extern char D_005ED850[];   /* "COMMON\\" */
extern char D_005ED860[];   /* "%sNPC\\N%02d.NBD" */
extern char D_005ED870[];   /* "%sNPC\\N%d.NBD" */
extern char D_005ED880[];   /* "%sPL\\P%02d_%02d.NBD" */
extern char D_005ED8A0[];   /* "%sPL\\EP%02d_%02d.NBD" */
void *memcpy(void *dst, const void *src, u32 n);
s32 read_default_archive_member(const char *name, void *buf);
void lz_decompress_halfwords(void *src, void *dst);
s32 register_texture_bytes(u32 tim, s32 id);
void flCompact(void);
void set_model_load_render_state(void);
s32 build_model_from_raw_sections(Slot1468 *m, s32 mode, void *model, void *motion, s16 *tex);
/* Loads an avatar's model file from the COMMON folder (a player character by character and costume, or an NPC),
   unpacks its textures and builds its model and motions.
   File 1 only. */
void Avatar_LoadModelFile(s32 slot, DrawObjFull *obj, Slot1468 *m) {
    NbdHeader hdr;
    s32 *motion;
    s32 i;
    char name[0x100];
    u8 *buf;
    u8 *out;
    s32 n;
    s32 size;
    u8 *p;
    s32 id;
    s32 tex;
    s32 count;
    s32 *model;

    if (obj->kind >= 0x14) {
        ((Slot1468 *)obj->model)->unk1460 = NULL;
        ((Slot1468 *)obj->model)->unk1464 = NULL;
    }
    buf = (u8 *)gOptionsWorkMemory[0];
    if (obj->npcModel != 0) {
        switch (obj->form) {
        case 1:
            sprintf(name, D_005ED840, D_005ED850, obj->character);
            break;
        default:
            if (obj->npcModel - 1 < 10) {
                sprintf(name, D_005ED860, D_005ED850, obj->npcModel - 1);
            } else {
                sprintf(name, D_005ED870, D_005ED850, obj->npcModel - 1);
            }
            break;
        }
    } else {
        switch (obj->form) {
        case 1:
            sprintf(name, D_005ED840, D_005ED850, obj->character);
            break;
        case 0:
            sprintf(name, D_005ED880, D_005ED850, obj->character, obj->costume);
            break;
        default:
            sprintf(name, D_005ED8A0, D_005ED850, obj->character, obj->costume);
            break;
        }
    }
    if (read_default_archive_member(name, buf) <= 0) {
        return;
    }
    memcpy(&hdr, buf, sizeof(hdr));
    if (obj->form == 1) {
        id = slot * 8 + 0x1100;
    } else {
        id = slot * 8 + 0x1000;
    }
    set_current_asset_registry_key(id);
    tex = hdr.tex;
    count = hdr.ntex;
    if (tex == 0) {
        return;
    }
    p = buf + tex;
    out = (u8 *)((s32)gOptionsWorkMemory[0] + 0x180000);
    for (i = 0; i < count; i++) {
        size = *(s32 *)p;
        lz_decompress_halfwords(p + 4, out);
        register_texture_bytes((u32)out, id);
        id++;
        p = (u8 *)((s32)p + 4 + size);
    }
    flCompact();
    model = (s32 *)&hdr.model;
    if (*model == 0) {
        return;
    }
    motion = (s32 *)&hdr.motion;
    if (*motion == 0) {
        return;
    }
    set_model_load_render_state();
    build_model_from_raw_sections(m, 2, buf + *model, buf + *motion, NULL);
    flCompact();
}

typedef struct {
    u8 pad0[0x80];
    u32 buttons;
} DebugCameraPad;

extern f32 gCameraPos[], D_0030633C[], D_00306340[], gCameraTarget[], D_00306348[], D_0030634C[];
extern f32 D_00306350[], D_00306354[], D_00306358[];
extern f32 D_00306368[], D_0030636C[], D_00306370[], D_00306374[], D_00306378[], D_00306380[];
extern s32 D_00306384[], D_00306388[], D_0030638C[];
extern u32 D_00306500[];
extern u32 D_00306508[];
extern DebugCameraPad *gPadInputPorts;
s32 disabled_feature_query_zero(s32 id);
#ifdef NON_MATCHING   /* 5 words: the original loads 1.0 and 500.0 into v0 and v1 ahead of 27.0; here the two registers are taken in another order */
/* A developer camera: with the camera pad's buttons it moves and turns the lobby camera, faster with one button
   held and slower with another; one button combination puts it back where it started.
   File 1 only. */
void AvatarScene_MoveDebugCamera(void) {
    f32 step;
    f32 turn;

    D_00306358[0] = 0.0f;
    D_00306354[0] = 0.0f;
    D_00306350[0] = 0.0f;
    if (D_00306508[0] == 0x330) {
        /* D_0030634C and D_00306348 written as addresses: by name the draft is four instructions further off */
        *(f32 *)D_0030634C = 0.0f;
        *(f32 *)D_00306348 = 0.0f;
        D_0030636C[0] = 1.0f;
        D_00306380[0] = 27.0f;
        gCameraTarget[0] = 0.0f;
        D_00306374[0] = 500.0f;
        D_00306340[0] = 500.0f;
        D_0030633C[0] = 0.0f;
        gCameraPos[0] = 0.0f;
        D_00306384[0] = 0;
        D_00306388[0] = 0;
        D_0030638C[0] = 0;
        D_00306368[0] = 0.0f;
        D_00306370[0] = 0.0f;
        D_00306378[0] = (f32)200000;
    }
    if (disabled_feature_query_zero(0x4B) == 0) {
        if (D_00306508[0] & 0x400) {
            step = 100.0f;
        } else {
            step = 20.0f;
        }
        turn = 256.0f;
    } else {
        if (D_00306508[0] & 0x400) {
            step = 10.0f;
        } else {
            step = 2.0f;
        }
        turn = 128.0f;
    }
    if (D_00306508[0] & 0x4000) {
        step = 5.0f;
        if (D_00306500[0] == 0x10) {
            D_00306380[0] = 27.0f;
        }
        if (D_00306508[0] & 2) {
            D_00306380[0] = D_00306380[0] + 1.0f;
        }
        if (D_00306508[0] & 1) {
            D_00306380[0] = D_00306380[0] - 1.0f;
        }
        if (D_00306508[0] & 0x800) {
            D_00306354[0] = step;
        }
        if (D_00306508[0] & 0x400) {
            D_00306354[0] = -step;
        }
    }
    step /= 2.0f;
    if (gPadInputPorts->buttons & 0x100000) {
        D_00306384[0] += (u32)turn;
    }
    if (gPadInputPorts->buttons & 0x200000) {
        D_00306384[0] -= (u32)turn;
    }
    if (gPadInputPorts->buttons & 0x800000) {
        D_00306388[0] -= (u32)turn;
    }
    if (gPadInputPorts->buttons & 0x400000) {
        D_00306388[0] += (u32)turn;
    }
    if (gPadInputPorts->buttons & 0x20000) {
        D_00306358[0] = step;
    }
    if (gPadInputPorts->buttons & 0x10000) {
        D_00306358[0] = -step;
    }
    if (gPadInputPorts->buttons & 0x80000) {
        D_00306350[0] = step;
    }
    if (gPadInputPorts->buttons & 0x40000) {
        D_00306350[0] = -step;
    }
    if (D_00306508[0] & 0x2000) {
        D_00306354[0] = step;
    }
    if (D_00306508[0] & 0x1000) {
        D_00306354[0] = -step;
    }
}
#endif

extern u8 D_0063ADF0[][0x1F44];     /* per avatar slot: its motion rows */

void bind_avatar_animation_track_and_prepare_root_blend(u8 *avatar, u8 *motion, u16 track, f32 frame, s32 layer,
                                                        f32 blend);
void find_and_clear_animation_track_links(void *anim, u16 layer);
void *memset(void *, int, u32);

/* Puts the lobby avatar's five animation layers on a new motion from its own motion rows.
   File 1 only. */
void Avatar_SetMotion(u8 *avatar, s16 track, f32 frame, f32 blend) {
    bind_avatar_animation_track_and_prepare_root_blend(avatar, D_0063ADF0[avatar[0xB98]], track, frame, 1, blend);
    bind_avatar_animation_track_and_prepare_root_blend(avatar, D_0063ADF0[avatar[0xB98]], track, frame, 0, blend);
    *(s16 *)(avatar + 0x212) = track;
    *(s16 *)(avatar + 0x1F2) = track;
    find_and_clear_animation_track_links(*(void **)(*(u8 **)(avatar + 0x34) + 0x820), 2);
    find_and_clear_animation_track_links(*(void **)(*(u8 **)(avatar + 0x34) + 0x820), 3);
    find_and_clear_animation_track_links(*(void **)(*(u8 **)(avatar + 0x34) + 0x820), 4);
    memset(avatar + 0x224, 0, 0x20);
    memset(avatar + 0x244, 0, 0x20);
    memset(avatar + 0x264, 0, 0x20);
    bind_avatar_animation_track_and_prepare_root_blend(avatar, D_0063ADF0[avatar[0xB98]], track, frame, 2, blend);
    bind_avatar_animation_track_and_prepare_root_blend(avatar, D_0063ADF0[avatar[0xB98]], track, frame, 3, blend);
    bind_avatar_animation_track_and_prepare_root_blend(avatar, D_0063ADF0[avatar[0xB98]], track, frame, 4, blend);
}

typedef struct { u8 unk0[3]; s8 unk3; s8 unk4; s8 unk5; u8 unk6[2]; s8 unk8; u8 unk9[7]; void *unk10; } NetBubble;
void play_actor_sound_unless_dialog();

/* Holds an avatar action for at least 30 frames: a new request starts it (play_actor_sound_unless_dialog(target, 0)),
   the
   30-frame timer starts over whenever the request changes, and when it runs out the action ends
   (play_actor_sound_unless_dialog(target, 1)).
   File 1 only. */
void Avatar_HoldAction(NetBubble *b) {
    switch (b->unk4) {
    case 0:
        if (b->unk5 != 0) {
            b->unk3 = b->unk5;
            b->unk5 = 0;
            b->unk4 = 1;
            b->unk8 = 0x1E;
            if (b->unk10 != 0) {
                play_actor_sound_unless_dialog(b->unk10, 0);
            }
        }
        break;
    case 1:
        if (b->unk3 != b->unk5) {
            b->unk8 = 0x1E;
        }
        if (--b->unk8 < 0) {
            b->unk4 = 0;
            b->unk5 = 0;
            if (b->unk10 != 0) {
                play_actor_sound_unless_dialog(b->unk10, 1);
            }
        }
        break;
    }
}

s32 func_00346C50(f32 *from, f32 *to);
extern f32 gCameraPos[];
extern f32 gCameraTarget[];
extern u16 D_005D61C0[][2];

/* Turns the stick's camera-relative heading into a forward button plus a left or right one in the controls,
   then refreshes the newly pressed and released masks.
   File 1 only. */
void Avatar_StickToButtons(DrawObjFull *o) {
    u32 buttons = 0;
    u16 i;
    u16 d;
    u16 sector;

    if (o->ctrl.rmag != 0) {
        s32 heading = o->ctrl.rangle + (s16)func_00346C50(gCameraPos, gCameraTarget);
        d = heading - o->unk92;
        o->stickHeading = heading;
        for (i = 0; i < 5; i++) {
            if (d >= D_005D61C0[i][0] || d <= D_005D61C0[i][1]) {
                sector = i;
                break;
            }
        }
        switch (sector) {
        case 0:
            buttons |= 1;
            break;
        case 1:
            buttons |= 1;
            buttons |= (d & 0x8000) ? 8 : 4;
            break;
        case 2:
        case 3:
        case 4:
        default:
            buttons |= 1;
            buttons |= (d & 0x8000) ? 8 : 4;
            break;
        }
        o->ctrl.cur &= 0xFFF0FFF0;
        o->ctrl.cur |= buttons;
        o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
        o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
    }
}

typedef struct { char *text; s16 frames; s16 last; } LobbyTextLine;
typedef struct { u8 pad0[0xC]; s32 unkC; LobbyTextLine **unk10; } LobbyTextSet;
typedef struct {
    u8 pad0[0xA]; u8 unkA; s16 unkC; u8 pad1[0x28 - 0xE]; s32 unk28; LobbyTextLine *unk2C;
    u8 pad2[0xB98 - 0x30]; u8 unkB98; u8 padB99[2]; s8 unkB9B; u8 padB9C[0xBB4 - 0xB9C]; u16 unkBB4;
    u8 padBB6[0xF78 - 0xBB6]; s32 unkF78;
} LobbyAvatar;
extern LobbyTextSet *D_0062EAF8[];
void latch_anim_target_frame_cross(u8 *o, f32 a);
void change_avatar_anim_default(void *, s32);
void ui_draw_set_color(s32);
void ui_draw_set_size(s32);
void set_avatar_action(s8 *w, s32 kind);

/* Plays a lobby avatar's text lines one after another: each is drawn centred near the bottom of the screen until
   its frame count runs out, or at once when the avatar's skip flag is set; after the last line the avatar's
   action is cleared.
   File 1 only. */
void Avatar_ShowTextLines(LobbyAvatar *a) {
    LobbyTextLine *line;
    LobbyTextSet *set;
    s32 n;
    s32 idx;

    switch (a->unkA) {
    case 0:
        set = D_0062EAF8[0];
        idx = a->unkB98;
        line = set->unk10[idx];
        line += a->unkBB4;
        a->unk28 = set->unkC;
        a->unk2C = line;
        a->unkC = line->frames;
        a->unkA++;
        latch_anim_target_frame_cross((u8 *)a, 30.0f);
        change_avatar_anim_default(a, 0x64);
        break;
    case 1:
        if (a->unkF78 & 0x20) {
            a->unkC = 0;
        }
        line = a->unk2C;
        if (--a->unkC < 0) {
            if (line->last == 0) {
                a->unkA++;
                a->unkB9B = 0;
            } else {
                a->unk2C = line + 1;
                a->unkC = line[1].frames;
            }
        } else {
            ui_draw_set_color(0);
            {
                char *text = line->text; /* match: a local copy of the pointer for the length loop */
                for (n = 0;; n++) {
                    if (text[n] == 0 || text[n] == 0xA) {
                        break;
                    }
                }
            }
            ui_draw_set_size(0x14);
            draw_lobby_text(0x140 - n * 10 / 2, 0x15E, 2, line->text);
        }
        break;
    case 2:
        a->unkB9B = 0;
        set_avatar_action((s8 *)a, 0);
        break;
    }
}
