/* FILE 2 ONLY | engine > not sorted yet > own4_f2.c */
/* More of File 2's own functions (no File 1 twin), drafted from the asm. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "drawlist.h"

s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *data);
s32 rescache_lookup_current(s32 id);
char *strcpy();
void attenuate_spatial_sound_and_request(s32 a, s32 b, s32 c, f32 *pos, s32 e, s32 f, s32 g);
s32 copy_sound_source_position(s32 obj, f32 *pos);

extern u8 *gOptionsWorkMemory[];
extern char D_002478B0[];
extern char D_00247810[];

/* One picture of the init.tex bundle's table, which starts at byte 8: where its packed data is, from the start of the bundle. */
typedef struct {
    s32 offset;
    s32 unk4;
} InitTexEntry;

extern s32 D_0021FAD0[4];    /* the four pictures' offsets in the unpacked file */
extern char D_00247840[];
extern char D_00247868[];
extern char D_00247880[];
extern char D_002478A0[];
extern s8 D_003065A7[];
s32 sprintf();
extern u16 gOptionsScenario[];

/* Loads pictures 0x2600 to 0x2603 from one packed file and then, unless it is already cached, the language's or
   the numbered picture as 0x2604.
   File 2 only. */
void load_cockpit_pictures(void) {
    char path[0x100];
    s32 size;
    u8 *buf = gOptionsWorkMemory[0];
    s32 id = 0x2600;
    u8 *picture;
    u8 *out = (u8 *)((u32)buf + 0x100000);
    char *name;
    s32 i;

    strcpy(path, D_00247840);
    name = path;
    if (gfx_decode_image_dispatch(name, buf, 1, 0) != 0) {
        lz_decompress_halfwords(buf, out);
        for (i = 0; i < 4; i++, id++) {
            picture = out + D_0021FAD0[i];
            rescache_alloc_load_variantA(id, picture);
        }
        if (rescache_lookup_current(id) == 0) {
            if (D_003065A7[0] == 0) {
                sprintf(path, D_00247868, D_00247880, gOptionsScenario[0]);
                if (gfx_decode_image_dispatch(name, picture, 1, 0) != 0) {
                    rescache_alloc_load_variantA(id, picture);
                }
            } else {
                sprintf(path, D_002478A0, gOptionsScenario[0]);
                size = gfx_decode_image_dispatch(name, picture, 0x10001, 0);
                lz_decompress_halfwords(picture, out);
                if (size != 0) {
                    rescache_alloc_load_variantA(id, out);
                }
            }
        }
    }
}

/* Loads the pictures of the init.tex bundle into the resource cache: at most four, the last one under the id 0xA.
   File 2 only. */
void load_init_tex_pictures(void) {
    char path[0x100];
    u8 *buf = gOptionsWorkMemory[0];
    u8 *out = (u8 *)((u32)buf + 0x100000); /* match: added as an integer, so the constant is built in a register first */
    InitTexEntry *p;
    s32 n;
    s32 next;
    s32 i;

    strcpy(path, D_002478B0);
    if (gfx_decode_image_dispatch(path, buf, 1, 0) != 0) {
        n = *(s32 *)(buf + 4);
        next = 1;
        p = (InitTexEntry *)(buf + 8);
        if (n > 4) {
            n = 4;
        }
        for (i = 0; i < n; i++) {
            lz_decompress_halfwords(buf + p++->offset, out);
            if (i == n - 1) {
                next = 0xA;
            }
            rescache_alloc_load_variantA(next++, out);
        }
    }
}

/* The same bundle read for the ids 1 up: each picture's cache entry is stored in the array given.
   File 2 only. */
void load_demo_common_pictures(s32 *entries) {
    char path[0x100];
    u8 *buf = gOptionsWorkMemory[0];
    u8 *out = (u8 *)((u32)buf + 0x100000); /* match: added as an integer, so the constant is built in a register first */
    s32 n;
    InitTexEntry *p;
    s32 id;
    s32 i;

    strcpy(path, D_00247810);
    if (gfx_decode_image_dispatch(path, buf, 1, 0) != 0) {
        n = *(s32 *)(buf + 4);
        p = (InitTexEntry *)(buf + 8);
        id = 1;
        for (i = 0; i < n - 1; i++) {
            lz_decompress_halfwords(buf + p++->offset, out);
            rescache_alloc_load_variantA(id, out);
            *entries = rescache_lookup_current(id);
            id++;
            entries++;
        }
    }
}

