#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > files_background.h */
#ifndef FILES_BACKGROUND_H
#define FILES_BACKGROUND_H

#include "common.h"

/* One of the 32 sparks that drift over the files screen's background: a position or a velocity. */
typedef struct SparkVec {
    f32 x;
    f32 y;
} SparkVec;

/* An upload of part of the background image: where in the file, its size and where in VRAM. */
typedef struct FileBgPart {
    s32 ofs;
    s32 w;
    s32 h;
    s32 tbp;
} FileBgPart;

/* What the sprite drawn before this one left behind. */
typedef struct {
    u8 unk0[0x1E];
    u8 blend;           /* 0x1E */
    u8 mode;            /* 0x1F */
} FileBgPrev;

/* The files screen's background, 0x594 bytes (gFilesBackground): the image's palettes and its upload packets, the
   scroll of the picture, the 32 sparks and how far the virus tints it. init_files_background builds it; the menu
   draws it every frame. */
typedef struct FilesBackground {
    u8 unk0[0x14];
    u32 nclut;              /* 0x14: how many palettes */
    u8 *src;                /* 0x18: the image file */
    u32 *clut;              /* 0x1C: the palettes after the image */
    u8 *pkt[2];             /* 0x20: the upload packets, one per buffer */
    u8 *pktEnd[2];          /* 0x28 */
    s32 uvSlot;             /* 0x30: which buffer is in use */
    u8 *unk34;              /* 0x34: the next free place in the packet */
    u32 tbp;                /* 0x38 */
    s32 tbp2;               /* 0x3C */
    s32 used;               /* 0x40: bytes the block and its packets take */
    s32 unk44;              /* 0x44 */
    u8 unk48[0x58 - 0x48];
    s64 *tabUv[2];          /* 0x58: per buffer, the open tab's texture coordinates */
    u8 unk60[8];
    s32 unk68[4];           /* 0x68 */
    s32 scrollU;            /* 0x78: where the scrolling picture starts (write_background_scroll_uv) */
    s32 unk7C;
    u8 unk80[4];
    s32 spriteCount;        /* 0x84: sprites drawn so far this frame */
    FileBgPrev prev;        /* 0x88 */
    u8 unkA8[4];
    u32 ang[32];            /* 0xAC: the sparks' */
    SparkVec vel[32];       /* 0x12C */
    SparkVec step[32];      /* 0x22C: how far each moves a frame */
    SparkVec pos[32];       /* 0x32C */
    s32 unk42C[32];         /* 0x42C */
    s32 unk4AC[32];         /* 0x4AC */
    s8 ofs[32][2];          /* 0x52C */
    s8 unk56C[32];          /* 0x56C */
    s32 tintSteps;          /* 0x58C: how many steps the tint takes, from the virus level */
    s32 virusLevel;         /* 0x590 */
} FilesBackground;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > files_background.h */
#ifndef FILES_BACKGROUND_H
#define FILES_BACKGROUND_H

#include "common.h"

/* One of the 32 sparks that drift over the files screen's background: a position or a velocity. */
typedef struct SparkVec {
    f32 x;
    f32 y;
} SparkVec;

/* An upload of part of the background image: where in the file, its size and where in VRAM. */
typedef struct FileBgPart {
    s32 ofs;
    s32 w;
    s32 h;
    s32 tbp;
} FileBgPart;

/* What the sprite drawn before this one left behind. */
typedef struct {
    u8 unk0[0x1E];
    u8 blend;           /* 0x1E */
    u8 mode;            /* 0x1F */
} FileBgPrev;

/* The files screen's background, 0x594 bytes (gFilesBackground): the image's palettes and its upload packets, the
   scroll of the picture, the 32 sparks and how far the virus tints it. init_files_background builds it; the menu
   draws it every frame. */
