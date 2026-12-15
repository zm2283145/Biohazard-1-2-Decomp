/* BOTH GAMES | engine > starting up > gamedata.c */
/* The game's object pools, cleared for each game: model blocks, materials, the packet groups and memory
   handles in use and the motion sets; loading a model's materials and parts, and freeing models. */
#ifdef VERSION_F2   /* File 2's names for these */
#define func_341B20 func_00341B20
#endif
#include "common.h"
#include "game.h"
#include "options.h"
#include "model.h"
#include "motion.h"
#include "ver.h"

void *memset(void *dst, s32 c, u32 n);
void release_char_motion_record(MotionSet *set);
void release_motion_family0(void);
void release_motion_families_one_and_two(void);

extern u16 D_48B9B8[], D_48B9BA[], D_48B9BC[], D_48B9BE[];

/* In the movie picture state (D_003209B0 + 0x84, ipu.c).
   match: volatile makes both reads load from memory. */
extern volatile s32 D_00320A34[];
extern s32 D_0053AA10[0x2BC];   /* packet groups in use (-1: free) */
extern s32 D_0053A910[0x40];    /* memory handles in use (-1: free) */

extern MotionSet D_004BBA40;
extern MotionSet D_004B9AF0;
extern MotionSet D_004B7BA0;
extern MotionSet D_004A8180[8];     /* per character */
extern MotionSet D_004948D0[10];
extern u8 D_0048C030[VER(0x3E, 0x42)];

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 anims[0x640];   /* 0x4 */
} RosterMotions;        /* 0xC84 */

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 anims[0x1F4];   /* 0x4 */
} RosterMotions2;       /* 0x3EC */

extern RosterMotions D_0048FDB0[6];
extern RosterMotions2 D_0048E620[6];

s32 member_id_present_in_any_group_roster(u16 id);
void zero_init_block_0x640(u16 *anims);
void release_500_motion_tokens(u16 *anims);
extern u8 *D_360104[];
#ifdef VERSION_F2   /* File 2's names for these */
#define D_48C070 D_0048C070
#define D_48CD00 D_0048CD00
#define D_48D990 D_0048D990
#endif
extern RosterMotions D_48D990, D_48CD00, D_48C070;

/* 0x480 blocks of 0x190 bytes, handed out from a stack of pointers. */
extern u8 D_004CA110[0x480][0x190];

extern u8 *D_004BDCF0[0x480];   /* the stack (it grows down from its end) */
extern u8 **D_0023BE20;         /* top */
extern s16 D_0023BE24;          /* free */

extern Material D_004BEEF0[0x258];
extern u8 D_004BDA90[0x258];    /* which of them are in use */
extern u8 D_0048AC10[VER(0x1254, 0x1324)];
s32 is_overlay_loaded(s32 id, s32 flag);
void func_005BB110(s32 a, s32 b);
void group_table_free_all(void);
void func_001CFC50(void);
void release_cached_models(void);
void release_all_motion_cache_tokens(void);
void release_global_character_additional_and_scene_motion_stores_candidate(void);
void release_all_motion_resources(void);
void func_005BA2B0(void);
void func_00548CD0(void);
void flSndAllStop(void);
void stop_three_stream_channels(void);
void func_003419C0(void);
void start_session_options(void);
void clear_float_overlay_state_and_status(void);
void func_00347950(void);
void clear_text_queue_and_unregister(void);
void cancel_profile_fade_clear_fullscreen(void);
extern s16 D_0048B9BC[];
extern s16 D_0048B9BE[];
extern u8 D_0048B9C0[];
extern u8 D_0048A810[VER(0x400, 0x600)];
s32 flReleaseClayHandle(u32 n);
s32 flReleaseInitMotionSetHandle(s32 handle);
void clear_model_part_arena(void);
s32 flReleaseMotionSetHandle(s32 handle);
extern MotionRange D_00216910[];
s32 roster_id_present_in_any_group(Slot1468 *m);
s32 member_list_intersects_active_group_dup(Slot1468 *m);
void func_341B20(void);
void func_001B9140(s32 a);
void stop_port_zero_controller_vibration(void);
void clear_resident_callback_slots(void);
void empty_room_archive_hook(void);
void func_001B69B0(void);
void start_system_after_save_check(void);
void init_slot4_and_request_primary(void);
extern s16 D_0023BB94, D_0023BB98;
s32 plAMOGetMaterialNum(void *p);
void *tlv_entryA_payload_ptr(void *p, u32 n);
void *plAMOGetTextureData(void *p, u32 n);
s32 find_asset_handle_at_offset(s32 n);
s32 rescache_lookup_current(s32 id);
s32 rescache_lookup_by_index_array(s16 *tex, s32 n);
extern u32 D_00218E30[];        /* packet layouts, by mode */
s32 plAMOGetModelNum(void *p);
s32 plAMOGetMaterialListNum(void *p, u32 n);
s32 plAMOGetMaterialList(void *p, u32 n, s32 *out);
s32 plAMOGetModelAttribute(u32 *out, void *p, u32 n);
s32 resource_entry_lookup_typed(void *out, void *p, u32 n);
s32 ModelFile_GetPartList(s16 *out, void *p, u32 n);
s32 flCreateClayHandle(void *mesh, u32 layout);
void handle_table700_add(s32 group);
void write_part_render_commands(u32 *b, ModelPart *part);
s32 flGetFrame(u32 *mark);
void flReleaseFrame(u32 *mark);
void flSetRenderState(s32 cmd, u32 arg);
extern s32 D_0023A0D0[2];
extern s32 D_0023A0D8[2];
extern s32 D_0023A0E0[2];
extern s32 D_0023A0E8[2];
extern s32 D_0023A0F0[2];
extern u32 D_00218EC0[];
extern u32 D_00218EF0[];
extern u32 D_00218F10[];

