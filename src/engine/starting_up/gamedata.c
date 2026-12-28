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

/* In the movie picture state (gMovieWork + 0x84, ipu.c).
   match: volatile makes both reads load from memory. */
extern volatile s32 D_00320A34[];
extern s32 gPacketGroupsInUse[0x2BC];   /* packet groups in use (-1: free) */
extern s32 gMemoryHandlesInUse[0x40];    /* memory handles in use (-1: free) */

extern MotionSet D_004BBA40;
extern MotionSet D_004B9AF0;
extern MotionSet D_004B7BA0;
extern MotionSet gCharacterMotionSets[8];     /* per character */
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

s32 enemy_motion_is_cached(u16 id);
void release_all_motion_handles(u16 *anims);
void release_500_motion_tokens(u16 *anims);
extern u8 *D_360104[];
#ifdef VERSION_F2   /* File 2's names for these */
#define D_48C070 D_0048C070
#define D_48CD00 D_0048CD00
#define D_48D990 D_0048D990
#endif
extern RosterMotions D_48D990, D_48CD00, D_48C070;

/* 0x480 blocks of 0x190 bytes, handed out from a stack of pointers. */
extern u8 gNodeBlocks[0x480][0x190];

extern u8 *gFreeNodeBlockStack[0x480];   /* the stack (it grows down from its end) */
extern u8 **gFreeNodeBlockTop;         /* top */
extern s16 gFreeNodeBlockCount;          /* free */

extern Material gMaterials[0x258];
extern u8 gMaterialInUse[0x258];    /* which of them are in use */
extern u8 D_0048AC10[VER(0x1254, 0x1324)];
s32 is_overlay_loaded(s32 id, s32 flag);
void func_005BB110(s32 a, s32 b);
void release_all_enemy_motion_slots(void);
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
void LevelFade_Stop(void);
void Movie_FreeGsMemory(void);
void clear_text_queue_and_unregister(void);
void AreaFade_ResetAndClearPause(void);
extern s16 D_0048B9BC[];
extern s16 D_0048B9BE[];
extern u8 D_0048B9C0[];
extern u8 D_0048A810[VER(0x400, 0x600)];
s32 flReleaseClayHandle(u32 n);
s32 flReleaseInitMotionSetHandle(s32 handle);
void clear_model_part_arena(void);
s32 flReleaseMotionSetHandle(s32 handle);
extern MotionRange D_00216910[];
s32 scenario_model_shares_part_group(Slot1468 *m);
s32 scenario_model_shares_part_group_twin(Slot1468 *m);
void func_341B20(void);
void Frame_RunSystemFrames(s32 a);
void stop_pad0_vibration(void);
void clear_resident_callback_slots(void);
void empty_room_archive_hook(void);
void func_001B69B0(void);
void reset_front_end_graphics(void);
void start_front_end_task(void);
extern s16 D_0023BB94, D_0023BB98;
s32 plAMOGetMaterialNum(void *p);
void *plAMOGetMaterialData(void *p, u32 n);
void *plAMOGetTextureData(void *p, u32 n);
s32 find_asset_handle_at_offset(s32 n);
s32 rescache_lookup_current(s32 id);
s32 rescache_lookup_by_index_array(s16 *tex, s32 n);
extern u32 D_00218E30[];        /* packet layouts, by mode */
s32 plAMOGetModelNum(void *p);
s32 plAMOGetMaterialListNum(void *p, u32 n);
s32 plAMOGetMaterialList(void *p, u32 n, s32 *out);
s32 plAMOGetModelAttribute(u32 *out, void *p, u32 n);
s32 plAMOCreateClayFromImage(void *out, void *p, u32 n);
s32 ModelFile_GetPartList(s16 *out, void *p, u32 n);
s32 flCreateClayHandle();
void add_packet_group_in_use(s32 group);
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

