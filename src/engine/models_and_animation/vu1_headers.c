/* BOTH GAMES | engine > models and animation > vu1_headers.c */
/* VU1 headers. */
#include "system.h"
#include "capcom/model_2.h"
#include "ps2mem.h"
#include "capcom/fllight.h"


extern u8 gVu1ProgInfo00[], gVu1ProgInfo01[], gVu1ProgInfo02[], gVu1ProgInfo03[], gVu1ProgInfo04[], gVu1ProgInfo05[],
          gVu1ProgInfo06[], gVu1ProgInfo07[], gVu1ProgInfo08[], gVu1ProgInfo09[], gVu1ProgInfo0A[], gVu1ProgInfo0B[],
          gVu1ProgInfo0C[], gVu1ProgInfo0D[], gVu1ProgInfo0E[], gVu1ProgInfo0F[], gVu1ProgInfo10[], gVu1ProgInfo11[],
          gVu1ProgInfo12[], gVu1ProgInfo13[], gVu1ProgInfo14[], gVu1ProgInfo15[], gVu1ProgInfo16[], gVu1ProgInfo17[],
          gVu1ProgInfo18[], gVu1ProgInfo19[], gVu1ProgInfo1A[];

#define SKIN_BONES_MAX 32 /* matrices one skinned model entry can use */

extern FLLight flLIGHT[3];
extern f32 flPS2ATTENUATION1[3];
extern Mat44 flPS2VIEWPROJ;
extern Mat44 flPS2VIEWPORT;
extern Mat44 flPS2CLIPPROJ;
extern f32 flPS2FadeColor[4];
extern f32 flPS2Ambient[4];
extern f32 flFogEnd;
extern f32 flFogStart;

u32 flPS2GetSystemTmpBuff(u32 size, s32 align);

/* The matrices the drawing code leaves in scratchpad memory. */
#define WORLD_MATRICES PS2_SPR(0x70003700) /* one for each bone */
#define VIEW_MATRIX PS2_SPR(0x70003F40)
#define UV_SCROLL PS2_SPR(0x70003FC0)

/* How every header starts: a DMA tag that sends the header and goes on to the clay's packets, then the codes that
   make VU1 finish its last batch and store what follows at the start of its memory. */
typedef struct {
    u32 dmaTag;
    u32 next;
    u64 pad;
    u32 flush;
    u32 nop;
    u32 cycle;
    u32 unpack;
    f32 ambient[4];
} VuHeaderStart;

/* How every header ends: the code that starts the VU1 program. */
typedef struct {
    u32 run;
    u32 nop[3];
} VuHeaderEnd;

typedef struct {
    f32 end;
    f32 perUnit;    /* 1 / the distance over which the fog thickens */
    u32 pad[2];
} VuFog;

/* Three directional lights. */
typedef struct {
    f32 vectors[3][4];
    f32 diffuse[3][4];
    f32 ambient[4];     /* the three lights' together */
} VuDirLights;

/* One directional light and two point lights. */
typedef struct {
    f32 vectors[3][4];
    f32 attenuation[4];
    f32 diffuse[3][4];
    f32 ambient[3][4];
} VuLights;

typedef struct {
    f32 position[3][4];
    f32 attenuation[4];
    f32 diffuse[4];
    f32 ambient[4];
} VuPointLight;

typedef struct {
    Mat44 matrices[SKIN_BONES_MAX];
    f32 normals[SKIN_BONES_MAX][3][4];
} VuBones;

#define VIF_FLUSHA 0x13000000
#define VIF_STCYCL_4_4 0x01000404
#define VIF_UNPACK_V4_32 0x6C000000
#define VIF_MSCALF 0x15000000
#define DMA_NEXT 0x20000000

/* Fill in a header's start; start is the address in VU1 memory where the program begins. */
#define START_HEADER(h, clay, packets)                                                          \
    (h)->start.dmaTag = DMA_NEXT | (sizeof(*(h)) / 16 - 1);                                     \
    (h)->start.next = (packets);                                                                \
    (h)->start.pad = 0;                                                                         \
    (h)->start.flush = VIF_FLUSHA;                                                              \
    (h)->start.nop = 0;                                                                         \
    (h)->start.cycle = VIF_STCYCL_4_4;                                                          \
    (h)->start.unpack = VIF_UNPACK_V4_32 | ((sizeof(*(h)) / 16 - 3) << 16);                     \
    (h)->start.ambient[0] = flPS2Ambient[0] * (clay)->progInfo->colorScale;                            \
    (h)->start.ambient[1] = flPS2Ambient[1] * (clay)->progInfo->colorScale;                            \
    (h)->start.ambient[2] = flPS2Ambient[2] * (clay)->progInfo->colorScale;                            \
    (h)->start.ambient[3] = flPS2Ambient[3]

#define END_HEADER(h, program)                                                                  \
    (h)->end.run = (program) | VIF_MSCALF;                                                      \
    (h)->end.nop[0] = 0;                                                                        \
    (h)->end.nop[1] = 0;                                                                        \
    (h)->end.nop[2] = 0

#define SET_FADE(h)                                                                             \
    (h)->fade[0] = flPS2FadeColor[0];                                                           \
    (h)->fade[1] = flPS2FadeColor[1];                                                           \
    (h)->fade[2] = flPS2FadeColor[2];                                                           \
    (h)->fade[3] = flPS2FadeColor[3]

#define SET_FOG(h)                                                                              \
    (h)->fog.end = flFogEnd;                                                                    \
    (h)->fog.perUnit = 1.0f / (flFogEnd - flFogStart);                                          \
    (h)->fog.pad[0] = 0;                                                                        \
    (h)->fog.pad[1] = 0

/* The matrices from the model to the screen and to the clipping volume. */
#define SET_MATRICES(h, modelView)                                                                          \
    flPS2matMul2((h)->toScreen.m[0], (modelView).m[0], WORLD_MATRICES, VIEW_MATRIX, flPS2VIEWPROJ.m[0]);    \
    flPS2matMul((h)->toClip.m[0], (modelView).m[0], flPS2CLIPPROJ.m[0])

