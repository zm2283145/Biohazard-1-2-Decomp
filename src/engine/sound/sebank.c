// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > sound > sebank.c */
/* Sound effect banks and playing their sounds. A .snd file (in partition 3 of the game's disc archive) is a sound
   bank: a header, the sample data and a table of sounds. In the order of the file:
   - loading: enqueue_sound_bank_load puts a bank name in a queue of eight; the queue's service function reads the
     file with ADXF and sends it to the sound driver (sdr.c), and install_sound_bank_and_wait does the same at once;
   - playing: play_bank_sound starts sound `id` of bank `bank` and the sounds chained to it;
     attenuate_spatial_sound_and_request does that for a sound at a position, with the volume and pan the listener
     hears;
   - the request_* functions are what the rest of the game calls: menu sounds (bank 0), bank 1 and 2 sounds, the
     players' own (bank 4 + player), enemies' (bank 13) and voices (bank 12);
   - room sounds (reserve_room_sound_record and the service_room_sound_* steps keep a looping sound at a place or
     following an actor), footsteps and hits (get_footstep_sound_offset and the request_actor_* functions) and the
     scenario's own sound numbers (remap_sound_event_by_scenario);
   - the sounds of a room's enemies are put together into one bank: combine_sound_payloads,
     merge_sound_bank_metadata (a draft that does not match yet) and stage_enemy_sound_bank_data; enemysnd.c picks
     the files. */
#ifdef VERSION_F2   /* File 2's names for these */
#define func_5445D0 func_005445D0
#endif
#include "cri.h"
#include "sce.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"
#include "scenarios.h"
#include "sound_bank_queue.h"

extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
typedef struct {
    f32 x, y, z;
} Pos3;
typedef struct {
    s8 used;
    s8 unk1;
    s8 sound;
    u8 unk3;
    s8 state;
    u8 unk5[3];
    s16 timer;
    u8 unkA[0x24 - 0xA];
    s32 unk24;
    void (*fn)();
    Pos3 pos;
    s16 unk38;
    u8 unk3A[2];
} SeSlot;
extern SeSlot gRoomSounds[];
void service_room_sound_spatial();
extern s8 D_00239F91;
s32 copy_sound_source_position(s32 id, f32 *pos);
extern u8 D_002170A0[];
typedef struct {
    s16 kind;
    s16 arg;
} RoomSound;
extern RoomSound D_557C00[];
extern u8 D_48C001[];
void flSndAllStop(void);
void stop_three_stream_channels(void);
void request_bank_twelve_sound_by_event(s32 id);
void start_ADXT_archive_member(s32 a, s32 b, s32 c);
void load_voice_archive_slot(s32 a, s32 b);

f32 func_634380(DrawObjFull *p, f32 *pos);
void request_bank1_sound_no_owner(f32 *pos, s32 id);

s32 printf(const char *fmt, ...);
s32 sprintf(char *dst, const char *fmt, ...);
s32 strlen(const char *s);
char *strupr(char *s);
s32 FlushCache(s32 op);

extern char *gSoundPartitionNames[];  /* partition 3's names */

#ifdef VERSION_F2
extern char *D_00219E10[];  /* File 2's name table for this lookup (0x73D names) */
#endif


extern char gSndFileNameFmt[];   /* "%s.snd" */
extern u8 D_003065D5[];     /* GS memory for movies: 2 a movie's */
s32 SdrPortClr(s32 port);

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 bA;
    u8 bB;
} SeInfo;               /* 0x0C */

extern SeInfo gBankSoundTable[14][128];
s32 SdrDmaLoadReq(u32 bank, u32 a0, s32 n0, u32 a1, s32 n1, u32 a2, s32 n2);
s32 SdrSendReq(s32 nowait);

typedef struct {
    u8 unk0[8];
    s32 off0;           /* 0x08 */
    s32 n0;             /* 0x0C */
    s32 off1;           /* 0x10 */
    s32 n1;             /* 0x14 */
    s32 off2;           /* 0x18 */
    s32 n2;             /* 0x1C */
    s32 tblOff;         /* 0x20: the sound table (16-byte entries after a 16-byte header) */
    s32 tblSize;        /* 0x24 */
} SndHead;

s32 queue_sound_bank_transfers(u8 *snd, u32 slot);
s32 SdrChkSendReq(s32 nowait);
s32 SdrGetState(u32 cmd, s32 arg);
void ADXM_Lock(void);   /* CRI: hold the disc for us */
void ADXM_Unlock(void);   /* and let it go */
extern s32 gDiscLockOn;      /* CRI file system up */
extern s32 gAdxmLockCount;      /* disc hold count */
s32 sceGsSyncV(s32 mode);
extern char gSndExtension[];   /* ".snd" */
extern u8 *gOptionsWorkMemory[];    /* (Options) bank buffer */
extern char gCommonBankName[];   /* "common" */
s32 SdrSetRev(u32 core, u32 mode, s16 depth, u8 delay, u8 feedback);
extern char gStartBankName[];   /* "start" */
extern char gDownloadBankName[];   /* "download" */
extern char gResultBankName[];   /* "result" */
extern char gShopBankName[];   /* "shop" */
extern u8 gSoundBankSlotUsed[];     /* the queue's slotUsed bytes: 1 once a bank's load has been queued */
u16 random_number(s32 which);   /* random numbers */
s32 SdrSeReq(u32 key, s8 vol, s8 pan, s16 pitch, s8 flag);
s32 SdrSeCancel(u32 key);
s32 play_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
s32 SdrSeChg(u32 key, s8 vol, s8 pan, s16 pitch);
s32 change_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);
extern s32 *gSoundFalloffTables[];
s32 compute_placed_sound_volume_pan(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
extern u16 gOptionsScenario[]; /* the scenario */
extern s16 D_006FC730[]; /* (GAME.BIN) per scenario: the sound for each of bank 2's */
extern s16 D_006FC8D0[];
extern s16 D_006FCA70[];
extern s16 D_006FCC10[];
extern s16 D_006FCDB0[];
extern s16 gLastRemappedSound; /* the last such sound */
u16 random_number(s32 n);
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 n);
extern s8 D_006FCF50[][2]; /* (GAME.BIN) per NPC model: [1] its footstep sound's offset */
extern s8 D_006FD080[][3]; /* (GAME.BIN) per character and costume */
u16 func_5445D0(f32 *pos);
extern Mat44 gViewMatrix;

/* The enemy sound bank: pieces (sequences and waves) added one by one, then merged and sent as
   one bank. */
typedef struct {
    s32 count; /* pieces */
    u8 *seqs[4]; /* each piece's sequences */
    s32 seqSize; /* sequence bytes so far */
    s32 waveSize; /* wave bytes so far */
    u8 *seqBase; /* where the sequences go */
    u8 *waveBase; /* where the waves go */
} SeMerge;

extern SeMerge hdpack;
extern char gSndDataOverMsg[]; /* "SND DATA OVER!" */
s32 merge_sound_bank_metadata(s32 n, u8 **seqs, u8 *out);
void cScriptBase_sm_printf(const char *fmt, ...);
void adxm_lock_counted(void);
void adxm_unlock_counted(void);
s32 combine_sound_payloads(u8 *data, u8 *work, u32 slot);
void flSndJointSet(u8 *snd);
extern char gNpcBankName[]; /* "s01_npc00" */
void SdrAllStop(void);

/* Merging sound-driver sequence banks: each piece is a 16-byte header, a 0x28-byte header of chunk
   offsets (-1: none) and up to five chunks, each {4 words: the 3rd its size, the 4th its last
   index} then a table of entry offsets (-1: none) and the entries. The merge keeps piece 0's
   headers and concatenates the entries, renumbering what entries refer to in the chunk before. */
typedef struct {
    u8 *base; /* the piece */
    u8 *base2;
    u8 *hdr; /* base + 0x10 */
    u8 *c24; /* its chunks (or (u8 *)-1) */
    u8 *c14;
    u8 *c18;
    u8 *c1C;
    u8 *c20;
} SePiece;