/* The model part at a byte offset into the model's parts.
   match: the loops that use it keep the offset in a local; indexing the parts multiplies at every use. */
#define PART_AT(m, off) ((ModelPart *)((m)->buf + (off)))

/* Marks all 700 entries of the list of packet groups in use as free. */
void init_model_pointer_cache_700(void) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 700; i++) {
        *p++ = -1;
    }
}

/* Marks all 64 entries of the list of memory handles in use as free. */
void init_motion_token_cache_64(void) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 64; i++) {
        *p++ = -1;
    }
}

/* Clears one of the six 0x640-motion stores. */
void zero_motion_store_c84_tail_adapter(void *p) {
    memset(p, 0, sizeof(RosterMotions));
}

/* Clears one motion set. */
void zero_char_motion_store_1f44(void *p) {
    memset(p, 0, sizeof(MotionSet));
}

/* Clears one of the six 500-motion stores. */
void zero_motion_store_3ec_tail_adapter(void *p) {
    memset(p, 0, sizeof(RosterMotions2));
}

/* Clears every character and scene motion store and resets the id map that says which motion each slot holds. */
void zero_motion_stores_reset_id_map(void) {
    s32 i;

    zero_char_motion_store_1f44(&D_004BBA40);
    zero_char_motion_store_1f44(&D_004B9AF0);
    zero_char_motion_store_1f44(&D_004B7BA0);
    for (i = 0; i < 8; i++) {
        zero_char_motion_store_1f44(&D_004A8180[i]);
    }
    for (i = 0; i < 10; i++) {
        zero_char_motion_store_1f44(&D_004948D0[i]);
    }
    for (i = 0; i < 6; i++) {
        zero_motion_store_c84_tail_adapter(&D_0048FDB0[i]);
    }
    for (i = 0; i < 6; i++) {
        zero_motion_store_3ec_tail_adapter(&D_0048E620[i]);
    }
    for (i = sizeof(D_0048C030) - 1; i >= 0; i--) {
        D_0048C030[i] = 0xFF;
    }
}

/* Rebuilds the stack of 0x480 free 0x190-byte blocks that the game's systems borrow from. */
void func_001B0230(void) {
    u8 *p;
    s16 i;

    memset(D_004CA110, 0, sizeof(D_004CA110));
    p = D_004CA110[0x47F];
    D_0023BE20 = &D_004BDCF0[0x480];
    for (i = 0; i < 1152; i++) {
        *--D_0023BE20 = p;
        p -= 0x190;
    }
    D_0023BE24 = 0x480;
}

/* A free 0x190-byte block from the stack (NULL: none left). */
u8 *take_stack_block_190(void) {
    u8 *p;

    if (D_0023BE24 == 0) {
        return NULL;
    }
    p = *D_0023BE20;
    *D_0023BE20 = NULL;
    D_0023BE20++;
    D_0023BE24--;
    return p;
}

/* Clears the 600 materials and marks them free. */
void func_001B02B0(void) {
    s16 i;

    for (i = 0; i < 600; i++) {
        memset(&D_004BEEF0[i], 0, sizeof(Material));
        D_004BDA90[i] = 0;
    }
}

/* Takes the first free material (of 600) and returns its id; 0 when none is free. */
// src: PAL-SERVER 0x001A9D30 GUESS (confidence: high)
u16 slot_alloc_bitmap600(void) {
    u16 i;

    for (i = 0; i < 600; i++) {
        if (D_004BDA90[i] == 0) {
            D_004BDA90[i] = 1;
            return i;
        }
    }
    return 0;
}

