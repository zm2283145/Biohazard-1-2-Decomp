# Text

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **text**

**This folder:** Fonts and writing text on the screen.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [card_message_groups_f1.c](card_message_groups_f1.c)

**File 1 only.**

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
| `set_font_square_size` | Sets the width of the characters, their height and the step to the next line to size, on the list that text goes to now |
| `set_active_font_cursor_xy` | Sets the active font's text position |
| `set_active_font_draw_order` | Sets the active font's draw depth |
| `set_active_font_no_shadow` | Sets whether the active font draws without its black shadow (0 draws the shadow) |
| `set_active_font_render_flag` | Sets the flag that switches render state 0x6C on when the main list is sent |
| `set_active_font_palette_index` | Sets the active font's palette (CLUT) index |
| `set_active_font_packed_rgba` | Sets the active font's colour (packed RGBA) |
| `append_gs_image_upload_dma_packet` |  |
| `append_font_blend_and_clamp_packet` | GS packet at the start of a list: sets the blend mode (register 0x42) and clamps texture coordinates to the glyph size (register 0x08) |
| `append_font_gs_state_packet` | The same as append_font_blend_and_clamp_packet's packet, then the Z buffer register with writes masked |
| `append_font_palette_uploads` | Upload the palettes |
| `set_up_picture_font_list` | Sets the second draw list up for font mode over the font file at font, with no glyph buffers of its own, and returns the font file's address |
| `set_up_main_list_in_own_memory` |  |
| `load_eighth_font_into_own_block` | Loads the eighth font file into its own 2.5 MB block and sets the main draw list up over it |
| `load_font_and_start_text_list` | Loads font file mode (its top bit set means the file is already loaded), sets the main draw list up over it and starts the text |
| `register_unique_render_callback_up` | Adds a function to the per-frame draw callbacks (at most 8) unless it is already there |
| `unregister_render_callback` | Removes a per-frame callback |
| `admit_text_priority_span` | Tells whether a line of size at y can be added: no when a line of a smaller priority number overlaps it on the screen or all 32 lines are in use |
| `is_message_new` | Returns 0 when a line with the same text is already shown at y, else 1 |
| `create_queued_text_record` | Puts up a line of text (fade 0: at once, else fading in) if nothing above prio is in its way; its alpha, or NULL |
| `create_text_message_unless_suppressed` | Shows a line of text with no fade, except that a line of priority below 6 is dropped while the game shows the text itself (an overlay is loaded and the game's ... |
| `create_priority1_text_message_alpha` | Shows text at x, y for timer frames (prio 1, no fade) at alpha |
| `clear_timed_messages` | Drops the text of every line in use that is timed and has a priority |
| `deactivate_queued_messages_by_text` | Takes away the lines showing text t |
| `clear_message_queue` | Clears every line |
| `start_message_queue` | Clears the 32 queued text lines and registers the callback that draws them |
| `func_001B2C70` | Does nothing |
| `func_001B2C80` | Does nothing |
| `select_font6_reset_text_workspace` | Selects font 6, then clears the queued text lines and registers their draw callback |
| `clear_text_queue_and_unregister` | The text is cleared and its drawing taken off the frame's jobs |
| `draw_queued_messages` | Each frame, when messages are switched on, draws every used line of the text queue at its position, size and colour |
| `advance_queued_text_lifetimes` | Once a frame: counts down each line's timer, fades lines in and out, and removes finished ones |
| `read_tag` | Reads the tag that starts with `c` ("&lt;p >", "&lt;c >") into tag; s is the text after `c` |
| `measure_first_line_half_width` | Width of a line in half-width units (tags don't count) |
| `draw_tagged_text_runs` | Draw a string at (x, y); \n starts a new line at x |
| `remap_byte_to_extended_pair` | Gives the font code of a half-width character for fonts that are not Shift JIS: shifts the code into the font's range, with 0xA5 special |
| `remap_single_byte_font_code` | Maps a one-byte character to a font code: Sony's ASCII-to-Shift-JIS table for encoding 0, else remap_byte_to_extended_pair |
| `JisCell` | Glyph number of a character's JIS code: its cell within the row |
| `map_char_pair_to_glyph_index` | The character's glyph number in the font: row \* 94 + cell of its JIS code |
| `expand_glyph_pixels_for_frame` | The glyph's pixels, expanded into this frame's upload buffer when the font is packed |
| `expand_glyph_2bit_to_4bit` | Expands glyph g's 2-bit pixels to 4-bit ones at dst, turned a quarter when the list's turned member is set; returns the end |
| `append_font_texture_glyph_packet` | GS packet: upload the glyph and draw it as a sprite at the list's position |
| `draw_text_at_cursor` | Adds a string's characters to the main list, each with a black shadow unless the list's noShadow is set, the online mode is 3 or a disabled-feature query for ... |
| `expand_glyph_pictures` | Expands the glyph pictures of s, one after another, into the buffer at p, and returns its new end |
| `draw_text_immediately` | Draws s at the main list's pen without a shadow, as its own packet chain that is queued at once (the send-now mode), if the buffer has room |
| `lookup_font_codepoint` | The glyph for a Unicode character: a 256-entry page table at the start of the font, then pages of 256 u16 glyph numbers (+1, 0 = none) |
| `is_glyph_in_range` | Tells whether a glyph number is below the draw list's glyph count |
| `classify_font_char_span` | Returns the number of bytes in the character at s (0 at the end), plus 0x10 when it takes two cells: every two- byte Shift JIS character, a control character, ... |
| `func_001B5ED0` | Always answers 1 (the lobby code tests it) |
| `func_001B5EE0` | Does nothing |
| `func_001B5EF0` | Does nothing |
| `func_001B5F00` | Does nothing |
| `func_001B5F10` | Does nothing |
| `func_001B5F20` | Does nothing |
| `func_001B5F30` | Does nothing |
| `set_font_glyph_sizes` | Sets the width of the characters and their height separately, on the list that text goes to now |
| `set_active_font_cursor_xy_second_entry` | Same as set_active_font_cursor_xy; the lobby code calls this copy |
| `set_active_font_draw_order_second_entry` | Same as set_active_font_draw_order; the lobby code calls this copy |
| `set_second_font_clut` | Same as set_active_font_palette_index; the lobby code calls this copy |
| `set_second_font_color` | Same as set_active_font_packed_rgba; the lobby code calls this copy |
| `draw_text_no_shadow` | Draws s at the main list's pen without a shadow |
| `draw_formatted_default_font_text` | printf through draw_text_no_shadow |
| `begin_immediate_text_list` | Puts the main list into send-now mode: starts again from its first buffer with all of its packet space free |
| `end_font_packet_segment` | Ends the packet at p with an end tag, queues n for the VIF1 channel, and gives where the next one goes |
| `draw_expanded_glyphs_with_shadow` | Draws s from glyph pictures already expanded one after another in buf: each glyph twice, first as a shadow (offset 2,2, one layer back, colour reduced to its ... |
| `draw_debug_text` | Prints a string at the cursor, wrapping at 640 and stopping below 448 |
| `append_atlas_glyph_sprite` | A glyph sprite of the 8x8 font sheet (16 per row) at pixels (x, y), w by h: colour, then the two corners' UV and XYZ. Returns the next packet slot |

### [gallery_label_tables_f2.c](gallery_label_tables_f2.c)

**File 2 only.**

### [hdd_prompt_tables_f2.c](hdd_prompt_tables_f2.c)

**File 2 only.**

### [knjsub.c](knjsub.c)

| Function | What it does |
|---|---|
| `sjis2jis_nec` | Converts a Shift JIS code to a JIS X 0208 code in the NEC arrangement |
| `ascii2sjis_sce` | Returns the Shift JIS code that Sony's font has for an ASCII or half-width katakana character |

### [language_tables_f2.c](language_tables_f2.c)

**File 2 only.**

### [menu_labels_f1.c](menu_labels_f1.c)

**File 1 only.**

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

### [sjis_to_jis.c](sjis_to_jis.c)

| Function | What it does |
|---|---|
| `Font_SjisToJis` | Converts a Shift JIS code (the first byte gives the row pair, the second the column) to a JIS X 0208 code |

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
| `get_default_character_name_unchecked` | Returns the default name of playable character n, in the current language; n is not range-checked |
| `get_scenario_description_lines` | Returns the list of description lines of scenario file number file, which the title screen shows |
| `get_results_heading_group` | Returns heading group n of the results screen (a list of strings), in the current language |
| `decode_event_list_text` | Returns the name of entry item of file file in the event list, converted for the font; NULL when the list is not loaded |
| `decode_description_name` | Returns the name of description number n, read from the description list file and converted for the font; NULL when that file is not loaded |
| `get_alternate_character_name` | Returns the alternate name of character n, or NULL when n is out of range (90 names, 93 in File 2) |
| `get_interaction_prompt_string` | Returns the on-screen prompt for interaction id, in the current language |
| `get_inventory_action_help_text_unchecked` | Returns the help text of inventory action n; n is not range-checked |
| `get_scenario_name` | Returns the name of scenario n (the scenario names the lobby and the results screen show) |
| `get_inventory_menu_label` | Returns the label of inventory menu entry n, in the current language |
| `get_language_text` | Returns string n of the current language's text table at 0x21EB00 |
| `func_001C17A0` | Returns string n of the current language's text table at 0x21EB80 |
| `func_001C1A40` | Returns string n of the current language's text table at 0x21EC00 |
| `func_001C1AA0` | Returns string n of the current language's text table at 0x21ED20 |
| `func_001C1EC0` | Returns string n of the current language's text table at 0x21F020 |
| `func_001C1EF0` | Returns string n of the current language's text table at 0x21F040 |
| `func_001C1F40` | Returns string n of the current language's text table at 0x21F080 |
| `func_001C1850` | The same, for the 93 numbered entries; NULL for a number outside them |
| `func_001C18D0` |  |

### [textwidth_f2.c](textwidth_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `measure_text_width` | Returns how many cells wide s is: its length unless the font is UTF-8; then 2 for a control character, 1 for ASCII (when the font does not map all of Unicode), ... |

### [utf8_to_unicode.c](utf8_to_unicode.c)

| Function | What it does |
|---|---|
| `utf82unicode` | Reads one UTF-8 character (one to three bytes) from the text, moves the pointer past it and returns its code, or -1 when the bytes are not valid |

Made by `tools/signs.py`.
