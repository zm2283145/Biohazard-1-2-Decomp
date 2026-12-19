# Reading html

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **reading html**

**This folder:** Reading a page's HTML: the parser, the attributes of a tag, the characters written by name.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [clearing_and_stopping.c](clearing_and_stopping.c)

| Function | What it does |
|---|---|
| `BsParseInitialize` | Clears the parser's request and results |
| `BsParseCancel` | Stops the reading of the page |

### [entities_in_text.c](entities_in_text.c)

| Function | What it does |
|---|---|
| `check_special_character` | Replaces each entity in s by its character, in place |

### [parser.c](parser.c)

| Function | What it does |
|---|---|
| `Html_ReadQuotedText` | The next quoted item into dst (at most max characters, CR and LF dropped), moving the parse position past its closing quote; 0 when read, 1 at a tag, -1 at the ... |
| `lookup_keyword` | The value of the keyword at text (upper-cased, up to '>') in tbl (size bytes); 0 when none |
| `Html_GameStyle` | Reads a &lt;GAME-STYLE> list, "KEYWORD=ON" ... (enum GameStyleKeyword): what the page lets the player do (HtmlState.pageStyle, a PAGE_STYLE_\* bit per keyword), ... |
| `Html_ParseTag` | At a '&lt;' or '&' (or inside a tag), looks the upper-cased text up in the tag set: moves \*cur past the tag's name, sets the mode (or the comment flag) and calls ... |
| `Html_Comment` | Reads a comment of the page |
| `start_parse_pass` | Sets the parser and the layout up for a pass over the page (HTML_PASS_\*), with black text and blue links on white |
| `Html_ParseSome` | Runs the parser from cur until the page's end (returns 0) or until maxTags tags were handled (1); -1 on an error |
| `Html_Parse` | Lays out and draws the page in steps (gHtmlParseStep: 0 start, 1 the measuring pass, 2 the second pass, 3 the page's frame, 4 the drawing pass), at most ... |
| `restart_html_parse` | Sends Html_Parse back to its first step for the next page |

### [starting_and_running.c](starting_and_running.c)

| Function | What it does |
|---|---|
| `BsParseStart` | Starts reading a page's HTML, unless one is being read |
| `run_html_parser_slice` | Runs the HTML parser on the page being loaded for up to 0x40 ticks of EE timer 0, then reports the load's state: 0 or 1 while it goes on, 2 when done; NULL ... |

### [tag_attributes.c](tag_attributes.c)

| Function | What it does |
|---|---|
| `get_tag_in_parameter` | Reads the attribute value at \*cur into buf (size bytes), Shift-JIS pairs whole; leaves \*cur at the quote or delimiter that ends it |
| `get_tag_in_parameter2` | Reads the attribute value at \*cur into buf (size bytes) upper-cased, for keywords; leaves \*cur at the quote or delimiter that ends it |
| `get_tag_in_parameter3` | Reads the value of &lt;META CONTENT=...> into buf (size bytes): it ends at `"` or `;`; leaves \*cur at the quote or delimiter that ends it |
| `get_numeric_parameter5` | A colour: "#RRGGBB" or a colour name (gHtmlColorNames); -1 when unknown |
| `get_numeric_parameter2` | A number: the decimal digits of str (other characters are skipped) |
| `Html_ParseLength` | A length: "N" pixels, or "N%" of whole (of the page's 584 when whole is 0) |
| `Html_ParseFontSize` | &lt;FONT SIZE=...>: "+N" or "-N" counts from 3, held to 7 and to 1; a bare digit is taken as it is (0, 8 and 9 too); anything else keeps the current size |
| `Html_SkipSpaces` | Skips spaces and tabs at pos, but only while the line is still empty and no text flag (such as PRE) is set |
| `Html_LookupKeyword` | The value of a keyword: word upper-cased and looked up in table (size bytes of HtmlKeyword), or 0 |

Made by `tools/signs.py`.