/* Each bone's matrix to the view, and the same for normals. */
#define SET_BONES(h, clay, i)                                                                               \
    for (i = 0; i < SKIN_BONES_MAX; i++) {                                                                  \
        if ((clay)->boneMask & (1 << i)) {                                                                  \
            flPS2matMulNormalize33((h)->bones.normals[i][0], (h)->bones.matrices[i].m[0],                   \
                                   (f32 *)WORLD_MATRICES + i * 16, VIEW_MATRIX);                            \
        }                                                                                                   \
    }

/* The three lights' directions, towards the light. */
#define SET_LIGHT_DIRECTIONS(v)                                                                 \
    (v)[0][0] = -flLIGHT[0].direction.x;                                                       \
    (v)[0][1] = -flLIGHT[0].direction.y;                                                       \
    (v)[0][2] = -flLIGHT[0].direction.z;                                                       \
    (v)[1][0] = -flLIGHT[1].direction.x;                                                       \
    (v)[1][1] = -flLIGHT[1].direction.y;                                                       \
    (v)[1][2] = -flLIGHT[1].direction.z;                                                       \
    (v)[2][0] = -flLIGHT[2].direction.x;                                                       \
    (v)[2][1] = -flLIGHT[2].direction.y;                                                       \
    (v)[2][2] = -flLIGHT[2].direction.z

/* The first light's direction and the other two lights' positions. */
#define SET_LIGHT_VECTORS(v)                                                                    \
    (v)[0][0] = -flLIGHT[0].direction.x;                                                       \
    (v)[0][1] = -flLIGHT[0].direction.y;                                                       \
    (v)[0][2] = -flLIGHT[0].direction.z;                                                       \
    (v)[0][3] = 1.0f;                                                                           \
    (v)[1][0] = flLIGHT[1].position.x;                                                         \
    (v)[1][1] = flLIGHT[1].position.y;                                                         \
    (v)[1][2] = flLIGHT[1].position.z;                                                         \
    (v)[1][3] = 1.0f;                                                                           \
    (v)[2][0] = flLIGHT[2].position.x;                                                         \
    (v)[2][1] = flLIGHT[2].position.y;                                                         \
    (v)[2][2] = flLIGHT[2].position.z;                                                         \
    (v)[2][3] = 1.0f

#define PICK(n, d)              \
    {                           \
        g->prog = (n);         \
        g->progInfo = (Vu1ProgInfo *)(d);         \
        return;                 \
    }

/* The VU1 program for the group: by its drawing flags (the low 24 bits; none above) and its mesh
   (flags | format: 0x21035/0x121035 plain, 0x221135/0x321135 with bone weights). unk48 stays -1
   when there's none.
   Both games. */
#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
void Vu1_SelectProgram(ModelEntry *g) {
    u32 flags;
    u32 fmt;

    g->prog = -1;
    g->progInfo = NULL;
    flags = g->renderFlags;
    fmt = g->used | g->vtxFormat;
    if (flags & 0xFF000000) {
        return;
    }
    switch (flags & 0xFFFFFF) {
    case 0x20080:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0, gVu1ProgInfo00);
        }
        return;
    case 0x8802:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(1, gVu1ProgInfo01);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(2, gVu1ProgInfo02);
        }
        return;
    case 0x2:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(3, gVu1ProgInfo03);
        }
        if (fmt == 0x121025 || fmt == 0x21025) {
            PICK(4, gVu1ProgInfo04);
        }
        return;
    case 0x20000:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(5, gVu1ProgInfo05);
        }
        if (fmt == 0x121025 || fmt == 0x21025) {
            PICK(6, gVu1ProgInfo06);
        }
        return;
    case 0x4202:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(7, gVu1ProgInfo07);
        }
        return;
    case 0x4002:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(8, gVu1ProgInfo08);
        }
        return;
    case 0x4000:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(9, gVu1ProgInfo09);
        }
        return;
    case 0x24000:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0xA, gVu1ProgInfo0A);
        }
        return;
    case 0xC202:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0xB, gVu1ProgInfo0B);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0xC, gVu1ProgInfo0C);
        }
        return;
    case 0x2C000:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0xD, gVu1ProgInfo0D);
        }
        return;
    case 0x2C080:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0xE, gVu1ProgInfo0E);
        }
        return;
    case 0x8882:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0xF, gVu1ProgInfo0F);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0x10, gVu1ProgInfo10);
        }
        return;
    case 0xC802:
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0x11, gVu1ProgInfo11);
        }
        return;
    case 0x2C822:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x12, gVu1ProgInfo12);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0x13, gVu1ProgInfo13);
        }
        return;
    case 0x2C802:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x14, gVu1ProgInfo14);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0x15, gVu1ProgInfo15);
        }
        return;
    case 0x28802:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x16, gVu1ProgInfo16);
        }
        if (fmt == 0x221135 || fmt == 0x321135) {
            PICK(0x17, gVu1ProgInfo17);
        }
        return;
    case 0x2C380:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x18, gVu1ProgInfo18);
        }
        return;
    case 0x24380:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x19, gVu1ProgInfo19);
        }
        return;
    case 0x24080:
        if (fmt == 0x121035 || fmt == 0x21035) {
            PICK(0x1A, gVu1ProgInfo1A);
        }
        return;
    }
}
#endif
#undef PICK

/* clang-format on */

/* out = a * b (4x4, rows).
   Both games. */
