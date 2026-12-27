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

### [dma_packets.c](dma_packets.c)

| Function | What it does |
|---|---|
| `flPS2DmaAddRefTag` | Writes a REF tag at tag: qwc quadwords are sent from addr, then the chain goes on after the tag |
| `flPS2DmaAddRefeTag` | Writes a REFE tag at tag: qwc quadwords are sent from addr and the chain ends |

### [dmaq.c](dmaq.c)

| Function | What it does |
|---|---|
| `flPS2DmaInitControl` | Sets up a two-buffer DMA queue of the given size with its interrupt handler |
| `flPS2DmaAddQueue` | Queues a packet for the frame being built: the entry (a DMA address) goes on the current buffer's list of queue q |
| `IntGsStoreImageHandler` | GS finish interrupt: start reading the image back |
| `flPS2DmaInterrupt` | The DMA-end interrupt of the queue's channel: once the packet just sent has finished, sends the next queued entry |
| `start_dma_send` | Starts sending the frame just built (the kick), and switches to filling the other buffer |
| `flPS2DmaWait` | Wait until the frame being drawn has been sent |
| `flPS2DmaTerminate` | Finishes everything queued: waits for the frame being drawn, then sends and waits for the one being built |

### [drawlist.c](drawlist.c)

| Function | What it does |
|---|---|
| `DrawList_PublishMain` | Closes the main draw list (the one the font and 2D primitives are added to) with an end tag, queues it on the VIF1 channel when it holds anything, and flips it ... |
| `DrawList_BuildSecond` |  |
| `DrawList_SendFrame` | PAL File 2 draws all its text through the one list, so the second list only gets its packet ended here |
| `Text_WidenToDoubleByte` | Copies Shift-JIS text to dst, turning each single-byte character into its double-byte form (gDoubleByteForms) and copying double-byte characters as they are, ... |

### [effect_draw.c](effect_draw.c)

