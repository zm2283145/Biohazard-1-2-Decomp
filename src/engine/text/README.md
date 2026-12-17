# Text

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **text**

**This folder:** Fonts and writing text on the screen.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [card_message_tables_f1.c](card_message_tables_f1.c)

**File 1 only.**

### [card_message_tables_f2.c](card_message_tables_f2.c)

**File 2 only.**

### [card_prompt_tables_f1.c](card_prompt_tables_f1.c)

**File 1 only.**

### [card_prompt_tables_f2.c](card_prompt_tables_f2.c)

**File 2 only.**

### [extra_char_tables_f1.c](extra_char_tables_f1.c)

**File 1 only.**

### [extra_char_tables_f2.c](extra_char_tables_f2.c)

**File 2 only.**

### [font.c](font.c)

| Function | What it does |
|---|---|
| `set_up_font_over_vram` | Sets the font up over the VRAM block D_003065E4 holds, 0 when there is none |
| `set_font_line_and_advance_size` | Text attributes of the list text currently goes to |
| `set_active_font_cursor_xy` | Sets the active font's text position |
| `set_active_font_draw_order_word78` | Sets the active font's draw depth |
| `set_active_font_shadow_suppression_word` | Sets the active font's shadow-suppression value |
| `set_active_font_control_word_a0` | Sets the active font's control word at offset 0xA0 |
| `set_active_font_palette_index_word` | Sets the active font's palette (CLUT) index |
| `set_active_font_packed_rgba` | Sets the active font's colour (packed RGBA) |
| `append_font_gs_mode_packet40bytes` | GS packet: TEXFLUSH and friends at the start of a list |
| `append_font_gs_state_packet` | The same as append_font_gs_mode_packet40bytes's packet, then the Z buffer register with writes masked |
| `append_font_palette_uploads` | Upload the palettes |
| `func_001B4030` | Sets the first text list up for font `mode` over `font`, with no glyph space of its own, and returns the font file's address |
| `func_001B4750` | Loads the eighth font file into its own 2.5 MB block and sets the second text list up over it |
| `load_font_and_start_text_list` |  |
| `register_unique_render_callback_up` | Per-frame callbacks |
| `unregister_render_callback` | Removes a per-frame callback |
| `admit_text_priority_span` | 1 if a line of size at y doesn't cross one above prio and a line is free |
| `reject_duplicate_message` | 0 if text is shown at y already |
| `create_queued_text_record` | Puts up a line of text (fade 0: at once, else fading in) if nothing above prio is in its way; its alpha, or NULL |
| `create_text_message_unless_suppressed` | Shows text (no fade), unless it is busy (is_overlay_loaded) online and func_006AC490 says the game shows it (prio &lt; 6) |
| `create_priority1_text_message_alpha` | Shows text at x, y for timer frames (prio 1, no fade) at alpha |
| `remove_messages_by_text_key` | Drops the text of every line in use that is timed and has a priority |
| `deactivate_queued_messages_by_text` | Takes away the lines showing text t |
| `clear_resident_text_queue_work_only` | Clears every line |
| `clear_ui_render_state_and_register` | Clears the 32 queued text lines and registers the callback that draws them |
| `func_001B2C70` | (empty: debug output, gone from the release) |
| `func_001B2C80` | Empty function |
| `select_font6_reset_text_workspace` | Selects font 6, then clears the queued text lines and registers their draw callback |
| `clear_text_queue_and_unregister` | The text is cleared and its drawing taken off the frame's jobs |
| `draw_queued_messages` | Each frame, when messages are switched on, draws every used line of the text queue at its position, size and colour |
| `advance_queued_text_lifetimes` | Once a frame: the lines' timers and fades |
| `read_tag` | Reads the tag that starts with `c` ("&lt;p >", "&lt;c >") into tag; s is the text after `c` |
| `measure_first_line_half_width` | Width of a line in half-width units (tags don't count) |
| `draw_tagged_text_runs` | Draw a string at (x, y); \n starts a new line at x |
| `remap_byte_to_extended_pair` | Half-width (ASCII, katakana) to the full-width Shift-JIS character (matched in the sf3 library, knjsub.c) |
| `remap_single_byte_font_code` | Maps a one-byte character to a font code: through the ASCII-to-Shift-JIS table for encoding 0, else through the extended pair table |
| `JisCell` | Glyph number of a character's JIS code: its cell within the row |
| `map_char_pair_to_glyph_index` | The character's glyph number in the font: row \* 94 + cell of its JIS code |
| `expand_glyph_pixels_for_frame` | The glyph's pixels, expanded into this frame's upload buffer when the font is packed |
| `expand_glyph_2bit_to_4bit` | Expands glyph g's 2-bit pixels to 4-bit ones at dst, turned a quarter when unk84 is set; returns the end |
| `append_font_texture_glyph_packet` | GS packet: upload the glyph and draw it as a sprite at the list's position |
| `draw_text_at_cursor` | Add a string's characters to the list (with a black shadow unless turned off) |
| `expand_glyph_pictures` | Expands the glyph pictures of s, one after another, into the buffer at p, and returns its new end |
| `add_text_without_shadow` | Draws s at the main list's pen without a shadow, if its buffer has room |
| `lookup_font_codepoint` | The glyph for a Unicode character: a 256-entry page table at the start of the font, then pages of 256 u16 glyph numbers (+1, 0 = none) |
| `glyph_in_draw_list` | Whether a glyph number is inside the draw list's glyph count |
| `classify_font_char_span` | Bytes in the character at s, \| 0x10 when the font has no glyph for it (0 at the end) |
| `func_001B5ED0` | Empty hooks (the first answers 1) |
| `func_001B5EE0` | Empty function |
| `func_001B5EF0` | Empty function |
| `func_001B5F00` | Empty function |
| `func_001B5F10` | Empty function |
| `func_001B5F20` | Empty function |
| `func_001B5F30` | Empty function |
| `set_font_glyph_sizes` | The text attributes again (a second set of setters, set_font_line_and_advance_size's family) |
| `set_active_font_cursor_xy_second_entry` | Sets the cursor position of the second font entry |
| `set_active_font_draw_order_second_entry` | Sets the draw order of the second font entry |
| `set_second_font_clut` | Sets the palette index of the second font entry |
| `set_second_font_color` | Sets the colour of the second font entry |
| `draw_default_font_text` | Draws s at the main list's pen: with a shadow when the list is drawn straight (unk0), else glyph by glyph while there is room |
| `draw_formatted_default_font_text` | printf through draw_default_font_text |
| `reset_default_font_state` | Starts the draw list again from its first buffer |
| `end_font_packet_segment` | Ends the packet at p with an end tag, queues n for the VIF1 channel, and gives where the next one goes |
| `append_debug_glyph_packets` | Prints a string at the cursor, wrapping at 640 and stopping below 448 |
| `append_atlas_glyph_sprite` | A glyph sprite of the 8x8 font sheet (16 per row) at pixels (x, y), w by h: colour, then the two corners' UV and XYZ. Returns the next packet slot |

Drafts that do not match the game yet: `append_gs_image_upload_dma_packet`, `func_001B3DB0`, `append_preexpanded_text_bitmap_glyphs_with_horizontal_or_vertical_layout_candidate`.

### [font_2.c](font_2.c)

| Function | What it does |
|---|---|
| `Font_SjisToJis` | Shift JIS to JIS X 0208: the first byte (0x81-0x9F, 0xE0-0xEF) gives the row pair, the trail byte (0x40-0x7E, 0x80-0x9E, 0x9F-0xFC) the column and the odd/even ... |

### [gallery_label_tables_f2.c](gallery_label_tables_f2.c)

**File 2 only.**

### [hdd_prompt_tables_f2.c](hdd_prompt_tables_f2.c)

**File 2 only.**

### [knjsub.c](knjsub.c)

| Function | What it does |
|---|---|
| `sjis2jis_nec` |  |
| `ascii2sjis_sce` |  |

### [knjsub_f2.c](knjsub_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ascii2sjis_sce` | Returns the Shift JIS code that Sony's font has for an ASCII or half-width katakana character |

### [knjsub_scan.c](knjsub_scan.c)

| Function | What it does |
|---|---|
| `utf82unicode` |  |

### [menu_prompt_tables_f1.c](menu_prompt_tables_f1.c)

**File 1 only.**

### [option_label_tables_f2.c](option_label_tables_f2.c)

**File 2 only.**

### [ranking_label_tables_f2.c](ranking_label_tables_f2.c)

**File 2 only.**

### [room_archive_label_tables_f1.c](room_archive_label_tables_f1.c)

**File 1 only.**

### [room_archive_label_tables_f2.c](room_archive_label_tables_f2.c)

**File 2 only.**

### [scenario_label_tables_f2.c](scenario_label_tables_f2.c)

**File 2 only.**

### [status_label_tables_f1.c](status_label_tables_f1.c)

**File 1 only.**

### [story_line_tables_f2.c](story_line_tables_f2.c)

**File 2 only.**

### [tagged_text.c](tagged_text.c)

| Function | What it does |
|---|---|
| `create_resource_message_lines` | Draws the lines of entry id of the message pack D_0030660C; returns its table of lines |
| `get_item_use_rejection_text_unchecked` | An entry of the two-entry table gPowerOffModes |
| `get_card_message_group` | Returns the group of message lines with the given id for the card screens |
| `get_hdd_status_msg_group` | Returns the status message lines with the given id, in the current language in File 2 |
| `draw_color_tagged_text` | Draws a line of tagged text at (x, y); with max > 0 only its first max characters |
| `draw_tagged_text_front` | The same in front of everything (z -2), for mode 4 |
| `copy_angle_tag_contents` | Text with &lt;tags> ("&lt;Cn>" sets colour n) |
| `copy_font_char_run` | Copies text up to the next tag (whole characters) and returns where it stopped |
| `apply_color_tag_palette` | Reads a colour tag (C followed by a digit 0 to 7) in a message and switches the font to that palette colour |
| `copy_three_digit_glyphs` | Writes n (0-999) as three full-width digits |
| `draw_message_line_list` | Draws the lines of a message at x, y, replacing "%a" with the number SAVE_KB (in the full-width digits of language 0) and cutting each line at "%r" |

### [tagged_text_f2.c](tagged_text_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_tagged_text_line` | Draws a line of tagged text ("&lt;Cn>" sets colour n) at (x, y); with max > 0 only its first max characters |

### [text.c](text.c)

| Function | What it does |
|---|---|
| `decode_ff_xor_message_string` | The event list's text is stored inverted: dst = each byte of src xor 0xFF, up to its end |
| `get_mode_and_difficulty_label` | Returns the label for game mode or difficulty number n, in the current language |
| `get_plain_yes_no_label_unchecked` | Returns the yes/no label n, in the current language; n is not range-checked |
| `get_default_character_name_unchecked` | Returns the default name of playable character n; n is not range-checked |
| `get_scenario_story_lines` | Returns the list of story text lines for scenario file number file |
| `get_results_heading_group` | Returns heading text number n of the results screen |
| `decode_event_list_text` | An item's name: entry `item` of file `file` in the event list, converted for the font |
| `decode_special_item_text` | Save description n's name (D_00306654 + n \* 0x108 + 4), converted into D_00308E30 |
| `get_alternate_character_name` | Returns the alternate name of character n, or NULL when n is out of range (90 names, 93 in File 2) |
| `get_interaction_prompt_string` | Returns the on-screen prompt for interaction id, in the current language |
| `get_inventory_action_help_text_unchecked` | Returns the help text of inventory action n; n is not range-checked |
| `get_default_char_name_table_2` | Returns entry n of the second table of default character names |
| `get_inventory_menu_label` | Returns the label of inventory menu entry n |
| `get_language_text` | Returns string n of the current language's text table at 0x21EB00 |
| `func_001C1740` | Returns string n of the current language's text table at 0x21EB40 |
| `func_001C17A0` | Returns string n of the current language's text table at 0x21EB80 |
| `func_001C17D0` | Returns string n of the current language's text table at 0x21EBA0 |
| `func_001C1A40` | Returns string n of the current language's text table at 0x21EC00 |
| `func_001C1A70` | Returns string n of the current language's text table at 0x21ED00 |
| `func_001C1AA0` | Returns string n of the current language's text table at 0x21ED20 |
| `func_001C1EC0` | Returns string n of the current language's text table at 0x21F020 |
| `func_001C1EF0` | Returns string n of the current language's text table at 0x21F040 |
| `func_001C1F40` | Returns string n of the current language's text table at 0x21F080 |
| `func_001C1850` | The same, for the 93 numbered entries; NULL for a number outside them |

Drafts that do not match the game yet: `func_001C18D0`.

### [textwidth_f2.c](textwidth_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `measure_text_width` | Width of s: its length unless the font is UTF-8; then 2 for a control character, 1 for ASCII (when the font doesn't map all of Unicode), else 1 for a glyph the ... |

Made by `tools/signs.py`.
