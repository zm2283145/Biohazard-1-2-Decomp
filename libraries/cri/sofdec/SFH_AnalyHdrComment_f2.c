// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnalyHdrComment_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/gSKzg): gSKzg.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define TRUE (1)

typedef int Sint32;

typedef struct {
    char buffer[0x40];
} SfhComment;

/* the Sofdec header, up to its comment */
typedef struct {
    /* 0x00 */ char pad0[0xE0];
    /* 0xE0 */ SfhComment comment;
} SFD_HEADER;

typedef struct {
    Sint32 status;
    SFD_HEADER *header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

Sint32 isEffectiveVer(SfhObj *sfh);

void *memset(void *dst, int value, unsigned int size);

/* Copies a Sofdec header's comment to a buffer of 0x41 bytes, so that the text always ends in a zero byte. Returns
   0 for an unsupported header version. */
// src: DECOMPME gSKzg.c SFH_AnalyHdrComment
Sint32 SFH_AnalyHdrComment(SfhObj *sfh, SfhComment *comment)  {
    Sint32 is_ok;
    SfhComment *data = &sfh->header_data->comment;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        memset(comment, 0, sizeof(SfhComment) + 1);
        *comment = *data;
        return TRUE;
    }
    return is_ok;
}
