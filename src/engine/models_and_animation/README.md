# Models and animation

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **models and animation**

**This folder:** 3D models and how they move.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [vu1/](vu1) |  | 0 |

## Files here

### [anim.c](anim.c)

| Function | What it does |
|---|---|
| `flMotionSetBaseAddress` | Makes motion the current one |
| `flCalcTransVelocity` | How far bone b's own motion moves it from time t0 to time t1 (its matrices' translations) |
| `flBlendMotionEx` | Blends the pose of layer id of tree src into tree dst: dst's by weight a, src's by weight b |
| `flBlendMotionExSub` | n = n \* a + m \* b over the nodes of layer id from n on (and m's matching ones): their scales and local matrices |
| `clear_motion_links_over_node_tree` | Takes the motions off all of root's tree |
| `find_and_clear_animation_track_links` | Takes the motions off layer id of root's tree |
| `clear_anim_links_in_subtree` | Takes the motion off the nodes of layer id from root on (descending only into those) |
| `flSetMotionEx` | Puts motion on root's nodes in layer id |
| `flSetMotionExSub` | Gives the nodes of layer id from root on (descending only into those) the current motion and its tracks, in order |
| `flFindGroupRoot` | The first node in layer id under root (depth first), or NULL |
| `flGetMotionSetTime` | A motion's length in frames |
| `flGetMotionSetLoopInfo` | A motion's unkC (and 1), or 0 when it has none |
| `flPlayMotionExSI` | Poses root's layer id at frame |
| `pose_layer_bones_at_frame` | Poses the bones of layer id from b on (its later siblings and their children too) from their motions at frame |
| `sample_whole_node_tree_tail_adapter` | Poses b's whole tree at frame |
| `Anim_PoseLayer` | Poses layer id of root's tree at frame |
| `compute_node_matrix_at_time` | The matrix m of a node at time: v gets its scale, rotation and translation (the bind pose's, bind, with the channels track animates); last keeps each channel's ... |
| `pose_all_bones_at_frame` | Poses b's whole tree (every bone, from its motion) at frame: pose_layer_bones_at_frame without the layer test |
| `bind_motion_offsets_to_nodes` | Puts motion on every node of root's tree, whatever its layer |
| `bind_sequential_motion_offsets` | Gives every node from root on the current motion and its tracks, in order (flSetMotionExSub without the layer test) |

### [anim_f2.c](anim_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `save_motion_layer_pose` | Applies save_layer_pose to the first bone of a layer, if the layer exists |

### [anim_curve.c](anim_curve.c)

| Function | What it does |
|---|---|
| `Anim_LerpKeys` | The value at time on the line through (prevTime, prevValue) and (nextTime, nextValue) |
| `Anim_CubicKeys` | The value at time on the cubic between two keys (their values and times, the first key's out slope and the second key's in slope) |

### [anim_file.c](anim_file.c)

| Function | What it does |
|---|---|
| `Anim_ChunkKeySize` | The bytes the keys of chunk's curve records take once converted |

### [chardata.c](chardata.c)

| Function | What it does |
|---|---|
| `move_pos_by_angle` | Moves pos by dist along angle (0x10000 per turn) around y, from the direction D_00358BB8 |
| `get_char_data_base` | Looks up the character data blocks' address and keeps it in D_0023BCD0 |
| `Character_LoadDataBlock` | Loads o's data block (players by character, NPCs, enemies whose type has one); other types: just file D_00358310[table][index] |
| `func_00347580` | An empty function in the original |
| `attach_char_data_block` | Points o's model at data block i |
| `func_00347040` | How far v sits off the camera's view, as two shares (sideways and up) of a turn, each scaled by x / y, fractional part kept |

### [charload.c](charload.c)

| Function | What it does |
|---|---|
| `set_model_load_render_state` | The render state models are loaded under |
| `select_actor_texture_list` | The character's textures |
| `reserve_held_item_model_slot` | The held item's model (only for characters whose kind has one) |
| `load_character_model` | The character's model |
| `load_model_by_file_name` | Loads a model by its file name (build_texture_file_name; id -1: the current texture id base): the .AMO file sets the model up (1), the .AHI file its motion (2) |
| `build_model_from_raw_sections` | Sets a model up from its data (and its motion, when there is one) |
| `load_character_motion_set_if_empty` | Loads kind's motion set file into its place unless it is already filled |
| `load_scenario_effects` | Loads the scenario's effects model (ef%02d) and data file (efdata%02d.bin) into the effects slot (key 0x2000) |
| `load_slot_small_model` | Sets up the render states and loads the small model for a slot into the model at t + 0x70 |
| `load_room_object_textures` | Loads the room's object textures (asset key 0x2A00) when the game reads loose files, not archives |
| `load_room_object_model` | The room's object model (objS%02d, textures 0x2A00) |
| `load_room_texture_list` | Loads the room's texture list from loose files into buffer a or b; load_room_objects loads the rest |
| `load_room_objects` | Loads the models and textures of a room's objects, or the saved ones when the session flag is set |
| `load_room_effects` | Reads the room's effects file (e%03d%02d%02d.bin) into a RoomEffects block; prints "ROOM EFFECT OVER!!" when it is too big (File 1: more than 0x8000 bytes, ... |
| `load_held_item_model` | Load the model of what a character holds into that character's slot |
| `load_room_collision_files` |  |
| `room_collision_load_adapter` | Loads a room's paired data files (collision data) |
| `load_held_item_model_file` |  |
| `load_file_list_screen_model` | Sets up the screen that lists the files: its model and picture in the work area after the frame's buffers |
| `load_object_model_with_pictures` | Loads model n (by number, or by name when the named files are in use) into its slot, then its picture file |

### [chunk.c](chunk.c)

| Function | What it does |
|---|---|
| `GetFileHeadAAN` | Returns the start of a motion (AAN) file, which is its header |
| `GetModelHeadAAN` | Motion n's chunk |
| `plGetLoopInfoAan` | Reports whether a motion file loops and, if it does, gives its loop frame |
| `plGetMotionSetSizeFromAAN` | Adds up the bytes a motion file's models need once loaded: a header per model plus its tracks |
| `plCreateMotionSetFromAAN` | Load the file's motions to mem (MotionHdr in out) |
| `plCreateMotionFromAAN` | Motion n into a |
| `plCreateMotionFromAANSub_SRT` | A motion's tracks (unused ones kind 0x20) |
| `plCreateFcurveDataAAN` | Copies one track's keys out of a motion file, using the copier for the track's key format (linear, hermite or complex; 32-bit or 16-bit) |
| `plCreateFcurveDataAAN_Linear` | Copies a track's 32-bit linear keys (time and value) into newly allocated key memory |
| `plCreateFcurveDataAAN_Hermite` | Copies a track's 32-bit hermite keys (four floats each) into newly allocated key memory |
| `plCreateFcurveDataAAN_Complex` | Copies a track's 32-bit complex keys (five words each) into newly allocated key memory |
| `plCreateFcurveDataAAN_LinearShort` | Copies a track's 16-bit linear keys into newly allocated key memory |
| `plCreateFcurveDataAAN_HermiteShort` | Copies a track's 16-bit hermite keys into newly allocated key memory |
| `plCreateFcurveDataAAN_ComplexShort` | Copies a track's 16-bit complex keys into newly allocated key memory |
| `plAANGetMotionEndTime` | Returns the latest end time among a motion's tracks |
| `plAANGetMotionStartTime` | Returns the earliest start time among a motion's tracks |
| `plAANGetModelNum` | Returns how many models a motion file animates |
| `plAHIGetModelNum` | Returns how many models a skeleton (AHI) file holds, not counting its trailing marker chunk |
| `plAHIGetTreeNum` | Returns how many bone trees a skeleton file holds |
| `plAHIGetTreeRootModel` | Returns the model number at the root of bone tree n, or -1 when there is none |
| `plAHIGetTreeModelNum` | Counts the models in bone tree n |
| `plAHIGetTreeModelNum2` | Counts the models in the tree below one bone |
| `GetTreeModelNum` | Adds one for this bone, then walks its child and sibling links |
| `GetFileHeadAHI` | Returns the start of a skeleton (AHI) file, which is its header |
| `GetDataHeadAHI` | Finds the first chunk of the given type in a skeleton file; NULL when there is none |
| `GetModelDataHeadAHI` | Finds model chunk n, counting only the chunks whose type is not 0 |
| `GetModelDataAHI` | Returns the data of model chunk n, or NULL |
| `plGetInitMotionSetSizeFromAHI` | Returns the bytes the initial pose of one bone tree needs: 0x40 per model plus a 0x10-byte header |
| `plCreateInitMotionSetFromAHI` | Builds root's skeleton in out; hdr gets out's header with word 2 pointing at out |
| `plAMOGetModelAttribute` | Copies a model's draw states (the 18-word block, 0x48 bytes) out of an AMO file; -1 when the model has none, -2 when its version is not 1 |
| `plAMOGetModelNum` | Returns how many models an AMO file holds |
| `plAMOGetMaterialNum` | Returns how many materials an AMO file holds |
| `plAMOGetMaterialData` | Returns the data of material n of an AMO file, or NULL when there is none |
| `plAMOGetTextureData` | Returns the pixel data of texture n in a model file, or NULL when it is missing |
| `plAMOGetMaterialListNum` | The number of entries in mesh n's material list (chunk 0x50000); 0 when it has none |
| `GetFileHeadAMO` | Returns the file header of a model file (the file itself) |
| `SearchDirectoryAMO` | 0 when f has a child chunk of the type, else -1 |
| `GetSubDataAMO` | f's n-th child chunk of the type, or its n-th child of any type for type -1; NULL when there is none |
| `GetIndexListNumAMOModelMesh` | Strip count (-1: none) |
| `GetIndexListDescAMOModelMesh` | Strip n's type |
| `GetPrimitiveNumAMOModelMesh` | Strip n's count |
| `GetAllPrimitiveNumAMOModelMesh` | All strips' counts |
| `GetVertexNumAMOModelMesh` | Vertex count (-1: none) |
| `GetMaterialIndexAMOModelMesh` | Strip n's k-th index |
| `GetPrimVertexNumAMOModelMesh` | Strip n's k-th primitive's length (each is {flags \| length, length words}) |
| `GetPrimCullTypeAMOModelMesh` | Strip n's k-th primitive's flag (bit 31) |
| `GetPrimVertexIndexAMOModelMesh` | Strip n's k-th primitive's j-th word |
| `GetVertexAMOModelMesh` | Vertex n (3 floats) |
| `GetNormalAMOModelMesh` | Normal n |
| `GetStAMOModelMesh` | UV n |
| `GetVertexColorAMOModelMesh` | Color n |
| `GetWeightNumAMOModelMesh` | Vertex n's weight count (each vertex: {count, count \* {bone, weight}}) |
| `GetWeightAMOModelMesh` | Vertex n's k-th weight ({bone, weight}) |
| `plAMOCreateClayFromImage` | Mesh n of the file, converted (only type 4 meshes; 3, 6, 7, 8 are skipped) |
| `ConvertModelMeshAMO` | Converts a model mesh to mesh output data, as a plain or a weighted (skinned) model |
| `CheckMaterialChangeAMO` | 1 when the strips' indices aren't all the same as strip 0's first |
| `ConvertModelMeshAMO_NormalModel` | Convert a mesh without vertex weights: primitives as ConvertModelMeshAMO_WeightModel's (no type), vertices of position, normal, colour and (when the mesh has ... |

### [enemyload.c](enemyload.c)

| Function | What it does |
|---|---|
| `texset_find_free_slot` | Returns the first unused slot of the 16 enemy texture sets, or NULL when all are in use |
| `texset_decref_and_free` | Drops one reference to an enemy texture set and frees its textures when none are left |
| `texset_find_by_key` | Finds the loaded enemy texture set with the given group and id |
| `texset_alloc_or_incref` | The texture slot of id (loaded when new): its index, -1 when all are taken |
| `texset_deref_with_flags` | Lets go of a texture slot for mode |
| `texset_bulk_clear_by_flags` | Lets go of every texture slot of group (-1: all) for mode |
| `texset_free_contained_handles` | Releases the asset handles held by a texture set (up to six, ended by -1) |
| `load_model_textures` | Loads a model's textures: up to 7 from its list file (from the archive in the release) |
| `modelcache_deref_with_flags` | Lets go of a model slot for mode |
| `modelcache_find_free_slot` | Returns the first unused slot of the 16 cached enemy models, or NULL when all are in use |
| `modelcache_decref_and_free` | Drops one reference to a cached enemy model and releases its parts and motions when none are left |
| `modelcache_find_by_key` | Finds the cached enemy model with the given group and id |
| `copy_model_state_buffer` | Gives an object's model a copy of a slot's (only the parts with shared) |
| `modelcache_bulk_clear_by_flags` | Lets go of every model slot of group (-1: all) for mode |
| `load_enemy_model_and_textures` | Loads model id with textures tex (or takes the slots that have them) for owner (NULL: just keep them loaded); flags 0x80000000 the scenario holds them, ... |
| `acquire_model_and_textures` | The same, held by the scenario when it is for no object |
| `load_cached_model_files` |  |
| `models_share_part_group` | Whether two models share a part group |
| `scenario_model_shares_part_group` | Whether a scenario model shares part groups with m |
| `scenario_model_shares_part_group_twin` | The same test as scenario_model_shares_part_group, a second copy in the original |
| `free_enemy_motion_slot` | Motion buffers |
| `release_all_enemy_motion_slots` | Frees every enemy motion slot in use (there are four) |
| `find_empty_enemy_motion_slot` | Returns the first unused enemy motion slot, or NULL when all four are in use |
| `find_enemy_motion_slot` | Finds the loaded enemy motion slot with the given type and kind |
| `find_enemy_motion_slot_by_type` | Finds the loaded enemy motion slot with the given type, whatever its kind |
| `copy_enemy_motion_slot` | A copy of type's motions |
| `load_enemy_motion_variant` |  |
| `enemy_motion_is_cached` | Whether a motion handle is in a buffer |
| `collect_enemy_cache_ids` | What the scenario holds now: model kinds, texture kinds and motion buffers {type, kind} |
| `collect_npc_cache_ids` | The model and texture ids of the entries in group 2 |
| `reconcile_enemy_asset_caches` |  |
| `release_unused_npc_models` | Releases the models and texture sets that neither the area's characters nor the room itself need |
| `load_room_npc_models` | The scenario's NPC models (texture ids 0x1400..) |
| `load_thing_slot_model` | A model of enemy type n (kind 0) or NPC type n (kind 1, D_00357E60), variant sub, into slot (textures from 0x1200/0x1300 + slot \* 4); shared models (D_0023BB98 ... |
| `decode_enemy_extra_motions` | Decodes a motion roster file in the 500-entry layout and marks it as state 2 |
| `owner_with_model` | A record pool owner: the model number above the owner kind |
| `load_slot_character_model` | Loads an NPC's model into its slot; kind 1 also gets the held item |

### [keyframe.c](keyframe.c)

| Function | What it does |
|---|---|
| `flFCVGetValue2` | The channel's value at frame |
| `flFCVGetValueLinear` | Float keys {value, frame}, linear |
| `flFCVGetValueHermite` | Float keys {value, frame, in, out}, with tangents |
| `flFCVGetValueComplex` | Float keys, each linear (0x10000) or with tangents (0x20000) |
| `flFCVGetValueLinearShort` | 16-bit keys, linear |
| `flFCVGetValueHermiteShort` | 16-bit keys, with tangents |
| `flFCVGetValueComplexShort` | 16-bit keys, each linear (0x10000) or with tangents (0x20000) |
| `flFCVSeekFcurveKeyLinear` | Finds the keys around frame: a the one at or before it, b the next (NULL when frame is on a or outside the keys) |
| `flFCVSeekFcurveKeyHermite` | Finds the two float keys around a frame in a Hermite curve, starting the search from the last position |
| `flFCVSeekFcurveKeyComplex` | Finds the two float keys around a frame in a complex curve, starting the search from the last position |
| `flFCVSeekFcurveKeyLinearShort` | Finds the two 16-bit keys around a frame in a linear curve, starting the search from the last position |
| `flFCVSeekFcurveKeyHermiteShort` | Finds the two 16-bit keys around a frame in a Hermite curve, starting the search from the last position |
| `flFCVSeekFcurveKeyComplexShort` | Finds the two 16-bit keys around a frame in a complex curve, starting the search from the last position |

### [mesh_packets.c](mesh_packets.c)

| Function | What it does |
|---|---|
| `flCreateClayHandle` | Makes a clay from a mesh and returns its handle (its number, from 1), or 0 when its packets couldn't be built |
| `flPS2CreateClay` | Sets a clay up from its mesh: picks the VU1 program, sizes and allocates its data, builds the VIF and part packets and collects the textures |
| `flPS2GetMLCLAY` | flPS2GetMLCLAY: Capcom's PS2 hardware code, get the clay's mesh |
| `flPS2GetClaySize` | The mesh's primitives batched for the group's VU1 program: the counts, the materials used and the packet memory (its size and layout) for them |
| `flPS2ConvClayData` | Build the group's packets: per material, a DMA chain of batches (UNPACK of a header and up to vp->bufSize bytes of vertices, then MSCNT), each vertex as the VU ... |
| `flPS2HalfColorSub` | Converts one colour component to the range a lit program wants: a half-intensity value in units of 1 (0xFF gives 128), or a fraction of 255 clamped to 0..1 |
| `Model_BuildPartPackets` | Writes the DMA packets of the n parts mat[] of a clay from dst (flPS2SetMaterialData, a step of gModelPktSteps[prog] bytes each), closed by an END tag |
| `flPS2SetMaterialData` | A material's part of the group's packet: a DMA call of its chain (chain) after the material's registers and colours for the VU program (by matKind), ending in ... |
| `flPS2RetouchMaterialTexData` | Writes the registers of count textures into the material blocks at pkt, one texture to a block |
| `flPS2SetMaterialData_sub` | Writes one texture's GS registers into a material block, or zeros when it has none |
| `flPS2SetMaterialData_sub_mult` | Writes the GS registers of two textures into a material block: the first for drawing context 1, the second for context 2 |
| `Model_CollectTextures` | Collects a clay's textures: partTex[i] = the texture of part i's material, tex[] the distinct ones |
| `flPS2ClayRetouchMaterialTag` | Repairs the DMA links of every clay after the engine has moved its memory |
| `flPS2ClayRetouchMaterialTag_sub` | Moves a group's chains after its memory moved: each NEXT tag's address follows the new base |
| `flExecuteClay` | Ported from Monster Hunter 2's decomp (mh2-decomp, CC0): Model_Draw |
| `flReleaseClayHandle` | Frees a clay and its memory, once the packets being sent are finished |
| `set_clay_texture` | Gives one of a clay's materials another texture |

### [model_file.c](model_file.c)

| Function | What it does |
|---|---|
| `ModelFile_GetPartList` | The list in MODEL_CHUNK_MTX_LIST of part partIdx of modelFile (a mesh part) into out: the count, then the entries as s16 |
| `ModelFile_GetPart` | Part partIdx of modelFile, or NULL. The test against the count lets partIdx equal the count, but that is harmless: ModelChunk_Get with MODEL_CHUNK_ANY refuses ... |
| `ModelFile_GetMat` | Material matIdx's chunk in modelFile, or NULL (as ModelFile_GetPart) |
| `ModelFile_GetTex` | Texture texIdx's chunk in modelFile, or NULL (as ModelFile_GetPart) |
| `ModelFile_GetPartMats` | The words of MODEL_CHUNK_PART_MATS of part partIdx of modelFile into outMatIds; 1, or 0 |

### [motion.c](motion.c)

| Function | What it does |
|---|---|
| `plFCVSetBaseAddress` | Sets the base address of the animation curve data |
| `plFCVFcurveInterpolateHermite` | Hermite interpolation at time t between key (t0, p0) with slope m0 and key (t1, p1) with slope m1 |
| `plGetFcurveStartTime` | The first key's time |
| `plGetFcurveTime` | Returns the end time of an animation curve |
| `plGetFcurveEndTime` | The last key's time |

### [motionload.c](motionload.c)

| Function | What it does |
|---|---|
| `decode_motion_groups_20` | Reads a roster file's motion groups into a motion set, from mode's place in D_00218E40 |
| `decode_motion_file_20_groups` | Motion file: {u16 count, u16 per, ...} then the groups at 8 |
| `decode_player_motion_file` |  |
| `load_common_player_motion_once` | Loads the common player motion file the first time it is needed |
| `load_character_motion_banks` |  |
| `load_scenario_motion_table` | The room's motions |
| `convert_raw_curve_set` | Builds a motion set from a raw animation curve file |
| `load_enemy_type_sounds` | Loads the sounds of the room's enemy types |
| `create_init_motion_set` | The skeleton of a motion file's root 0 |
| `load_model_skeleton` | The model's skeleton from its motion file (kept in memory of its own), and a 0x190-byte block per bone for it |
| `load_model_skeleton_second_set` | Blocks for the model's second set too |
| `load_model_motion_by_id` | Set a model's motion up by its texture id range: characters (0x1800-, 0x2000-, 0x2100-, 0x2400-), things 0x2A00-, others the plain way |
| `load_object_model_skeletons` |  |
| `load_body_part_bone_ids` | Builds, for each body part of a character, its root bone id and the list of bone ids it holds |
| `load_door_skeleton_matrices` | The room's door models: per skeleton root its first bone, scale number, position and matrices |
| `load_effects_bone_matrices` | Models 0x2100-0x23FF: the world matrices of root 0's numbered bones (unk174) into Options.unk68 |
| `decode_motion_groups_8` | Another motion file layout: up to 8 groups {count, offset of count motion offsets}; group k's motions go to anims[base + k \* stride + i] |
| `decode_motion_file_8_groups` | That file: {u16 count, u16 per, ...}, the groups at 8 |
| `load_demo_motions` | Loads the demo characters' three motion files: room's and a's set, its second, and the third |
| `func_001D5100` | Empty function |
| `func_001D50F0` | Empty function |
| `load_demo_bg_motion` | Reads the file D_00238490 names for (a, b) into the work buffer and decodes it into D_48C070 |
| `load_model_picture_sets` | Reads the model's picture sets from data (a count, then from 0x10 one 8-byte record a set: id, part, number of materials, offset of the colours): makes a copy ... |

### [skel.c](skel.c)

| Function | What it does |
|---|---|
| `Players_PoseSkeletons` | Each frame, for the eight player slots in play: puts the skeleton at the player's position and scale, poses it from its motion and puts the items in its hands |
| `Npcs_PoseSkeletons` | The same for each NPC in play, with one item in hand |
| `Enemies_PoseSkeletons` | The same for each enemy thing in play, with the extra work some kinds need (the floor-height adjustment, the kind 0x38 effect, File 2's kinds 0x0F and 0x2A) |
| `Character_PoseSkeleton` | One character's skeleton (when it is active) |
| `Character_TurnSphereCentre` | The character's point at 0x1AC through its matrix, into 0x1CC |
| `Actor_PoseSkeleton` | Poses o's skeleton from its matrix (0x50) and its motion |

### [skeleton.c](skeleton.c)

| Function | What it does |
|---|---|
| `flCreateInitMotionSetHandle` | A skeleton (see chunk.c: hdr's word 2 points at it, word 3 is its size) copied to memory of its own: the handle |
| `flCreateMotionSetHandle` | Copies a motion's data block into new memory and returns its handle |
| `flReleaseInitMotionSetHandle` | Frees the memory block behind an initial motion set handle |
| `flReleaseMotionSetHandle` | Frees the memory block behind a motion set handle |
| `flSetSkinTransMatrixList` | Each bone's skinning matrix (its bind pose's inverse times its world matrix) into out, by its number, for the tree from root |
| `flSetMatrixList` | The matrices a part uses (list: a count, then their numbers) into the scratchpad's area |
| `get_skeleton_bone_count` | A skeleton handle's bone count |
| `flCalcTransSI` | World matrices of the tree from b at scale 1, under parent |
| `flCalcTransSISub` | Each bone's world matrix: its scale, the inverse of the parents' scale, its local translation, times its parent's |
| `build_bone_run_maya` | The same into a run of bones |
| `flGetHierarchy3` | build_bone_list for a run of bones |
| `flGetHierarchy3_sub` | link_bone_list for a run of bones |
| `build_bone_list_maya` | Set the skeleton's bones up in blocks |
| `build_bone_list` | The bones from a skeleton handle: cleared, read from the skeleton, linked, and posed (mode 0 or 1) from the root |
| `link_bone_list` | Link bone b (and, through it, its children and siblings) to its parent |
| `flInitPostureHierarchySI` | Pose the tree from b at scale 1 (the two ways) |
| `flInitPostureHierarchySISub` | The bind pose of the tree from b: each bone's matrix (scale from the parents' scales) times its parent's |
| `flInitPostureHierarchyMAYA` | Sets up a bone tree's rest pose with unit scale, for skeletons in Maya format |
| `flInitPostureHierarchyMAYASub` | The same with the local matrix only rotation and translation (the scale applied separately) |
| `flGetMatrixWithoutScale` | Rotation (v[3..5]) and translation (v[6..8]) |
| `flGetMatrixSI` | Scale (v[0..2] times s), rotation, then translation, the parents' scale taken back out |
| `flGetMatrixMAYA` | The same without the parents' scale on this bone's own |
| `flGetHierarchyData2` | Bone i of the skeleton: its ids, links and vectors |
| `flGetFcurveValue` | Evaluates track at frame into cur (fixed-point tracks: angles to radians, the rest / 16) |

### [thingdef.c](thingdef.c)

| Function | What it does |
|---|---|
| `test_thing_def_flag_nonzero` | Tells whether byte 6 of the actor's resource definition is set |
| `read_thing_variant_signed` | Returns the variant byte of the actor's resource definition |
| `init_room_sound_records_and_cue` | Sets the room's up to four sounds up from the room data, and the reverb; hangs when a sound's kind has no function |
| `service_active_room_sounds` | Once a frame: runs the function of each of the room's sounds |
| `clear_one_room_sound_work_record` | Clears one 0x3C-byte room sound work record |
| `end_room_sounds_and_clear` | Leaving the room: the sounds that don't loop play their end, then all are cleared |
| `copy_sound_source_position` | Where an object is, by its type: the position of types 0-3 and 9, type 5's at 0x70; 0 (and zeros) for the rest |

### [vu1_headers.c](vu1_headers.c)

| Function | What it does |
|---|---|
| `Vu1_SelectProgram` | The VU1 program for the group: by its drawing flags (the low 24 bits; none above) and its mesh's flags and format (meshKey) |
| `flPS2matMul` | out = a \* b (4x4, rows) |
| `flPS2matMul2` | ab = a \* b, dst = ab \* c (4x4): the model-view matrix and model to clip space in one |
| `flPS2matMulNormalize33` | m = a \* b; n = m's 3x3 rows normalized (w 0) |
| `PS2SHADER_ADD_LIGHTVECD3` | Takes the three light directions dirs[0..2] into model space (each times the transpose of the 3x3 part of model, the model's matrix, which undoes its ... |
| `PS2SHADER_ADD_LIGHTVECP1` | The point v in m's inverse, as three rows (x, 0, 0, 1), (y, ...), (z, ...); \*f its scale |
| `PS2SHADER_ADD_LIGHTVECD1P2` | Three lights into m's frame, as columns: the first a direction (normalized, through the transpose of the 3x3 part), the other two through m's inverse; f the ... |
| `PS2SHADER_ADD_LIGHTVECD1P2_2` | Three lights into m's frame, as columns: the first a direction (normalized, through the 3x3 part), the other two through all of m; f the lighting constants |
| `PS2SHADER_ADD_LIGHTCOL3` | The three lights' colours folded into one: the ambient parts (w 0), then the ambient plus light times s, at most s (alpha 128) |
| `PS2SHADER_ADD_LIGHTCOL3_2` | The three lights' colours: the ambient parts (w 0), then the light parts times s, at most s (alpha 128) |
| `PS2SHADER_ADD_LIGHTCOL1` | The ambient colour into a, the light's (times s, at most s; alpha 128) into b |
| `PS2SHADER_ADD_UVSCROLL` | Rows 0, 1 and 3 of the scratchpad matrix at 0x3FC0 |
| `PS2SHADER_FLMATRIX_COPY` | Copies the scratchpad matrices (from 0x70003700) whose bit is set in mask to out |
| `Vu1Pkt_Plain` | Packet header for the simplest unlit program: the ambient colour (scaled) and the matrices |
| `Vu1Pkt_Dir3Scroll` | Three directional lights: ambient, matrices, light directions and colour, UV scroll |
| `Vu1Pkt_Scroll` | The smallest header (the shadow programs): the light scale, the matrices, no Mat44 copy |
| `Vu1Pkt_Dir3ScrollFog` | The same with fog |
| `Vu1Pkt_Fade` | The same with the fade colour |
| `Vu1Pkt_FadeScroll` | Fade colour, matrices and the UV scroll |
| `Vu1Pkt_FadeScrollFog` | Fade colour, matrices, UV scroll and fog |
| `Vu1Pkt_FadeScrollFogView` | Fade colour, matrices, UV scroll, fog and the viewport |
| `Vu1Pkt_FadeView` | Fade colour, matrices and the viewport |
| `Vu1Pkt_LitFog` | A directional and two point lights: fog, matrices, light vectors and colours |
| `Vu1Pkt_LitFogBones` | Skinned, a directional and two point lights: fog, matrices and up to 32 bones with their normal matrices |
| `Vu1Pkt_LitFogView` | The same with the viewport matrix |
| `Vu1Pkt_LitFogViewBones` | The same with the viewport matrix |
| `Vu1Pkt_LitFadeFog` | The same as Vu1Pkt_LitFog with the fade colour |
| `Vu1Pkt_LitFadeFogBones` | The same as Vu1Pkt_LitFogBones with the fade colour |
| `Vu1Pkt_LitFadeFogScroll` | The same with the fade colour and UV scroll |
| `Vu1Pkt_LitFadeFogScrollBones` | The skinned lit programs' header: as Vu1Pkt_PointFadeFogScrollView's, with up to 32 bone matrices (and their normal matrices) and three lights |
| `Vu1Pkt_PointFadeFogScrollView` | The draw packets' header for the lit VU1 programs: the matrices, the light and the fog, then a call into buf and the program's start (MSCAL code) |
| `Vu1Pkt_PointFadeScrollView` | The lit programs' header without fog |
| `Vu1Pkt_Dir3ScrollFogBones` | Skinned, three directional lights: the bones' matrices, light directions and colour, fog and UV scroll |
| `Vu1Pkt_LitFogScrollBones` | The same as Vu1Pkt_LitFogBones with UV scroll |
| `Vu1Pkt_FadeScrollView` | The same for the unlit programs: the matrices only |

Made by `tools/signs.py`.
