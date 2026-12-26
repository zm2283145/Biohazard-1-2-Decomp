# Html tags

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **html tags**

**This folder:** What each HTML tag does, one file per kind of tag.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [area_coordinates.c](area_coordinates.c)

| Function | What it does |
|---|---|
| `read_area_coords_attribute` | Reads the tag's value, four decimal numbers separated by commas (such as "10,20,110,60"), into the parser's four area numbers, storing each as its digits come ... |

### [attribute_readers_f1.c](attribute_readers_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `read_image_alt_attribute` | &lt;IMG ALT=...>: keeps the image's alternative text, with its entities turned into characters |
| `tagAct_714` | &lt;AREA ALT=...>: keeps the area's alternative text |
| `tagAct_191` | &lt;FONT COLOR=...>: keeps the font colour as text |

### [character_entities_f1.c](character_entities_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `add_less_than_entity` | &lt; File 1 JP/US only |
| `add_greater_than_entity` | &gt; File 1 JP/US only |
| `add_quote_entity` | &quot; File 1 JP/US only |
| `add_ampersand_entity` | &amp; File 1 JP/US only |
| `add_nbsp_entity` | &nbsp; File 1 JP/US only |

### [character_entities_f2.c](character_entities_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `add_less_than_entity` | &lt; |
| `add_greater_than_entity` | &gt; |
| `add_quote_entity` | &quot; |
| `add_ampersand_entity` | &amp; |
| `add_nbsp_entity` | &nbsp; |
| `add_apostrophe_entity` | &#039; |

### [document_tags.c](document_tags.c)

| Function | What it does |
|---|---|
| `tagAct_000` | &lt;!--, &lt;HTML ...>, &lt;MAP ...> and ends that do nothing |
| `start_html_tag` | &lt;HTML>, and the ">" of &lt;HTML ...>: starts the page at the top left with black text and blue links |
| `tagAct_040` | &lt;/HTML>, &lt;/BODY>: puts out the text left |
| `discard_text_read` | &lt;HEAD>, &lt;/HEAD>, &lt;TITLE>, &lt;BASE>, &lt;BODY ...>, and the ends of &lt;SCRIPT>, &lt;STYLE>, &lt;DIV ...> and &lt;OPTION ...>: drops the text read so far |
| `tagAct_210` | &lt;/TITLE> File 1 JP/US + File 2 only |
| `read_base_href_attribute` | &lt;BASE HREF=...>: on the drawing pass outside a frame, the address the page's links start from |
| `tagAct_125` | &lt;BODY>: drops the text read so far and applies the default colours |
| `tagAct_120` | &lt;BODY ...>'s ">": applies the attributes read |
| `read_meta_content_attribute` | &lt;META CONTENT=...> of a refresh: the seconds to wait |
| `tagAct_304` | &lt;META URL=...> of a refresh File 1 JP/US + File 2 only |
| `finish_meta_tag` | &lt;META ...>'s ">": asks for a refresh outside a frame, on the drawing pass, or on any pass when it waits 0 seconds |
| `apply_body_settings` | Sets the page's font size and the colours &lt;BODY> gave; on the drawing pass outside a frame, also the page's background |
| `tagAct_121` | &lt;BODY BGCOLOR=...>: keeps the page's background colour as text for the colours applied at the tag's end |
| `tagAct_122` | &lt;BODY BACKGROUND=...>: keeps the name of the page's background picture |
| `tagAct_123` | &lt;BODY TEXT=...>: keeps the colour of the page's text as text |
| `tagAct_124` | &lt;BODY LINK=...>: keeps the colour of the page's links as text |
| `tagAct_300` | &lt;META ...>: clears the refresh settings before its attributes are read |
| `read_meta_http_equiv_attribute` | &lt;META HTTP-EQUIV=...>: marks the tag as a page refresh when the value starts with REFRESH. File 1 JP/US + File 2 only |

### [end_of_a_link.c](end_of_a_link.c)

| Function | What it does |
|---|---|
| `tagAct_170` | &lt;A ...>'s ">" File 1 JP/US only |
| `end_link_tag` | &lt;/A>: lays out the link's text without its trailing spaces and ends the link |

### [form_tags.c](form_tags.c)