static void flPS2matMul(f32 *out, const f32 *a, const f32 *b) {
    /* match: VU0 instructions, which the compiler cannot emit */
    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf4, 0x0(b)
        lqc2 vf5, 0x10(b)
        lqc2 vf6, 0x20(b)
        lqc2 vf7, 0x30(b)
        lqc2 vf8, 0x0(a)
        lqc2 vf9, 0x10(a)
        lqc2 vf10, 0x20(a)
        lqc2 vf11, 0x30(a)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf8, vf7, vf8w
        vmulax.xyzw ACC, vf4, vf9x
        vmadday.xyzw ACC, vf5, vf9y
        vmaddaz.xyzw ACC, vf6, vf9z
        vmaddw.xyzw vf9, vf7, vf9w
        vmulax.xyzw ACC, vf4, vf10x
        vmadday.xyzw ACC, vf5, vf10y
        vmaddaz.xyzw ACC, vf6, vf10z
        vmaddw.xyzw vf10, vf7, vf10w
        vmulax.xyzw ACC, vf4, vf11x
        vmadday.xyzw ACC, vf5, vf11y
        vmaddaz.xyzw ACC, vf6, vf11z
        vmaddw.xyzw vf11, vf7, vf11w
        sqc2 vf8, 0x0(out)
        sqc2 vf9, 0x10(out)
        sqc2 vf10, 0x20(out)
        sqc2 vf11, 0x30(out)
    }
    /* clang-format on */
}

/* clang-format off */
/* ab = a * b, dst = ab * c (4x4): the model-view matrix and model to clip space in one. Static and
   defined before its callers, so they keep values in caller-saved registers across the call (as do the
   other static VU0 helpers below). Was MH2's Vu1_MtxMulChain in vu1_packets.c.
   Both games. */
// src: MH2 0x002F1840
// src: MH1-SYM 0x0017BEA0
static asm void flPS2matMul2(f32 *dst, f32 *ab, f32 *a, f32 *b, f32 *c) {
    .set noreorder
    lqc2 vf4, 0x0(a3)
    lqc2 vf5, 0x10(a3)
    lqc2 vf6, 0x20(a3)
    lqc2 vf7, 0x30(a3)
    lqc2 vf8, 0x0(a2)
    lqc2 vf9, 0x10(a2)
    lqc2 vf10, 0x20(a2)
    lqc2 vf11, 0x30(a2)
    vmulax.xyzw ACC, vf4, vf8x
    vmadday.xyzw ACC, vf5, vf8y
    vmaddaz.xyzw ACC, vf6, vf8z
    vmaddw.xyzw vf8, vf7, vf8w
    vmulax.xyzw ACC, vf4, vf9x
    vmadday.xyzw ACC, vf5, vf9y
    vmaddaz.xyzw ACC, vf6, vf9z
    vmaddw.xyzw vf9, vf7, vf9w
    vmulax.xyzw ACC, vf4, vf10x
    vmadday.xyzw ACC, vf5, vf10y
    vmaddaz.xyzw ACC, vf6, vf10z
    vmaddw.xyzw vf10, vf7, vf10w
    vmulax.xyzw ACC, vf4, vf11x
    vmadday.xyzw ACC, vf5, vf11y
    vmaddaz.xyzw ACC, vf6, vf11z
    vmaddw.xyzw vf11, vf7, vf11w
    sqc2 vf8, 0x0(a1)
    sqc2 vf9, 0x10(a1)
    sqc2 vf10, 0x20(a1)
    sqc2 vf11, 0x30(a1)
    lqc2 vf4, 0x0(t0)
    lqc2 vf5, 0x10(t0)
    lqc2 vf6, 0x20(t0)
    lqc2 vf7, 0x30(t0)
    vmulax.xyzw ACC, vf4, vf8x
    vmadday.xyzw ACC, vf5, vf8y
    vmaddaz.xyzw ACC, vf6, vf8z
    vmaddw.xyzw vf8, vf7, vf8w
    vmulax.xyzw ACC, vf4, vf9x
    vmadday.xyzw ACC, vf5, vf9y
    vmaddaz.xyzw ACC, vf6, vf9z
    vmaddw.xyzw vf9, vf7, vf9w
    vmulax.xyzw ACC, vf4, vf10x
    vmadday.xyzw ACC, vf5, vf10y
    vmaddaz.xyzw ACC, vf6, vf10z
    vmaddw.xyzw vf10, vf7, vf10w
    vmulax.xyzw ACC, vf4, vf11x
    vmadday.xyzw ACC, vf5, vf11y
    vmaddaz.xyzw ACC, vf6, vf11z
    vmaddw.xyzw vf11, vf7, vf11w
    sqc2 vf8, 0x0(a0)
    sqc2 vf9, 0x10(a0)
    sqc2 vf10, 0x20(a0)
    sqc2 vf11, 0x30(a0)
    jr ra
    nop
}

/* m = a * b; n = m's 3x3 rows normalized (w 0).
   Both games. */