#ifdef NON_MATCHING /* OTHER, 21 words: the original copies buf to a3 in the delay slot of the mode test and walks the data with a0 */

s32 unscramble_save_image(u16 *s);

/* Decodes a profile container in place: each halfword after the 16-byte header is xored with a running key (the key
   starts at the halfword at 2 and steps by x * 0xB0 mod 65363), and their sum has to equal the halfword at 4. 0 when
   it does, -2 when it doesn't. Mode 5 is a fixed-length container with a decoder of its own.
   File 2 only. */
s32 Profile_DecodeInPlace(u8 *buf, s32 len, s32 mode) {
    u16 *p;
    u16 key;
    u16 sum;
    s32 i;
    s32 n;

    switch (mode) {
    case 5:
        return unscramble_save_image(buf);
    }
    key = *(u16 *)(buf + 2);
    p = (u16 *)(buf + 0x10);
    sum = 0;
    n = (len - 0x10) / 2;
    for (i = 0; i < n; i++) {
        *p ^= key;
        sum += *p;
        p++;
        if (key == 0) {
            key = 1;
        }
        key = (key * 0xB0) % 65363;
    }
    return *(u16 *)(buf + 4) != sum ? -2 : 0;
}
#endif

s32 is_session_offline(void);
void func_543780(void *p);

extern u32 D_0023BE14;
extern u8 D_4747E0[];
extern u8 D_47BD25[];
extern u8 gPlayers[];

/* Once the game is idle, updates each player object that is flagged and clears its flag.
   File 2 only. */
void update_flagged_player_objects(void) {
    u32 i;
    u8 cur;

    if (is_session_offline() == 1) {
        for (i = 0; i < D_0023BE14; i++) {
            if (D_4747E0[i + 0x7545] != 0) {
                func_543780(gPlayers + i * 0x1100);
                D_4747E0[i + 0x7545] = 0;
            }
        }
        return;
    }
    cur = *(u8 *)0x4912BD;
    if (D_47BD25[cur] != 0) {
        func_543780(gPlayers + cur * 0x1100);
        D_47BD25[*(u8 *)0x4912BD] = 0;
    }
}


extern s32 gSoundFalloffTables[];
extern s8 D_00249429;
s32 change_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);
s32 compute_placed_sound_volume_pan(f32 *pos, s32 a, s32 *out1, s32 *out2);

/* match: pos is f32[3] (8-aligned in the frame), the countdown is re-extended from a local (s16)t, and `default:` shares case 2's return.
   File 2 only. */
void update_following_room_sound(u8 *o) {
    f32 pos[3];
    s32 out1;
    s32 out2;
    s32 found;
    s32 t;
    s32 sel = D_00249429;

    found = copy_sound_source_position(*(s32 *)(o + 0x24), pos);
    switch (*(s8 *)(o + 4)) {
    case 0:
        *(s8 *)(o + 4) += 1;
        if (found != 0) {
            attenuate_spatial_sound_and_request(2, o[2], 0, pos, 1, 0, 0);
        } else {
            attenuate_spatial_sound_and_request(2, o[2], 0, NULL, 1, 0, 0);
            *(s8 *)(o + 4) = 2;
        }
        *(s16 *)(o + 8) = 4;
        /* fallthrough */
    case 1:
        t = *(s16 *)(o + 8) - 1;
        *(s16 *)(o + 8) = t;
        if ((s16)t < 0) {
            *(s16 *)(o + 8) = 4;
            if (compute_placed_sound_volume_pan(pos, gSoundFalloffTables[sel], &out1, &out2) != 0) {
                change_bank_sound(2, o[2], 0, out1, out2, 0x2000);
            }
        }
        /* fallthrough */
    case 2:
    default:
        return;
    }
}

#ifdef NON_MATCHING /* 38 differ: the original reads gOptionsScenario once and lays the two branches out differently
                       (permuter best: 6 words) */
extern u16 gOptionsScenario[];
extern s16 D_47C270[];
extern s16 D_47C272[];
void request_bank1_sound_no_owner();