/* Resets the sound, options, textures, fades and the rest of the shell's own state. */
void release_scene_subsystems(void) {
    flSndAllStop();
    stop_three_stream_channels();
    func_003419C0();
    func_001CFC50();
    start_session_options();
    clear_float_overlay_state_and_status();
    func_00347950();
    clear_text_queue_and_unregister();
    cancel_profile_fade_clear_fullscreen();
}

/* Clears the game's work when leaving it: the overlays' own (when overlay 2 or 3 is loaded, is_overlay_loaded),
   textures, packet groups and memory handles, then the shell's (release_scene_subsystems). */
// src: MH1 (the name)
void clr_shell_work(void) {
    if (is_overlay_loaded(2, 0)) {
        func_005BB110(2, -1);
        group_table_free_all();
    }
    func_001CFC50();
    release_cached_models();
#ifdef VERSION_F2
    release_all_motion_resources();    /* File 2's own function here */
#else
    release_global_character_additional_and_scene_motion_stores_candidate();
#endif
    release_all_motion_cache_tokens();
    if (is_overlay_loaded(2, 0)) {
        func_005BA2B0();
    }
#ifndef VERSION_F2
    if (is_overlay_loaded(3, 0)) {
        func_00548CD0();
    }
#endif
    release_scene_subsystems();
}

/* Clears the game's state (D_0048BF60) and the block at D_0048AC10. */
void clear_two_scene_state_blocks(void) {
    memset(&D_0048BF60, 0, VER(sizeof(D_0048BF60), 0xD4));
    memset(D_0048AC10, 0, sizeof(D_0048AC10));
}

/* Clears the settings byte at offset 0xD. */
void clear_session_byte_3243CD(void) {
    D_00306590.unkD = 0;
}

/* Left empty in the release (it took arguments). */
void func_001B69A0(void) {
}

/* Sets the settings byte at offset 0xD. */
void set_session_byte_3243CD(void) {
    D_00306590.unkD = 1;
}

/* Left empty in the release. */
void func_001CF590(void) {
}

/* Draws with the movie picture's texture from here on and notes its handle in p[1]. */
void func_001CF5A0(s16 *p) {
    p[1] = D_00320A34[0];
    flSetRenderState(4, D_00320A34[0]);
}

/* Forgets which resource each scene slot holds. */
void clear_scene_resource_trackers(void) {
    D_0048B9BC[0] = 0;
    D_0048B9BE[0] = 0;
    memset(D_0048B9C0, 0, 4);
    memset(D_0048A810, 0xFF, sizeof(D_0048A810));
}

/* Clears the motion and scene resource selectors and resets their id arrays. */
void clear_resource_selectors_reset_ids(void) {
#ifdef VERSION_F2
    D_48B9BA[0] = 0;
    D_48B9BC[0] = 0;
    D_48B9BE[0] = 0;
    D_48B9B8[0] = 0;
    memset(D_0048A810, 0xFF, 0x600);
#else
    D_48B9BC[0] = 0;
    D_48B9BE[0] = 0;
    D_48B9B8[0] = 0;
    D_48B9BA[0] = 0;
    memset(D_0048A810, 0xFF, 0x400);
#endif
}

/* Freeing a model. */

/* Frees every packet group in use and resets the materials, the block stack and the model part buffers. */
void release_cached_models(void) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 700; i++, p++) {
        if (*p != -1 && *p != 0) {
            flReleaseClayHandle(*p);
            *p = -1;
        }
    }
    func_001B02B0();
    func_001B0230();
    clear_model_part_arena();
}

/* Frees every memory handle in use. */
void release_all_motion_cache_tokens(void) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 64; i++, p++) {
        if (*p != -1) {
            flReleaseInitMotionSetHandle(*p);
            *p = -1;
        }
    }
}

/* Notes a packet group as in use, in the first free entry. */
// src: PAL-SERVER 0x001A99C0 GUESS (confidence: high)
void handle_table700_add(s32 group) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 700; i++, p++) {
        if (*p == -1) {
            *p = group;
            return;
        }
    }
}

/* Takes a packet group off the list of those in use. */
void invalidate_model_pointer_cache_matches(s32 group) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 700; i++, p++) {
        if (*p == group) {
            *p = -1;
        }
    }
}

/* Notes a memory handle as in use, in the first free entry. */
// src: PAL-SERVER 0x001A9A90 GUESS (confidence: high)
void handle_table64_add(s32 handle) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 64; i++, p++) {
        if (*p == -1) {
            *p = handle;
            return;
        }
    }
}