#ifndef VERSION_F2
MotionRange D_00216910[4] = {
    { 100, 200, 5, 995 },
    { 300, 1700, 1000, 1000 },
    { 0, 100, 1000, 1000 },
    { 0, 0, 0, 0 },
};
#endif

u32 D_00218E30[4] = {
    0x00000000u, 0x00000002u, 0x00000004u, 0x00000006u,
};

#ifdef VERSION_F2
s32 D_0023A0E8[2] = {
    0, 1,
};

u32 D_00249638[2] = {
    0x00000000U, 0x00000001U,
};
#endif

/* Marks all 700 entries of the list of packet groups in use as free.
   Both games. */
void reset_packet_groups_in_use(void) {
    s32 *p = gPacketGroupsInUse;
    s32 i;

    for (i = 0; i < 700; i++) {
        *p++ = -1;
    }
}

/* Marks all 64 entries of the list of memory handles in use as free.
   Both games. */
void reset_memory_handles_in_use(void) {
    s32 *p = gMemoryHandlesInUse;
    s32 i;

    for (i = 0; i < 64; i++) {
        *p++ = -1;
    }
}

/* Clears one of the six 0x640-motion stores.
   Both games. */
void clear_640_motion_store(void *p) {
    memset(p, 0, sizeof(RosterMotions));
}

/* Clears one motion set.
   Both games. */
void clear_motion_set(void *p) {
    memset(p, 0, sizeof(MotionSet));
}

/* Clears one of the six 500-motion stores.
   Both games. */
void clear_500_motion_store(void *p) {
    memset(p, 0, sizeof(RosterMotions2));
}

/* Clears every character and scene motion store and resets the id map that says which motion each slot holds.
   Both games. */