| Function | What it does |
|---|---|
| `end_form_tag` | &lt;/FORM>: as &lt;DL>, but in a table only when the innermost part open is a cell |
| `finish_form_tag` | &lt;FORM ...>'s ">": on the drawing pass outside a frame, starts the form |
| `tagAct_034` | &lt;INPUT ...>: ends the text before it and clears the attributes |
| `tagAct_144` | &lt;INPUT SIZE=...>: 16 characters when it is 0 |
| `Option_tag_close_check` | Ends the &lt;OPTION> that is open, if any: its text becomes an entry of the list |
| `start_option_tag` | &lt;OPTION>: ends the one before it and opens one without a value |
| `start_option_with_attributes_tag` | &lt;OPTION ...>: ends the one before it, opens one and clears the attributes |
| `Html_AttrOptionSelected` | &lt;OPTION SELECTED> File 1 JP/US + File 2 only |
| `tagAct_202` | &lt;/OPTION>: its text becomes an entry of the list |
| `tagAct_203` | &lt;SELECT>: ends the text before it and starts a list without a name |
| `tagAct_037` | &lt;SELECT ...>: ends the text before it and clears the attributes |
| `tagAct_200` | Opens the drop-down list |
| `tagAct_201` | &lt;/SELECT>: ends the last option and the list |
| `reset_input_record` | Clears &lt;INPUT>'s attributes: 256 characters at the most, 30 by 30 dots |
| `tagAct_133` | &lt;FORM ...>: ends the text before the form and clears the form's attributes |
| `tagAct_130` | &lt;FORM ACTION=...>: keeps the address the form is sent to |
| `read_form_method_attribute` | &lt;FORM METHOD=...>: makes the form post its fields when the value starts with POST. File 1 JP/US + File 2 only |
| `tagAct_141` | &lt;INPUT TYPE=...>: looks the type up in the table of input kinds (text, password, button, radio and so on) |
| `tagAct_142` | &lt;INPUT NAME=...>: keeps the name of the input field |
| `tagAct_1401` | &lt;INPUT SRC=...>: keeps the name of an image button's picture |
| `tagAct_1402` | &lt;INPUT WIDTH=...>: keeps the width of an image button |
| `tagAct_1403` | &lt;INPUT HEIGHT=...>: keeps the height of an image button |
| `tagAct_160` | &lt;OPTION VALUE=...>: keeps the value of the list entry |
| `tagAct_150` | &lt;SELECT NAME=...>: keeps the name of the drop-down list |
| `read_input_value_attribute` | &lt;INPUT VALUE=...>: keeps the field's value, with its entities turned into characters |
| `read_input_alt_attribute` | &lt;INPUT ALT=...>: keeps an image button's alternative text, with its entities turned into characters |

### [input_checked_f1.c](input_checked_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `read_input_checked_attribute` | &lt;INPUT CHECKED> File 1 JP/US only |
| `tagAct_140` | &lt;INPUT ...>'s ">" File 1 JP/US only |

### [input_checked_f2.c](input_checked_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `read_input_checked_attribute` | &lt;INPUT CHECKED> |

### [line_and_paragraph_tags.c](line_and_paragraph_tags.c)

| Function | What it does |
|---|---|
| `tagAct_047` | &lt;BR>: ends the line |
| `start_center_tag` | &lt;CENTER>: lays out the text so far and centres what follows, in the table cell or on the page |
| `tagAct_044` | &lt;/CENTER>: lays out the text so far and takes one &lt;CENTER> back |
| `start_definition_list_tag` | &lt;DL>: ends the text before it, with an empty line unless the line above is one |
| `start_paragraph_tag` | &lt;P>: as &lt;DL>, unless a paragraph is open; opens one |
| `end_paragraph_tag` | &lt;/P>: closes the paragraph, then as &lt;DL>. File 1 JP/US + File 2 only |
| `end_definition_list_tag` | &lt;/DL>: ends the text before it and the indent of &lt;DD>. File 1 JP/US + File 2 only |
| `start_definition_tag` | &lt;DD>: ends the text before it and indents what follows by 60 dots |
| `start_term_tag` | &lt;DT>: ends the indent of &lt;DD> and the text before it |
| `start_rule_tag` | &lt;HR>: a rule 4 dots thick across the page |
| `start_rule_with_attributes_tag` | &lt;HR ...>: the same thickness and width until its attributes say otherwise |
| `finish_rule_tag` | &lt;HR ...>'s ">": draws the rule, centred when a WIDTH was given |
| `read_rule_size_attribute` | &lt;HR SIZE=...>: 4 dots at the least |
| `tagAct_182` | &lt;HR WIDTH=...>: 2 dots at the least |
| `Html_TagPre` | &lt;PRE> File 1 JP/US + File 2 only |
| `Html_TagEndPre` | &lt;/PRE> File 1 JP/US + File 2 only |
| `tagAct_604` | &lt;DIV>: one deeper, with no ALIGN yet; the text so far is laid out |
| `Html_AttrDivAlign` | &lt;DIV ALIGN=...> File 1 JP/US + File 2 only |
| `Html_TagEndDiv` | &lt;/DIV> File 1 JP/US + File 2 only |
| `lay_out_text_for_tag` | &lt;/DT>, &lt;/DD>, &lt;SCRIPT> and &lt;STYLE>: lays out the text read so far, without ending the line |