/* Takes a memory handle off the list of those in use. */
// src: PAL-SERVER 0x001A9AE0 GUESS (confidence: high)
void handle_table64_remove(s32 handle) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 64; i++, p++) {
        if (*p == handle) {
            *p = -1;
        }
    }
}

/* Tells whether a block is already on the stack of free blocks. */
static s32 is_block_free(u8 *block) {
    u8 **p = D_004BDCF0;
    s32 i;

    for (i = 0; i < 1152; i++, p++) {
        if (*p == block) {
            return 1;
        }
    }
    return 0;
}

/* Gives a block back to the pool. */
void return_stack_block_190(u8 *block) {
    if (is_block_free(block) != 1) {
        D_0023BE24++;
        *--D_0023BE20 = block;
        memset(block, 0, 0x190);
    }
}

/* Gives a model's node blocks back to the block pool and clears the model's pointers to them. */
void recycle_model_node_arrays(Slot1468 *m) {
    u32 *p;
    s32 i;
    u32 *q;
    s32 k;

    for (i = 0, p = m->unk0; i < m->nblocks; i++, p++) {
        return_stack_block_190((u8 *)*p);
        *p = 0;
    }
    m->unk0 = NULL;
    q = m->unk4;
    if (q != NULL && m->unk81C != 1) {
        for (k = 0; k < m->nblocks; k++, q++) {
            if (*q != 0) {
                return_stack_block_190((u8 *)*q);
            }
            *q = 0;
        }
    }
    m->unk4 = NULL;
    m->nblocks = 0;
}

/* Frees the materials a model owns. */
void release_model_auxiliary_record_indices(Slot1468 *m) {
    s32 i;

    for (i = 0; i < m->nids; i++) {
        D_004BDA90[m->ids[i]] = 0;
        memset(&D_004BEEF0[m->ids[i]], 0, sizeof(Material));
        m->ids[i] = 0;
    }
    m->nids = 0;
}

/* Clears the span of 0x98-byte model parts that starts at this buffer. */
void clear_model_part_span(u8 *buf) {
    GameWork *w = &D_0029B140;
    s32 i;

    for (i = 0; i < 100; i++) {
        if (w->bufs[i] == buf) {
            break;
        }
    }
    if (i != 100) {
        if (w->counts[i] != 0) {
            memset(w->bufs[i], 0, w->counts[i] * 0x98);
            w->owner[i] = 0;
        }
    }
}

/* Clears the game's work as clr_shell_work does, but keeps the session's options (no start_session_options). */
void release_scene_caches_variant(void) {
    if (is_overlay_loaded(2, 0)) {
        func_005BB110(2, -1);
        group_table_free_all();
    }
    func_001CFC50();
    release_cached_models();
    release_global_character_additional_and_scene_motion_stores_candidate();
    release_all_motion_cache_tokens();
    if (is_overlay_loaded(2, 0)) {
        func_005BA2B0();
    }
    if (is_overlay_loaded(3, 0)) {
        func_00548CD0();
    }
    flSndAllStop();
    stop_three_stream_channels();
    func_003419C0();
    func_001CFC50();
    clear_float_overlay_state_and_status();
    func_00347950();
    clear_text_queue_and_unregister();
    cancel_profile_fade_clear_fullscreen();
}

/* Ends a game: stops sound and effects, clears the tasks and the game's work. */
void enter_light_render_mode(void) {
    D_0023BB94 = 0;
    func_341B20();
    stop_three_stream_channels();
    flSndAllStop();
    func_001B9140(3);
    stop_port_zero_controller_vibration();
    clear_resident_callback_slots();
    if (is_overlay_loaded(2, 0)) {
        if (D_00306590.unk0 != 0 || D_0023BB98 == 1) {
            clear_two_scene_state_blocks();
            clr_shell_work();
        }
    }
    if (is_overlay_loaded(3, 0)) {
        clr_shell_work();
    }
    release_scene_subsystems();
    D_0023BB98 = 0;
    empty_room_archive_hook();
    func_001B69B0();
    start_system_after_save_check();
    init_slot4_and_request_primary();
}

/* Frees a model's part groups, materials, node blocks, motion handle and part span. */
void destroy_model_nodes_and_parts(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * sizeof(ModelPart);
        g = PART_AT(m, off)->group;
        if (g != -1 && g != 0) {
            flReleaseClayHandle(g);
            invalidate_model_pointer_cache_matches(PART_AT(m, off)->group);
            PART_AT(m, off)->group = 0;
        }
    }
    release_model_auxiliary_record_indices(m);
    recycle_model_node_arrays(m);
    if (m->unk80C != 0) {
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
    clear_model_part_span(m->buf);
    m->buf = NULL;
    m->nparts = 0;
}