// src: MH1-SYM 0x0017C000
static void flPS2matMulNormalize33(f32 *n, f32 *m, const f32 *a, const f32 *b) {
    /* match: VU0 instructions, which the compiler cannot emit */
    /* clang-format off */
    asm {
        .set noreorder
         lqc2       vf4, 0x0(b)
         lqc2       vf5, 0x10(b)
         lqc2       vf6, 0x20(b)
         lqc2       vf7, 0x30(b)
         lqc2       vf8, 0x0(a)
         lqc2       vf9, 0x10(a)
         lqc2       vf10, 0x20(a)
         lqc2       vf11, 0x30(a)
         vmulax.xyzw ACC, vf4, vf8x
         vmadday.xyzw ACC, vf5, vf8y
         vmaddaz.xyzw ACC, vf6, vf8z
         vmaddw.xyzw vf8, vf7, vf8w
         vmulax.xyzw ACC, vf4, vf9x
         vmadday.xyzw ACC, vf5, vf9y
         vmaddaz.xyzw ACC, vf6, vf9z
         vmaddw.xyzw vf9, vf7, vf9w
         vmulax.xyzw ACC, vf4, vf10x
         vmadday.xyzw ACC, vf5, vf10y
         vmaddaz.xyzw ACC, vf6, vf10z
         vmaddw.xyzw vf10, vf7, vf10w
         vmulax.xyzw ACC, vf4, vf11x
         vmadday.xyzw ACC, vf5, vf11y
         vmaddaz.xyzw ACC, vf6, vf11z
         vmaddw.xyzw vf11, vf7, vf11w
         sqc2       vf8, 0x0(m)
         sqc2       vf9, 0x10(m)
         sqc2       vf10, 0x20(m)
         sqc2       vf11, 0x30(m)
         vmul.xyz   vf5, vf8, vf8
         vmul.xyz   vf6, vf9, vf9
         vmul.xyz   vf7, vf10, vf10
         vsub.w     vf8, vf0, vf0
         vaddy.x    vf5, vf5, vf5y
         vaddy.x    vf6, vf6, vf6y
         vaddy.x    vf7, vf7, vf7y
         vsub.w     vf9, vf0, vf0
         vaddz.x    vf5, vf5, vf5z
         vaddz.x    vf6, vf6, vf6z
         vaddz.x    vf7, vf7, vf7z
         vsub.w     vf10, vf0, vf0
         vrsqrt     Q, vf0w, vf5x
         vwaitq
         vmulq.xyz  vf8, vf8, Q
         vrsqrt     Q, vf0w, vf6x
         vwaitq
         vmulq.xyz  vf9, vf9, Q
         vrsqrt     Q, vf0w, vf7x
         vwaitq
         vmulq.xyz  vf10, vf10, Q
         sqc2       vf8, 0x0(n)
         sqc2       vf9, 0x10(n)
         sqc2       vf10, 0x20(n)
    }
    /* clang-format on */
}

/* Takes the three light directions dirs[0..2] into model space (each times the transpose
 * of the 3x3 part of model, the model's matrix, which undoes its rotation), normalises them
 * and stores them transposed in dst, so that the VU1 program gets the three N.L with
 * one matrix product.
 * Both games. */
// src: MH2 0x002F1920
// src: MH1-SYM 0x0017C0E0
static asm void PS2SHADER_ADD_LIGHTVECD3(f32 *dst, f32 *model, f32 *dirs) {
    .set noreorder
    lqc2 vf7, 0x0(a1)
    lqc2 vf8, 0x10(a1)
    lqc2 vf9, 0x20(a1)
    vaddx.x vf4, vf0, vf7x
    vaddy.x vf5, vf0, vf7y
    vaddz.x vf6, vf0, vf7z
    vaddx.y vf4, vf0, vf8x
    vaddy.y vf5, vf0, vf8y
    vaddz.y vf6, vf0, vf8z
    vaddx.z vf4, vf0, vf9x
    vaddy.z vf5, vf0, vf9y
    vaddz.z vf6, vf0, vf9z
    lqc2 vf7, 0x0(a2)
    lqc2 vf8, 0x10(a2)
    lqc2 vf9, 0x20(a2)
    vmulax.xyz ACC, vf4, vf7x
    vmadday.xyz ACC, vf5, vf7y
    vmaddz.xyz vf7, vf6, vf7z
    vmulax.xyz ACC, vf4, vf8x
    vmadday.xyz ACC, vf5, vf8y
    vmaddz.xyz vf8, vf6, vf8z
    vmulax.xyz ACC, vf4, vf9x
    vmadday.xyz ACC, vf5, vf9y
    vmaddz.xyz vf9, vf6, vf9z
    vmul.xyz vf10, vf7, vf7
    vaddy.x vf10, vf10, vf10y
    vaddz.x vf10, vf10, vf10z
    vrsqrt Q, vf0w, vf10x
    vwaitq
    vmulq.xyz vf7, vf7, Q
    vmul.xyz vf10, vf8, vf8
    vaddy.x vf10, vf10, vf10y
    vaddz.x vf10, vf10, vf10z
    vrsqrt Q, vf0w, vf10x
    vwaitq
    vmulq.xyz vf8, vf8, Q
    vmul.xyz vf10, vf9, vf9
    vaddy.x vf10, vf10, vf10y
    vaddz.x vf10, vf10, vf10z
    vrsqrt Q, vf0w, vf10x
    vwaitq
    vmulq.xyz vf9, vf9, Q
    vaddx.x vf10, vf0, vf7x
    vaddy.x vf11, vf0, vf7y
    vaddz.x vf12, vf0, vf7z
    vaddx.y vf10, vf0, vf8x
    vaddy.y vf11, vf0, vf8y
    vaddz.y vf12, vf0, vf8z
    vaddx.z vf10, vf0, vf9x
    vaddy.z vf11, vf0, vf9y
    vaddz.z vf12, vf0, vf9z
    sqc2 vf10, 0x0(a0)
    sqc2 vf11, 0x10(a0)
    sqc2 vf12, 0x20(a0)
    jr ra
    nop
}

/* The point v in m's inverse, as three rows (x, 0, 0, 1), (y, ...), (z, ...); *f its scale.
   Both games. */
// src: MH1-SYM 0x0017C1C0
static void PS2SHADER_ADD_LIGHTVECP1(f32 *out, f32 *f, const f32 *m, const f32 *v) {
    f32 inv[16];
    f32 *p;

    flmatInvert(inv, m);
    p = inv;
    /* match: VU0 instructions, which the compiler cannot emit */
    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf4, 0x0(v)
        lqc2 vf5, 0x0(p)
        lqc2 vf6, 0x10(p)
        lqc2 vf7, 0x20(p)
        lqc2 vf8, 0x30(p)
        vmulax.xyzw ACC, vf5, vf4x
        vmadday.xyzw ACC, vf6, vf4y
        vmaddaz.xyzw ACC, vf7, vf4z
        vmaddw.xyzw vf4, vf8, vf4w
        vmove.xyzw vf5, vf0
        vmove.xyzw vf6, vf0
        vmove.xyzw vf7, vf0
        vaddx.x vf5, vf5, vf4x
        vaddy.x vf6, vf6, vf4y
        vaddz.x vf7, vf7, vf4z
        sqc2 vf5, 0x0(out)
        sqc2 vf6, 0x10(out)
        sqc2 vf7, 0x20(out)
    }
    /* clang-format on */
    *f = flPS2ATTENUATION1[0];
}

