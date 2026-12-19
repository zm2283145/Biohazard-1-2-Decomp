/* BOTH GAMES | engine > models and animation > model_file.c */
/* Model files (AMO): finding a part, material or texture chunk, and a part's matrix and material lists.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/model_file.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define ModelFile_Header GetFileHeadAMO
#define ModelChunk_Check SearchDirectoryAMO
#define ModelChunk_Get GetSubDataAMO
#define ModelFile_GetMat plAMOGetMaterialHead
#define ModelFile_GetPart plAMOGetModelHead
#define ModelFile_GetPartMats plAMOGetMaterialList
#define ModelFile_GetTex plAMOGetTextureHead

#include "capcom/common_9.h"
#include "capcom/model_2.h"
#include "capcom/heap.h"

ModelChunk *ModelFile_Header(u8 *file);

s32 ModelChunk_Check(ModelChunk *parent, s32 type);

ModelChunk *ModelChunk_Get(ModelChunk *parent, s32 type, s32 idx);

/* The list in MODEL_CHUNK_MTX_LIST of part partIdx of modelFile (a mesh part) into out: the
 * count, then the entries as s16. 0, or -1.
 * Both games. */
// src: MH2 0x002F6770
s32 ModelFile_GetPartList(s16 *out, u8 *modelFile, s32 partIdx) {
    ModelChunk *part;
    ModelChunk *listChunk;
    s32 *entry;
    s32 i;
    s32 entryCount;

    part = ModelFile_GetPart(modelFile, partIdx);
    if (part->type != MODEL_PART_MESH) {
        return -1;
    }
    listChunk = ModelChunk_Get(part, MODEL_CHUNK_MTX_LIST, 0);
    if (listChunk == NULL) {
        return -1;
    }
    entryCount = listChunk->count;
    entry = MODEL_CHUNK_DATA(listChunk);
    out[0] = entryCount;
    for (i = 0; i < entryCount; i++) {
        out[i + 1] = entry[0];
        entry = &entry[1];
    }
    return 0;
}

/* Part partIdx of modelFile, or NULL. The test against the count lets partIdx equal the count, but that is harmless:
   ModelChunk_Get with MODEL_CHUNK_ANY refuses an index that is not below the count, so it still gives NULL. The same
   holds for the material and texture lookups below.
   Both games. */
// src: MH2 0x002F6A30
// src: MH1 0x001908C0
ModelChunk *ModelFile_GetPart(u8 *modelFile, u32 partIdx) {
    ModelChunk *root = ModelFile_Header(modelFile);
    ModelChunk *chunk;

    if (ModelChunk_Check(root, MODEL_CHUNK_PARTS) != 0) {
        return NULL;
    }
    chunk = ModelChunk_Get(root, MODEL_CHUNK_PARTS, 0);
    if (chunk == NULL) {
        return NULL;
    }
    if (chunk->count < partIdx) {
        return NULL;
    }
    chunk = ModelChunk_Get(chunk, MODEL_CHUNK_ANY, partIdx);
    if (chunk == NULL) {
        return NULL;
    }
    return chunk;
}

/* Material matIdx's chunk in modelFile, or NULL (as ModelFile_GetPart).
   Both games. */
// src: MH2 0x002F6B50
// src: MH1 0x001909E0
ModelChunk *ModelFile_GetMat(u8 *modelFile, u32 matIdx) {
    ModelChunk *root = ModelFile_Header(modelFile);
    ModelChunk *chunk;

    if (ModelChunk_Check(root, MODEL_CHUNK_MATERIALS) != 0) {
        return NULL;
    }
    chunk = ModelChunk_Get(root, MODEL_CHUNK_MATERIALS, 0);
    if (chunk == NULL) {
        return NULL;
    }
    if (chunk->count < matIdx) {
        return NULL;
    }
    chunk = ModelChunk_Get(chunk, MODEL_CHUNK_ANY, matIdx);
    if (chunk == NULL) {
        return NULL;
    }
    return chunk;
}

/* Texture texIdx's chunk in modelFile, or NULL (as ModelFile_GetPart).
   Both games. */
// src: MH2 0x002F6D30
// src: MH1 0x00190BC0
ModelChunk *ModelFile_GetTex(u8 *modelFile, u32 texIdx) {
    ModelChunk *root = ModelFile_Header(modelFile);
    ModelChunk *chunk;

    if (ModelChunk_Check(root, MODEL_CHUNK_TEXTURES) != 0) {
        return NULL;
    }
    chunk = ModelChunk_Get(root, MODEL_CHUNK_TEXTURES, 0);
    if (chunk == NULL) {
        return NULL;
    }
    if (chunk->count < texIdx) {
        return NULL;
    }
    chunk = ModelChunk_Get(chunk, MODEL_CHUNK_ANY, texIdx);
    if (chunk == NULL) {
        return NULL;
    }
    return chunk;
}

/* The words of MODEL_CHUNK_PART_MATS of part partIdx of modelFile into outMatIds; 1, or 0.
   Both games. */
// src: MH2 0x002F6E70
// src: MH1 0x00190D00
s32 ModelFile_GetPartMats(u8 *modelFile, u32 partIdx, s32 *outMatIds) {
    ModelChunk *part;
    ModelChunk *matsChunk;
    u32 i;
    u32 matCount;
    s32 *matIds;

    part = ModelFile_GetPart(modelFile, partIdx);
    if (part == NULL) {
        return 0;
    }
    matsChunk = ModelChunk_Get(part, MODEL_CHUNK_PART_MATS, 0);
    if (matsChunk == NULL) {
        return 0;
    }
    matCount = matsChunk->count;
    matIds = MODEL_CHUNK_DATA(matsChunk);
    for (i = 0; i < matCount; i++) {
        outMatIds[i] = *matIds++;
    }
    return 1;
}