/* Releases a model's part groups, materials and motion handle, keeping its part buffer and node blocks. */
void release_model_parts_and_motion(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * sizeof(ModelPart);
        g = PART_AT(m, off)->group;
        if (g != -1 && g != 0) {
            flReleaseClayHandle(g);
            invalidate_model_pointer_cache_matches(PART_AT(m, off)->group);
            PART_AT(m, off)->group = 0;
        }
    }
    release_model_auxiliary_record_indices(m);
    if (m->unk80C != 0) {
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
    m->nparts = 0;
}

/* Releases a model's parts: their groups only when no scenario model shares them (returned: 1 when one does, or
   when there are no parts). */
s32 release_model_storage_by_status(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 shared;

    if (m->buf == NULL) {
        return 1;
    }
    shared = roster_id_present_in_any_group(m) == 1;
    for (i = 0; i < m->nparts; i++) {
        g = ((ModelPart *)m->buf)[i].group;
        if (g != -1 && g != 0) {
            if (!shared) {
                flReleaseClayHandle(g);
                invalidate_model_pointer_cache_matches(((ModelPart *)m->buf)[i].group);
            }
            ((ModelPart *)m->buf)[i].group = 0;
        }
    }
    if (m->unk80C != 0) {
        flReleaseInitMotionSetHandle(m->unk80C);
        handle_table64_remove(m->unk80C);
        m->unk80C = 0;
    }
    clear_model_part_span(m->buf);
    m->buf = NULL;
    m->nparts = 0;
    return shared;
}

/* Frees a model's parts and node blocks, and its materials unless a scenario model shares its groups. */
void release_model_and_node_ownership(Slot1468 *m) {
    if (release_model_storage_by_status(m) != 1) {
        release_model_auxiliary_record_indices(m);
    }
    recycle_model_node_arrays(m);
}

/* As release_model_and_node_ownership, asking member_list_intersects_active_group_dup whether a scenario model
   shares the part groups. */
void release_model_alt_status_gate(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 shared;

    if (m->buf == NULL) {
        shared = 1;
    } else {
        if (member_list_intersects_active_group_dup(m) == 1) {
            shared = 1;
        } else {
            shared = 0;
        }
        for (i = 0; i < m->nparts; i++) {
            g = ((ModelPart *)m->buf)[i].group;
            if (g != -1 && g != 0) {
                if (!shared) {
                    flReleaseClayHandle(g);
                    invalidate_model_pointer_cache_matches(((ModelPart *)m->buf)[i].group);
                }
                ((ModelPart *)m->buf)[i].group = 0;
            }
        }
        if (m->unk80C != 0) {
            flReleaseInitMotionSetHandle(m->unk80C);
            handle_table64_remove(m->unk80C);
            m->unk80C = 0;
        }
        clear_model_part_span(m->buf);
        m->buf = NULL;
        m->nparts = 0;
    }
    if (shared != 1) {
        release_model_auxiliary_record_indices(m);
    }
    recycle_model_node_arrays(m);
}

/* Releases a model's parts and materials and leaves its motion handle and node blocks alone. */
void release_model_parts_keep_motion(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * sizeof(ModelPart);
        g = PART_AT(m, off)->group;
        if (g != -1 && g != 0) {
            flReleaseClayHandle(g);
            invalidate_model_pointer_cache_matches(PART_AT(m, off)->group);
            PART_AT(m, off)->group = 0;
        }
    }
    release_model_auxiliary_record_indices(m);
    clear_model_part_span(m->buf);
    m->buf = NULL;
    m->nparts = 0;
}

/* What a character holds: frees its model when there's one. */
void release_active_model_record(s8 *held) {
    if (*held != 0) {
        release_model_parts_keep_motion((Slot1468 *)(held + 4));
    }
    *held = 0;
}

/* Motion sets: per character D_004A8180[8], the player's D_004B9AF0 and the shared D_004B7BA0. */

/* Frees anims first..first+n-1. */
void release_motion_token_halfword_range(u16 *anims, s32 first, s32 n) {
    s32 end = first + n;

    for (; first < end; first++) {
        if (anims[first] != 0) {
            flReleaseMotionSetHandle(anims[first]);
            anims[first] = 0;
        }
    }
}

#ifdef VERSION_F2
/* A motion set, let go: its 2000 anims freed and its table cleared. */
void release_char_motion_record(MotionSet *set) {
    release_motion_token_halfword_range(set->anims, 0, 2000);
    memset(set->index, 0, sizeof(set->index));
    set->unk1F46 = 0;
    set->count = set->per = set->unk1F44 = 0;
}
#else
/* A motion set, let go: its 2000 anims freed and its table cleared. */
void release_char_motion_record(MotionSet *set) {
    release_motion_token_halfword_range(set->anims, 0, 2000);
    memset(set->index, 0, sizeof(set->index));
    set->per = 0;
    set->count = 0;
}
#endif