/* Asks for a sound effect from bank 0: 0x50 or 0x51 in three of the game's modes, else 0 or 1, plus 2 when the
   player's first counter is under 40 percent of the second. flag picks the variant of each pair.
   File 2 only. */
void request_bank0_event_sound(s32 flag, s32 unused, u8 who) {
    s32 snd;
    s32 off;
    s32 mode;

    if ((*(s32 *)0x48FE70 & 0x40000) && ((mode = gOptionsScenario[0]) == 0x1B || mode == 0x1D || mode == 0x1E)) {
        snd = 0x51;
        if (flag == 0) {
            snd = 0x50;
        }
    } else {
        snd = 1;
        if (flag == 0) {
            snd = 0;
        }
        who = *(u8 *)0x4912BD;
        off = who * 0x1100;
        if (100.0f * ((f32) * (s16 *)((u8 *)D_47C270 + off) / (f32) * (s16 *)((u8 *)D_47C272 + off)) < 40.0f) {
            snd += 2;
        }
    }
    request_bank1_sound_no_owner(0, snd, who);
}

#endif

extern s8 D_00247710[];
extern char D_00247720[];
extern u8 D_004948D0[];
s32 sprintf();
s32 decode_motion_file_20_groups();

/* Loads the motion table of the character with this id (one of the ids listed in D_00247710, ended by -1) into
   the roster grid, from the file named after the id and its place in the list.
   File 2 only. */
void load_npc_motion_table_if_allowed(u8 id) {
    char name[0x80];
    s8 *list;
    u8 *buf;
    s32 i;

    for (i = 0, list = D_00247710; list[i] != -1; i++) {
        if (id == list[i]) {
            break;
        }
    }
    if (D_00247710[i] != -1) {
        buf = gOptionsWorkMemory[0];
        sprintf(name, D_00247720, id, i);
        decode_motion_file_20_groups(buf, D_004948D0, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 0);
    }
}

s32 utf82unicode(u8 **str);
s32 lookup_font_codepoint(DrawList *dl, u32 c);
s32 is_glyph_in_range(DrawList *dl, u32 glyph);
extern char D_00231CB8[];
extern char D_00231CC0[];
s32 strcmp();

/* Counts the character cells of a text: a lead byte of a two-byte character counts 2 with its trail byte, a line
   feed none, and the three-character tags <p> and <c> (the two strings at D_00231CB8 and D_00231CC0) none; every
   other byte counts 1.
   File 2 only. */
/* match: the tag copy reads through an integer address, so it is not shared with the test above it */
s32 count_text_cells(u8 *str) {
    char tag[8];
    s32 n = 0;
    u8 *text = str;
    char *mid = &tag[2];
    s32 i;
    u8 c;

    for (;;) {
        c = *text++;
        if (c == 0) {
            break;
        }
        if (c == 0xA) {
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            if (*text++ == 0) {
                break;
            }
            n += 2;
            continue;
        }
        if (c == '<') {
            tag[0] = c;
            for (i = 1; i < 4; i++) {
                if (text[i - 1] == 0) {
                    break;
                }
                tag[i] = *(u8 *)((s32)text + (i - 1));
            }
            tag[i] = 0;
            if (*mid != 0) {
                *mid = ' ';
            }
            if (strcmp(tag, D_00231CB8) == 0) {
                text += 3;
                continue;
            }
            if (strcmp(tag, D_00231CC0) == 0) {
                text += 3;
                continue;
            }
        }
        n++;
    }
    return n;
}

/* The same count for the file's text encoding: with a UTF-8 font, glyphs the font has count 1 and others 2, a
   control character 2, the tags none; with any other encoding it is count_text_cells.
   File 2 only. */