| Function | What it does |
|---|---|
| `Effect_Draw` | Draws an effect: its model part (from its def's model, by frame unless flag 0x4000) with its colour, texture scroll (0x200) and matrix: its own or the one it ... |

### [fade.c](fade.c)

| Function | What it does |
|---|---|
| `FullFade_Step` | Steps the full-screen fade's level down (the cover fades away) or up (the picture fades to the colour) each frame and updates its alpha |
| `Fade_StepFullAndArea` | Steps the full-screen fade, then the area fade: its alpha moves by step toward the target area's, and it ends when it arrives (mode 1) or goes on holding the ... |
| `FullFade_ClearAndDraw` | Queues the screen-clear rectangle (colour 0, mode 0: it clears the depth buffer), then, unless the feature is off or the full-screen fade is idle, draws a ... |
| `FullFade_IsRunning` | Whether the full-screen fade is in its running state (1) |
| `Brightness_DrawTint` | The brightness option: above 0x80 the screen is brightened (added white), below it darkened |
| `Fade_DrawFullAndArea` | The frame's screen effects: the full-screen fade (outside the game only), then the area fade over its rectangle |
| `AreaFade_Start` | Starts area fade `id` (1-based, an index into gFadeAreas): the colour's alpha goes from the area's `from` to its `to` over its `frames`, in the colour ... |
| `AreaFade_ResetAndClearPause` | Resets the area fade to idle with no target, then clears the pause work |
| `Letterbox_Update` | Task: each frame moves the black letterbox bars' alpha up (mode 1) or down (mode 2) over their set duration |
| `Letterbox_SetBars` | Bars of these heights at the top and bottom of the 640x448 screen |
| `Letterbox_Start` | Starts the bars: they fade in over `frames` (out == 0) or fade out (out != 0) |
| `LevelFade_Update` | Task: each frame moves the level fade's level by its step, toward 1.0 (mode 1) or 0.0 (mode 2) |
| `LevelFade_ToColour` | Fades the picture out to the colour: the level rises from 0 to 1 over `frames` (halved at double rate), so the cover grows |
| `LevelFade_FromColour` | Fades the picture in from the colour: the level falls from 1 to 0 over `frames` (halved at double rate), so the cover goes |
| `LevelFade_Stop` | Stops the level fade at once and clears its wait |
| `LevelFade_IsDone` | Whether the level fade has reached its end (its wait is LEVEL_FADE_DONE) |
| `Backdrop_RememberColourKey` | Remembers a message action of kind 2 (a colour key) as the one the backdrop's colour starts from; other kinds are ignored |
| `Backdrop_UpdateColour` | The backdrop's colour: blended toward the next kind-2 action's by the time between them |
| `Backdrop_Init` | Clears the backdrop and sets it up as a 640x480 rectangle of this colour with no colour key |
| `Backdrop_DrawBarsAndFade` | Draws, unless the feature is off: the backdrop rectangle (when the game is running, the byte at 0x48BF88 is set and its colour is not transparent), the ... |
| `LevelFade_Draw` | Draws the level fade's cover over the screen in its colour, with the level as the alpha, when it has a wait set and the level is not zero |
| `FullFade_Start` | Starts the full-screen fade over `frames` steps in `color`. toColour == 0: the cover starts fully opaque and fades away, so the picture appears; otherwise the ... |

### [flps2_screen_coords.c](flps2_screen_coords.c)

| Function | What it does |
|---|---|
| `flPS2CheckUV` | Keeps u and v inside texture t |
| `flPS2ConvScreenY` | Converts a screen y coordinate to the display's line, halving it for interlaced fields |
| `flPS2ConvScreenFY` | Converts a floating-point screen y coordinate to the display's line, halving it for interlaced fields |

### [flps2dma.c](flps2dma.c)

| Function | What it does |
|---|---|
| `Dma_BuildLoadImage` | Builds the DMA chain that loads a picture of size bytes from data_ptr into GS memory at block dbp (width dbw, pixel format dpsm), at x, y and w by h pixels: ... |

### [flps2math.c](flps2math.c)

| Function | What it does |
|---|---|
| `flPS2MakeClipViewport` | Builds the clip viewport matrix flPS2VIEWPORT for a viewport of dwWidth by dwHeight pixels and depths dvMinz to dvMaxz: the half sizes (the height flipped) and ... |

### [flps2render_f1.c](flps2render_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Gs_InitRenderState` | Sets the GS drawing state to its start values (alpha, test, depth buffer, scissor, fog colour and texture filter for context 2), the frame's texture scale (the ... |

### [flps2render_f2.c](flps2render_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Gs_InitRenderState` | Sets the GS drawing state to its start values (alpha, test, depth buffer, scissor, fog colour and texture filter for context 2), the frame's texture scale (the ... |

### [gfxstate.c](gfxstate.c)

| Function | What it does |
|---|---|
| `Render_ApplyState` | Applies render state command cmd with value arg to the renderer's state and draw packets |
| `Render_GetState` | Reads back a piece of the renderer's state (the commands of Render_ApplyState) |
| `Render_SetClearColour` | Sets the colour the frame is cleared to (0xAARRGGBB) |
| `Render_GetClearColour` | Returns the screen clear colour |
| `flPS2SendRenderState_SCISSOR` | Clips drawing to the rectangle (context 0 or 1, 2 for both) |
| `flPS2SendRenderState_ZBUF` | Depth writes on or off (flag 0x8000) |
| `flPS2SendRenderState_TEST` | The alpha and depth test, from the flags RF_ATEST_MASK (alpha function) and RF_ZTEST_MASK (depth function) and the alpha reference |
| `flPS2SendRenderState_ALPHA` | The blend equation from flags 0xC00 (operation), 0xF0 (destination) and 0xF (source); without flag 0x1000000, blending is off |
| `flPS2SendRenderState_FOGCOL` | Sends the fog colour (0xRRGGBB) |
| `SetFilterMode` | Sets the texture filter mode (an index into filter_mode_265), applying it only when it changes |

### [gs_setup.c](gs_setup.c)

| Function | What it does |
|---|---|
| `Gs_SetupDisplay` | Sets the display up for a TV mode, frame mode and pixel depths: resets the GS, takes GS memory for the two frame buffers and the Z buffer, builds the two draw ... |
| `Gs_ShowFrame` | Shows frame buffer buf (0 or 1): sends its draw environment (gDrawEnv[buf], with the field's drawing offset when the frames are interlaced) and waits for the ... |

### [gsstate.c](gsstate.c)

| Function | What it does |
|---|---|
| `Gs_QueueTexFilter` | Queues a write of the TEX1 register for context ctx (0 context 1, else 2): bilinear filtering, or point sampling when the flags hold RF_TEX_NEAREST. Despite ... |
| `Gs_SendTexRegisters` | Gs_SendTexRegisters: Capcom's PS2 hardware code, send texture register |
| `Gs_BuildTexRegisters` | Gs_BuildTexRegisters: Capcom's PS2 hardware code, set texture register |

### [ingame.c](ingame.c)

| Function | What it does |
|---|---|
| `clear_shadow_queue` | Clears the count of drop shadows queued this frame |
| `Mtx_RotAngles` | Rotates m by three 16-bit angles (x, then y, then z) |
| `func_00340310` | A rotation matrix from three 16-bit angles |
| `Mtx_RotAnglesZYX` | Rotates m by three 16-bit angles (flmatRotZYX33's order) |
| `Vec3_ZeroTinyParts` | out = v with its tiny components set to 0 |
| `Camera_MoveAndAim` | Moves the camera by unk30 turned by its angles (unk64, unk68), and puts what it looks at unk54 ahead of it |
| `build_view_matrix` | The view matrix from the camera |
| `Camera_SendToRenderer` | Hands the camera to the renderer |
| `Camera_SetDefaults` | The camera's defaults |
| `AdxDelete__Fv` | Clears the effect work and starts the in-game screen's per-frame work: registers its render callbacks and resets the user interface |
| `func_00341B80` |  |
| `func_003424B0` |  |
| `Model_GetSkinWorkArea` | The glow pass n's 8 KiB of the work area (0xFF: the current pass); 0 past 8 |
| `Camera_SetFixedView` | A fixed camera (D_00358B90 looking at D_00358B9C) |
| `Model_DrawParts` | Draws a model: each shown part with its materials and render state, or queued for sorted drawing (anim's alpha and glow parts), the env-mapped ones with their ... |
| `Character_QueueHeldItemParts` | Queues what a character holds (held + 4) for sorted drawing: each part with a packet group, placed by the bone of the character that anim->alphaXf names for it |
| `func_00341EB0` | Draws one object by its kind: players, NPCs and enemies through their model parts (with their lights), the room and items through their own routines, and ... |
| `reset_texture_matrix` | Resets the texture matrix (render state 0x19) to the identity |
| `apply_part_render_state` | Sets the render states a room part is drawn with: its blend, fog and lighting values, and a's value as the tint (-1 without a) |
| `draw_room_parts` | Draws a room's shown parts, group by group, each lit at its group's place, with its textures and through its own matrix (or the override pointer's), moved by ... |
| `draw_object_shadow` | An object's shadow, unless a debug switch or the camera says otherwise |
| `draw_enemy_shadow` | An enemy's shadow, unless switched off or out of its draw distance |
| `Points_RotateAboutCenter` | Turns n points about center by the three angles (0x10000 per turn); with camera set, relative to the view |
| `draw_picture_with_texture` | Draws the picture p, textured with resource tex when its kind is 2 or 3 |
| `Effect_QueuePictureDraw` | Queues a light or shadow object's drawing (func_00345E50) unless flag 0x8000: flat ones by depth, the others by place, with flag 0x800 pushed out toward the ... |
| `func_00345E50` |  |
| `queue_drop_shadow` | Makes obj's shadow normals, then queues its shadow at D_003062C0 (func_003479E0 draws the frame's); 0 when 0x10 are queued |
| `func_003479E0` | Once a frame: draws the queued drop shadows into a packet of their own and queues it |
| `PutGsReg` | Writes one GS register (A+D data, then its number) at the end of the packet |
| `open_shadow_packet` | Opens the shadow packet (its two tags are filled by SEND_EFFECT_PACKET): draws into the buffer at D_003065E6 and clears it with a full screen sprite |
| `func_00348880` | Lays the frame's shadow buffer over the picture: draws two grey sprites over the shadow area (one blend each way), then draws the shadow buffer (the texture at ... |
| `compute_shadow_normals` | The drop shadow's normals: at each of a strip's first four points, the normal of the face from it to the point 4 on and the next of the four, stored 8 points on |
| `draw_drop_shadow` | Draws o's drop shadow from its model's parts; always 1 |
| `func_00347D60` | Draws the shadow volume of one strip of 13 points (four on the bottom ring, four on the top ring, four side normals, the centre): picks the silhouette from the ... |
| `set_model_render_defaults` | The renderer's defaults for models |
| `draw_online_players_and_shadows` | Draws the shadows of the players, NPCs and enemies, sends the shadow packet, then draws the online players |
| `draw_character_and_held_item` | Draws a character (its own draw function), then what it holds |
| `func_003419D0` | Runs func_001CF590, which is empty in the release |
| `Math_SafeSqrt` | sqrt that's 0 for 0 |
| `sqrt_abs` | sqrt of \|x\|, 0 for 0 |
| `func_00343330` | Draws an effect (a draw callback) |
| `Character_DrawBlobShadow` | Draws a character's blob shadow (a draw callback): the shadow model's part scaled to the shadow's size and length, turned its way, on the floor under its ... |
| `Effect_DrawQueuedPart` | Draws one queued part of an effect: its scroll, materials and matrix |
| `func_003419C0` | Lets go of the movie playing (release_effect_movie) |
| `build_zyx_rotation_matrix` | A rotation matrix from three 16-bit angles, applied z, y, x (func_00340310 with flmatSetZYX33) |
| `set_texture_matrix_translation` | Sets the texture matrix (render state 0x19) to a translation to pos |
| `get_env_map_offsets` | The texture offsets (u, v) for an environment map seen on a surface at pos with normal angles rot (0x10000 per turn) |
| `set_env_map_texture_matrix` | Sets the texture matrix (render state 0x19) to the environment map offsets for angles rot seen from the camera, each multiplied by 5 |
| `set_env_map_texture_matrix_at` | Sets the texture matrix (render state 0x19) to a translation to the two offsets get_env_map_offsets gives for pos, rot and mat |
| `draw_sorted_part` | A sorted part's drawing (a draw callback): lit by where its object is (players and enemies by a bone, things by 100 above their place), then its materials, ... |
| `draw_sorted_skinned_part` | As draw_sorted_part, for a skinned part: it hands the part's glow work area over instead of a matrix |
| `draw_own_model_object` | Draws an object that has its own model (type 10): sorted (by its third block's place, or its own) when a shown part has a render block |
| `draw_object_model` | Draws an object's own model with its skin matrices, the parts with a render block environment mapped |
| `draw_object_model_cb` | A drawing callback's wrapper for draw_object_model |

### [ingame_f2.c](ingame_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Angle_SinEighthTurns` | sin of an angle in eighths of a turn (as Angle_SinEighthTurns) |
| `func_003430C0` | sin of a 16-bit angle |
| `func_00343100` | cos of a 16-bit angle (as func_00340100) |
| `Mtx_RotAnglesZYX` | Rotates m by three 16-bit angles (File 2's copy of Mtx_RotAnglesZYX) |
| `func_00343310` | A rotation matrix from three 16-bit angles (File 2's copy of func_00340310) |
| `func_003466B0` | Render callback: runs Effect_Draw on the callback's argument |
| `func_00344CB0` |  |
| `func_00345030` |  |
| `func_00345770` |  |

### [logo.c](logo.c)

| Function | What it does |
|---|---|
| `Logo_Draw` | Draws boot logo 1, 2 or 3 over the screen |
| `Loading_DrawPictureThrice` | The "now loading" picture (texture 0, a 256x128 sprite at 368,320) drawn for 3 frames |
| `Loading_DrawPicture` | Draws the "now loading" picture (texture 0) into the frame being built |

### [mat_build_basis_xy.c](mat_build_basis_xy.c)

| Function | What it does |
|---|---|
| `Mat_MakeBasisXAxisXY` | Builds an orthonormal 4x4 basis matrix: row 0 is a normalised, row 2 is a x b normalised, and row 1 completes the basis |
| `Mat_BuildBasisXZ` | Builds an orthonormal 4x4 basis matrix: row 0 is a normalised, row 1 is b x a normalised, and row 2 completes the basis |
| `Mat_MakeBasisYAxisYZ` | Builds an orthonormal 4x4 basis matrix: row 1 is a normalised, row 0 is a x b normalised, and row 2 completes the basis |
| `Mat_MakeBasisZAxisZY` | Builds an orthonormal 4x4 basis matrix: row 2 is dir normalised, row 0 is up x dir normalised, and row 1 completes the basis |

### [ordering_table.c](ordering_table.c)

| Function | What it does |
|---|---|
| `plplInit` | Chains count buckets in order, with no items in them; the last link is 0 |
| `plplAdd` | Links an item in right after a bucket, before the items already there |
| `plplNext` | Moves the cursor \*list on to the next item, past the empty buckets, and returns it; 0 at the end of the chain |

### [pool.c](pool.c)

| Function | What it does |
|---|---|
| `DrawCb_Init` | Fills the free list of 0x100 callback ids (from 0xFF down) and starts the pool |
| `DrawCb_ResetAndRun` | Resets the callback pool, then runs every registered render callback |
| `DrawCb_Reset` | Fills the free list of callback ids as DrawCb_Init does, and clears the callbacks |
| `DrawCb_AddByDepth` | Queues fn(arg) in bucket 0x9F - depth: depth, or -1 when depth is 0x100 or more or the pool is empty |
| `DrawCb_AddByDistance` | Queues fn(arg) at distance dist (0 to 50000) from the camera |
| `DrawCb_RunFrame` | Runs this frame's draw callbacks |
| `DrawCb_Take` | Takes a callback from the pool (cleared), NULL when none is left |
| `DrawCb_Return` | Gives back the callback just taken: it steps the id stack back, so only the latest take can be returned |
| `DrawCb_InsertByDistance` | Links e into the list at head, before the first entry that is nearer than it or as near (the list runs far to near) |
| `DrawCb_AddByCameraDistance` | Queues fn(arg) to be drawn back to front by the distance of pos from the camera (within 50000) |

### [projection.c](projection.c)

| Function | What it does |
|---|---|
| `flmatMakeProjection` | A perspective matrix (fov in radians, aspect = width / height) |
| `flPS2MakeClipProjection` | The projection scaled to the screen |
| `flmatrMakeProjection` | Builds the projection matrix for a slot, with its clip version, from the near and far planes, field of view and aspect ratio |
| `flmatrMakeViewport` | A viewport in matrix slot `slot` (and the GS scissor for it) |
| `Mat_InvertRigid` | Inverts a rotation + translation matrix in place |
| `add_matrix_translation_xyz` | Moves a matrix by (x, y, z) |
| `flmatAddTrans2` | Moves a matrix by v |
| `flmatSetTrans` | Sets the translation row |
| `flmatGetTrans` | A matrix's translation row |
| `flmatCopy33` | Copies a matrix's 3x3 part |
| `flmatScaleFactor33` | Scales m by (x, y, z) |
| `flvecrRotTransPers` | v on screen: through the world-to-view (scratchpad 0x3700), view-to-screen (0x3F40) and gProjViewportMatrix matrices |
| `Mat_CopySlot` | Copies scratchpad matrix n (at 0x70003700) to dst |

### [sprite2d.c](sprite2d.c)

| Function | What it does |
|---|---|
| `flPS2psAddQueue` | Closes a GS packet built in scratchpad (a flush and a direct-mode header), copies it to temporary memory and queues it on the VIF1 DMA channel, which sends it ... |
| `test_offset_xy_in_gs_range` | Whether (x, y, z), after the screen offset, is on the 4096x4096 drawing area and in depth |
| `Sprite2D_DrawRectGame` | Queues a flat rectangle between two corners (x0,y0) and (x1,y1) in game pixels |
| `Sprite2D_DrawTexRectGame` | Queues a textured rectangle in game pixels from a sprite descriptor: texture corners (u0,v0) and (u1,v1) over the box at x, y of size w by h |
| `emit_flat_screen_triangle` | Queues a single-colour triangle from three points in game pixels |
| `Sprite2D_DrawTexTriGame` | Queues a triangle of the current texture from three points in game pixels, each with its texture coordinates clamped to the texture (flPS2CheckUV) |
| `emit_float_screen_sprite` | Queues a flat sprite between two corners given as floats in game pixels, with a depth each |
| `emit_float_textured_sprite` | Queues a textured sprite between two corners given as floats in game pixels, with a depth each, moved to GS coordinates here instead of by the convert helpers |
| `project_and_emit_gouraud_line` | A 3D line through the world, view and projection matrices, dropped when an end is clipped |
| `project_and_emit_flat_sprite` | A 3D sprite through the matrices |
| `project_and_emit_textured_sprite` | A textured 3D sprite through the matrices |
| `project_textured_triangle_packet` | A Gouraud-shaded, textured 3D triangle through the matrices |
| `convert_color_to_half_intensity` | Turns a 0xAARRGGBB colour's 0-255 channels into the GS's 0-128 (255 becomes 128, others are halved, a non-zero one stays at least 1): the alpha only when ... |
| `Sprite2D_DrawRectScreen` | Queues a flat rectangle given in 640x448 screen units, its x scaled to the display's width |
| `Sprite2D_FillScreenRect` | Queues a screen-sized rectangle of colour c with its own TEST setting, then restores the saved one |
| `Sprite2D_DrawTexRectScreen` | Queues a rectangle of the current texture in 640x448 screen units; the texture coordinates are not clamped |
| `Sprite2D_DrawTexTriScreen` | Queues a triangle of the current texture in 640x448 screen units; the texture coordinates are not clamped |
| `Sprite2D_DrawGradientRect` | Queues a screen rectangle shaded between four corner colours |

Made by `tools/signs.py`.