### [link_and_image_tags.c](link_and_image_tags.c)

| Function | What it does |
|---|---|
| `start_image_tag` | &lt;IMG>: laid out at once File 1 JP/US + File 2 only |
| `tagAct_103` | &lt;IMG ...>'s ">": the image is laid out File 1 JP/US + File 2 only |
| `tagAct_700` | &lt;MAP NAME=...> File 1 JP/US + File 2 only |
| `tagAct_701` | &lt;/MAP>: clears the name |
| `Html_TagAreaEnd` | &lt;AREA ...>'s ">": a rectangle is added to the map |
| `tagAct_031` | &lt;A ...>: puts out the text before the link |
| `read_link_href_attribute` | &lt;A HREF=...>: a place in this page when it starts with "#", else another page |
| `tagAct_172` | &lt;A NAME=...>: marks a place in the page that links can go to |
| `reset_image_record` | Clears &lt;IMG>'s attributes: 30 by 30 dots until WIDTH and HEIGHT say otherwise |
| `start_image_with_attributes_tag` | &lt;IMG ...>: ends the text before the image and clears the image's attributes |
| `tagAct_100` | &lt;IMG SRC=...>: keeps the name of the image |
| `tagAct_101` | &lt;IMG WIDTH=...>: keeps the width the image is drawn at |
| `tagAct_102` | &lt;IMG HEIGHT=...>: keeps the height the image is drawn at |
| `tagAct_106` | &lt;IMG USEMAP=...>: keeps the name of the image map the image uses |
| `tagAct_710` | &lt;AREA ...>: clears the area's attributes before they are read |
| `tagAct_711` | &lt;AREA SHAPE=...>: keeps the shape of the clickable area |
| `tagAct_713` | &lt;AREA HREF=...>: keeps the address the area leads to |

### [table_tags.c](table_tags.c)