s32 count_text_cells_by_encoding(u8 *str) {
    u8 t;
    s32 n;
    s32 c;
    u8 *text;
    DrawList *font = &gDrawList;
    char tag[8];
    s32 i;
    char *mid;

    if (gDrawList.encoding != 2) {
        return count_text_cells(str);
    }
    text = str;
    n = 0;
    mid = &tag[2];
    for (;;) {
        c = utf82unicode(&text);
        if (c == 0) {
            break;
        }
        if (c == 0xA) {
            continue;
        }
        if (font->unicode == 0) {
            if (c < 0x10) {
                n += 2;
                continue;
            }
            if (c < 0x80) {
                if (c == '<') {
                    tag[0] = c;
                    for (i = 1; i < 4; i++) {
                        if (text[i - 1] == 0) {
                            break;
                        }
                        t = *(u8 *)((s32)text + (i - 1));
                        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
                            break;
                        }
                        tag[i] = t;
                    }
                    tag[i] = 0;
                    if (*mid != 0) {
                        *mid = ' ';
                    }
                    if (strcmp(tag, D_00231CB8) == 0) {
                        text += 3;
                        continue;
                    }
                    if (strcmp(tag, D_00231CC0) == 0) {
                        text += 3;
                        continue;
                    }
                }
                n++;
                continue;
            }
        } else {
            if (c < 0x80 && c == '<') {
                tag[0] = c;
                for (i = 1; i < 4; i++) {
                    if (text[i - 1] == 0) {
                        break;
                    }
                    tag[i] = *(u8 *)((s32)text + (i - 1));
                }
                tag[i] = 0;
                if (*mid != 0) {
                    *mid = ' ';
                }
                if (strcmp(tag, D_00231CB8) == 0) {
                    text += 3;
                    continue;
                }
                if (strcmp(tag, D_00231CC0) == 0) {
                    text += 3;
                    continue;
                }
            }
        }
        n += is_glyph_in_range(font, lookup_font_codepoint(font, c)) == 0 ? 2 : 1;
    }
    return n;
}

typedef struct F2SoundSlot {
    s8 unk0;
    s8 unk1;
    u8 unk2;
    s8 unk3;
    char pad4[0x20];
    s32 unk24;
    char pad28[4];
    f32 pos[4];
} F2SoundSlot;

extern F2SoundSlot gRoomSounds[];
void *memset();

/* Starts the position sound of each of the four active slots (a fixed place, the slot's own position or the
   position of the object it follows) and then clears the table.
   File 2 only. */
void end_room_sounds_and_clear_twin(void) {
    f32 pos[4];
    s32 i;
    F2SoundSlot *s;
    s32 k;

    for (i = 0; i < 4; i++) {
        s = &gRoomSounds[i];
        if (s->unk0 != 0 && s->unk1 == 0) {
            k = s->unk3;
            if (k == 0) {
                if (s->unk24 != 0) {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, (f32 *)(s->unk24 + 8), 1, 0,
                                                                          0);
                } else {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, s->pos, 1, 0, 0);
                }
            } else if ((s8)k == 2) {
                if (copy_sound_source_position(s->unk24, pos) != 0) {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, pos, 1, 0, 0);
                } else {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, 0, 1, 0, 0);
                }
            }
        }
    }
    memset(gRoomSounds, 0, 0xF0);
}

u16 random_number(s32 which);
void scramble_save_image();

#ifdef NON_MATCHING /* 33 differ: the original keeps buf in s1 and len in s0, here the other way round */
/* Encodes a profile container in place (the decoder is Profile_DecodeInPlace): 16 random bytes, the header halfwords,
   then each
   halfword of the rest is added to the checksum at 4 and xored with a running key (the key at 2). Mode 5 has an encoder
   of its own.
   File 2 only. */
void encode_profile_container(u8 *buf, s32 len, s32 mode) {
    u8 *p = buf;
    u16 *w;
    u16 *sum;
    u16 key;
    s32 k;
    s32 i;
    s32 n;

    if (mode == 5) {
        scramble_save_image();
        return;
    }
    for (k = 0; k < 16; k++) {
        *p++ = (u16)random_number(1);
        len--;
    }
    *(u16 *)buf = 0x9012;
    sum = (u16 *)(buf + 4);
    *sum = 0;
    key = *(u16 *)(buf + 2);
    n = len / 2;
    w = (u16 *)p;
    for (i = 0; i < n; i++) {
        *sum += *w;
        *w ^= key;
        w++;
        if (key == 0) {
            key = 1;
        }
        key = (key * 0xB0) % 65363;
    }
}
#endif

extern s32 D_0021C954[];
extern u8 D_48C001[];
extern s16 D_47BF12[];
s32 compute_placed_sound_volume_pan();
s32 query_stream_channel();
s32 request_stream_or_prior_transition();
void set_stream_channel_level();

