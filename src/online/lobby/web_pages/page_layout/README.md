# Page layout

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **page layout**

**This folder:** Laying out the page: lines of text, inputs, tables and their cells, the page's size.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cell_contents.c](cell_contents.c)

| Function | What it does |
|---|---|
| `Layout_CellChainEnd` | The first cell of a ROWSPAN chain (followed up its spanPrev links); its index |
| `Layout_RowSpanCell` | A cell of a row that a cell above spans into (ROWSPAN): it takes that cell's place, width and span, and is closed at once |
| `Layout_CellColSpan` | After a cell with COLSPAN: the cells it covers (each continues it) |
| `Layout_BeforeOpen` | Before &lt;TABLE>, &lt;TR>, &lt;TH> or &lt;TD> (kind, HTML_CELL_\*): closes what the new one cannot be inside, and opens a missing &lt;TABLE> or &lt;TR>. File 1 JP/US + File 2 ... |
| `Layout_BeforeClose` | Before &lt;/TABLE>, &lt;/TR>, &lt;/TH> or &lt;/TD> (kind, HTML_CELL_\*): closes what is open inside it, and opens a missing &lt;TR> or &lt;TD> (an empty table or row) |
| `Html_CloseTables` | Closes every open table, row and cell |
| `Layout_DrawCellBox` | Draws a cell's box and background (from the background stack) |
| `Layout_CellSkipSpaces` | Skips spaces at text in a cell, but only while the cell's line is still empty and the cell is not PRE. File 1 JP/US + File 2 only |
| `Layout_CellRule` | Layout_Rule in a cell: an &lt;HR> (measuring: widens the cell) |
| `Layout_CellWrapBefore` | Layout_WrapBefore in a cell: wraps before a thing of width w unless it fits (or NOWRAP); moves \*xPtr, \*yPtr to where it goes (measuring: widens the cell) |
| `Layout_CellSelectEnd` | Layout_SelectEnd in a cell: &lt;/SELECT>'s box (measuring: widens the cell) |
| `Layout_CellImage` | Layout_Image in a cell: an &lt;IMG> laid out (measuring: widens the cell) and drawn |
| `Layout_CellPlaceRun` | Layout_PlaceRun in a cell: lays out the run of text at the cell pen |
| `Layout_CellBreakLine` | Layout_BreakLine in a cell |
| `Layout_CellText` | Lays out text in a cell (Layout_Text's cell version, from the cell's pen and wrapping at the cell's width); measuring a table, only the cell's least and widest ... |

### [cell_widths.c](cell_widths.c)

| Function | What it does |
|---|---|
| `Layout_CellAbove` | The cell of the row above in the same column that spans down into this row (ROWSPAN >= 2), or NULL. File 1 JP/US + File 2 only |
| `Layout_MergeColumns` | Merges a row's column edges into the table's (both n long): a fixed (WIDTH) edge wins, and the columns after a moved edge move with it |
| `Layout_MeasureColumns` | From a table's first row, on the pass given by measure: works out the column widths from what is in the cells, sets each cell's place and width, and returns ... |
| `Layout_CellInput` | Places a form field w wide in the current table cell: while the page is measured, adds the field's box to the cell's widest and narrowest widths; after that, ... |
| `Layout_SpreadColumns` | MH2's Layout_SpreadColumns: gives a table's spare width to its columns by their widest and narrowest content |

### [centring_and_page_height.c](centring_and_page_height.c)

| Function | What it does |
|---|---|
| `set_MAX_Y_SIZE` | On the drawing pass, lowers the page's bottom to the pen's when that is further down |
| `get_center_data` | The x offset that centres the line while &lt;CENTER> or a centred &lt;DIV> is open, else 0 |

### [inputs_and_lists.c](inputs_and_lists.c)

| Function | What it does |
|---|---|
| `Layout_PenNewLine` | Moves the pen to the start of the next line |
| `Html_MapKeyCode` | The key code (1-4 or 17) an access key gives a link, an input or a map area (the key a page comment set, HtmlState.accessKey), which it clears |
| `Layout_Input` | Lays out and draws an &lt;INPUT> of w characters (w pixels for an image) at x, y; the pen moves past it |
| `Layout_InputEnd` | &lt;INPUT ...>'s ">": the control's width (characters, or pixels for an image) and its layout |
| `Layout_SelectEnd` | &lt;/SELECT>: the list's box (8 pixels a character of the longest option, plus 24) is laid out and drawn |

### [line_of_text.c](line_of_text.c)

| Function | What it does |
|---|---|
| `DispFontSize` | The widths of a full and a half-width character at the current font size, bold or not |
| `next_line` | Goes to the next line; the page stays on the last of its 1000 |
| `next_line_at` | The same, moving \*linePtr with it |
| `wrap_to_next_line` | Wraps to the next line and returns the x it starts at; the second pass keeps the finished line's width, its left edge plus x |
| `wrap_before_item` | Before something w dots wide at (\*xPtr, \*yPtr): in a table, the cell's own version decides; on the drawing pass, moves \*xPtr by the line's left edge and ... |
| `break_text_line` | Breaks the line of text on the page: lays out the buffer and goes to the next line |
| `add_two_byte_char` | Adds the two-byte character at \*src to the line; leaves \*src at its second byte |
| `add_nbsp_char` | Adds a space for &nbsp; to the line and moves the pen by a half-width character |
| `add_one_byte_char` | Adds the one-byte character at \*src to the line, a tab as a space |
| `place_line_text` | Places the text collected for the line, if there is any, and starts the next run where it ends |
| `tagoutprintf3` | Lays out the waiting text; what follows goes on from its end |
| `tagoutprintf4` | Lays out the waiting text and ends the line |
| `tagoutprintf6` | Lays out the waiting text and ends the line unless it is empty |
| `wrap_to_next_line_in_cell` | As wrap_to_next_line, with the pen and the indent of the table cell |
| `place_line_text_in_cell` | As place_line_text, with the pen of the table cell |
| `tagoutprintf_cr_t` | Ends the line in a table cell; an empty one is as high as a character |
| `Layout_TextInCell` | tagoutprintf3 in a table cell: also keeps the height of the cell's text |
| `tagoutprintf4_t` | tagoutprintf4 in a table cell |
| `Layout_TextAndEndNonemptyCellLine` | tagoutprintf6 in a table cell |

### [page_size.c](page_size.c)

| Function | What it does |
|---|---|
| `grow_page_size_to_u16` | Grows the page to reach x, y |
| `grow_page_size` | Grows the page to reach x, y, and works out the scroll bars' scale; a page larger than the view gets the bar of that direction |
| `Page_IsDataPage` | True for a page whose &lt;CSV> block holds the lobby's data, which draws no form fields |
| `Page_SetMargins` | Sets the page's margins: wide ones at the top and bottom for a page with a front label, else by its style flags |

### [tables_rows_and_cells.c](tables_rows_and_cells.c)

| Function | What it does |
|---|---|
| `set_align_data` | Sets the x offset of the cell's current line: centred for ALIGN=CENTER, inside &lt;CENTER> and in a &lt;TH>, at the right for ALIGN=RIGHT, else 0 |
| `Layout_OpenCell` | Opens a table, row or cell of the kind (1 &lt;TABLE>, 2 &lt;TR>, 3 &lt;TH>, 4 &lt;TD>): the next of cells[], pushed on the cell stack and (measuring) linked as its ... |
| `Layout_TableFromAttrs` | A table takes &lt;TABLE>'s attributes (measuring) |
| `Layout_TableOrigin` | A table's origin: on the page at the pen (centred in &lt;CENTER>), or in its cell, aligned by the cell's ALIGN and VALIGN. File 1 JP/US + File 2 only |
| `start_row_layout` | While measuring, gives a new row its number and its table's settings, &lt;TR>'s attributes and the table's width less its border and spacing |
| `Layout_RowOrigin` | A row's origin: its table's origin and the rows so far |
| `start_cell_layout` | Gives a new cell the next column of its row; while measuring, also the row's settings, with &lt;TD>'s own ALIGN and VALIGN first |
| `Layout_CellSize` | A cell's size from &lt;TD WIDTH HEIGHT COLSPAN ROWSPAN> (measuring), or at least its row's height |
| `Layout_CellOrigin` | A cell's origin in its row |
| `position_cell_pen` | Puts the cell pen at the cell's top left corner, with the cell's width to wrap at; on the drawing pass also works out the cell's VALIGN and ALIGN. File 1 JP/US ... |
| `find_rowspan_cell_above` | The cell that this cell continues, or NULL: while measuring, the cell in the same column of the row above if its ROWSPAN reaches here; later the one spanPrev ... |
| `open_cells_spanned_from_above` | Opens a cell in the row for each cell above that spans into it, from above on |
| `continue_rowspan_cells` | After the current cell opens: while a cell above spans into its place, makes it that cell's continuation and opens the next one |

### [text_and_images.c](text_and_images.c)

| Function | What it does |
|---|---|
| `Layout_DrawRun` | Draws the pending run of text (gHtml->line) at (x, y) on its line, by what it is (HtmlState.link): plain, struck or underlined text, or a link with its target |
| `Layout_Anchor` | &lt;A NAME=...>: an anchor at the pen's position |
| `Layout_PlaceRun` | Lays out the current run of text (line[]) at the pen |
| `Layout_Rule` | &lt;HR>: a rule of hrSize x hrWidth (the page's width when not given), centred when asked, on a line of its own |
| `Layout_DrawImage` | Draws an &lt;IMG> at x, y on a line (in a link: an image map area); an image with USEMAP places its map |
| `Layout_MapArea` | On the drawing pass, draws an &lt;AREA> of the image map named by &lt;MAP> (HtmlState.mapName) as a link over the image that uses it, with its access key |
| `Layout_Image` | &lt;IMG>'s ">": the image is laid out (a new line when it doesn't fit) and drawn |
| `Layout_Text` | Lays out text (spaces collapsed unless in &lt;PRE>) into runs, breaking lines at the page's width; -1 when there is nothing to lay out |
| `Layout_EndLine` | Ends a line: its width (measuring), the pen to the next line |
| `Html_ClearFontAttrs` | Clears &lt;FONT>'s attributes |
| `Html_PushFont` | Pushes a font (&lt;FONT>, &lt;Hn>, &lt;SMALL>, &lt;BIG>): the colour and size read, or the current ones |
| `Html_PopFont` | Pops a font (&lt;/FONT>, &lt;/Hn>, &lt;/SMALL>, &lt;/BIG>) |

### [text_before_a_tag.c](text_before_a_tag.c)

| Function | What it does |
|---|---|
| `tagoutprintf2` | Hands the text the tag parser has buffered (text, gHtml->textLen bytes) on to tagoutprintf3 to be laid out, as the parser reaches a tag |

Made by `tools/signs.py`.