extern u8 *D_003089D0; /* the output */
extern u8 *D_003089D4; /* its header */
extern u8 *D_003089D8; /* its chunk-offset header */
extern u8 *D_003089E0; /* the chunks written */
extern u8 *D_003089E4;
extern u8 *D_003089E8;
extern u8 *D_003089EC;
extern SePiece D_003089F0[16];
void flMemset(void *p, u8 value, s32 size);
s8 func_00584790(u8 item); /* GAME.BIN */
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 se);

/* Looks a file name up in a partition's name table (stored XORed with 0xFF). Leading ROM\, RDT\ or
   EDIT\ is dropped and \ / . - become _.
   Both games. */
s32 find_archive_name_in_table(char **table, s32 n, const char *name) {
    s32 found;
    char *q;
    char up[0x100];
    s32 k;
    char *p;
    char key[0x100];
    s32 i;
    s32 len;
    char tmp[0x100];
    char *src;

    strcpy(up, name);
    strupr(up);
    p = up;
    len = strlen(p);
    i = 0;
    found = 0;
    while (*p != 0) {
        if ((s8)(s32)p[0] == 'R' && p[1] == 'O' && p[2] == 'M' && (p[3] == '\\' || p[3] == '/')) {
            found = 1;
            p += 4;
            break;
        }
        if ((s8)(s32)p[0] == 'R' && p[1] == 'D' && p[2] == 'T' && (p[3] == '\\' || p[3] == '/')) {
            found = 1;
            p += 4;
            break;
        }
        if ((s8)(s32)p[0] == 'E' && p[1] == 'D' && p[2] == 'I' && p[3] == 'T' && (p[4] == '\\' || p[4] == '/')) {
            found = 1;
            p += 5;
            break;
        }
        i++;
        p++;
        if (i + 3 >= len) {
            break;
        }
    }
    if (!found) {
        p = up;
    }
    strcpy(key, p);
    for (q = key; *q != 0; q++) {
        if ((s8)(s32)*q == '\\') {
            *q = '_';
        }
        if (*q == '/') {
            *q = '_';
        }
        if (*q == '.') {
            *q = '_';
        }
        if (*q == '-') {
            *q = '_';
        }
    }
    for (k = 0; k < n; table++, k++) {
        src = *table;
        len = strlen(src);
        for (i = 0; i < len; i++) {
            tmp[i] = *src++ ^ 0xFF;
        }
        tmp[i] = 0;
        if (strcmp(key, tmp) == 0) {
            return k;
        }
    }
    return -1;
}

/* Returns the index of a sound archive member in the game's name table, or a negative number when it is not
   listed.
   Both games. */
s32 lookup_sound_archive_name(const char *name) {
#ifdef VERSION_F2
    return find_archive_name_in_table(D_00219E10, 0x73D, name);
#else
    return find_archive_name_in_table(gSoundPartitionNames, 420, name);
#endif
}

/* Looks a sound archive member name up in partition 3's table of 420 names.
   File 1 only. */
s32 find_sound_archive_member(const char *name) {
    return find_archive_name_in_table(gSoundPartitionNames, 420, name);
}

/* Queues loading sound bank name into slot (-1 if it can't now).
   Both games. */
// src: PAL-SERVER 0x001A5BB0 GUESS (confidence: medium)
s32 enqueue_sound_bank_load(char *name, s32 slot) {
    SoundBankQueue *q;
    u8 next;

    if (name == NULL) {
        return -1;
    }
    if (D_003065D5[0] == 2) {
        return -1;
    }
    q = &gSoundBankQueue;
    if (gSoundBankQueue.count >= 8) {
        return -1;
    }
    next = q->tail + 1;
    if (next >= 8) {
        next = 0;
    }
    q->result[q->tail] = 0;
    q->slot[q->tail] = slot;
    memcpy(q->name[q->tail], name, 0x10);
    q->name[q->tail][15] = 0;
    q->tail = next;
    q->count++;
    if (q->state == 0) {
        q->state = 1;
    }
    return 0;
}

/* Take the next request
   Both games. */
s32 pop_sound_bank_queue_slot(SoundBankQueue *q) {
    s32 h = -1;

    if (q->count == 0) {
        q->state = 0;
    } else {
        h = q->head++;
        if (q->head >= 8) {
            q->head = 0;
        }
        q->count--;
    }
    return h;
}

// src: PAL-SERVER 0x001A5440 GUESS (confidence: medium)
/* Clears sound port `slot`: it only calls SdrPortClr. The name is the PAL server's guess (a command ring is not
   visible here); the new name is in review-46-names-for-lead.tsv.
   match: the old-style (K&R) parameter list is what the original compiled from; a prototype form gives other code. */
void cmdring_push_byte(slot) u8 slot;
{
    SdrPortClr(slot);
}

s32 queue_sound_bank_transfers(u8 *snd, u32 slot) {
    s32 r;
    s32 i;
    u32 n;
    s8 *base;
    SndHead *h;
    s8 *src;
    SeInfo *dst;
    SeInfo *tbl;

    if (slot >= 14) {
        return -1;
    }
    base = (s8 *)snd;
    h = (SndHead *)snd;
    src = (s8 *)(base + h->tblOff + 0x10);
    tbl = gBankSoundTable[slot];
    dst = tbl;
    memset(tbl, 0, sizeof(gBankSoundTable[0]));
    n = (u32)h->tblSize >> 4;
    i = 0;
    while (i < 128 && (u32)i < (u32)(h->tblSize - 0x10) >> 4) {
        i++;
        dst->b0 = src[0];
        dst->b5 = src[9];
        dst->b4 = src[8];
        dst->h2 = *(s16 *)(src + 0xA);
        dst->b6 = src[0xC];
        dst->b7 = src[0xD];
        dst->b8 = src[6] & 0x7F;
        dst->b9 = (src[6] & 0x80) != 0;
        dst->bB = src[0xF];
        src += 0x10;
        dst++;
    }
    r = SdrDmaLoadReq(slot, (u32)(base + h->off0), h->n0, (u32)(base + h->off1), h->n1, (u32)(base + h->off2), h->n2);
    if (r < 0) {
        memset(tbl, 0xFF, sizeof(gBankSoundTable[0]));
        return r;
    }
    FlushCache(0);
    SdrSendReq(1);
    return n;
}

/* Once a frame: work on the bank queue.
   File 1 only. */
void service_sound_bank_load_phases(void) {
    SoundBankQueue *q = &gSoundBankQueue;
    char path[0x100];
    s32 slot;
    s32 fid;

    switch (q->state) {
    case 0:
        break;
    case 1:
        q->cur = pop_sound_bank_queue_slot(q);
        if (q->cur < 0) {
            return;
        }
        slot = q->slot[q->cur];
        if (slot < 15 && q->loaded[slot] != NULL && strcmp(q->name[q->cur], q->loaded[slot]) == 0) {
            return;
        }
        cmdring_push_byte(slot);
        sprintf(path, gSndFileNameFmt, q->name[q->cur]);
        fid = find_sound_archive_member(path);
        if (fid < 0) {
            return;
        }
        q->adxf = ADXF_OpenAfs(3, fid);
        if (q->adxf == NULL) {
            return;
        }
        ADXF_ReadNw(q->adxf, ADXF_GetFsizeSct(q->adxf), q->buffer);
        q->state++;
        q->slotState[slot] = 1;
        q->slotUsed[slot] = 1;
        return;
    case 2:
        if (ADXF_GetStat(q->adxf) != 3) {
            return;
        }
        ADXF_Close(q->adxf);
        q->adxf = NULL;
        slot = q->slot[q->cur];
        q->result[q->cur] = queue_sound_bank_transfers(q->buffer, slot);
        if (q->result[q->cur] < 0) {
            q->state = 1;
            q->slotState[slot] = 0;
            return;
        }
        if (slot < 16) {
            q->loaded[slot] = q->name[q->cur];
        }
        q->state++;
    case 3:
        if (SdrChkSendReq(1) > 0) {
            return;
        }
        q->state++;
    case 4:
        if (SdrGetState(0x8000000C, 1) > 0) {
            return;
        }
        q->state++;
    case 5:
        q->slotState[q->slot[q->cur]] = 2;
        q->state = 1;
        break;
    }
}

/* Takes the ADXM lock on the first call and counts each nested call. The mc code compiled from the Street Fighter III
   decomp calls it as ADXM_Lock.
   Both games. */