void zero_motion_stores_reset_id_map(void) {
    s32 i;

    clear_motion_set(&D_004BBA40);
    clear_motion_set(&D_004B9AF0);
    clear_motion_set(&D_004B7BA0);
    for (i = 0; i < 8; i++) {
        clear_motion_set(&gCharacterMotionSets[i]);
    }
    for (i = 0; i < 10; i++) {
        clear_motion_set(&D_004948D0[i]);
    }
    for (i = 0; i < 6; i++) {
        clear_640_motion_store(&D_0048FDB0[i]);
    }
    for (i = 0; i < 6; i++) {
        clear_500_motion_store(&D_0048E620[i]);
    }
#ifdef VERSION_F2_PAL
    for (i = 0; i < 0x42; i++) {
#else
    for (i = sizeof(D_0048C030) - 1; i >= 0; i--) {
#endif
        D_0048C030[i] = 0xFF;
    }
}

/* Rebuilds the stack of 0x480 free 0x190-byte blocks that the game's systems borrow from.
   Both games. */
void func_001B0230(void) {
    u8 *p;
    s16 i;

    memset(gNodeBlocks, 0, sizeof(gNodeBlocks));
    p = gNodeBlocks[0x47F];
    gFreeNodeBlockTop = &gFreeNodeBlockStack[0x480];
    for (i = 0; i < 1152; i++) {
        *--gFreeNodeBlockTop = p;
        p -= 0x190;
    }
    gFreeNodeBlockCount = 0x480;
}

/* A free 0x190-byte block from the stack (NULL: none left).
   Both games. */
u8 *take_node_block(void) {
    u8 *p;

    if (gFreeNodeBlockCount == 0) {
        return NULL;
    }
    p = *gFreeNodeBlockTop;
    *gFreeNodeBlockTop = NULL;
    gFreeNodeBlockTop++;
    gFreeNodeBlockCount--;
    return p;
}

/* Clears the 600 materials and marks them free.
   Both games. */
void func_001B02B0(void) {
    s16 i;

    for (i = 0; i < 600; i++) {
        memset(&gMaterials[i], 0, sizeof(Material));
        gMaterialInUse[i] = 0;
    }
}

/* Takes the first free material (of 600) and returns its id; 0 when none is free.
   Both games. */
// src: PAL-SERVER 0x001A9D30 GUESS (confidence: high)
u16 take_material_slot(void) {
    u16 i;

    for (i = 0; i < 600; i++) {
        if (gMaterialInUse[i] == 0) {
            gMaterialInUse[i] = 1;
            return i;
        }
    }
    return 0;
}

/* Resets the sound, options, textures, fades and the rest of the shell's own state.
   Both games. */
void release_scene_subsystems(void) {
    flSndAllStop();
    stop_three_stream_channels();
    func_003419C0();
    func_001CFC50();
    start_session_options();
    LevelFade_Stop();
    Movie_FreeGsMemory();
    clear_text_queue_and_unregister();
    AreaFade_ResetAndClearPause();
}

/* clr_shell_work: clear shell work.
   Clears the game's work when leaving it: the overlays' own (when overlay 2 or 3 is loaded, is_overlay_loaded),
   textures, packet groups and memory handles, then the shell's (release_scene_subsystems).
   Both games. */
// src: MH1 (the name)
void clr_shell_work(void) {
    if (is_overlay_loaded(2, 0)) {
        func_005BB110(2, -1);
        release_all_enemy_motion_slots();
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

/* Clears the game's state (gGame) and the block at D_0048AC10.
   Both games. */
void clear_two_scene_state_blocks(void) {
    #ifdef VERSION_F1_PAL
    memset(&gGame, 0, 0xD4);
#else
    memset(&gGame, 0, VER(sizeof(gGame), 0xD4));
#endif
    memset(D_0048AC10, 0, sizeof(D_0048AC10));
}

/* Clears the settings byte at offset 0xD.
   File 1 only. */
void clear_session_byte_3243CD(void) {
    gOptions.unkD = 0;
}

/* Left empty in the release (it took arguments).
   Both games. */
void func_001B69A0(void) {
}

/* Sets the settings byte at offset 0xD.
   Both games. */
void set_session_byte_3243CD(void) {
    gOptions.unkD = 1;
}

/* Left empty in the release.
   File 1 only. */
void func_001CF590(void) {
}

/* Draws with the movie picture's texture from here on and notes its handle in p[1].
   Both games. */
void func_001CF5A0(s16 *p) {
    p[1] = D_00320A34[0];
    flSetRenderState(4, D_00320A34[0]);
}

/* Forgets which resource each scene slot holds.
   File 1 only. */
void clear_scene_resource_trackers(void) {
    D_0048B9BC[0] = 0;
    D_0048B9BE[0] = 0;
    memset(D_0048B9C0, 0, 4);
    memset(D_0048A810, 0xFF, sizeof(D_0048A810));
}

/* Clears the motion and scene resource selectors and resets their id arrays.
   Both games. */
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

/* Frees every packet group in use and resets the materials, the block stack and the model part buffers.
   Both games. */
void release_cached_models(void) {
    s32 *p = gPacketGroupsInUse;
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

/* Frees every memory handle in use.
   Both games. */
void release_all_motion_cache_tokens(void) {
    s32 *p = gMemoryHandlesInUse;
    s32 i;

    for (i = 0; i < 64; i++, p++) {
        if (*p != -1) {
            flReleaseInitMotionSetHandle(*p);
            *p = -1;
        }
    }
}

/* Notes a packet group as in use, in the first free entry.
   Both games. */
// src: PAL-SERVER 0x001A99C0 GUESS (confidence: high)
void add_packet_group_in_use(s32 group) {
    s32 *p = gPacketGroupsInUse;
    s32 i;

    for (i = 0; i < 700; i++, p++) {
        if (*p == -1) {
            *p = group;
            return;
        }
    }
}

/* Takes a packet group off the list of those in use.
   Both games. */
void remove_packet_group_in_use(s32 group) {
    s32 *p = gPacketGroupsInUse;
    s32 i;

    for (i = 0; i < 700; i++, p++) {
        if (*p == group) {
            *p = -1;
        }
    }
}

/* Notes a memory handle as in use, in the first free entry.
   Both games. */
// src: PAL-SERVER 0x001A9A90 GUESS (confidence: high)
void add_memory_handle_in_use(s32 handle) {
    s32 *p = gMemoryHandlesInUse;
    s32 i;

    for (i = 0; i < 64; i++, p++) {
        if (*p == -1) {
            *p = handle;
            return;
        }
    }
}

/* Takes a memory handle off the list of those in use.
   Both games. */
// src: PAL-SERVER 0x001A9AE0 GUESS (confidence: high)
void remove_memory_handle_in_use(s32 handle) {
    s32 *p = gMemoryHandlesInUse;
    s32 i;

    for (i = 0; i < 64; i++, p++) {
        if (*p == handle) {
            *p = -1;
        }
    }
}

/* Tells whether a block is already on the stack of free blocks.
   Both games. */
static s32 is_block_free(u8 *block) {
    u8 **p = gFreeNodeBlockStack;
    s32 i;

    for (i = 0; i < 1152; i++, p++) {
        if (*p == block) {
            return 1;
        }
    }
    return 0;
}

/* Gives a block back to the pool.
   Both games. */
void return_node_block(u8 *block) {
    if (is_block_free(block) != 1) {
        gFreeNodeBlockCount++;
        *--gFreeNodeBlockTop = block;
        memset(block, 0, 0x190);
    }
}

/* Gives a model's node blocks back to the block pool and clears the model's pointers to them.
   Both games. */
void recycle_model_node_arrays(Slot1468 *m) {
    u32 *p;
    s32 i;
    u32 *q;
    s32 k;

    for (i = 0, p = m->blocks; i < m->nblocks; i++, p++) {
        return_node_block((u8 *)*p);
        *p = 0;
    }
    m->blocks = NULL;
    q = m->unk4;
    if (q != NULL && m->unk81C != 1) {
        for (k = 0; k < m->nblocks; k++, q++) {
            if (*q != 0) {
                return_node_block((u8 *)*q);
            }
            *q = 0;
        }
    }
    m->unk4 = NULL;
    m->nblocks = 0;
}

/* Frees the materials a model owns.
   Both games. */
void release_model_materials(Slot1468 *m) {
    s32 i;

    for (i = 0; i < m->nids; i++) {
        gMaterialInUse[m->ids[i]] = 0;
        memset(&gMaterials[m->ids[i]], 0, sizeof(Material));
        m->ids[i] = 0;
    }
    m->nids = 0;
}

/* Clears the span of 0x98-byte model parts that starts at this buffer.
   Both games. */
void clear_model_part_span(u8 *buf) {
    GameWork *w = &gModelPartPool;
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

/* Clears the game's work as clr_shell_work does, but keeps the session's options (no start_session_options).
   File 1 only. */
void release_scene_caches_variant(void) {
    if (is_overlay_loaded(2, 0)) {
        func_005BB110(2, -1);
        release_all_enemy_motion_slots();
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
    LevelFade_Stop();
    Movie_FreeGsMemory();
    clear_text_queue_and_unregister();
    AreaFade_ResetAndClearPause();
}

#ifdef VERSION_F1_PAL
#define OVL_FRONT_END 5
#else
#define OVL_FRONT_END 3
#endif

/* Ends a game: stops sound and effects, clears the tasks and the game's work.
   Both games. */
void return_to_front_end(void) {
    D_0023BB94 = 0;
    func_341B20();
    stop_three_stream_channels();
    flSndAllStop();
    Frame_RunSystemFrames(3);
    stop_pad0_vibration();
    clear_resident_callback_slots();
    if (is_overlay_loaded(2, 0)) {
        if (gOptions.inGame != 0 || D_0023BB98 == 1) {
            clear_two_scene_state_blocks();
            clr_shell_work();
        }
    }
    if (is_overlay_loaded(OVL_FRONT_END, 0)) {
        clr_shell_work();
    }
    release_scene_subsystems();
    D_0023BB98 = 0;
    empty_room_archive_hook();
#if !defined(VERSION_F1_US_200) && !defined(VERSION_F1_PAL)
    func_001B69B0();
#endif
    reset_front_end_graphics();
    start_front_end_task();
}

/* Frees a model's part groups, materials, node blocks, motion handle and part span.
   Both games. */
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
            remove_packet_group_in_use(PART_AT(m, off)->group);
            PART_AT(m, off)->group = 0;
        }
    }
    release_model_materials(m);
    recycle_model_node_arrays(m);
    if (m->motionHandle != 0) {
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
    clear_model_part_span(m->buf);
    m->buf = NULL;
    m->nparts = 0;
}

/* Releases a model's part groups, materials and motion handle, keeping its part buffer and node blocks.
   Both games. */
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
            remove_packet_group_in_use(PART_AT(m, off)->group);
            PART_AT(m, off)->group = 0;
        }
    }
    release_model_materials(m);
    if (m->motionHandle != 0) {
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
    m->nparts = 0;
}

/* Releases a model's parts: their groups only when no scenario model shares them (returned: 1 when one does, or
   when there are no parts).
   Both games. */
s32 release_model_storage_by_status(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 shared;

    if (m->buf == NULL) {
        return 1;
    }
    shared = scenario_model_shares_part_group(m) == 1;
    for (i = 0; i < m->nparts; i++) {
        g = ((ModelPart *)m->buf)[i].group;
        if (g != -1 && g != 0) {
            if (!shared) {
                flReleaseClayHandle(g);
                remove_packet_group_in_use(((ModelPart *)m->buf)[i].group);
            }
            ((ModelPart *)m->buf)[i].group = 0;
        }
    }
    if (m->motionHandle != 0) {
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
    clear_model_part_span(m->buf);
    m->buf = NULL;
    m->nparts = 0;
    return shared;
}

/* Frees a model's parts and node blocks, and its materials unless a scenario model shares its groups.
   Both games. */
void release_model_and_node_ownership(Slot1468 *m) {
    if (release_model_storage_by_status(m) != 1) {
        release_model_materials(m);
    }
    recycle_model_node_arrays(m);
}

/* As release_model_and_node_ownership, asking scenario_model_shares_part_group_twin whether a scenario model
   shares the part groups.
   Both games. */
void release_model_alt_status_gate(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 shared;

    if (m->buf == NULL) {
        shared = 1;
    } else {
        if (scenario_model_shares_part_group_twin(m) == 1) {
            shared = 1;
        } else {
            shared = 0;
        }
        for (i = 0; i < m->nparts; i++) {
            g = ((ModelPart *)m->buf)[i].group;
            if (g != -1 && g != 0) {
                if (!shared) {
                    flReleaseClayHandle(g);
                    remove_packet_group_in_use(((ModelPart *)m->buf)[i].group);
                }
                ((ModelPart *)m->buf)[i].group = 0;
            }
        }
        if (m->motionHandle != 0) {
            flReleaseInitMotionSetHandle(m->motionHandle);
            remove_memory_handle_in_use(m->motionHandle);
            m->motionHandle = 0;
        }
        clear_model_part_span(m->buf);
        m->buf = NULL;
        m->nparts = 0;
    }
    if (shared != 1) {
        release_model_materials(m);
    }
    recycle_model_node_arrays(m);
}

/* Releases a model's parts and materials and leaves its motion handle and node blocks alone.
   Both games. */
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
            remove_packet_group_in_use(PART_AT(m, off)->group);
            PART_AT(m, off)->group = 0;
        }
    }
    release_model_materials(m);
    clear_model_part_span(m->buf);
    m->buf = NULL;
    m->nparts = 0;
}