/* The whole motion list of a set: 500 entries. */
void release_500_motion_tokens(u16 *anims) {
    release_motion_token_halfword_range(anims, 0, 0x1F4);
}

#ifdef VERSION_F2
/* Lets go of the three sets (D_004BBA40, D_004B9AF0, D_004B7BA0) and the eight characters'. */
void func_001B1A60(void) {
    s32 i;

    release_char_motion_record(&D_004BBA40);
    release_char_motion_record(&D_004B9AF0);
    release_char_motion_record(&D_004B7BA0);
    for (i = 0; i < 8; i++) {
        release_char_motion_record(&D_004A8180[i]);
    }
    D_0048BF60.unk3F = 0;
}
#else
/* Lets go of the three sets (D_004BBA40, D_004B9AF0, D_004B7BA0). */
void release_global_motion_stores(void) {
    release_char_motion_record(&D_004BBA40);
    release_char_motion_record(&D_004B9AF0);
    release_char_motion_record(&D_004B7BA0);
    D_0048BF60.unk3F = 0;
}
#endif

#ifdef VERSION_F2
/* Lets go of character i's motion set. */
void func_001B1B20(s32 i) {
    release_char_motion_record(&D_004A8180[i]);
}
#else
/* Releases the motion records of the eight character slots. */
void release_char_motion_stores(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        release_char_motion_record(&D_004A8180[i]);
    }
}
#endif

/* Releases the motion records of the ten extra motion slots. */
void release_extra_motion_stores(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        release_char_motion_record(&D_004948D0[i]);
    }
}

/* Drops the roster motion sets: a set whose motions nobody on the roster uses is freed, else only cleared. */
void release_motion_store_pairs(void) {
    RosterMotions2 *set2;
    s32 i;
    s32 j;
    RosterMotions *set;

    for (i = 0; i < 6; i++) {
        for (j = 0, set = &D_0048FDB0[i]; j < 1600; j++) {
            if (member_id_present_in_any_group_roster(set->anims[j]) == 1) {
                break;
            }
        }
        if (j == 0x640) {
            zero_init_block_0x640(set->anims);
        } else {
            memset(set->anims, 0, sizeof(set->anims));
        }
        set->unk0 = 0;
        set->unk1 = 0;
        set2 = &D_0048E620[i];
        release_500_motion_tokens(set2->anims);
        set2->unk0 = 0;
        set2->unk1 = 0;
    }
    for (i = sizeof(D_0048C030) - 1; i >= 0; i--) {
        D_0048C030[i] = 0xFF;
    }
}

/* When the game state's unk28 is set: frees the motion of each of 16 entries of 0x11A0 bytes and the three roster
   motion tables. */
void release_scene_motion_resources(void) {
    s32 i;
    u8 *c;

    if (D_0048BF60.unk28 != 0) {
        c = D_360104[0];
        if (c != NULL) {
            for (i = 0; i < 16; i++, c += 0x11A0) {
                s32 h = *(u16 *)(c + 0x1170);

                if (h != 0) {
                    flReleaseMotionSetHandle((u16)h);
                }
            }
        }
        zero_init_block_0x640(D_48D990.anims);
        D_48D990.unk0 = 0;
        D_48D990.unk1 = 0;
        zero_init_block_0x640(D_48CD00.anims);
        D_48CD00.unk0 = 0;
        D_48CD00.unk1 = 0;
        zero_init_block_0x640(D_48C070.anims);
        D_48C070.unk0 = 0;
        D_48C070.unk1 = 0;
    }
}

/* Frees the 0x640 motions of an animation list. */
// src: PAL-SERVER 0x001AA580 GUESS (confidence: high)
void zero_init_block_0x640(u16 *anims) {
    release_motion_token_halfword_range(anims, 0, 0x640);
}

#ifdef VERSION_F2
/* Frees one end of a motion set: mode 1 the motions marked 0x8000 stay and the anims at the end go;
   any other mode drops the marked ones and the anims from 5. */