void adxm_lock_counted(void) {
    if (gDiscLockOn != 0) {
        if (gAdxmLockCount == 0) {
            ADXM_Lock();
            gAdxmLockCount++;
        } else {
            gAdxmLockCount++;
        }
    }
}

/* Counts one nested lock down and releases the ADXM lock on the last one. The Street Fighter III decomp's mc code
   calls it as ADXM_Unlock.
   Both games. */
void adxm_unlock_counted(void) {
    if (gDiscLockOn != 0) {
        if (gAdxmLockCount == 1) {
            ADXM_Unlock();
            gAdxmLockCount--;
            return;
        }
        gAdxmLockCount--;
        if (gAdxmLockCount < 0) {
            gAdxmLockCount = 0;
        }
    }
}

/* Send a bank and wait until the driver has it.
   Both games. */
// src: PAL-SERVER 0x001A4CD0 GUESS (confidence: medium)
s32 install_sound_bank_and_wait(u8 *snd, u32 slot) {
    s32 r;

    SdrGetState(0x8000000C, 1);
    if ((r = queue_sound_bank_transfers(snd, slot)) < 0) {
        return r;
    }
    adxm_lock_counted();
    while (SdrChkSendReq(1) > 0) {
        sceGsSyncV(0);
    }
    while (SdrGetState(0x8000000C, 1) > 0) {
        sceGsSyncV(0);
    }
    adxm_unlock_counted();
    return r;
}

/* Load a .snd file into bank `slot` now. */
#ifdef VERSION_F2
extern char D_002479E0[], D_002479F8[];     /* the bank's directory and extension */
char *strcat(char *dst, const char *src);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 mode, s32 size);

/* Reads a bank's .snd file into the load buffer and installs it in the given sound slot.
   File 2 only. */
void read_snd_file_and_install_bank(const char *name, u32 slot) {
    char path[0x80];
    u8 *buf;

    strcpy(path, D_002479E0);
    strcat(path, name);
    strcat(path, D_002479F8);
    buf = gOptionsWorkMemory[0];
    if (gfx_decode_image_dispatch(path, buf, 1, 0) > 0) {
        install_sound_bank_and_wait(buf, slot);
    }
}
#else
/* Reads a bank's .snd file into the load buffer and installs it in the given sound slot.
   File 1 only. */
void read_snd_file_and_install_bank(const char *name, u32 slot) {
    char path[0x80];
    s32 fid;
    u8 *buf;
    ADXF adxf;

    strcpy(path, name);
    strcat(path, gSndExtension);
    fid = find_sound_archive_member(path);
    if (fid < 0) {
        return;
    }
    buf = gOptionsWorkMemory[0];
    adxf = ADXF_OpenAfs(3, fid);
    if (adxf == NULL) {
        return;
    }
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    install_sound_bank_and_wait(buf, slot);
}
#endif

/* Installs the common sound bank, in slot 0.
   Both games. */
void load_common_sound_bank(void) {
    read_snd_file_and_install_bank(gCommonBankName, 0);
}

/* Sets the reverb mode, depth, delay and feedback of one sound core.
   Both games. */
// src: MH1 0x00216030
s32 flSndSetRev(u32 core, u32 mode, s32 depth, s32 delay, s32 feedback) {
    return SdrSetRev(core, mode, depth, delay, feedback);
}

/* The sound bank and reverb of a front-end screen.
   Both games. */
void load_front_end_sound_bank(s32 screen) {
    char name[0x80];
    s32 depth;

    switch (screen) {
    case 0:
        sprintf(name, gStartBankName);
        depth = 0x2000;
        break;
    case 1:
        sprintf(name, gDownloadBankName);
        depth = 0x2500;
        break;
    case 2:
        sprintf(name, gResultBankName);
        depth = 0x2500;
        break;
    case 3:
        sprintf(name, gShopBankName);
        depth = 0x2500;
        break;
    }
    read_snd_file_and_install_bank(name, 0xC);
    flSndSetRev(1, 4, depth, 0, 0);
}

/* Loads front-end sound bank 0.
   File 1 only. */
void load_start_sound_bank(void) {
    load_front_end_sound_bank(0);
}

/* Plays sound `id` of sound effect bank `bank`, then the sounds chained after it. vol (scaled from
   the table's, -1: as is) and pan (-1: the table's) apply to all of them; pitch and volume get the
   table's random spread.
   Both games. */
s32 play_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag) {
    s32 pitch;
    SeInfo *e = &gBankSoundTable[bank][id];
    s32 sign;
    u32 key;
    s32 v;
    u8 *st;

    st = (u8 *)&gSoundBankQueue;
    if (gSoundBankSlotUsed[bank] == 0) {
        goto start;
    }
    if (((u8 *)(bank + (s32)st))[SOUND_BANK_SLOT_STATE_OFFSET] == 2) {
        goto start;
    }
    return -1;
loop:
    if ((u32)id < 0x80) {
        if (e->b0 == 0) {
            if (e->b5 != 0xFF || pan == -1) {
                pan = e->b5;
            }
            if (e->b7 != 0) {
                sign = (random_number(1) & 1) ? 1 : -1;
                pitch = ((u16)e->h2 + 0x2000 + (random_number(1) % e->b7) * sign * 32) & 0x3FFF;
            } else {
                pitch = ((u16)e->h2 + 0x2000) & 0x3FFF;
            }
            sign = (random_number(1) & 1) ? 1 : -1;
            if (e->b6 != 0) {
                v = e->b4 + (random_number(1) % e->b6) * sign;
            } else {
                v = e->b4;
            }
            if (v < 0) {
                v = 0;
            } else if (v > 0x7F) {
                v = 0x7F;
            }
            if (vol == (u32)-1) {
                vol = v;
            } else {
                vol = (f32)v * ((f32)vol / 128.0f);
            }
            if (SdrSeReq((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F)), vol, pan, pitch,
                              flag) < 0) {
                goto out;
            }
        } else if (e->b0 == 1) {
            if (SdrSeCancel((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F))) < 0) {
                goto out;
            }
        } else {
            return 0;
        }
        if (e->bB == 0xFF || e->bB == id) {
            goto out;
        }
        id = e->bB;
        e = &gBankSoundTable[bank][id];
        goto loop;
    }
out:
    return 0;
start:
    /* match: two steps, which gives key the first saved register. */
    key = bank & 0x7F;
    key <<= 16;
    goto loop;
}

/* Changes sound `id` of bank `bank` (and those chained after it) as it plays: volume (scaled from
   the table's) and pan (-1: the table's), with the table's random spread.
   Both games. */
s32 change_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2) {
    s32 pitch;
    SeInfo *e = &gBankSoundTable[bank][id];
    s32 sign;
    u32 key;
    s32 v;
    u8 *st;

    st = (u8 *)&gSoundBankQueue;
    if (gSoundBankSlotUsed[bank] == 0) {
        goto start;
    }
    if (((u8 *)(bank + (s32)st))[SOUND_BANK_SLOT_STATE_OFFSET] == 2) {
        goto start;
    }
    return -1;
loop:
    if ((u32)id < 0x80) {
        if (e->b0 == 0) {
            if (e->b5 != 0xFF || pan == -1) {
                pan = e->b5;
            }
            if (e->b7 != 0) {
                sign = (random_number(1) & 1) ? 1 : -1;
                pitch = ((u16)e->h2 + 0x2000 + (random_number(1) % e->b7) * sign * 32) & 0x3FFF;
            } else {
                pitch = ((u16)e->h2 + 0x2000) & 0x3FFF;
            }
            sign = (random_number(1) & 1) ? 1 : -1;
            if (e->b6 != 0) {
                v = e->b4 + (random_number(1) % e->b6) * sign;
            } else {
                v = e->b4;
            }
            if (v < 0) {
                v = 0;
            } else if (v > 0x7F) {
                v = 0x7F;
            }
            vol = (f32)v * ((f32)vol / 128.0f);
            if (SdrSeChg((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F)), vol, pan, pitch) <
                0) {
                goto out;
            }
        } else if (e->b0 == 1) {
            if (SdrSeCancel((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F))) < 0) {
                goto out;
            }
        } else {
            return 0;
        }
        id = e->bB;
        if (id == 0xFF) {
            goto out;
        }
        e = &gBankSoundTable[bank][id];
        goto loop;
    }
