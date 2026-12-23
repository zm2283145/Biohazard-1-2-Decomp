# Pictures

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **pictures**

**This folder:** Unpacking a page's PNG and BMP pictures and making textures of them.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [asking_for_page_images.c](asking_for_page_images.c)

| Function | What it does |
|---|---|
| `request_page_images` | Asks for the page's images, PAGE_IMG_MAX at most; the others fail, and an image without an address counts as loaded |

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
| `_png_read_chunk` | Reads n bytes of the file (fewer at its end): s->ptr points at them; err -3 when nothing is left |
| `Png_FilterRow` | Undoes a row's filter (the row's first byte): 1 Sub, 2 Up, 3 Average, 4 Paeth; prev is the row above (zeros for the first row) |
| `_png_read_start_row` | Sets up the rows: the row buffer (32 bytes of room before it) and the previous row (zeros) |
| `_png_read_finish_row` | The next row: after the last one, zlib is reset |
| `Img_TexWidth` | A texture width for an image w wide (see Img_TexSize); 8-bit images not 32 or 64 high are at least 128 wide |
| `Img_TexSize` | A texture size for n: n itself for 32 .. 512, else the next of them |
| `plBMPSetContextFromImage` | Describes a BMP (8-bit palette or 24-bit RGB) in img; 0 when it is neither |
| `bmp_pixel_data_offset` | The pixels of the BMP at p; NULL when it is not one |
| `copy_bmp_rows_bottom_up` | Copies a BMP's bottom-up pixels (24-bit BGR as RGB, or 8-bit indices) into img, rows padded to 4 bytes; zeros past the source's w by h |
| `upload_bmp_palette_to_clut` | Copies a BMP picture's palette into a free palette slot in video memory; returns the slot's handle, 0 when none is free |
| `upload_png_palette_with_clut_swizzle_and_binary_transparency` | As upload_bmp_palette_to_clut, for the PNG being read: each colour opaque unless the transparency chunk gives it an alpha other than 0xFF (then fully clear); File 1 only |

Made by `tools/signs.py`.