void func_001B1960(MotionSet *set, u8 mode) {
    u32 i;

    if (mode != 1) {
        for (i = 0; i < 2000; i++) {
            if (set->index[i] & 0x8000) {
                set->index[i] = 0;
            }
        }
        release_motion_token_halfword_range(set->anims, 5, set->unk1F44);
    } else {
        for (i = 0; i < 2000; i++) {
            if (!(set->index[i] & 0x8000)) {
                set->index[i] = 0;
            }
        }
        release_motion_token_halfword_range(set->anims, 2000 - set->unk1F46, set->unk1F46);
    }
}
#else
/* Clears the index and animation entries that one motion family (mode) uses in a motion set. */
void release_char_motion_subranges(MotionSet *set, u8 mode) {
    memset(&set->index[D_00216910[mode].index], 0, D_00216910[mode].nindex * 2);
    release_motion_token_halfword_range(set->anims, D_00216910[mode].anim, D_00216910[mode].nanim);
}
#endif

#ifdef VERSION_F2
/* Releases one motion family's entries in the player's and the shared motion set. */
void release_motion_resource_family(u8 mode) {
    func_001B1960(&D_004B9AF0, mode);
    func_001B1960(&D_004B7BA0, mode);
}
#else
/* Releases one motion family's entries in the player's, the shared and the eight characters' motion sets (family 0
   there too with family 1). */
void release_motion_resource_family(u8 mode) {
    MotionSet *set;
    s32 i;

    release_char_motion_subranges(&D_004B9AF0, mode);
    release_char_motion_subranges(&D_004B7BA0, mode);
    for (i = 0; i < 8; i++) {
        set = &D_004A8180[i];
        release_char_motion_subranges(set, mode);
        if (mode == 1) {
            release_char_motion_subranges(set, 0);
        }
    }
}
#endif

/* Releases motion family 0 and clears its flag. */
void release_motion_family0(void) {
    release_motion_resource_family(0);
    D_0048BF60.unk3F = 0;
}

#ifdef VERSION_F2
/* Releases motion family 1 (File 2 has no family 2). */
void release_motion_families_one_and_two(void) {
    release_motion_resource_family(1);
}
#else
/* Releases motion families 1 and 2. */
void release_motion_families_one_and_two(void) {
    release_motion_resource_family(1);
    release_motion_resource_family(2);
}
#endif

#ifdef VERSION_F2
/* Releases every motion family and the eight characters' motion sets, and clears the two shared sets' counts. */
void release_all_char_motion_families(void) {
    u32 i;

    release_motion_family0();
    release_motion_families_one_and_two();
    /* match: one chain across both sets gives the original's store order and widths */
    D_004B7BA0.unk1F46 = 0;
    D_004B9AF0.count = D_004B9AF0.per = D_004B9AF0.unk1F44 =
        D_004B9AF0.unk1F46 = D_004B7BA0.count = D_004B7BA0.per =
        D_004B7BA0.unk1F44 = 0;
    for (i = 0; i < 8; i++) {
        func_001B1B20(i);
    }
}
#else
/* Releases every motion family and clears the counts of all motion sets. */
void release_all_char_motion_families(void) {
    u32 i;

    release_motion_family0();
    release_motion_families_one_and_two();
    D_004B7BA0.per = 0;
    D_004B7BA0.count = 0;
    D_004B9AF0.per = 0;
    D_004B9AF0.count = 0;
    for (i = 0; i < 8; i++) {
        D_004A8180[i].count = 0;
        D_004A8180[i].per = 0;
    }
}
#endif

/* The model's materials, each given a material id; their textures by the model's own texture list
   (tex) or by number from the texture base (D_0023A0C4), else texture 0xFF0. */
// src: PAL-SERVER 0x001D1740 GUESS (confidence: high)
void load_character_stat_table(Slot1468 *m, void *model, s16 *tex) {
    FileMaterial *fm;
    Material *mt;
    u16 *id;
    s32 i;

    m->nids = plAMOGetMaterialNum(model);
    for (i = 0; i < m->nids; i++) {
        fm = tlv_entryA_payload_ptr(model, i);
        id = &m->ids[i];
        *id = slot_alloc_bitmap600();
        mt = &D_004BEEF0[*id];
        if (fm->textured != 0) {
            s32 n = *(s32 *)plAMOGetTextureData(model, fm->tex);

            if (tex == NULL) {
                mt->tex = find_asset_handle_at_offset(n);
                if (mt->tex == 0) {
                    mt->tex = rescache_lookup_current(0xFF0);
                }
            } else {
                mt->tex = rescache_lookup_by_index_array(tex, n);
            }
            mt->col2[0] = fm->col2[0];
            mt->col2[1] = fm->col2[1];
            mt->col2[2] = fm->col2[2];
            mt->col2[3] = fm->col2[3];
            mt->col1[0] = fm->col1[0];
            mt->col1[1] = fm->col1[1];
            mt->col1[2] = fm->col1[2];
            mt->col1[3] = fm->col1[3];
            mt->col3[0] = fm->col3[0];
            mt->col3[1] = fm->col3[1];
            mt->col3[2] = fm->col3[2];
            mt->col3[3] = fm->col3[3];
            mt->unk34[3] = 0;
            mt->unk34[2] = 0;
            mt->unk34[1] = 0;
            mt->unk34[0] = 0;
            mt->power = fm->power;
        } else {
            mt->col2[0] = fm->col2[0];
            mt->col2[1] = fm->col2[1];
            mt->col2[2] = fm->col2[2];
            mt->col2[3] = fm->col2[3];
            mt->col1[0] = fm->col1[0];
            mt->col1[1] = fm->col1[1];
            mt->col1[2] = fm->col1[2];
            mt->col1[3] = fm->col1[3];
            mt->col3[0] = fm->col3[0];
            mt->col3[1] = fm->col3[1];
            mt->col3[2] = fm->col3[2];
            mt->col3[3] = fm->col3[3];
            mt->unk34[3] = 0;
            mt->unk34[2] = 0;
            mt->unk34[1] = 0;
            mt->unk34[0] = 0;
            mt->power = fm->power;
            mt->tex = 0;
        }
    }
}