out:
    return 0;
start:
    /* match: two steps, which gives key the first saved register. */
    key = bank & 0x7F;
    key <<= 16;
    goto loop;
}

/* Play a sound effect (the table's volume and pan).
   Both games. */
s32 request_sound_default_params(s32 bank, s32 id, s32 unused) {
    return play_bank_sound(bank, id, unused, -1, -1, -1, 0);
}

/* Play a sound effect at pos (volume and pan from the listener, table k), once or (once 0)
   with flag.
   Both games. */
void attenuate_spatial_sound_and_request(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag) {
    s32 pan;
    s32 vol;

    if (k == 1) {
        k = 1;
    }
    if (compute_placed_sound_volume_pan(pos, gSoundFalloffTables[k], &vol, &pan)) {
        if (once == 0) {
            play_bank_sound(bank, id, unused, vol, pan, -1, flag);
        } else {
            change_bank_sound(bank, id, unused, vol, pan, 0x2000);
        }
    }
}

/* Plays a sound from bank 12 at an actor's position.
   File 1 only. */
void request_bank12_actor_sound(DrawObjFull *o, s32 id) {
    attenuate_spatial_sound_and_request(12, id, o->kind, o->pos, 1, 0, 0);
}

/* Plays at o one of two sounds of bank 12, picked at random from the pair of o's character.
   File 1 only. */
void request_bank12_random_actor_sound(DrawObjFull *o) {
    Pos3 pos;
    u16 r = random_number(1) & 1;
    u16 id;

    switch (o->character) {
    case 0:
    case 1:
    case 3:
    case 4:
        id = r + 10;
        break;
    case 2:
    case 6:
        id = r + 12;
        break;
    case 5:
    case 7:
        id = r + 14;
        break;
    }
    pos = *(Pos3 *)o->pos;
    attenuate_spatial_sound_and_request(12, id, o->kind, &pos.x, 1, 0, 0);
}

/* Plays a nearby player's sound se (0: the one their held item asks for) when it isn't ours and is within
   2000 of us.
   Both games. */
void play_other_room_character_sound(DrawObjFull *o, s32 se) {
    s32 pan;
    s32 vol;
    s32 i;
    s8 k;

    if (se != 0) {
        if (o->handItem == 0xFF) {
            return;
        }
        k = func_00584790((u8)(s32)o->handItem);
        if (k == -1) {
            return;
        }
        se = D_002170A0[k];
        if (se >= 4) {
            return;
        }
    }
    i = gGamePlayerNo[0];
    if (o->room != gPlayers[i].room) {
        if (!(2000.0f < func_634380(&gPlayers[i], o->pos))) {
            if (compute_placed_sound_volume_pan(o->pos, gSoundFalloffTables[6], &vol, &pan)) {
                play_bank_sound(1, se + 4, 0, vol, pan, -1, 0);
            }
        }
    }
}

/* Takes a free one of the four sound slots for bank 2's sound id at pos; a non-zero low byte of a sets unk3
   to 3.
   File 1 only. */
void reserve_room_sound_record(s32 id, s32 a, s16 b, f32 *pos) {
    SeSlot *s;
    s32 i;

    for (i = 0; i < 4; i++) {
        s = &gRoomSounds[i];
        if (s->used == 0) {
            s->used = 1;
            s->unk1 = a;
            if ((s8)a) {
                s->unk3 = 3;
            } else {
                s->unk3 = 0;
            }
            s->sound = remap_sound_event_by_scenario(id);
            s->fn = service_room_sound_spatial;
            s->pos = *(Pos3 *)pos;
            s->unk38 = b;
            s->unk24 = 0;
            break;
        }
    }
}

/* A slot's bank 2 sound: starts it at the position copy_sound_source_position gives for unk24, then keeps its
   volume and pan up to date every fifth frame.
   File 1 only. */
void service_room_sound_following_actor(SeSlot *s) {
    s32 vol;
    s32 pan;
    f32 pos[3];
    s32 k = D_00239F91;
    s32 found = copy_sound_source_position(s->unk24, pos);

    switch (s->state) {
    case 0:
        s->state++;
        if (found) {
            attenuate_spatial_sound_and_request(2, s->sound, 0, pos, 1, 0, 0);
        } else {
            attenuate_spatial_sound_and_request(2, s->sound, 0, NULL, 1, 0, 0);
            s->state = 2;
        }
        s->timer = 4;
    case 1:
        if (--s->timer < 0) {
            s->timer = 4;
            if (compute_placed_sound_volume_pan(pos, gSoundFalloffTables[k], &vol, &pan)) {
                change_bank_sound(2, s->sound, 0, vol, pan, 0x2000);
            }
        }
        break;
    case 2:
        break;
    }
}

/* Plays a sound from bank 8 plus the given bank number at a position.
   Both games. */
void request_bank8_sound_at_pos(s32 bank, f32 *pos, s32 id) {
    attenuate_spatial_sound_and_request(bank + 8, id, bank, pos, 1, 0, 0);
}

/* Plays a bank 13 sound at a type-1 actor's position; other actors make no sound.
   File 1 only. */
void request_class1_actor_sound(DrawObjFull *o, s32 id, s32 flag) {
    if (o->type == 1) {
        attenuate_spatial_sound_and_request(13, id, 9 - o->kind, o->pos, 1, 0, flag);
    }
}

/* Sound id of bank 2, at pos when there is one.
   Both games. */
void request_bank2_sound_unremapped(f32 *pos, s32 id, s32 flag) {
    if (pos == NULL) {
        request_sound_default_params(2, id, 0);
    } else {
        attenuate_spatial_sound_and_request(2, id, 0, pos, 1, 0, flag);
    }
}

/* Plays a bank 1 sound at a position, or at default settings when no position is given.
   Both games. */
void request_bank1_sound_at_pos(f32 *pos, s32 id) {
    if (pos == NULL) {
        request_sound_default_params(1, id, 0);
    } else {
        attenuate_spatial_sound_and_request(1, id, 0, pos, 2, 0, 0);
    }
}

/* Tells whether the floor sound under the actor (the low byte of func_5445D0's answer) is anything but 1.
   Both games. */
s32 test_actor_sound_selector_not_one(DrawObjFull *o) {
    return (u8)func_5445D0(o->pos) != 1;
}

/* Sound se of bank 12 at o's position, when o has a voice (unk554) or a flag (unk31[2], byte 0x33).
   Both games. */
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 se, s32 unused) {
    if (o->unk554[0] != 0 || o->unk31[2] != 0) {
        attenuate_spatial_sound_and_request(12, se, o->unk554[0], o->pos, 1, 0, o->unk31[2]);
    }
}

/* Plays a sound from the given bank with default settings. The name is Monster Hunter's: its symbols give a 20-byte
   function of this name, called with the same ids from its village code.
   Both games. */
void play_bank_sound_default(s32 id, s32 bank) {
    request_sound_default_params(bank, id, 0);
}

/* Plays sound 0 of bank 0 (a menu sound) with default settings.
   Both games. */
void request_bank_zero_sound_event_zero(void) {
    request_sound_default_params(0, 0, 0);
}

/* Plays sound 1 of bank 0 with default settings.
   Both games. */
void request_bank_zero_sound_event_one(void) {
    request_sound_default_params(0, 1, 0);
}

/* Plays sound 2 of bank 0 with default settings.
   Both games. */
void request_bank_zero_sound_event_two(void) {
    request_sound_default_params(0, 2, 0);
}

/* Plays sound 3 of bank 0 with default settings.
   Both games. */
void request_bank_zero_sound_event_three(void) {
    request_sound_default_params(0, 3, 0);
}

/* Plays sound 4 of bank 0 with default settings.
   File 1 only. */
void request_bank_zero_sound_event_four(void) {
    request_sound_default_params(0, 4, 0);
}

/* Plays sound id of bank 12 (a voice) with default settings.
   Both games. */
void request_bank_twelve_sound_by_event(s32 id) {
    request_sound_default_params(12, id, 0);
}