typedef struct FilesBackground {
    u8 unk0[0x14];
    u32 nclut;              /* 0x14: how many palettes */
    u8 *src;                /* 0x18: the image file */
    u32 *clut;              /* 0x1C: the palettes after the image */
    u8 *pkt[2];             /* 0x20: the upload packets, one per buffer */
    u8 *pktEnd[2];          /* 0x28 */
    s32 uvSlot;             /* 0x30: which buffer is in use */
    u8 *unk34;              /* 0x34: the next free place in the packet */
    u32 tbp;                /* 0x38 */
    s32 tbp2;               /* 0x3C */
    s32 used;               /* 0x40: bytes the block and its packets take */
    s32 unk44;              /* 0x44 */
    u8 unk48[0x58 - 0x48];
    s64 *tabUv[2];          /* 0x58: per buffer, the open tab's texture coordinates */
    u8 unk60[8];
    s32 unk68[4];           /* 0x68 */
    s32 scrollU;            /* 0x78: where the scrolling picture starts (write_background_scroll_uv) */
    s32 unk7C;
    u8 unk80[4];
    s32 spriteCount;        /* 0x84: sprites drawn so far this frame */
    FileBgPrev prev;        /* 0x88 */
    u8 unkA8[4];
    u32 ang[32];            /* 0xAC: the sparks' */
    SparkVec vel[32];       /* 0x12C */
    SparkVec step[32];      /* 0x22C: how far each moves a frame */
    SparkVec pos[32];       /* 0x32C */
    s32 unk42C[32];         /* 0x42C */
    s32 unk4AC[32];         /* 0x4AC */
    s8 ofs[32][2];          /* 0x52C */
    s8 unk56C[32];          /* 0x56C */
    s32 tintSteps;          /* 0x58C: how many steps the tint takes, from the virus level */
    s32 virusLevel;         /* 0x590 */
} FilesBackground;

#endif

#else
#ifndef FILES_BACKGROUND_H
#define FILES_BACKGROUND_H

#include "common.h"

/* One of the 32 sparks that drift over the files screen's background: a position or a velocity. */
typedef struct SparkVec {
    f32 x;
    f32 y;
} SparkVec;

/* An upload of part of the background image: where in the file, its size and where in VRAM. */
typedef struct FileBgPart {
    s32 ofs;
    s32 w;
    s32 h;
    s32 tbp;
} FileBgPart;

/* The files screen's background, 0x594 bytes (gFilesBackground): the image's palettes and its upload packets, the
   scroll of the picture, the 32 sparks and how far the virus tints it. init_files_background builds it; the menu
   draws it every frame. */
typedef struct FilesBackground {
    u8 unk0[0x14];
    u32 nclut;              /* 0x14: how many palettes */
    u8 *src;                /* 0x18: the image file */
    u32 *clut;              /* 0x1C: the palettes after the image */
    u8 *pkt[2];             /* 0x20: the upload packets, one per buffer */
    u8 *pktEnd[2];          /* 0x28 */
    s32 uvSlot;             /* 0x30: which buffer is in use */
    u8 *unk34;              /* 0x34 */
    s32 tbp;                /* 0x38 */
    s32 tbp2;               /* 0x3C */
    s32 used;               /* 0x40: bytes the block and its packets take */
    s32 unk44;              /* 0x44 */
    u8 unk48[0x68 - 0x48];
    s32 unk68[4];           /* 0x68 */
    s32 scrollU;            /* 0x78: where the scrolling picture starts (write_background_scroll_uv) */
    s32 unk7C;
    u8 unk80[4];
    s32 sparkFrame;         /* 0x84 */
    u8 unk88[0xAC - 0x88];
    u32 ang[32];            /* 0xAC: the sparks' */
    SparkVec vel[32];       /* 0x12C */
    s32 unk22C[32][2];      /* 0x22C */
    SparkVec pos[32];       /* 0x32C */
    s32 unk42C[32];         /* 0x42C */
    s32 unk4AC[32];         /* 0x4AC */
    s8 ofs[32][2];          /* 0x52C */
    s8 unk56C[32];          /* 0x56C */
    s32 tintSteps;          /* 0x58C: how many steps the tint takes, from the virus level */
    s32 virusLevel;         /* 0x590 */
} FilesBackground;

#endif

#endif