/* The model's parts: their materials (state commands 0x3A on), lighting blocks and packets. */
// src: PAL-SERVER 0x001D1960 GUESS (confidence: high)
void load_room_object_table(Slot1468 *m, void *model, u8 mode) {
    u32 mark[2];
    u8 mesh[0x28];
    u32 light[0x14];
    s32 i;
    s32 j;
    u32 *layout;
    s32 off;

    m->nparts = plAMOGetModelNum(model);
    layout = &D_00218E30[mode];
    for (i = 0; i < m->nparts; i++) {
        off = i * sizeof(ModelPart);
        PART_AT(m, off)->nmats = plAMOGetMaterialListNum(model, i);
        plAMOGetMaterialList(model, i, PART_AT(m, off)->mats);
        /* match: here the original adds the offset first */
        for (j = 0; j < ((ModelPart *)(off + (s32)m->buf))->nmats; j++) {
            flSetRenderState((j + 0x3A) & 0xFF,
                             (u32)&D_004BEEF0[m->ids[((ModelPart *)(off + (s32)m->buf))->mats[j]]]);
        }
        if (plAMOGetModelAttribute(light, model, i) >= 0) {
            write_part_render_commands(light, PART_AT(m, off));
            PART_AT(m, off)->lit = 1;
        } else {
            PART_AT(m, off)->lit = 0;
        }
        flGetFrame(mark);
        if (resource_entry_lookup_typed(mesh, model, i) != 0) {
            PART_AT(m, off)->group = flCreateClayHandle(mesh, *layout);
            if (PART_AT(m, off)->group != 0) {
                handle_table700_add(PART_AT(m, off)->group);
            }
        } else {
            PART_AT(m, off)->group = -1;
        }
        if (m->unk818 != NULL) {
            ModelFile_GetPartList((s16 *)(m->unk818 + i * 0x42), model, i);
        }
        flReleaseFrame(mark);
    }
}

/* A part's render block (a mesh's 0x48 bytes, plAMOGetModelAttribute) as drawing state commands. */
void write_part_render_commands(u32 *b, ModelPart *part) {
    flSetRenderState(0x15, D_0023A0D0[b[1]]);
    if (D_0023A0D0[b[1]] == 2) {
        flSetRenderState(2, D_00218EF0[b[2]]);
        part->unk8D = 0;
        part->unk90 = b[5];
    } else {
        flSetRenderState(2, 0);
        part->unk90 = 0;
        if (b[2] & 1) {
            part->unk8D = 1;
        } else {
            part->unk8D = 0;
        }
    }
    flSetRenderState(0x12, D_0023A0D8[b[8]]);
    flSetRenderState(1, D_00218EC0[b[5]]);
    flSetRenderState(0x66, D_0023A0E0[b[9]]);
    flSetRenderState(0x62, D_0023A0E8[b[7]]);
    flSetRenderState(0xC, D_0023A0F0[b[4]]);
    flSetRenderState(0, D_00218F10[b[3]]);
    switch (b[10]) {
    case 6:
        flSetRenderState(0x5D, 0x06000000);
        break;
    case 5:
        flSetRenderState(0x5D, 0x05000000);
        break;
    default:
    case 0:
        flSetRenderState(0x5D, 0);
        break;
    }
    part->unk89 = b[11];
    part->unk8A = b[12];
    part->unk8B = b[13];
    part->unk8C = (s32)b[16] >> 16;
    part->unk8F = b[15];
}