/* Plays sound id of bank 12 with default settings; the same as request_bank_twelve_sound_by_event.
   Both games. */
void request_bank12_sound_by_event(s32 id) {
    request_sound_default_params(12, id, 0);
}

/* Bank 2's sound as the scenario has it. File 1 remaps the sounds of Outbreak, Hellfire, The Hive, Below Freezing
   Point and Decisions, Decisions; File 2 those of eleven scenarios (the cases below). */
#ifdef VERSION_F2
/* (GAME.BIN) per scenario: the sound for each of bank 2's */
extern s16 D_73D0D0[], D_73D290[], D_73D450[], D_73D610[], D_73D990[], D_73D7D0[], D_73DB50[], D_73DD10[];

/* File 2's scenarios and tables.
   File 2 only. */
s32 remap_sound_event_by_scenario(s32 sound) {
    switch (gOptionsScenario[0]) {
    case SCENARIO_WILD_THINGS:
        sound = D_73D0D0[sound];
        break;
    case SCENARIO_END_OF_THE_ROAD:
        sound = D_73D290[sound];
        break;
    case SCENARIO_UNDERBELLY:
        sound = D_73D450[sound];
        break;
    case SCENARIO_DESPERATE_TIMES:
        sound = D_73D610[sound];
        break;
    case SCENARIO_SHOWDOWN_1:
    case SCENARIO_SHOWDOWN_2:
    case SCENARIO_SHOWDOWN_3:
        sound = D_73D990[sound];
        break;
    case SCENARIO_FLASHBACK:
        sound = D_73D7D0[sound];
        break;
    case SCENARIO_ELIMINATION_3:
    case SCENARIO_ELIMINATION_1:
    case SCENARIO_ELIMINATION_2:
        sound = D_73DB50[sound];
        break;
    case SCENARIO_TRAINING_GROUND:
        sound = D_73DD10[sound];
        break;
    default:
        sound = 0;
        break;
    }
    return sound;
}
#else
/* Swaps a sound id for the one the current scenario uses; five scenarios have their own tables (File 1).
   File 1 only. */
s32 remap_sound_event_by_scenario(s32 sound) {
    switch (gOptionsScenario[0]) {
    case SCENARIO_OUTBREAK:
        sound = D_006FC730[sound];
        break;
    case SCENARIO_HELLFIRE:
        sound = D_006FC8D0[sound];
        break;
    case SCENARIO_THE_HIVE:
        sound = D_006FCA70[sound];
        break;
    case SCENARIO_BELOW_FREEZING_POINT:
        sound = D_006FCC10[sound];
        break;
    case SCENARIO_DECISIONS_DECISIONS:
        sound = D_006FCDB0[sound];
        break;
    }
    return sound;
}
#endif

/* Plays a sound effect of bank 2 (remap_sound_event_by_scenario picks it; 0xFF: none), at pos if given.
   Both games. */
void request_bank2_sound_remapped(f32 *pos, s32 id) {
    id = remap_sound_event_by_scenario(id);

    if (id != 0xFF) {
        if (pos == NULL) {
            request_sound_default_params(2, id, 0);
        } else {
            attenuate_spatial_sound_and_request(2, id, 0, pos, 1, 0, 0);
        }
        gLastRemappedSound = id;
    }
}

/* One of two sounds at random: a player's own (1 or 2), or an enemy's (request_class1_actor_sound_bank13, 0 or 1).
   Both games. */
void request_random_actor_sound_variant(DrawObjFull *o) {
    s32 n = (random_number(1) & 0xFFFF & 1) + 1;

    if (o->type == 0) {
        attenuate_spatial_sound_and_request(o->kind + 4, n, o->kind, o->pos, 1, 0, 0);
    } else if (o->type == 1) {
        request_class1_actor_sound_bank13(o, n - 1);
    }
}

/* A player's own sound se (their bank, 4 + player) at their position.
   Both games. */
void request_class0_actor_sound(DrawObjFull *o, s32 se) {
    if (o->type == 0) {
        attenuate_spatial_sound_and_request(o->kind + 4, se, o->kind, o->pos, 1, 0, 0);
    }
}

/* The footstep sound's offset for a character (NPCs by model, players by character and costume).
   File 1 only. */
s8 get_footstep_sound_offset(DrawObjFull *o) {
    if (o->npcModel != 0) {
        s32 i = (o->npcModel & 0xFFFF) - 1;

        return D_006FCF50[i][1];
    }
    return *(&D_006FD080[0][o->costume] + o->character * 3);
}

/* A character's footstep (kind 0/1 left and right foot, 2, 3, 4): bank 3's sound for it (players
   add their floor's, get_footstep_sound_offset) at its feet, plus the floor's (func_5445D0: low byte, high
   byte a second sound).
   File 1 only. */
void play_footstep_sound(DrawObjFull *o, s8 kind) {
    u16 id;
    u16 se;
    u16 floor;
    u16 at;
    Mat44 m;
    Vec3 pos;

    switch (kind) {
    case 0:
    case 1:
        id = kind * 2 + (random_number(1) & 1);
        break;
    case 2:
        id = 4;
        break;
    case 3:
        id = 5;
        break;
    case 4:
        id = (random_number(1) & 1) + 6;
        break;
    }
    at = 0;
    if (o->type == 0) {
        se = id + get_footstep_sound_offset(o);
        if (o->motionKind == 0x2B && o->act[1] == 0x6D) {
            at = 1;
        }
    } else {
        se = id;
    }
    floor = func_5445D0(o->pos);
    if (at) {
        flmatInvert(&m, &gViewMatrix);
        pos.x = m.m[3][0];
        pos.y = m.m[3][1];
        pos.z = m.m[3][2];
    } else {
        pos = *(Vec3 *)o->pos;
    }
    attenuate_spatial_sound_and_request(3, se, o->kind, &pos.x, 1, 0, floor & 0xFF);
    if ((u16)(floor >> 8)) {
        attenuate_spatial_sound_and_request(3, se, o->kind, &pos.x, 1, 0, (u16)(floor >> 8));
    }
}

/* Merges the pieces into work and sends them as bank slot (waiting until the driver has it).
   Both games. */
// src: PAL-SERVER 0x001A56F0 GUESS (confidence: medium)
s32 install_merged_sound_bank_and_wait(u8 *data, u8 *work, u32 slot) {
    s32 r;

    SdrGetState(0x8000000C, 1);
    if ((r = combine_sound_payloads(data, work, slot)) < 0) {
        return r;
    }
    adxm_lock_counted();
    while (SdrChkSendReq(1) > 0) {
        sceGsSyncV(0);
    }
    while (SdrGetState(0x8000000C, 1) > 0) {
        sceGsSyncV(0);
    }
    adxm_unlock_counted();
    return r;
}

/* Builds a bank's sound info table from two payloads and prepares the combined bank for the sound driver; returns
   -1 for a slot above 15.
   Both games. */
s32 combine_sound_payloads(u8 *data, u8 *work, u32 slot) {
    u8 *snd;
    s8 *src;
    SeInfo *dst;
    SeInfo *d0;
    s32 i;
    s32 n;
    s32 r;

    if (slot >= 0x10) {
        return -1;
    }
    snd = gOptionsWorkMemory[0];
    d0 = gBankSoundTable[slot];
    dst = d0;
    src = (s8 *)(snd + *(s32 *)(snd + 0x20) + 0x10);
    memset(dst, 0, sizeof(gBankSoundTable[0]));
    for (i = 0; i < 128 && (u32)i < (*(u32 *)(snd + 0x24) - 0x10) >> 4; i++) {
        dst->b0 = src[0];
        dst->b5 = src[9];
        dst->b8 = src[6] & 0x7F;
        dst->b9 = (src[6] & 0x80) != 0;
        dst->b4 = src[8];
        dst->b6 = src[0xC];
        dst->b7 = src[0xD];
        dst->bB = src[0xF];
        src += 0x10;
        dst++;
    }
    memset(work, 0, 0x40000);
    n = merge_sound_bank_metadata(hdpack.count, hdpack.seqs, work);
    if (*(s32 *)(snd + 0x1C) + (n + hdpack.waveSize) > 0xBFFE0) {
        cScriptBase_sm_printf(gSndDataOverMsg, n, hdpack.waveSize, *(s32 *)(snd + 0x1C));
    }
    r = SdrDmaLoadReq(slot, (u32)work, n, (u32)hdpack.waveBase, hdpack.waveSize, (u32)(snd + *(s32 *)(snd + 0x18)),
                      *(s32 *)(snd + 0x1C));
    if (r < 0) {
        memset(d0, 0, sizeof(gBankSoundTable[0]));
        return r;
    }
    FlushCache(0);
    SdrSendReq(1);
    return 0;
}