/* clang-format on */

/* Three lights into m's frame, as columns: the first a direction (normalized, through the transpose of the
   3x3 part), the other two through m's inverse; f the lighting constants.
   Both games. */
// src: MH1-SYM 0x0017C3E0 GUESS (confidence: high; PS2SHADER_ADD_LIGHTVECD1P2_2 with an inverse)
static void PS2SHADER_ADD_LIGHTVECD1P2(f32 *out, f32 *f, const f32 *m, const f32 *l) {
    f32 inv[16];
    f32 *p;

    flmatInvert(inv, m);
    p = inv;
    /* match: VU0 instructions, which the compiler cannot emit */
    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf10, 0x0(m)
        lqc2 vf11, 0x10(m)
        lqc2 vf12, 0x20(m)
        vaddx.x vf7, vf0, vf10x
        vaddy.x vf8, vf0, vf10y
        vaddz.x vf9, vf0, vf10z
        vaddx.y vf7, vf0, vf11x
        vaddy.y vf8, vf0, vf11y
        vaddz.y vf9, vf0, vf11z
        vaddx.z vf7, vf0, vf12x
        vaddy.z vf8, vf0, vf12y
        vaddz.z vf9, vf0, vf12z
        lqc2 vf10, 0x0(l)
        vmulax.xyz ACC, vf7, vf10x
        vmadday.xyz ACC, vf8, vf10y
        vmaddz.xyz vf10, vf9, vf10z
        vmul.xyz vf7, vf10, vf10
        vaddy.x vf7, vf7, vf7y
        vaddz.x vf7, vf7, vf7z
        vrsqrt Q, vf0w, vf7x
        vwaitq
        vmulq.xyz vf4, vf10, Q
        lqc2 vf7, 0x0(p)
        lqc2 vf8, 0x10(p)
        lqc2 vf9, 0x20(p)
        lqc2 vf10, 0x30(p)
        lqc2 vf11, 0x10(l)
        lqc2 vf12, 0x20(l)
        vmulax.xyzw ACC, vf7, vf11x
        vmadday.xyzw ACC, vf8, vf11y
        vmaddaz.xyzw ACC, vf9, vf11z
        vmaddw.xyzw vf5, vf10, vf11w
        vmulax.xyzw ACC, vf7, vf12x
        vmadday.xyzw ACC, vf8, vf12y
        vmaddaz.xyzw ACC, vf9, vf12z
        vmaddw.xyzw vf6, vf10, vf12w
        vaddx.x vf7, vf0, vf4x
        vaddy.x vf8, vf0, vf4y
        vaddz.x vf9, vf0, vf4z
        vaddx.y vf7, vf0, vf5x
        vaddy.y vf8, vf0, vf5y
        vaddz.y vf9, vf0, vf5z
        vaddx.z vf7, vf0, vf6x
        vaddy.z vf8, vf0, vf6y
        vaddz.z vf9, vf0, vf6z
        sqc2 vf7, 0x0(out)
        sqc2 vf8, 0x10(out)
        sqc2 vf9, 0x20(out)
    }
    /* clang-format on */
    f[0] = 0.0f;
    f[1] = flPS2ATTENUATION1[1];
    f[2] = flPS2ATTENUATION1[2];
}

/* Three lights into m's frame, as columns: the first a direction (normalized, through the 3x3
   part), the other two through all of m; f the lighting constants.
   Both games. */
// src: MH1-SYM 0x0017C5D0
static void PS2SHADER_ADD_LIGHTVECD1P2_2(f32 *out, f32 *f, const f32 *m, const f32 *l) {
    /* match: VU0 instructions, which the compiler cannot emit */
    /* clang-format off */
    asm {
        .set noreorder
         lqc2       vf7, 0x0(m)
         lqc2       vf8, 0x10(m)
         lqc2       vf9, 0x20(m)
         lqc2       vf10, 0x30(m)
         lqc2       vf11, 0x0(l)
         vmulax.xyz ACC, vf7, vf11x
         vmadday.xyz ACC, vf8, vf11y
         vmaddz.xyz vf11, vf9, vf11z
         vmul.xyz   vf12, vf11, vf11
         vaddy.x    vf12, vf12, vf12y
         vaddz.x    vf12, vf12, vf12z
         vrsqrt     Q, vf0w, vf12x
         vwaitq
         vmulq.xyz  vf4, vf11, Q
         lqc2       vf11, 0x10(l)
         lqc2       vf12, 0x20(l)
         vmulax.xyzw ACC, vf7, vf11x
         vmadday.xyzw ACC, vf8, vf11y
         vmaddaz.xyzw ACC, vf9, vf11z
         vmaddw.xyzw vf5, vf10, vf11w
         vmulax.xyzw ACC, vf7, vf12x
         vmadday.xyzw ACC, vf8, vf12y
         vmaddaz.xyzw ACC, vf9, vf12z
         vmaddw.xyzw vf6, vf10, vf12w
         vaddx.x    vf7, vf0, vf4x
         vaddy.x    vf8, vf0, vf4y
         vaddz.x    vf9, vf0, vf4z
         vaddx.y    vf7, vf0, vf5x
         vaddy.y    vf8, vf0, vf5y
         vaddz.y    vf9, vf0, vf5z
         vaddx.z    vf7, vf0, vf6x
         vaddy.z    vf8, vf0, vf6y
         vaddz.z    vf9, vf0, vf6z
         sqc2       vf7, 0x0(out)
         sqc2       vf8, 0x10(out)
         sqc2       vf9, 0x20(out)
    }
    /* clang-format on */
    f[0] = 0.0f;
    f[1] = flPS2ATTENUATION1[1];
    f[2] = flPS2ATTENUATION1[2];
}

/* The three lights' colours folded into one: the ambient parts (w 0), then the ambient plus light times s, at
   most s (alpha 128).
   Both games. */