/* What a character holds: frees its model when there's one.
   Both games. */
void release_active_model_record(s8 *held) {
    if (*held != 0) {
        release_model_parts_keep_motion((Slot1468 *)(held + 4));
    }
    *held = 0;
}

/* Motion sets: per character gCharacterMotionSets[8], the player's D_004B9AF0 and the shared D_004B7BA0. */

/* Frees anims first..first+n-1.
   Both games. */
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
/* A motion set, let go: its 2000 anims freed and its table cleared.
   File 2 only. */
void release_char_motion_record(MotionSet *set) {
    release_motion_token_halfword_range(set->anims, 0, 2000);
    memset(set->index, 0, sizeof(set->index));
    set->usedBack = 0;
    set->count = set->per = set->usedFront = 0;
}
#else
/* A motion set, let go: its 2000 anims freed and its table cleared.
   File 1 only. */
void release_char_motion_record(MotionSet *set) {
    release_motion_token_halfword_range(set->anims, 0, 2000);
    memset(set->index, 0, sizeof(set->index));
    set->per = 0;
    set->count = 0;
}
#endif

/* The whole motion list of a set: 500 entries.
   Both games. */
void release_500_motion_tokens(u16 *anims) {
    release_motion_token_halfword_range(anims, 0, 0x1F4);
}