/* Starts the stream with this id on channel ch + 1 for the object o, from the stream slot the object names (4 when its
   byte 2 is set), and sets the channel's level from the object's distance, a third of it when the object's id at 0x1E2
   is not the player's. -1 when the slot is off, the id is negative or the channel is busy.
   File 2 only. */
s32 start_object_stream(u8 *o, s32 ch, s32 id) {
    s32 level;
    s32 pan;
    s32 st;
    s32 slot;

    if (id < 0) {
        return -1;
    }
    slot = 4;
    if (o[2] == 0) {
        slot = o[3];
    }
    if (D_48C001[slot] == 0) {
        return -1;
    }
    if (id > 0xC7) {
        id = 0;
    }
    st = query_stream_channel(ch + 1, 0);
    if (st == 1 || st == 2) {
        return -1;
    }
    if (request_stream_or_prior_transition(ch + 1, id, slot + 5) == 0) {
        if (compute_placed_sound_volume_pan(o + 0x38, D_0021C954[0], &level, &pan) == 0) {
            set_stream_channel_level(ch + 1, 0);
        } else {
            if (*(u16 *)(o + 0x1E2) != *(u16 *)((u8 *)D_47BF12 + *(u8 *)0x4912BD * 0x1100)) {
                level = level / 3;
            }
            set_stream_channel_level(ch + 1, level);
        }
    }
    return 0;
}

typedef struct F2BundleEntry {
    s32 offset;
    s32 size;
} F2BundleEntry;

extern char D_002474D0[];
extern char D_00247500[];
extern s32 D_00313868[];
extern s32 gLabelFile[];
void *memcpy();
s32 sprintf();

#ifdef NON_MATCHING /* about 40 differ: the saved registers of dst, the total and the entry pointer are allocated differently */
/* Loads the last picture of one archive and the fourth of the language's own archive into the memory at dst
   (the second one 0x40-aligned after the first); the total size.
   File 2 only. */
s32 load_archive_pictures_to_memory(s32 dst) {
    char name[0x100];
    u8 *buf = gOptionsWorkMemory[0];
    F2BundleEntry *e;
    s32 total = 0;
    s32 n;
    s32 i;

    gLabelFile[0] = dst;
    if (gfx_decode_image_dispatch(D_002474D0, buf, 1, 0) != 0) {
        e = (F2BundleEntry *)(buf + 8);
        for (i = 0; i < *(s32 *)(buf + 4) - 1; i++) {
            e++;
        }
        n = e->size;
        total = n;
        memcpy((void *)dst, buf + e->offset, n);
        dst = (n + dst + 0x3F) & ~0x3F;
    }
    D_00313868[0] = dst;
    sprintf(name, D_00247500, gOptionsScenario[0]);
    if (gfx_decode_image_dispatch(name, buf, 0x10001, 0) != 0) {
        e = (F2BundleEntry *)(buf + 8);
        for (i = 0; i < 3; i++) {
            e++;
        }
        n = e->size;
        total += n;
        memcpy((void *)dst, buf + e->offset, n);
    }
    return total;
}
#endif

#ifdef NON_MATCHING   /* 52 of 52 words, 6 differ: the picture count and the loop counter are in each other's registers */
extern char D_002478D0[];
void set_current_asset_registry_key(s32 key);

/* Loads the pictures of the third picture bundle under the ids 0x4200 up and stores each one's cache entry in the
   array given.
   File 2 only. */
void load_select_pictures(s32 unused, s32 *entries) {
    u8 *buf;
    u8 *out;
    InitTexEntry *p;
    s32 i;
    s32 n;

    set_current_asset_registry_key(0x4200);
    buf = gOptionsWorkMemory[0];
    out = (u8 *)((u32)buf + 0x100000); /* match: added as an integer, so the constant is built in a register first */
    if (gfx_decode_image_dispatch(D_002478D0, buf, 1, 0) != 0) {
        p = (InitTexEntry *)(buf + 8);
        n = *(s32 *)(buf + 4);
        for (i = 0; i < n; i++) {
            lz_decompress_halfwords(buf + p++->offset, out);
            rescache_alloc_load_variantA(0x4200 + i, out);
            *entries++ = rescache_lookup_current(0x4200 + i);
        }
    }
}
#endif