// src: MH1-SYM 0x0017C8A0 GUESS (confidence: medium; PS2SHADER_ADD_LIGHTCOL3_2's one-colour form)
static void PS2SHADER_ADD_LIGHTCOL3(f32 *out, f32 s) {
    FLColor v[6];
    FLColor *p = v;

    v[0] = flLIGHT[0].diffuse;
    v[1] = flLIGHT[0].ambient;
    v[2] = flLIGHT[1].diffuse;
    v[3] = flLIGHT[1].ambient;
    v[4] = flLIGHT[2].diffuse;
    v[5] = flLIGHT[2].ambient;
    /* match: VU0 instructions, which the compiler cannot emit */
    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf4, 0x0(p)
        lqc2 vf5, 0x20(p)
        lqc2 vf6, 0x40(p)
        lqc2 vf7, 0x10(p)
        lqc2 vf8, 0x30(p)
        lqc2 vf9, 0x50(p)
        vsub.w vf4, vf0, vf0
        vsub.w vf5, vf0, vf0
        vsub.w vf6, vf0, vf0
        mfc1 t0, s
        ctc2.ni t0, vi21
        vadda.xyz ACC, vf7, vf8
        vmaddw.xyz vf10, vf9, vf0w
        sqc2 vf4, 0x0(out)
        sqc2 vf5, 0x10(out)
        sqc2 vf6, 0x20(out)
        vmuli.xyz vf10, vf10, I
        vminii.xyz vf10, vf10, I
        sqc2 vf10, 0x30(out)
    }
    /* clang-format on */
    out[15] = 128.0f;
}

/* The three lights' colours: the ambient parts (w 0), then the light parts times s, at most s
   (alpha 128).
   Both games. */
// src: MH1-SYM 0x0017C960
static void PS2SHADER_ADD_LIGHTCOL3_2(f32 *out, f32 s) {
    FLColor v[6];
    FLColor *p = v;

    v[0] = flLIGHT[0].diffuse;
    v[1] = flLIGHT[0].ambient;
    v[2] = flLIGHT[1].diffuse;
    v[3] = flLIGHT[1].ambient;
    v[4] = flLIGHT[2].diffuse;
    v[5] = flLIGHT[2].ambient;
    /* match: VU0 instructions, which the compiler cannot emit */
    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf4, 0x0(p)
        lqc2 vf5, 0x20(p)
        lqc2 vf6, 0x40(p)
        lqc2 vf7, 0x10(p)
        lqc2 vf8, 0x30(p)
        lqc2 vf9, 0x50(p)
        vsub.w vf4, vf0, vf0
        vsub.w vf5, vf0, vf0
        vsub.w vf6, vf0, vf0
        mfc1 t0, s
        ctc2.ni t0, vi21
        sqc2 vf4, 0x0(out)
        sqc2 vf5, 0x10(out)
        sqc2 vf6, 0x20(out)
        vmuli.xyz vf7, vf7, I
        vmuli.xyz vf8, vf8, I
        vmuli.xyz vf9, vf9, I
        vnop
        vminii.xyz vf7, vf7, I
        vminii.xyz vf8, vf8, I
        vminii.xyz vf9, vf9, I
        vnop
        sqc2 vf7, 0x30(out)
        sqc2 vf8, 0x40(out)
        sqc2 vf9, 0x50(out)
    }
    /* clang-format on */
    out[23] = 128.0f;
    out[19] = 128.0f;
    out[15] = 128.0f;
}

/* The ambient colour into a, the light's (times s, at most s; alpha 128) into b.
   Both games. */
static void PS2SHADER_ADD_LIGHTCOL1(f32 *a, f32 *b, f32 s) {
    a[0] = flLIGHT[0].diffuse.r;
    a[1] = flLIGHT[0].diffuse.g;
    a[2] = flLIGHT[0].diffuse.b;
    a[3] = flLIGHT[0].diffuse.a;
    b[0] = flLIGHT[0].ambient.r * s;
    b[1] = flLIGHT[0].ambient.g * s;
    b[2] = flLIGHT[0].ambient.b * s;
    b[3] = 128.0f;
    if (!(b[0] <= s)) {
        b[0] = s;
    }
    if (!(b[1] <= s)) {
        b[1] = s;
    }
    if (!(b[2] <= s)) {
        b[2] = s;
    }
}

/* Rows 0, 1 and 3 of the scratchpad matrix at 0x3FC0.
   Both games. */
static void PS2SHADER_ADD_UVSCROLL(f32 *out) {
    f32 *m = (f32 *)UV_SCROLL;

    /* match: VU0 instructions, which the compiler cannot emit */
    /* clang-format off */
    asm {
        .set noreorder
        lqc2 vf4, 0x0(m)
        lqc2 vf5, 0x10(m)
        lqc2 vf6, 0x30(m)
        sqc2 vf4, 0x0(out)
        sqc2 vf5, 0x10(out)
        sqc2 vf6, 0x20(out)
    }
    /* clang-format on */
}

/* Copies the scratchpad matrices (from 0x70003700) whose bit is set in mask to out. match: hand-written assembly in the
   original (no compiler form comes close), kept as assembly like flPS2matMul2 above. Static and defined before its
   caller, so Vu1Pkt_Dir3ScrollFogBones keeps its packet in v0 across the call.
   Both games. */
static asm void PS2SHADER_FLMATRIX_COPY(u128 *out, u32 mask) {
    .set noreorder
    lui $v1, 0x7000
    addiu $t2, $zero, 1
    ori $t3, $v1, 0x3700
L_loop:
    and $v1, $a1, $t2
    beqz $v1, L_skip
    nop
    lq $a2, 0x0($t3)
    lq $a3, 0x10($t3)
    lq $t0, 0x20($t3)
    lq $t1, 0x30($t3)
    sq $a2, 0x0($a0)
    sq $a3, 0x10($a0)
    sq $t0, 0x20($a0)
    sq $t1, 0x30($a0)
L_skip:
    sll $t2, $t2, 1
    addiu $a0, $a0, 0x40
    bnez $t2, L_loop
    addiu $t3, $t3, 0x40
    jr $ra
    nop
}