#ifdef VERSION_F2
/* Lets go of the three sets (D_004BBA40, D_004B9AF0, D_004B7BA0) and the eight characters'.
   File 2 only. */
void func_001B1A60(void) {
    s32 i;

    release_char_motion_record(&D_004BBA40);
    release_char_motion_record(&D_004B9AF0);
    release_char_motion_record(&D_004B7BA0);
    for (i = 0; i < 8; i++) {
        release_char_motion_record(&gCharacterMotionSets[i]);
    }
    gGame.playerMotionsLoaded = 0;
}
#else
/* Lets go of the three sets (D_004BBA40, D_004B9AF0, D_004B7BA0).
   File 1 only. */
void release_global_motion_stores(void) {
    release_char_motion_record(&D_004BBA40);
    release_char_motion_record(&D_004B9AF0);
    release_char_motion_record(&D_004B7BA0);
    gGame.playerMotionsLoaded = 0;
}
#endif

#ifdef VERSION_F2
/* Lets go of character i's motion set.
   File 2 only. */
void func_001B1B20(s32 i) {
    release_char_motion_record(&gCharacterMotionSets[i]);
}
#else
/* Releases the motion records of the eight character slots.
   File 1 only. */
void release_char_motion_stores(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        release_char_motion_record(&gCharacterMotionSets[i]);
    }
}
#endif