/* The bank's table and its first piece's waves: {.., 0x18 table offset, 0x1C size, 0x20 info
   offset, 0x24 info size} with the table and the waves after a 0x40-byte header.
   Both games. */
void stage_enemy_sound_bank_data(u8 *src, s32 size, s32 size2) {
    u8 *snd = gOptionsWorkMemory[0];
    u8 *p;

    memset(snd, 0, 0x40);
    *(s32 *)(snd + 0x18) = 0x40;
    *(s32 *)(snd + 0x1C) = size;
    memcpy(snd + 0x40, src, size);
    p = (u8 *)((u32)(snd + 0x40) + size + 0x3F & ~0x3F);
    *(s32 *)(snd + 0x20) = p - snd;
    *(s32 *)(snd + 0x24) = size2;
    memcpy(p, src + size, size2);
}

/* Starts a merged sound bank by recording where the sequence and wave data go and clearing the counts.
   Both games. */
// src: MH1 0x002162C0
void flSndJointInit(u8 *seqs, u8 *waves) {
    hdpack.seqBase = seqs;
    hdpack.waveBase = waves;
    hdpack.count = 0;
    hdpack.seqSize = 0;
    hdpack.waveSize = 0;
}

/* The NPC voice bank.
   File 1 only. */
void load_s01_npc00_sound_bank_slot13(s32 unused) {
    read_snd_file_and_install_bank(gNpcBankName, 0xD);
}

/* Stops every sound on the sound driver.
   Both games. */
void flSndAllStop(void) {
    SdrAllStop();
}

#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
#define CH_SIZE(c) (*(s32 *)((c) + 8))
#define CH_LAST(c) (*(s32 *)((c) + 0xC))
#define CH_OFF(c, j) (*(s32 *)((c) + 0x10 + (j) * 4))

/* Pads the output to the next 16-byte boundary with 0xFF bytes.
   Both games. */
static u8 *pad_sound_data_to_16_bytes(u8 *p, u8 *chunk) {
    u32 k = 0x10 - ((p - chunk) & 0xF);
    u32 i;

    if (k != 0x10) {
        for (i = 0; i < k; i++) {
            *p++ = 0xFF;
        }
    }
    return p;
}

/* Turns an offset inside a bank into a pointer, keeping -1 as "no data".
   Both games. */
static u8 *offset_to_pointer(u8 *base, s32 off) {
    return off == -1 ? (u8 *)-1 : base + off;
}

/* Combines the headers of several sound banks into the single header of the merged bank.
   Both games. */
s32 merge_sound_bank_metadata(s32 n, u8 **seqs, u8 *out) {
    u16 nA[16];
    u16 nB[16];
    u16 nC[16];
    u32 i;
    u32 j;
    u32 k;
    u8 *src;
    u8 *dst;
    s32 *tab;
    s32 waves;
    u16 acc;

    flMemset(nA, 0, 0x20);
    flMemset(nB, 0, 0x20);
    flMemset(nC, 0, 0x20);
    flMemset(&D_003089D0, 0, 0x20);
    flMemset(D_003089F0, 0, 0x200);
    for (i = 0; i < (u32)n; i++) {
        SePiece *p = &D_003089F0[i];
        p->base = seqs[i];
        p->base2 = p->base;
        p->hdr = p->base + 0x10;
        p->c24 = offset_to_pointer(p->base, *(s32 *)(p->hdr + 0x24));
        p->c14 = offset_to_pointer(p->base, *(s32 *)(p->hdr + 0x14));
        p->c18 = offset_to_pointer(p->base, *(s32 *)(p->hdr + 0x18));
        p->c1C = offset_to_pointer(p->base, *(s32 *)(p->hdr + 0x1C));
        p->c20 = offset_to_pointer(p->base, *(s32 *)(p->hdr + 0x20));
    }

    D_003089D0 = out;
    D_003089D4 = D_003089D0;
    memcpy(D_003089D4, D_003089F0[0].base2, 0x10);
    *(s32 *)(D_003089D4 + 8) = 0x10;
    D_003089D8 = D_003089D0 + 0x10;
    memcpy(D_003089D8, D_003089F0[0].hdr, 0x28);
    for (k = 0; k < 7; k++) {
        *(s32 *)(D_003089D8 + 0xC + k * 4) = -1;
    }
    dst = D_003089D8 + 0x28;
    for (k = 0; k < 24; k++) {
        *dst++ = 0xFF;
    }

    /* chunk 0x20: 8-byte entries; the first word moves by the wave bytes before */
    D_003089EC = dst;
    memcpy(D_003089EC, D_003089F0[0].c20, 0x10);
    CH_SIZE(D_003089EC) = -1;
    CH_LAST(D_003089EC) = 0;
    for (i = 0; i < (u32)n; i++) {
        src = D_003089F0[i].c20;
        if (src != (u8 *)-1) {
            nA[i] = CH_LAST(src) + 1;
            CH_LAST(D_003089EC) += nA[i];
        }
    }
    CH_LAST(D_003089EC)--;
    tab = (s32 *)(D_003089EC + 0x10);
    dst = (u8 *)tab + (CH_LAST(D_003089EC) + 1) * 4;
    waves = 0;
    for (i = 0; i < (u32)n; i++) {
        src = D_003089F0[i].c20;
        if (src == (u8 *)-1) {
            continue;
        }
        for (j = 0; j < nA[i]; j++) {
            s32 o = CH_OFF(src, j);
            if (o != -1) {
                *tab++ = dst - D_003089EC;
                memcpy(dst, src + o, 8);
                *(s32 *)dst += waves;
                dst += 8;
            } else {
                *tab++ = o;
            }
        }
        waves += *(s32 *)(D_003089F0[i].hdr + 0x10);
    }
    dst = pad_sound_data_to_16_bytes(dst, D_003089EC);
    CH_SIZE(D_003089EC) = dst - D_003089EC;

    /* chunk 0x1C: 0x2A-byte entries; the first halfword indexes chunk 0x20 */
    D_003089E8 = dst;
    memcpy(D_003089E8, D_003089F0[0].c1C, 0x10);
    CH_SIZE(D_003089E8) = -1;
    CH_LAST(D_003089E8) = 0;
    for (i = 0; i < (u32)n; i++) {
        src = D_003089F0[i].c1C;
        if (src != (u8 *)-1) {
            nB[i] = CH_LAST(src) + 1;
            CH_LAST(D_003089E8) += nB[i];
        }
    }
    CH_LAST(D_003089E8)--;
    tab = (s32 *)(D_003089E8 + 0x10);
    dst = (u8 *)tab + (CH_LAST(D_003089E8) + 1) * 4;
    acc = 0;
    for (i = 0; i < (u32)n; i++) {
        src = D_003089F0[i].c1C;
        if (src == (u8 *)-1) {
            continue;
        }
        for (j = 0; j < nB[i]; j++) {
            s32 o = CH_OFF(src, j);
            if (o != -1) {
                *tab++ = dst - D_003089E8;
                memcpy(dst, src + o, 0x2A);
                *(u16 *)dst += acc;
                dst += 0x2A;
            } else {
                *tab++ = o;
            }
        }
        acc += nA[i];
    }
    dst = pad_sound_data_to_16_bytes(dst, D_003089E8);
    CH_SIZE(D_003089E8) = dst - D_003089E8;

    /* chunk 0x18: {4 bytes, the 4th a count} then that many halfwords indexing chunk 0x1C */
    D_003089E4 = dst;
    memcpy(D_003089E4, D_003089F0[0].c18, 0x10);
    CH_SIZE(D_003089E4) = -1;
    CH_LAST(D_003089E4) = 0;
    for (i = 0; i < (u32)n; i++) {
        src = D_003089F0[i].c18;
        if (src != (u8 *)-1) {
            nC[i] = CH_LAST(src) + 1;
            CH_LAST(D_003089E4) += nC[i];
        }
    }
    CH_LAST(D_003089E4)--;
    tab = (s32 *)(D_003089E4 + 0x10);
    dst = (u8 *)tab + (CH_LAST(D_003089E4) + 1) * 4;
    acc = 0;
    for (i = 0; i < (u32)n; i++) {
        src = D_003089F0[i].c18;
        if (src == (u8 *)-1) {
            continue;
        }
        for (j = 0; j < nC[i]; j++, tab++) {
            s32 o = CH_OFF(src, j);
            if (o != -1) {
                u8 *e = src + o;
                u16 *v = (u16 *)(e + 4);
                *tab = dst - D_003089E4;
                memcpy(dst, e, 4);
                dst += 4;
                for (k = 0; k < e[3]; k++) {
                    *(u16 *)dst = *v++ + acc;
                    dst += 2;
                }
            } else {
                *tab = o;
            }
        }
        acc += nB[i];
    }
    dst = pad_sound_data_to_16_bytes(dst, D_003089E4);
    CH_SIZE(D_003089E4) = dst - D_003089E4;

    /* chunk 0x14: programs by number, each a 0x24-byte header and [4] 0x14-byte entries whose
       first halfword indexes chunk 0x18; two pieces may not use the same number */
    D_003089E0 = dst;
    memcpy(D_003089E0, D_003089F0[0].c14, 0x10);
    CH_SIZE(D_003089E0) = -1;
    *(u32 *)(D_003089E0 + 0xC) = 0;
    for (i = 0; i < (u32)n; i++) {
        src = D_003089F0[i].c14;
        if (src != (u8 *)-1 && *(u32 *)(D_003089E0 + 0xC) < *(u32 *)(src + 0xC)) {
            *(u32 *)(D_003089E0 + 0xC) = *(u32 *)(src + 0xC);
        }
    }
    for (k = 0; k <= *(u32 *)(D_003089E0 + 0xC); k++) {
        CH_OFF(D_003089E0, k) = -1;
    }
    dst = D_003089E0 + 0x10 + (*(u32 *)(D_003089E0 + 0xC) + 1) * 4;
    acc = 0;
    for (i = 0; i < (u32)n; i++) {
        src = D_003089F0[i].c14;
        if (src == (u8 *)-1) {
            continue;
        }
        for (j = 0; j <= *(u32 *)(src + 0xC); j++) {
            u8 *e;
            u8 *s;
            if (CH_OFF(src, j) == -1) {
                continue;
            }
            if (CH_OFF(D_003089E0, j) != -1) {
                return -4;
            }
            CH_OFF(D_003089E0, j) = dst - D_003089E0;
            e = src + CH_OFF(src, j);
            memcpy(dst, e, 0x24);
            dst += 0x24;
            s = e + 0x24;
            for (k = 0; k < e[4]; k++) {
                memcpy(dst, s, 0x14);
                s += 0x14;
                *(u16 *)dst += acc;
                dst += 0x14;
            }
        }
        acc += nC[i];
    }
    dst = pad_sound_data_to_16_bytes(dst, D_003089E0);
    CH_SIZE(D_003089E0) = dst - D_003089E0;

    *(s32 *)(D_003089D8 + 0xC) = dst - D_003089D0;
    *(s32 *)(D_003089D8 + 0x10) = waves;
    *(s32 *)(D_003089D8 + 0x14) = D_003089E0 - D_003089D0;
    *(s32 *)(D_003089D8 + 0x18) = D_003089E4 - D_003089D0;
    *(s32 *)(D_003089D8 + 0x1C) = D_003089E8 - D_003089D0;
    *(s32 *)(D_003089D8 + 0x20) = D_003089EC - D_003089D0;
    *(s32 *)(D_003089D8 + 0x24) = -1;
    return *(s32 *)(D_003089D8 + 0xC);
}
#endif