/* Vu1Pkt_Plain: VU1 drawing packet, plain.
   Packet header for the simplest unlit program: the ambient colour (scaled) and the matrices.
   Both games. */
u32 Vu1Pkt_Plain(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        Mat44 toScreen;
        Mat44 toClip;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_MATRICES(h, modelView);
    END_HEADER(h, start);
    return (u32)h;
}

/* Three directional lights: ambient, matrices, light directions and colour, UV scroll.
   Both games. */
u32 Vu1Pkt_Dir3Scroll(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        Mat44 toScreen;
        Mat44 toClip;
        VuDirLights lights;
        f32 scroll[3][4];
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 dirs[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_MATRICES(h, modelView);
    SET_LIGHT_DIRECTIONS(dirs);
    PS2SHADER_ADD_LIGHTVECD3(h->lights.vectors[0], (f32 *)WORLD_MATRICES, dirs[0]);
    PS2SHADER_ADD_LIGHTCOL3(h->lights.diffuse[0], g->progInfo->colorScale);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_Scroll: VU1 drawing packet, scroll.
   The smallest header (the shadow programs): the light scale, the matrices, no Mat44 copy.
   Both games. */
u32 Vu1Pkt_Scroll(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    END_HEADER(h, start);
    return (u32)h;
}

/* The same with fog.
   Both games. */
u32 Vu1Pkt_Dir3ScrollFog(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        Mat44 toScreen;
        Mat44 toClip;
        VuDirLights lights;
        f32 scroll[3][4];
        VuFog fog;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 dirs[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_MATRICES(h, modelView);
    SET_LIGHT_DIRECTIONS(dirs);
    PS2SHADER_ADD_LIGHTVECD3(h->lights.vectors[0], (f32 *)WORLD_MATRICES, dirs[0]);
    PS2SHADER_ADD_LIGHTCOL3(h->lights.diffuse[0], g->progInfo->colorScale);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    SET_FOG(h);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_Fade: VU1 drawing packet, fade.
   The same with the fade colour.
   Both games. */
u32 Vu1Pkt_Fade(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_FadeScroll: VU1 drawing packet, fade scroll.
   Fade colour, matrices and the UV scroll.
   Both games. */
u32 Vu1Pkt_FadeScroll(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_FadeScrollFog: VU1 drawing packet, fade scroll fog.
   Fade colour, matrices, UV scroll and fog.
   Both games. */
u32 Vu1Pkt_FadeScrollFog(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuFog fog;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    SET_FOG(h);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_FadeScrollFogView: VU1 drawing packet, fade scroll fog view.
   Fade colour, matrices, UV scroll, fog and the viewport.
   Both games. */
u32 Vu1Pkt_FadeScrollFogView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuFog fog;
        Mat44 viewport;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    h->viewport = flPS2VIEWPORT;
    SET_FOG(h);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_FadeView: VU1 drawing packet, fade view.
   Fade colour, matrices and the viewport.
   Both games. */
u32 Vu1Pkt_FadeView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        Mat44 viewport;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    h->viewport = flPS2VIEWPORT;
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFog: VU1 drawing packet, lit fog.
   A directional and two point lights: fog, matrices, light vectors and colours.
   Both games. */
u32 Vu1Pkt_LitFog(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        VuLights lights;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FOG(h);
    SET_MATRICES(h, modelView);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2(h->lights.vectors[0], h->lights.attenuation, (f32 *)WORLD_MATRICES, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->progInfo->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFogBones: VU1 drawing packet, lit fog bones.
   Skinned, a directional and two point lights: fog, matrices and up to 32 bones with their normal matrices.
   Both games. */
u32 Vu1Pkt_LitFogBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        VuLights lights;
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);
    s32 i;

    START_HEADER(h, g, buf);
    SET_FOG(h);
    h->toScreen = flPS2VIEWPROJ;
    h->toClip = flPS2CLIPPROJ;
    SET_BONES(h, g, i);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2_2(h->lights.vectors[0], h->lights.attenuation, (f32 *)VIEW_MATRIX, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->progInfo->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFogView: VU1 drawing packet, lit fog view.
   The same with the viewport matrix.
   Both games. */
u32 Vu1Pkt_LitFogView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        Mat44 viewport;
        VuLights lights;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FOG(h);
    SET_MATRICES(h, modelView);
    h->viewport = flPS2VIEWPORT;
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2(h->lights.vectors[0], h->lights.attenuation, (f32 *)WORLD_MATRICES, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->progInfo->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFogViewBones: VU1 drawing packet, lit fog view bones.
   The same with the viewport matrix.
   Both games. */
u32 Vu1Pkt_LitFogViewBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        Mat44 viewport;
        VuLights lights;
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);
    s32 i;

    START_HEADER(h, g, buf);
    SET_FOG(h);
    h->toScreen = flPS2VIEWPROJ;
    h->toClip = flPS2CLIPPROJ;
    h->viewport = flPS2VIEWPORT;
    SET_BONES(h, g, i);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2_2(h->lights.vectors[0], h->lights.attenuation, (f32 *)VIEW_MATRIX, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->progInfo->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFadeFog: VU1 drawing packet, lit fade fog.
   The same as Vu1Pkt_LitFog with the fade colour.
   Both games. */
u32 Vu1Pkt_LitFadeFog(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        VuLights lights;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_FOG(h);
    SET_MATRICES(h, modelView);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2(h->lights.vectors[0], h->lights.attenuation, (f32 *)WORLD_MATRICES, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->progInfo->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFadeFogBones: VU1 drawing packet, lit fade fog bones.
   The same as Vu1Pkt_LitFogBones with the fade colour.
   Both games. */
u32 Vu1Pkt_LitFadeFogBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        VuLights lights;
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);
    s32 i;

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_FOG(h);
    h->toScreen = flPS2VIEWPROJ;
    h->toClip = flPS2CLIPPROJ;
    SET_BONES(h, g, i);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2_2(h->lights.vectors[0], h->lights.attenuation, (f32 *)VIEW_MATRIX, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->progInfo->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFadeFogScroll: VU1 drawing packet, lit fade fog scroll.
   The same with the fade colour and UV scroll.
   Both games. */
u32 Vu1Pkt_LitFadeFogScroll(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuLights lights;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_FOG(h);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2(h->lights.vectors[0], h->lights.attenuation, (f32 *)WORLD_MATRICES, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->progInfo->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFadeFogScrollBones: VU1 drawing packet, lit fade fog scroll bones.
   The skinned lit programs' header: as Vu1Pkt_PointFadeFogScrollView's, with up to 32 bone matrices (and their
   normal matrices) and three lights.
   Both games. */
u32 Vu1Pkt_LitFadeFogScrollBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuLights lights;
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);
    s32 i;

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_FOG(h);
    h->toScreen = flPS2VIEWPROJ;
    h->toClip = flPS2CLIPPROJ;
    SET_BONES(h, g, i);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2_2(h->lights.vectors[0], h->lights.attenuation, (f32 *)VIEW_MATRIX, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->progInfo->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_PointFadeFogScrollView: VU1 drawing packet, point fade fog scroll view.
   The draw packets' header for the lit VU1 programs: the matrices, the light and the fog, then
   a call into buf and the program's start (MSCAL code).
   Both games. */
u32 Vu1Pkt_PointFadeFogScrollView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        Mat44 viewport;
        f32 scroll[3][4];
        VuPointLight light;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 position[4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_FOG(h);
    SET_MATRICES(h, modelView);
    h->viewport = flPS2VIEWPORT;
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    position[0] = flLIGHT[0].position.x;
    position[3] = 1.0f;
    position[1] = flLIGHT[0].position.y;
    position[2] = flLIGHT[0].position.z;
    PS2SHADER_ADD_LIGHTVECP1(h->light.position[0], h->light.attenuation, WORLD_MATRICES, position);
    PS2SHADER_ADD_LIGHTCOL1(h->light.diffuse, h->light.ambient, g->progInfo->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_PointFadeScrollView: VU1 drawing packet, point fade scroll view.
   The lit programs' header without fog.
   Both games. */
u32 Vu1Pkt_PointFadeScrollView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        Mat44 viewport;
        f32 scroll[3][4];
        VuPointLight light;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    f32 position[4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    h->viewport = flPS2VIEWPORT;
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    position[0] = flLIGHT[0].position.x;
    position[3] = 1.0f;
    position[1] = flLIGHT[0].position.y;
    position[2] = flLIGHT[0].position.z;
    PS2SHADER_ADD_LIGHTVECP1(h->light.position[0], h->light.attenuation, WORLD_MATRICES, position);
    PS2SHADER_ADD_LIGHTCOL1(h->light.diffuse, h->light.ambient, g->progInfo->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Skinned, three directional lights: the bones' matrices, light directions and colour, fog and UV scroll.
   Both games. */
u32 Vu1Pkt_Dir3ScrollFogBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        Mat44 toScreen;
        Mat44 toClip;
        VuDirLights lights;
        VuFog fog;
        f32 scroll[3][4];
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    flPS2matMul(h->toScreen.m[0], (f32 *)VIEW_MATRIX, flPS2VIEWPROJ.m[0]);
    flPS2matMul(h->toClip.m[0], (f32 *)VIEW_MATRIX, flPS2CLIPPROJ.m[0]);
    SET_LIGHT_DIRECTIONS(h->lights.vectors);
    PS2SHADER_FLMATRIX_COPY((u128 *)h->bones.matrices, g->boneMask);
    PS2SHADER_ADD_LIGHTCOL3(h->lights.diffuse[0], g->progInfo->colorScale);
    SET_FOG(h);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_LitFogScrollBones: VU1 drawing packet, lit fog scroll bones.
   The same as Vu1Pkt_LitFogBones with UV scroll.
   Both games. */
u32 Vu1Pkt_LitFogScrollBones(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        VuFog fog;
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        VuLights lights;
        VuBones bones;
        VuHeaderEnd end;
    } Header;
    f32 vectors[3][4];
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);
    s32 i;

    START_HEADER(h, g, buf);
    SET_FOG(h);
    h->toScreen = flPS2VIEWPROJ;
    h->toClip = flPS2CLIPPROJ;
    SET_BONES(h, g, i);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    SET_LIGHT_VECTORS(vectors);
    PS2SHADER_ADD_LIGHTVECD1P2_2(h->lights.vectors[0], h->lights.attenuation, (f32 *)VIEW_MATRIX, vectors[0]);
    PS2SHADER_ADD_LIGHTCOL3_2(h->lights.diffuse[0], g->progInfo->colorScale);
    END_HEADER(h, start);
    return (u32)h;
}

/* Vu1Pkt_FadeScrollView: VU1 drawing packet, fade scroll view.
   The same for the unlit programs: the matrices only.
   Both games. */
u32 Vu1Pkt_FadeScrollView(ModelEntry *g, u32 start, u32 buf) {
    typedef struct {
        VuHeaderStart start;
        f32 fade[4];
        Mat44 toScreen;
        Mat44 toClip;
        f32 scroll[3][4];
        Mat44 viewport;
        VuHeaderEnd end;
    } Header;
    Mat44 modelView;
    Header *h = (Header *)flPS2GetSystemTmpBuff(sizeof(Header), 0x10);

    START_HEADER(h, g, buf);
    SET_FADE(h);
    SET_MATRICES(h, modelView);
    PS2SHADER_ADD_UVSCROLL(h->scroll[0]);
    h->viewport = flPS2VIEWPORT;
    END_HEADER(h, start);
    return (u32)h;
}
