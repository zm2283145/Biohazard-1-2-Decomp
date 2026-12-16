# Drawing

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **drawing**

**This folder:** Setting up the screen and sending things to be drawn, the in-game scene among them.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [display.c](display.c)

| Function | What it does |
|---|---|
| `flPS2VramFullClear` | Clears all of GS memory (16 strips of 1024x64 32-bit pixels) from a zeroed 256 KiB block |
| `flPS2DmaAddEndTag` | Starts a DMA packet: an "end" tag for qwc quadwords (with an interrupt when irq is 1) |
| `flPS2VSyncCallback` | V-blank handler: flips to the finished frame buffer once the frame's wait has passed |

### [dma_packets.c](dma_packets.c)

| Function | What it does |
|---|---|
| `DmaTag_Ref` | Writes a REF tag at tag: qwc quadwords are sent from addr, then the chain goes on after the tag |
| `DmaTag_RefE` | Writes a REFE tag at tag: qwc quadwords are sent from addr and the chain ends |
| `Dma_BuildEndPacket` | An END tag (qwc 3) and a GIF packet whose one A+D write is 0 to GS_REG_TEXFLUSH. The tags are written through the u64 view (`(u128 \*)p`, which orders the ... |

### [dmaq.c](dmaq.c)

| Function | What it does |
|---|---|
| `flPS2DmaInitControl` | Sets up a two-buffer DMA queue of the given size with its interrupt handler |
| `flPS2DmaAddQueue` |  |
| `IntGsStoreImageHandler` | GS finish interrupt: start reading the image back |
| `start_dma_send` | Start sending the frame just built (and switch to filling the other buffer) |
| `flPS2DmaWait` | Wait until the frame being drawn has been sent |
| `flPS2DmaTerminate` | Waits for the queued DMA lists of the current frame to finish; returns 0 when none were queued |

Drafts that do not match the game yet: `flPS2DmaInterrupt`.

### [drawlist.c](drawlist.c)

| Function | What it does |
|---|---|
| `select_draw_list` | Chooses the list that text and primitives are added to: 0 the main list, anything else the second one |
| `publish_font_packet_chain` | Closes the main list and queues it, then flips its buffers |
| `build_second_draw_list` | Builds the second list (GAME.BIN fills it) and closes it |
| `send_frame_draw_lists` | Sends the frame's lists |
| `copy_multibyte_font_pairs` | Copies Shift-JIS text, turning single-byte characters into their double-byte forms (D_00239F84) |

### [fade.c](fade.c)

| Function | What it does |
|---|---|
| `advance_fullscreen_fade` | Steps the full-screen fade's level up or down each frame and updates its alpha |
| `advance_both_fades` | Steps the full-screen fade and the alpha fade of its target |
| `draw_active_fullscreen_fade_rectangle` | Draw the fade to black over the whole screen |
| `is_fullscreen_fade_advancing` | Whether the full-screen fade is in its running state (1) |
| `draw_brightness_tint` | The brightness option: above 0x80 the screen is brightened (added white), below it darkened |
| `draw_screen_effects` | The frame's screen effects: the fade to black, then the coloured fade over its area |
| `func_001BA7A0` | Start coloured fade `id` (1-based, D_002172A0) |
| `cancel_profile_fade_clear_fullscreen` | Stops the profile fade and clears the full-screen fade, then clears the pause work |
| `update_letterbox_bar_alpha` | Task: each frame moves the black letterbox bars' alpha up or down over their set duration |
| `set_letterbox_rects` | Bars of these heights at the top and bottom of the 640x448 screen |
| `start_letterbox_alpha_ramp` | The bars come in (out != 0: go) over frames |
| `update_fullscreen_overlay_level` | Task: each frame moves the full-screen overlay's level toward 1.0 or 0.0 by its step, and ends the change when it gets there |
| `start_float_overlay_rise` | Fades the screen in from color over frames (fewer at double speed) |
| `start_float_overlay_fall` | Fades the screen out to color over frames (fewer at double speed) |
| `clear_float_overlay_state_and_status` | Stops the full-screen overlay's change and clears its wait |
| `test_float_overlay_status_equals_63` | Whether the fade is done |
| `publish_cutscene_color_track_type2` | A kind-2 message action sets the backdrop's colour from now on |
| `init_cutscene_fullscreen_color` | The full-screen rectangle behind messages, in this colour (drawn while D_0048BF60.unk28) |
| `draw_gated_ui_overlay_blocks` | Draws the screen-fade overlay blocks when the game is running and the fade colour is not transparent |
| `draw_fullscreen_overlay` | Draws the full-screen overlay in its colour, with its level as the alpha, when it is shown and not zero |
| `begin_fullscreen_fade` | Starts a fade of frames steps towards color: out when in is 0 (level from 1), in otherwise |

Drafts that do not match the game yet: `func_001BA180`.

### [flps2dma.c](flps2dma.c)

| Function | What it does |
|---|---|
| `Dma_BuildLoadImage` |  |

### [flps2math.c](flps2math.c)

| Function | What it does |
|---|---|
| `flPS2MakeClipViewport` | flmatMakeViewport: built from src/engine/drawing/projection.c |

### [flps2math_f2.c](flps2math_f2.c)

**File 2 only.**

### [flps2render.c](flps2render.c)

| Function | What it does |
|---|---|
| `Gs_ResetState` | NOT USED BY FILE 2: its own is in engine/drawing/flps2render_f2.c |

### [flps2render_f2.c](flps2render_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Gs_ResetState` | Sends the default render state to the graphics chip, works out the scale of the frame texture and resets the initial matrix |

### [flr05.c](flr05.c)

| Function | What it does |
|---|---|
| `flPS2CheckUV` | Keeps u and v inside texture t |
| `flPS2ConvScreenY` | Converts a screen y coordinate to the display's line, halving it for interlaced fields |
| `flPS2ConvScreenFY` | Converts a floating-point screen y coordinate to the display's line, halving it for interlaced fields |

### [fs1_01.c](fs1_01.c)

| Function | What it does |
|---|---|
| `SetFilterMode` | Sets the texture filter mode, applying it only when it changes |

### [gfxstate.c](gfxstate.c)

| Function | What it does |
|---|---|
| `func_00195970` | Applies render state command cmd with value arg to the renderer's state and draw packets |
| `func_001966F0` | Reads back a piece of the renderer's state (the commands of func_00195970) |
| `set_clear_color` | Sets the colour the frame is cleared to (0xAARRGGBB) |
| `get_screen_clear_colour` | Returns the screen clear colour |
| `flPS2SendRenderState_SCISSOR` | Clips drawing to the rectangle (context 0 or 1, 2 for both) |
| `flPS2SendRenderState_ZBUF` | Depth writes on or off (flag 0x8000) |
| `flPS2SendRenderState_TEST` | The alpha and depth test, from flags 0x380000 (alpha function), 0x7000 (depth function) and the alpha reference |
| `flPS2SendRenderState_ALPHA` | The blend equation from flags 0xC00 (operation), 0xF0 (destination) and 0xF (source); without flag 0x1000000, blending is off |
| `flPS2SendRenderState_FOGCOL` | Sends the fog colour (0xRRGGBB) |

### [gs_setup.c](gs_setup.c)

| Function | What it does |
|---|---|
| `Gs_SetupDisplay` | Sets the display up for a TV mode, frame mode and pixel depths: resets the GS, takes GS memory for the two frame buffers and the Z buffer, builds the two draw ... |
| `Gs_ShowFrame` | Shows frame buffer buf (0 or 1): sends its draw environment (gDrawEnv[buf], with the field's drawing offset when the frames are interlaced) and waits for the ... |

### [gsstate.c](gsstate.c)

| Function | What it does |
|---|---|
| `flPS2SendRenderState_TEX1` | TEX1: bilinear filtering unless flags bit 16 |
| `flPS2SendTextureRegister` | Use texture handle h for drawing (0 if it isn't in GS memory) |
| `flPS2SetTextureRegister` | The GS registers for texture handle h: flags bit 16 point sampling, bits 17-18 clamp to the texture's size, bits 22-23 mipmapping (1 nearest level, 2/3 blend ... |

### [ingame.c](ingame.c)

| Function | What it does |
|---|---|
| `clear_queued_effects` | Clears the count of effects queued this frame |
| `func_00340210` | Rotates m by three 16-bit angles (x, then y, then z) |
| `func_00340310` | A rotation matrix from three 16-bit angles |
| `func_00340290` | Rotates m by three 16-bit angles (flmatRotZYX33's order) |
| `func_003408A0` | out = v with its tiny components set to 0 |
| `func_00345620` | Moves the camera by unk30 turned by its angles (unk64, unk68), and puts what it looks at unk54 ahead of it |
| `build_view_matrix` | The view matrix from the camera |
| `func_00345740` | Hands the camera to the renderer |
| `AdxDelete__Fv` | Clears the effect work and starts the in-game screen's per-frame work: registers its render callbacks and resets the user interface |
| `func_00344AB0` |  |
| `func_00345800` | A fixed camera (D_00358B90 looking at D_00358B9C) |
| `func_00343E10` |  |
| `reset_world_matrix` | Resets the world matrix (renderer command 0x19) to the identity |
| `get_room_part_render_state` | The renderer state a room part is drawn with (and the texture word a, -1 without) |
| `draw_room_parts` | Draws a room's shown parts, group by group, each lit at its group's place, with its textures and through its own matrix (or the override pointer's), moved by ... |
| `draw_object_shadow` | An object's shadow, unless a debug switch or the camera says otherwise |
| `draw_enemy_shadow` | An enemy's shadow, unless switched off or out of its draw distance |
| `func_00345960` |  |
| `draw_picture_with_texture` | Draws the picture p, textured with resource tex when its kind is 2 or 3 |
| `func_00345D00` | Queues a light or shadow object's drawing (func_00345E50) unless flag 0x8000: flat ones by depth, the others by place, with flag 0x800 pushed out toward the ... |
| `func_00347830` | Queues an effect for obj at D_003062C0 (func_003479E0 draws the frame's); 0 when 0x10 are queued |
| `func_003479E0` | Once a frame: draws the queued effects into a packet of their own and queues it |
| `PutGsReg` | Writes one GS register (A+D data, then its number) at the end of the packet |
| `open_shadow_packet` | Opens the shadow packet (its two tags are filled by SEND_EFFECT_PACKET): draws into the buffer at D_003065E6 and clears it with a full screen sprite |
| `compute_shadow_normals` | The drop shadow's normals: at each of a strip's first four points, the normal of the face from it to the point 4 on and the next of the four, stored 8 points on |
| `draw_drop_shadow` | Draws o's drop shadow from its model's parts; always 1 |
| `set_model_render_defaults` | The renderer's defaults for models |
| `draw_other_player_effects` | Online: the other players' shadows and effects |
| `draw_character_and_held_item` | Draws a character (its own draw function), then what it holds |
| `func_003419D0` | Runs func_001CF590, which is empty in the release |
| `func_00341860` | sqrt that's 0 for 0 |
| `sqrt_abs` | sqrt of \|x\|, 0 for 0 |
| `func_00343330` | Draws an effect (a draw callback) |
| `func_00343030` | Draws one queued part of an effect: its scroll, materials and matrix |
| `func_003419C0` | Lets go of the movie playing (func_001CF7B0) |
| `build_zyx_rotation_matrix` | A rotation matrix from three 16-bit angles, applied z, y, x (func_00340310 with flmatSetZYX33) |
| `set_world_matrix_translation` | Sets the world matrix (render state 0x19) to a translation to pos |
| `get_env_map_offsets` | The texture offsets (u, v) for an environment map seen on a surface at pos with normal angles rot (0x10000 per turn) |
| `set_env_map_world_matrix` | Sets the world matrix to a translation to the camera's environment map offsets for angles rot |
| `set_env_map_world_matrix_at` | Sets the world matrix to a translation to the two values get_env_map_offsets gives for pos, rot and mat |
| `draw_sorted_part` |  |
| `draw_sorted_skinned_part` |  |
| `draw_object` | Draws o: sorted (by its third block's place, or its own) when a shown part has a render block |
| `draw_object_model` | Draws an object's own model with its skin matrices, the parts with a render block environment mapped |
| `draw_object_model_cb` | A drawing callback's wrapper for draw_object_model |

Drafts that do not match the game yet: `func_00345480`, `func_00341B80`, `func_003424B0`, `func_003435F0`, `func_00341EB0`, `func_00343340`, `func_00342740`.

### [ingame_f2.c](ingame_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00343080` | sin of a 0x100-a-turn angle (as sin_byte_angle) |
| `func_003430C0` | sin of a 16-bit angle |
| `func_00343100` | cos of a 16-bit angle (as func_00340100) |
| `func_00343290` | Rotates m by three 16-bit angles (File 2's copy of func_00340290) |
| `func_00343310` | A rotation matrix from three 16-bit angles (File 2's copy of func_00340310) |
| `func_003466B0` | Render callback: runs func_00342740 on the callback's argument |

### [logo.c](logo.c)

| Function | What it does |
|---|---|
| `draw_transition_panel` | Draws boot logo 1, 2 or 3 over the screen |
| `draw_status_sprite_three_passes` | The "now loading" picture (texture 0, a 256x128 sprite at 368,320) drawn for 3 frames |
| `draw_status_sprite` | Draws the "now loading" picture (texture 0) into the frame being built |

### [ordering_table.c](ordering_table.c)

| Function | What it does |
|---|---|
| `plplInit` | Chains count buckets in order, with no items in them; the last link is 0 |
| `plplAdd` | Links an item in right after a bucket, before the items already there |
| `plplNext` | Moves the cursor \*list on to the next item, past the empty buckets, and returns it; 0 at the end of the chain |

### [pool.c](pool.c)

| Function | What it does |
|---|---|
| `func_001B1360` | Fills the free list of 0x100 callback ids (from 0xFF down) and starts the pool |
| `reset_render_work_run_callbacks` | Resets the callback pool, then runs every registered render callback |
| `func_001B13D0` | Fills the free list of callback ids as func_001B1360 does, and clears the callbacks |
| `enqueue_callback_work_by_explicit_order` | Queues fn(arg) in bucket 0x9F - depth: depth, or -1 when depth is 0x100 or more or the pool is empty |
| `enqueue_callback_by_distance` | Queues fn(arg) at distance dist (0 to 50000) from the camera: its bucket, or -1 |
| `drain_ordering_table_callback_work` | Runs this frame's draw callbacks |
| `take_callback_from_pool` | Takes a callback from the pool (cleared), NULL when none is left |
| `return_callback_to_pool` | Gives back the one just taken |
| `insert_callback_by_distance` | Links e into the list at head, before the first farther-or-equal one |
| `enqueue_callback_work_by_camera_distance` | Queues fn(arg) to be drawn back to front by the distance of pos from the camera (within 50000): its bucket, or -1 |

### [projection.c](projection.c)

| Function | What it does |
|---|---|
| `flmatMakeProjection` | A perspective matrix (fov in radians, aspect = width / height) |
| `flPS2MakeClipProjection` | The projection scaled to the screen |
| `flmatrMakeProjection` | Builds the projection matrix for a slot, with its clip version, from the near and far planes, field of view and aspect ratio |
| `flmatrMakeViewport` | A viewport in matrix slot `slot` (and the GS scissor for it) |
| `invert_rigid_transform` | Inverts a rotation + translation matrix in place |
| `add_matrix_translation_xyz` | Moves a matrix by (x, y, z) |
| `flmatAddTrans2` | Moves a matrix by v |
| `flmatSetTrans` | Sets the translation row |
| `flmatGetTrans` | A matrix's translation row |
| `flmatCopy33` | Copies a matrix's 3x3 part |
| `Mat_BuildBasisXY` | Builds an orthonormal 4x4 basis matrix: row 0 is a normalised, row 2 is a x b normalised, and row 1 completes the basis |
| `Mat_BuildBasisXZ` | Builds an orthonormal 4x4 basis matrix: row 0 is a normalised, row 1 is b x a normalised, and row 2 completes the basis |
| `Mat_BuildBasisYZ` | Builds an orthonormal 4x4 basis matrix: row 1 is a normalised, row 0 is a x b normalised, and row 2 completes the basis |
| `Mat_BuildBasisZY` | Builds an orthonormal 4x4 basis matrix: row 2 is dir normalised, row 0 is up x dir normalised, and row 1 completes the basis |
| `scale_all_matrix_components_in_place` | Every component of the 4x4 matrix m times s (VU0) |
| `flmatScale33` | The 3x3 part of m times s (VU0) |
| `flmatScaleFactor33` | Scales m by (x, y, z) |
| `flvecrRotTransPers` | v on screen: through the world-to-view (scratchpad 0x3700), view-to-screen (0x3F40) and D_002771E0 matrices |
| `copy_scratchpad_matrix_slot` | Copies scratchpad matrix n (at 0x70003700) to dst |

### [sprite2d.c](sprite2d.c)

| Function | What it does |
|---|---|
| `flPS2psAddQueue` | Closes a GS packet built in scratchpad (a flush and a direct-mode header), copies it to temporary memory and queues it on the VIF1 DMA channel |
| `test_offset_xy_in_gs_range` | Whether (x, y, z), after the screen offset, is on the 4096x4096 drawing area and in depth |
| `emit_colored_two_vertex_packet` | Queues a coloured two-vertex rectangle (screen corners x0,y0 and x1,y1); returns 0 when a corner is outside the GS range, and 1 when drawing is off |
| `emit_textured_rect_from_desc` | Queues a textured rectangle from a sprite descriptor: texture corners (u0,v0) and (u1,v1) over the screen box at x, y of size w by h |
| `emit_flat_screen_triangle` | Queues a single-colour triangle from three screen points |
| `emit_textured_screen_triangle` | Queues a triangle of the current texture from three screen points, each with its (clamped) texture coordinates |
| `emit_float_screen_sprite` | A sprite at screen-space float corners |
| `emit_float_textured_sprite` | A textured sprite at float corners, taken to GS screen space by hand |
| `project_and_emit_gouraud_line` | A 3D line through the world, view and projection matrices, dropped when an end is clipped |
| `project_and_emit_flat_sprite` | A 3D sprite through the matrices |
| `project_and_emit_textured_sprite` | A textured 3D sprite through the matrices |
| `project_textured_triangle_packet` | A Gouraud-shaded, textured 3D triangle through the matrices |
| `convert_color_to_half_intensity` | PS2 alpha (0-128) from 0-255: the alpha only, or (all 0) every channel |
| `net_flps0004` | Draw a rectangle given in 640x448 screen coordinates |
| `emit_full_viewport_color_packet` | Clear the screen to a colour: mode 0 with Z test, 1 without |
| `emit_textured_sprite_from_desc` | A textured rectangle (the current texture) in 640x448 screen coordinates |
| `emit_textured_triangle_three_uv` | A textured triangle (the current texture) in 640x448 screen coordinates |
| `emit_four_color_screen_rectangle_as_gouraud_triangle_strip` | Queues a screen rectangle shaded between four corner colours |

Made by `tools/signs.py`.
