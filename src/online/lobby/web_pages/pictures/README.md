# Pictures

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **pictures**

**This folder:** Unpacking a page's PNG and BMP pictures and making textures of them.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [asking_for_page_images.c](asking_for_page_images.c)

| Function | What it does |
|---|---|
| `CheckHTMLSource` | Takes the page's answer once it came |
| `request_page_images` | Asks for the page's images, PAGE_IMG_MAX at most; the others fail, and an image without an address counts as loaded |
| `CheckAllImages` | Polls the page's image requests: each image answered gets its texture slot (PAGE_IMG_LOADED) or fails (PAGE_IMG_FAILED) |

### [image_heap.c](image_heap.c)

| Function | What it does |
|---|---|
| `zcalloc` | zlib's allocation callback: the picture decoder takes its memory from the browser's own pool, not the system's |
| `zcfree` | zlib's free callback: gives the memory back to that pool |
| `Img_InitHeap` | Empties the image heap (the 64 KiB at NetBrowserWork.imgHeap) and sets it up as one free block: the cell list has a first cell that marks 16 bytes just before ... |

### [image_heap_f1.c](image_heap_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `_png_free_all` | Frees everything on the image heap (sets it up again) |

### [page_textures.c](page_textures.c)

| Function | What it does |
|---|---|
| `release_page_textures` | Releases the cached textures the page holds |
| `PageTex_Get` | Page texture i, or -1 when there is no such one |
| `PageTex_Add` | Decodes the picture name into the work buffer and files it as the next page texture (up to 0x80), kind 0 or 1 |
| `load_browser_static_graphics` | Loads the browser's own pictures: the pair every page needs (mode 1 or 2), or one of the two further sets |

### [png_and_bmp.c](png_and_bmp.c)

| Function | What it does |
|---|---|
| `pool_find_free_slot` | Finds a free cell of the image heap, which has 64; NULL when all are used |
| `pool_free` | Unlinks the image heap cell with the given id (the browser's BsMemFree, for this heap) |
| `zcalloc` | zlib's allocator for the image heap: the first gap between two cells of the list (in address order) that holds n bytes, rounded up to a multiple of 16 and ... |
| `_png_malloc` | n bytes from the image heap, cleared |
| `Png_ReadInto` | Reads n bytes of the file (fewer at its end) into dst; err -3 when nothing is left |
| `_png_read_chunk` | Reads n raw bytes of the file (fewer at its end), not a PNG chunk as Capcom's name says: s->ptr points at them; err -3 when nothing is left |
| `Png_FilterRow` | Undoes a row's filter (the row's first byte): 1 Sub, 2 Up, 3 Average, 4 Paeth; prev is the row above (zeros for the first row) |
| `_png_read_start_row` | Sets up the rows: the row buffer (32 bytes of room before it) and the previous row (zeros) |
| `_png_read_finish_row` | The next row: after the last one, zlib is reset |
| `Png_DecodeIdat` | Reads the next row of the picture into dst (libpng's png_read_row): IDAT data through zlib, then the row's filter undone |
| `Img_TexWidth` | A texture width for an image w wide (see Img_TexSize); 8-bit images not 32 or 64 high are at least 128 wide |
| `plPNGSetContextFromImage` | Checks a PNG's signature, sets up zlib, reads the chunks up to IDAT (IHDR, PLTE, tRNS) and describes the picture in img, its sizes rounded up for a texture ... |
| `Img_TexSize` | A texture size for n: n itself for 32 .. 512, else the next of them |
| `Png_ReadImage` | Reads the picture's rows into dst, a texture of img's size: 8-bit indices, or RGB with alpha 0x80 (0 for tRNS's colour); the rest of the texture is cleared |
| `load_png_texture` | Makes a texture of a PNG picture of size bytes: reads its chunks, unpacks its rows into the texture's memory and, for an 8-bit picture, uploads its palette; ... |
| `plBMPSetContextFromImage` | Describes a BMP (8-bit palette or 24-bit RGB) in img; 0 when it is neither |
| `bmp_pixel_data_offset` | The pixels of the BMP at p; NULL when it is not one |
| `copy_bmp_rows_bottom_up` | Copies a BMP's bottom-up pixels (24-bit BGR as RGB, or 8-bit indices) into img, rows padded to 4 bytes; zeros past the source's w by h |
| `upload_bmp_palette_to_clut` | Copies a BMP picture's palette into a free palette slot in video memory; returns the slot's handle, 0 when none is free |
| `Png_CreatePalette` | The palette of an 8-bit PNG as a palette handle: 256 colours in the GS's CLUT order, transparent where the tRNS chunk says so |
| `NetAutoLoad` | Loads the network settings from the memory card, a step a frame: checks the card in the port in unk79, loads the file and unpacks the settings; on an error it ... |

Made by `tools/signs.py`.
