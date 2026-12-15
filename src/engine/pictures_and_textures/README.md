# Pictures and textures

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **pictures and textures**

**This folder:** Pictures, textures and video memory.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [bm_picture_header.c](bm_picture_header.c)

| Function | What it does |
|---|---|
| `read_bmp_header` | Reads a 24-bit BM picture's header s into d: its width, height, row size and colour layout; 0 (with a report) when it is not "BM" or not 24-bit |

### [flps2vram.c](flps2vram.c)

| Function | What it does |
|---|---|
| `flPS2GetTextureBuffWidth` |  |
| `Tex_Swizzle4` |  |
| `Tex_Swizzle8` |  |
| `Tex_Swizzle8Kernel` |  |

### [fltex.c](fltex.c)

| Function | What it does |
|---|---|
| `flPS2DmaAddCntTag` | DMA cnt tag: qwc quadwords follow |
| `flPS2DmaAddNextTag` | DMA next tag: qwc quadwords follow, then the chain goes on at next |
| `flPS2DmaAddCallTag` | DMA call tag: qwc quadwords follow, then the chain at addr runs and comes back |
| `flPS2DmaAddRetTag` | DMA ret tag: qwc quadwords follow, then back to the caller |
| `flPS2VIF1CodeAddMscnt` | VIF MSCNT (run the VU1 program from where it stopped), after three NOPs |
| `flPS2VIF1CodeAddUnpackr` | VIF STCYCL 4/4 and UNPACK V4-32 of qwc quadwords to VU address addr (relative to TOPS) |
| `flPS2VIF1CodeAddDirectHL` | VIF DIRECT of n quadwords (after three NOPs) |
| `flPS2VIF1CalcLoadImageSize` | Bytes of upload packet for an image of size bytes (0x70000 bytes a transfer) |
| `flPS2VIF1CalcEndLoadImageSize` | Returns the fixed size (0x40) of the packet that ends an image load |
| `Tex_AlphaToGs` | PS2 alpha is 0-128: halves 32-bit pixels' alpha (255 becomes 128, others at least 1) |
| `Tex_FindFree` | A free texture slot (+1; 0x101 when full) |
| `flReleaseTextureHandle` | Free texture handle tex: out of VRAM, its pixels released, its slot cleared |
| `flReleasePaletteHandle` | Free palette slot pal (1-based), the same way |
| `Pal_FindFree` | A free palette slot, as a handle's high half (0x101 &lt;&lt; 16 when full) |
| `flPS2GetTextureVramBlock` | VRAM blocks a texture needs: whole pages per mipmap level |
| `flPS2GetPaletteVramBlock` | VRAM blocks a palette needs |
| `flPS2GetVramFreeArea` | Gives each handle's texture and palette VRAM if they haven't any |
| `flRetrieveTextureInfo` | Describes a texture's pixels |
| `ensure_palette_list_resident` | Makes the textures and palettes of n handles resident in VRAM (uploading what isn't) |
| `admit_texture_palette_residency` | Makes sure the palettes of the listed textures are in VRAM |
| `flFCVSetBaseAddress` | Sets D_0023BA10 (the current motion's data) |
| `release_palette_index` | flReleasePaletteHandle without the wait for the DMA queue (MH1 calls its texture twin ..._NOWAITDMA) |
| `create_texture_from_bm_24bit` | A texture from a 24-bit BMP file in memory (stored bottom-up, B G R); 0 for any other depth |
| `flPS2ConvertTextureFromContext` | Fills the texture's memory from its mip levels' contexts, converting pixel formats and swizzling |
| `convert_image_channel_descs` | Converts a context's pixels to another's format: direction 0 to GS alpha (0-0x80), else back; type 1 reorders a 256-colour palette |

### [fltex01.c](fltex01.c)

| Function | What it does |
|---|---|
| `flPS2GetTextureInfoFromContext` | Fills a texture's entry from context c and works out its GS sizes; 0 when the width or height is not a power of two from 32 to 1024 |

### [gs_tex_regs_p.c](gs_tex_regs_p.c)

| Function | What it does |
|---|---|
| `Gs_ScreenX` | Screen x to GS x: subtracts the scroll (gSysScrollX) |
| `Gs_ScreenXf` | Gs_ScreenX for a float |
| `Gs_DepthToZ` | Depth z in -1..1 to a GS Z value: (1 - z) / 2 times gSysZMax, so 1 maps to 0 and -1 to gSysZMax |

### [ipu.c](ipu.c)

| Function | What it does |
|---|---|
| `func_001CF840` | Decodes the next picture of the playing movie when one is loaded |
| `decode_movie_next_picture` | Decodes the movie's next picture through the IPU (first feeding the whole stream), waits for the picture's DMA, hands it on ... |
| `start_movie_ipu_input_chain` | Starts DMA channel 4 (to the IPU) in chain mode from the tag at addr |
| `func_001CF7B0` | The movie (or picture) is let go: its texture slot freed and its state cleared |
| `build_movie_ipu_ref_dma_chain` | A DMA chain at tag (written uncached) that sends size bytes from addr, at most 0xFFFF0 a link |
| `start_movie_ipu_output_dma` | Starts DMA channel 3 (from the IPU) into addr for size bytes (counted in 16-byte quadwords) |
| `peek_movie_ipu_byte` | Peeks the next byte of the IPU's input (an FDEC of no bits), then takes its eight bits off (File 1 only) |
| `copy_effect_movie_output_to_texture_then_toggle_descriptor_flag` | Writes the decoded picture to the movie's texture, then flips the flag the next picture waits on |

Drafts that do not match the game yet: `func_001CF620`.

### [packet_tim2.c](packet_tim2.c)

| Function | What it does |
|---|---|
| `Tex_CreateFromTim2` | Makes a texture (and, for 4- and 8-bit pictures, a palette) from picture 0 of the TIM2 file tim2 with all its mip levels: copies the pixels into a heap block ... |

### [packet_tim2_p.c](packet_tim2_p.c)

| Function | What it does |
|---|---|
| `Packet_Alloc` | Returns size bytes of the frame's packet buffer at the next multiple of align (a power of two) |

### [texconv.c](texconv.c)

| Function | What it does |
|---|---|
| `Tex_Size` | Bytes of a texture of psm, width x height at the top level, over levels mip levels (each half the width and height of the one before) |
| `Tex_Swizzle` | Swizzles width x height pixels at src into the GS memory layout at dst: is8Bit 0 for 4-bit pixels (Tex_Swizzle4), 1 for 8-bit (Tex_Swizzle8) |
| `Tex_Swizzle4Block` | A 128 x 128 block of 4-bit pixels (rows of 64 bytes) into GS memory, as 32 swizzled 32 x 16 pieces |
| `Tex_Swizzle4Kernel` | Swizzles one 32 x 16 piece of 4-bit pixels at src into dst: four column groups, each by its table of gTexSwizzle4Tbls giving the source nibble of every ... |
| `Tex_Swizzle8Block` | A 128 x 64 block of 8-bit pixels into GS memory, as 32 swizzled 16 x 16 pieces |

### [texture.c](texture.c)

| Function | What it does |
|---|---|
| `flCreateTextureHandle` | Creates a texture handle from img (one mip level) with mode (the TexRec mode: 1 and 4 keep it out of GS memory) |
| `Tex_Upload` | Sends the texture to GS memory unless mode is TEX_MODE_DEFERRED or TEX_MODE_ON_DEMAND (it becomes TEX_MODE_ON_DEMAND also when no GS memory is free) |
| `Tex_SendLevels` | Queues the upload of every mip level of rec from its heap pixels (mem) to its GS address (Tex_LevelVram), one load-image chain per level |
| `Tex_LevelVram` | GS address (256-byte blocks) of mip level level of rec: its vram plus the sizes of the levels before it |
| `Pal_SetupRec` | Fills the palette record of handle from img: format (16, 24 or 32 bits), mode, size as a texture (16 x 16 for 256 colours, 8 x 2 for 16), one level, GS memory ... |
| `Pal_Upload` | Sends the palette of handle to GS memory unless mode is 1 or 4 (mode 4 also when no GS memory is free), as Tex_Upload does for textures |

### [texture_f1.c](texture_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Pal_ReleaseKeep` | As flReleasePaletteHandle, without flushing the DMA queue first |

### [texture_f2.c](texture_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Pal_ReleaseKeep` | As flReleasePaletteHandle, without flushing the DMA queue first |

### [tim2.c](tim2.c)

| Function | What it does |
|---|---|
| `plTIM2GetMipmapTextureNum` | Mipmap levels after the first |
| `plTIM2SetContextFromImage` | Describes each mipmap level's pixels (fmt[0..mipmaps-1]) |
| `plTIM2SetPaletteContextFromImage` | Describes the palette |
| `plTIM2GetPixelAddressFromImage` | Returns the address of a TIM2 image's pixels for a mip level |
| `plTIM2GetPaletteAddressFromImage` | Returns the address of a TIM2 image's palette |
| `validate_single_picture_tim2_header` | A TIM2 file with one picture? |
| `InputTim2AlignRegulation` | n rounded up to the file's alignment |
| `walk_tim2_picture_records` |  |
| `locate_tim2_first_palette` | The palette, or NULL |

Drafts that do not match the game yet: `locate_tim2_first_mip_payload`.

### [vr01.c](vr01.c)

| Function | What it does |
|---|---|
| `flPS2AddVramList` | Adds a texture's video memory record to the list after the given record |
| `flPS2RewriteVramList` | Rewrites a video memory record for a texture, taking a new one when none is given |
| `flPS2SearchVramSpace` | Searches the video memory list for a gap of len blocks at the given alignment |

### [vram.c](vram.c)

| Function | What it does |
|---|---|
| `flPS2PullVramWork` | Takes the first unused video memory record, or NULL when all 0x200 are in use |
| `flPS2PushVramWork` | Unlinks a video memory record from the list and frees it |
| `flPS2SearchVramList` | The VRAM allocation holding texture t, if it's in VRAM |
| `flPS2DeleteVramList` | Takes texture t out of VRAM |
| `flPS2DeleteAllVramList` | Frees every video memory record |
| `Vram_AllocBlock` | Reserves a block of video memory of the given size and returns its address, or 0 when none is left |
| `release_vram_block` | Frees the block at addr: blocks are a stack, so the allocator goes back to it |

### [vram_slots.c](vram_slots.c)

| Function | What it does |
|---|---|
| `VramSlot_Insert` | Links slot into the slot list after pos (at the head when pos is NULL) |
| `VramSlot_FindVictim` | The slot from which texRec can take GS memory by evicting the textures there that are not among the handleCount handles (pass 0: only textures drawn on demand, ... |

Made by `tools/signs.py`.