/* Sends a bank into slot 3 (the room's).
   Both games. */
s32 install_room_sound_bank_3(u8 *snd) {
    return install_sound_bank_and_wait(snd, 3);
}

/* Sends a bank into slot 2.
   Both games. */
s32 install_room_sound_bank_2(u8 *snd) {
    return install_sound_bank_and_wait(snd, 2);
}

/* Sound id of bank 1: at pos when given, else plain.
   Both games. */
void request_bank1_sound_no_owner(f32 *pos, s32 id) {
    if (pos == NULL) {
        request_sound_default_params(1, id, 0);
    } else {
        attenuate_spatial_sound_and_request(1, id, 0, pos, 1, 0, 0);
    }
}

/* Sound se of bank 13 at an enemy's (type 1) position, its kind giving 9 - kind as the third value. File 2 leaves
   out enemies with byte 0x1177 set and passes its model's flag (D_00724131, 0x14 bytes each). */
#ifdef VERSION_F2
extern u8 D_00724131[][0x14];

/* Plays a bank 13 sound at a type-1 actor's position.
   File 2 only. */
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se) {
    if (o->type == 1 && ((u8 *)o)[0x1177] == 0) {
        attenuate_spatial_sound_and_request(13, se, 9 - o->kind, o->pos, 1, 0, D_00724131[o->npcModel][0]);
    }
}
#else
/* Plays a bank 13 sound at a type-1 actor's position.
   File 1 only. */
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se) {
    if (o->type == 1) {
        attenuate_spatial_sound_and_request(13, se, 9 - o->kind, o->pos, 1, 0, 0);
    }
}
#endif

/* A hit's sound se: an enemy's own (se 0, 6, 0x19: its sounds 6, 8, 9), or for a player the item in hand's
   (bank 8 + kind) when func_00584790 knows the item.
   Both games. */
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 se) {
    u8 item = o->handItem;

    if (o->type != 0) {
        if (se == 0) {
            request_class1_actor_sound_bank13(o, 6);
        } else if (se == 6) {
            request_class1_actor_sound_bank13(o, 8);
        } else if (se == 0x19) {
            request_class1_actor_sound_bank13(o, 9);
        }
        return;
    }
    if (func_00584790(item) != -1) {
        attenuate_spatial_sound_and_request(o->kind + 8, se, o->kind, o->pos, 1, 0, 0);
    }
}

/* A character's sound se at its position: a player's from its bank (8 + player; with rnd 1, se or the one
   after it at random), an NPC's or enemy's (types 2 and 3) from bank 12 with its voice. None for type 1 or se 0.
   Both games. */
void request_actor_sound_by_type(DrawObjFull *o, s32 se, s32 rnd) {
    s32 bank;
    s32 voice;
    s32 flag;

    if (se != 0) {
        flag = 0;
        switch (o->type) {
        case 0:
            voice = o->kind;
            bank = voice + 8;
            if (rnd == 1) {
                se += random_number(1) & 0xFFFF & 1;
            }
            break;
        case 1:
            return;
        case 2:
        case 3:
            voice = o->unk554[0];
            bank = 12;
            flag = o->unk31[2];
            break;
        }
        attenuate_spatial_sound_and_request(bank, se, voice, o->pos, 1, 0, flag);
    }
}

/* Plays the sound a motion event asks for: bit 0x40 a player's own (request_class0_actor_sound), else
   request_actor_sound_by_type with bit 0x80 as its random flag; the low six bits are the sound.
   Both games. */
void dispatch_packed_actor_sound(DrawObjFull *o, u8 ev) {
    switch (ev & 0x40) {
    case 0:
        request_actor_sound_by_type(o, ev & 0x3F, (ev & 0x80) != 0);
        break;
    case 0x40:
        request_class0_actor_sound(o, ev & 0x3F);
        break;
    }
}

/* Plays the sound of picture i of the collection's record viewer (entry i of D_557C00): stops every sound, then by the
   entry's kind plays a bank 12 sound (1), an archive member on stream channel 0 (3), or a voice archive's member on
   channel 2 (4 to 11).
   File 1 only. */