| Function | What it does |
|---|---|
| `start_table_with_attributes_tag` | &lt;TABLE ...> File 1 JP/US + File 2 only |
| `start_table_tag` | &lt;TABLE> File 1 JP/US + File 2 only |
| `finish_table_tag` | &lt;TABLE ...>'s ">": sets the new table up from the attributes read and places it |
| `read_table_border_attribute` | &lt;TABLE BORDER=...>, read on the measuring pass: one dot wider than given, unless it is 0 |
| `read_table_bordercolor_attribute` | &lt;TABLE BORDERCOLOR=...>, read on the measuring pass File 1 JP/US + File 2 only |
| `Html_TagEndTable` | &lt;/TABLE> File 1 JP/US + File 2 only |
| `start_row_with_attributes_tag` | &lt;TR ...>: opens a row |
| `start_row_tag` | &lt;TR>: the same without attributes |
| `finish_row_tag` | &lt;TR ...>'s ">": sets the new row up from its table and places it; while measuring, also keeps where its cells start in the page |
| `read_row_bgcolor_attribute` | &lt;TR BGCOLOR=...> File 1 JP/US + File 2 only |
| `Html_TagEndTr` | &lt;/TR> File 1 JP/US + File 2 only |
| `tagAct_052` | &lt;TH ...>: opens a heading cell, in bold |
| `start_heading_cell_tag` | &lt;TH>: the same without attributes |
| `tagAct_053` | &lt;TD ...>: opens a cell |
| `start_cell_tag` | &lt;TD>: the same without attributes |
| `finish_cell_tag` | &lt;TD ...>/&lt;TH ...>'s ">": lays the new cell out in its row (pushing its BACKGROUND image on the drawing pass), continues the ROWSPAN cells from above, then ... |
| `read_cell_nowrap_attribute` | &lt;TD NOWRAP>, &lt;TH NOWRAP>, read on the measuring pass File 1 JP/US + File 2 only |
| `Html_TagEndTd` | &lt;/TD>, &lt;/TH> File 1 JP/US + File 2 only |
| `init_table_data` | Clears &lt;TABLE>'s attributes: no colours, 2 dots between cells |
| `init_tr_data` | Clears &lt;TR>'s attributes: no alignment, no colour |
| `init_td_data` | Clears &lt;TD>'s and &lt;TH>'s attributes: no colour, wrapping on |
| `set_cell_valign_offset` | Sets the y offset of the cell's text: 0 for VALIGN=TOP (2) and in a &lt;PRE> cell, at the bottom for BOTTOM (3), else in the middle (1) |
| `read_table_cellpadding_attribute` | &lt;TABLE CELLPADDING=...>, read on the measuring pass: the space inside each cell |
| `read_table_cellspacing_attribute` | &lt;TABLE CELLSPACING=...>, read on the measuring pass: the space between cells |
| `read_table_width_attribute` | &lt;TABLE WIDTH=...>, read on the measuring pass: a number of dots, or a percentage of the enclosing cell's width |
| `read_table_height_attribute` | &lt;TABLE HEIGHT=...>, read on the measuring pass |
| `read_table_bgcolor_attribute` | &lt;TABLE BGCOLOR=...>, read on the measuring pass; an empty value keeps the colour as it was |
| `tagAct_321` | &lt;TR ALIGN=...>: looks the horizontal alignment up in the table of alignments |
| `tagAct_322` | &lt;TR VALIGN=...>: looks the vertical alignment up in the table of alignments |
| `read_cell_width_attribute` | &lt;TD WIDTH=...>, read on the measuring pass: a number of dots, or a percentage of the enclosing table's width |
| `read_cell_height_attribute` | &lt;TD HEIGHT=...>, read on the measuring pass |
| `read_cell_rowspan_attribute` | &lt;TD ROWSPAN=...>, read on the measuring pass: 1 counts as no span |
| `read_cell_bgcolor_attribute` | &lt;TD BGCOLOR=...>, read on the measuring pass; an empty value keeps the colour as it was |
| `tagAct_319` | &lt;TABLE BACKGROUND=...>: keeps the name of the table's background picture |
| `read_cell_colspan_attribute` | &lt;TD COLSPAN=...>, read on the measuring pass: 1 counts as no span |
| `tagAct_3401` | &lt;TD BACKGROUND=...>: keeps the name of the cell's background picture |
| `read_cell_align_attribute` | &lt;TD ALIGN=...> and &lt;TH ALIGN=...>, read on the measuring pass |
| `read_cell_valign_attribute` | &lt;TD VALIGN=...> and &lt;TH VALIGN=...>, read on the measuring pass |

### [text_tags.c](text_tags.c)

| Function | What it does |
|---|---|
| `start_bold_tag` | &lt;B>, &lt;STRONG>: bold text from here, in the open cell or on the page |
| `Html_TagEndB` | &lt;/B>, &lt;/STRONG> File 1 JP/US + File 2 only |
| `tagAct_042` | &lt;H1> to &lt;H6>: the font size of the heading's digit, which is just before \*cur; goes on after the tag's ">". File 1 JP/US + File 2 only |
| `tagAct_193` | &lt;FONT>: back to the normal font size, 3 |
| `start_font_with_attributes_tag` | &lt;FONT ...> File 1 JP/US + File 2 only |
| `finish_font_tag` | &lt;FONT ...>'s ">": uses the colour and size read |
| `tagAct_033` | &lt;/FONT>, &lt;/SMALL>, &lt;/BIG> File 1 JP/US + File 2 only |
| `tagAct_602` | &lt;SMALL>: the font one size down, 1 at the least |
| `tagAct_603` | &lt;BIG>: the font one size up, 7 at the most |
| `tagAct_028` | &lt;U>: lays out the text before it and underlines what follows |
| `tagAct_029` | &lt;/U>: lays out the text before it and stops underlining |
| `tagAct_038` | &lt;STRIKE>: lays out the text before it and strikes out what follows |
| `tagAct_039` | &lt;/STRIKE>: lays out the text before it and stops striking out |
| `end_heading_tag` | &lt;/H1> to &lt;/H6>: lays out the text, ends the line and goes back to the font before the heading |
| `tagAct_192` | &lt;FONT SIZE=...>: keeps the font size as text |

Made by `tools/signs.py`.