/* Releases the motion records of the ten extra motion slots.
   Both games. */
void release_extra_motion_stores(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        release_char_motion_record(&D_004948D0[i]);
    }
}

/* Drops the roster motion sets: a set whose motions nobody on the roster uses is freed, else only cleared.
   Both games. */
void release_motion_store_pairs(void) {
    RosterMotions2 *set2;
    s32 i;
    s32 j;
    RosterMotions *set;

    for (i = 0; i < 6; i++) {
        for (j = 0, set = &D_0048FDB0[i]; j < 1600; j++) {
            if (enemy_motion_is_cached(set->anims[j]) == 1) {
                break;
            }
        }
        if (j == 0x640) {
            release_all_motion_handles(set->anims);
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
#ifdef VERSION_F2_PAL
    for (i = 0; i < 0x42; i++) {
#else
    for (i = sizeof(D_0048C030) - 1; i >= 0; i--) {
#endif
        D_0048C030[i] = 0xFF;
    }
}

/* When the game state's unk28 is set: frees the motion of each of 16 entries of 0x11A0 bytes and the three roster
   motion tables.
   Both games. */
void release_scene_motion_resources(void) {
    s32 i;
    u8 *c;

    if (gGame.unk28 != 0) {
        c = D_360104[0];
        if (c != NULL) {
            for (i = 0; i < 16; i++, c += 0x11A0) {
                s32 h = *(u16 *)(c + 0x1170);

                if (h != 0) {
                    flReleaseMotionSetHandle((u16)h);
                }
            }
        }
        release_all_motion_handles(D_48D990.anims);
        D_48D990.unk0 = 0;
        D_48D990.unk1 = 0;
        release_all_motion_handles(D_48CD00.anims);
        D_48CD00.unk0 = 0;
        D_48CD00.unk1 = 0;
        release_all_motion_handles(D_48C070.anims);
        D_48C070.unk0 = 0;
        D_48C070.unk1 = 0;
    }
}

/* Frees the 0x640 motions of an animation list.
   Both games. */
// src: PAL-SERVER 0x001AA580 GUESS (confidence: high)
void release_all_motion_handles(u16 *anims) {
    release_motion_token_halfword_range(anims, 0, 0x640);
}

#ifdef VERSION_F2
/* Frees one end of a motion set: mode 1 the motions marked 0x8000 stay and the anims at the end go;
   any other mode drops the marked ones and the anims from 5.
   File 2 only. */
void func_001B1960(MotionSet *set, u8 mode) {
    u32 i;

    if (mode != 1) {
        for (i = 0; i < 2000; i++) {
            if (set->index[i] & 0x8000) {
                set->index[i] = 0;
            }
        }
        release_motion_token_halfword_range(set->anims, 5, set->usedFront);
    } else {
        for (i = 0; i < 2000; i++) {
            if (!(set->index[i] & 0x8000)) {
                set->index[i] = 0;
            }
        }
        release_motion_token_halfword_range(set->anims, 2000 - set->usedBack, set->usedBack);
    }
}
#else
/* Clears the index and animation entries that one motion family (mode) uses in a motion set.
   File 1 only. */
void release_char_motion_subranges(MotionSet *set, u8 mode) {
    memset(&set->index[D_00216910[mode].index], 0, D_00216910[mode].nindex * 2);
    release_motion_token_halfword_range(set->anims, D_00216910[mode].anim, D_00216910[mode].nanim);
}
#endif

#ifdef VERSION_F2
/* Releases one motion family's entries in the player's and the shared motion set.
   File 2 only. */
void release_motion_resource_family(u8 mode) {
    func_001B1960(&D_004B9AF0, mode);
    func_001B1960(&D_004B7BA0, mode);
}
#else
/* Releases one motion family's entries in the player's, the shared and the eight characters' motion sets (family 0
   there too with family 1).
   File 1 only. */
void release_motion_resource_family(u8 mode) {
    MotionSet *set;
    s32 i;

    release_char_motion_subranges(&D_004B9AF0, mode);
    release_char_motion_subranges(&D_004B7BA0, mode);
    for (i = 0; i < 8; i++) {
        set = &gCharacterMotionSets[i];
        release_char_motion_subranges(set, mode);
        if (mode == 1) {
            release_char_motion_subranges(set, 0);
        }
    }
}
#endif

/* Releases motion family 0 and clears its flag.
   Both games. */
void release_motion_family0(void) {
    release_motion_resource_family(0);
    gGame.playerMotionsLoaded = 0;
}

#ifdef VERSION_F2
/* Releases motion family 1 (File 2 has no family 2).
   File 2 only. */
void release_motion_families_one_and_two(void) {
    release_motion_resource_family(1);
}
#else
/* Releases motion families 1 and 2.
   File 1 only. */
void release_motion_families_one_and_two(void) {
    release_motion_resource_family(1);
    release_motion_resource_family(2);
}
#endif

#ifdef VERSION_F2
/* Releases every motion family and the eight characters' motion sets, and clears the two shared sets' counts.
   File 2 only. */
void release_all_char_motion_families(void) {
    u32 i;

    release_motion_family0();
    release_motion_families_one_and_two();
    /* match: one chain across both sets gives the original's store order and widths */
    D_004B7BA0.usedBack = 0;
    D_004B9AF0.count = D_004B9AF0.per = D_004B9AF0.usedFront =
        D_004B9AF0.usedBack = D_004B7BA0.count = D_004B7BA0.per =
        D_004B7BA0.usedFront = 0;
    for (i = 0; i < 8; i++) {
        func_001B1B20(i);
    }
}
#else
/* Releases every motion family and clears the counts of all motion sets.
   File 1 only. */
void release_all_char_motion_families(void) {
    u32 i;

    release_motion_family0();
    release_motion_families_one_and_two();
    D_004B7BA0.per = 0;
    D_004B7BA0.count = 0;
    D_004B9AF0.per = 0;
    D_004B9AF0.count = 0;
    for (i = 0; i < 8; i++) {
        gCharacterMotionSets[i].count = 0;
        gCharacterMotionSets[i].per = 0;
    }
}
#endif

/* The model's materials, each given a material id; their textures by the model's own texture list
   (tex) or by number from the texture base (gAssetKeyBase), else texture 0xFF0.
   Both games. */
// src: PAL-SERVER 0x001D1740 GUESS (confidence: high)
void load_model_materials(Slot1468 *m, void *model, s16 *tex) {
    FileMaterial *fm;
    Material *mt;
    u16 *id;
    s32 i;

    m->nids = plAMOGetMaterialNum(model);
    for (i = 0; i < m->nids; i++) {
        fm = plAMOGetMaterialData(model, i);
        id = &m->ids[i];
        *id = take_material_slot();
        mt = &gMaterials[*id];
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

/* The model's parts: their materials (state commands 0x3A on), lighting blocks and packets.
   Both games. */
// src: PAL-SERVER 0x001D1960 GUESS (confidence: high)
void load_model_parts(Slot1468 *m, void *model, u8 mode) {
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
                             (u32)&gMaterials[m->ids[((ModelPart *)(off + (s32)m->buf))->mats[j]]]);
        }
        if (plAMOGetModelAttribute(light, model, i) >= 0) {
            write_part_render_commands(light, PART_AT(m, off));
            PART_AT(m, off)->lit = 1;
        } else {
            PART_AT(m, off)->lit = 0;
        }
        flGetFrame(mark);
        if (plAMOCreateClayFromImage(mesh, model, i) != 0) {
            PART_AT(m, off)->group = flCreateClayHandle(mesh, *layout);
            if (PART_AT(m, off)->group != 0) {
                add_packet_group_in_use(PART_AT(m, off)->group);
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

/* A part's render block (a mesh's 0x48 bytes, plAMOGetModelAttribute) as drawing state commands.
   Both games. */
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

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u32 D_00218EC0[12] = {
    0x00000000u, 0x00000100u, 0x00000200u, 0x00000300u, 0x00000400u, 0x00000500u,
    0x00000600u, 0x00000700u, 0x00000800u, 0x00000000u, 0x00000000u, 0x00000000u,
};

u32 D_00218EF0[8] = {
    0x00000000u, 0x00000004u, 0x00000008u, 0x0000000Cu, 0x00000010u, 0x00000014u,
    0x00000018u, 0x00000000u,
};

u32 D_00218F10[4] = {
    0x00000000u, 0x00000020u, 0x00000040u, 0x00000060u,
};

#ifndef VERSION_F2
s32 D_0023A0F0[2] = {
    0, 1,
};
#endif

s32 D_0023A0D0[2] = { 0, 2 };
s32 D_0023A0D8[2] = { 0x8000, 0 };
s32 D_0023A0E0[2] = { 1, 0 };
#ifndef VERSION_F2
s32 D_0023A0E8[2] = { 0, 1 };
#endif