s32 play_collection_picture_sound(s32 i) {
    RoomSound *s = &D_557C00[i];

    flSndAllStop();
    stop_three_stream_channels();
    switch (s->kind) {
    case 1:
        request_bank_twelve_sound_by_event(s->arg);
        break;
    case 3:
        start_ADXT_archive_member(0, s->arg, 0);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (D_48C001[0] == 0 || D_48C001[0] != s->kind - 3) {
            load_voice_archive_slot(0, s->kind - 4);
        }
        start_ADXT_archive_member(2, s->arg, 5);
        break;
    }
    return 0;
}

/* Motion event ev for o, or for the thing it carries when o is a kind 9.
   Both games. */
void route_packed_sound_byte(DrawObjFull *o, u8 ev) {
    DrawObjFull *held;

    if (o != NULL) {
        switch (o->type) {
        case 0:
            dispatch_packed_actor_sound(o, ev);
            break;
        case 9:
            held = *(DrawObjFull **)o->unk28;
            if (held != NULL) {
                switch (held->type) {
                case 0:
                    dispatch_packed_actor_sound(held, ev);
                    break;
                default:
                    request_actor_sound_by_type(held, ev & 0x7F, (ev & 0x80) != 0);
                    break;
                }
            }
            break;
        default:
            request_actor_sound_by_type(o, ev & 0x7F, (ev & 0x80) != 0);
            break;
        }
    }
}

/* Plays sound 0 (a = 0) or 1 of bank 1, or sound 2 or 3 when our character's health is under 40 % of its maximum.
   File 1 only. */
void play_health_state_sound(s32 a) {
    s32 low;
    s32 n = gGamePlayerNo[0];

    if (100.0f * ((f32)gPlayers[n].hp / (f32)gPlayers[n].maxHp) < 40.0f) {
        low = 2;
    } else {
        low = 0;
    }
    if (a == 0) {
        request_bank1_sound_no_owner(NULL, low);
    } else {
        request_bank1_sound_no_owner(NULL, low + 1);
    }
}

/* Loads front-end sound bank 1.
   File 1 only. */
void load_download_sound_bank(void) {
    load_front_end_sound_bank(1);
}

/* Loads front-end sound bank 2.
   File 1 only. */
void func_001D6CF0(void) {
    load_front_end_sound_bank(2);
}

/* Loads front-end sound bank 3.
   File 1 only. */
void load_shop_sound_bank(void) {
    load_front_end_sound_bank(3);
}

/* A positioned looping sound: a start sound (or a stream), then calls every 60 frames and the loop every 4. */
typedef struct {
    u8 unk0;
    s8 stream;          /* 0x01: 0 sound effects of bank 2, else the stream table's volume */
#ifdef VERSION_F2
    u8 id;              /* 0x02: unsigned in File 2 */
#else
    s8 id;              /* 0x02 */
#endif
    u8 unk3;
    s8 state;           /* 0x04 */
    u8 unk5[3];
    s16 loopWait;       /* 0x08 */
    s16 callWait;       /* 0x0A */
    u8 unkC[0x20];
    f32 pos[3];         /* 0x2C */
    s16 kind;           /* 0x38: of D_00239F90 */
} SoundLoop;

#ifdef VERSION_F2   /* the stream that positioned sounds play on, and File 2's names */
#define ROOM_SOUND_STREAM 0
#define service_room_sound_retrigger func_001B9520
#define D_00239F90 D_00249428
#else
#define ROOM_SOUND_STREAM 1
#endif
extern s8 D_00239F90[8];
void clear_one_room_sound_work_record(SoundLoop *s);
void set_stream_channel_level(s32 n, s32 vol);

/* Runs one looping room sound: plays it, then replays it at fixed intervals until it is cleared.
   Both games. */
void service_room_sound_retrigger(SoundLoop *s) {
    s32 vol;
    s32 pan;
    s32 k = D_00239F90[s->kind];

    switch (s->state) {
    case 0:
        s->state++;
        if (s->stream == 0) {
            attenuate_spatial_sound_and_request(2, s->id, 0, s->pos, 1, 0, 0);
            s->loopWait = 4;
            s->callWait = 60;
        } else {
            clear_one_room_sound_work_record(s);
        }
    case 1:
        if (--s->callWait < 0) {
            s->callWait = 60;
            attenuate_spatial_sound_and_request(2, s->id + random_number(1) % 3, 0, s->pos, 1, 0, 0);
        }
        if (--s->loopWait < 0) {
            s->loopWait = 4;
            if (s->stream == 0) {
                if (compute_placed_sound_volume_pan(s->pos, gSoundFalloffTables[k], &vol, &pan)) {
                    change_bank_sound(2, s->id, 0, vol, pan, 0x2000);
                }
            } else {
                if (compute_placed_sound_volume_pan(s->pos, gSoundFalloffTables[k], &vol, &pan)) {
                    set_stream_channel_level(ROOM_SOUND_STREAM, vol);
                }
            }
        }
        break;
    }
}

/* An object's owner references: (type, number) pairs looked up with func_631920. */
typedef struct {
    u8 unk0[0x117];
    u8 type2;           /* 0x117: 0xFF none */
    u8 num2;
    u8 type;            /* 0x119: 0xFF none, else used first */
    u8 num;
} OwnerRef;

void *func_631920(u8 type, u8 num);     /* GAME.BIN */

/* Returns 1 when the actor the reference names exists and is not hidden or disabled: 0 when it is missing, has status
   bit 8 set (types 0 and 1), or has enemyFlags bit 0x400 set (type 2, a thing).
   Both games. */
s32 is_owner_active(OwnerRef *r) {
    void *o = NULL;

    if (r->type != 0xFF) {
        o = func_631920(r->type, r->num);
    } else if (r->type2 != 0xFF) {
        o = func_631920(r->type2, r->num2);
    }
    if (o == NULL) {
        return 0;
    }
    switch (((DrawObjFull *)o)->type) {
    case 0:
    case 1:
        if (((DrawObjFull *)o)->status & 8) {
            return 0;
        }
        break;
    case 2:
        if (((Thing *)o)->enemyFlags & 0x400) {
            return 0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

#ifdef VERSION_F2
extern char D_0023DB30[];
s32 lookup_room_part_name(const char *path);
s32 func_001AD1B0(void) {
    SoundBankQueue *q = &gSoundBankQueue;
    char path[256];
    s32 slot;
    s32 fid;

    switch (q->state) {
    case 0:
        break;
    case 1:
        q->cur = pop_sound_bank_queue_slot(q);
        if (q->cur < 0) {
            return;
        }
        slot = q->slot[q->cur];
        if (slot < 15 && q->loaded[slot] != NULL && strcmp(q->name[q->cur], q->loaded[slot]) == 0) {
            memcpy(q->loaded[slot], q->name[q->cur], sizeof(q->loaded[0]));
            return;
        }
        cmdring_push_byte(slot);
        sprintf(path, D_0023DB30, q->name[q->cur]);
        fid = lookup_room_part_name(path);
        if (fid < 0) {
            return;
        }
        q->adxf = ADXF_OpenAfs(0xB, fid);
        if (q->adxf == NULL) {
            return;
        }
        ADXF_ReadNw(q->adxf, ADXF_GetFsizeSct(q->adxf), q->buffer);
        q->state++;
        q->slotState[slot] = 1;
        q->slotUsed[slot] = 1;
        return;
    case 2:
        if (ADXF_GetStat(q->adxf) != 3) {
            return;
        }
        ADXF_Close(q->adxf);
        q->adxf = NULL;
        slot = q->slot[q->cur];
        q->result[q->cur] = queue_sound_bank_transfers(q->buffer, slot);
        if (q->result[q->cur] < 0) {
            q->state = 1;
            q->slotState[slot] = 0;
            return;
        }
        if (slot < 16) {
            memcpy(q->loaded[slot], q->name[q->cur], sizeof(q->loaded[0]));
        }
        q->state++;
    case 3:
        if (SdrChkSendReq(1) > 0) {
            return;
        }
        q->state++;
    case 4:
        if (SdrGetState(0x8000000C, 1) > 0) {
            return;
        }
        q->state++;
    case 5:
        q->slotState[q->slot[q->cur]] = 2;
        q->state = 1;
        break;
    }
}
#endif
