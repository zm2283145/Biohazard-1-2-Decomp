# Html tags

**You are in:** [start](../../../../README.md) > [src](../../../..) > [online](../../..) > [lobby](../..) > [web pages](..) > **html tags**

**This folder:** What each HTML tag does, one file per kind of tag.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [area_coordinates.c](area_coordinates.c)

| Function | What it does |
|---|---|
| `func_0057F3F0` | Reads the tag's four numbers into the parser's work at 0x1538; gives up where the value ends early |

### [character_entities_f1.c](character_entities_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tagAct_500` | &lt; |
| `tagAct_501` | &gt; |
| `tagAct_502` | &quot; |
| `tagAct_503` | &amp; |
| `tagAct_504` | &nbsp; |

### [character_entities_f2.c](character_entities_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00581D60` |  |
| `func_00581DD0` |  |
| `func_00581E40` |  |
| `func_00581EB0` |  |
| `func_00581F20` |  |
| `func_00581F90` |  |

### [document_tags.c](document_tags.c)

| Function | What it does |
|---|---|
| `Html_TagIgnore` | &lt;!--, &lt;HTML ...>, &lt;MAP ...> and ends that do nothing |
| `tagAct_001` | &lt;HTML>, and the ">" of &lt;HTML ...>: starts the page at the top left with black text and blue links |
| `tagAct_040` | &lt;/HTML>, &lt;/BODY>: puts out the text left |
| `tagAct_002` | &lt;HEAD>, &lt;/HEAD>, &lt;TITLE>, &lt;BASE>, &lt;BODY ...>, and the ends of &lt;SCRIPT>, &lt;STYLE>, &lt;DIV ...> and &lt;OPTION ...>: drops the text read so far |
| `tagAct_210` | &lt;/TITLE> |
| `tagAct_110` | &lt;BASE HREF=...>: on the drawing pass outside a frame, the address the page's links start from |
| `tagAct_125` | &lt;BODY>: drops the text read so far and applies the default colours |
| `tagAct_120` | &lt;BODY ...>'s ">": applies the attributes read |
| `tagAct_303` | &lt;META CONTENT=...> of a refresh: the seconds to wait |
| `tagAct_304` | &lt;META URL=...> of a refresh |
| `tagAct_301` | &lt;META ...>'s ">": asks for a refresh outside a frame, on the drawing pass, or on any pass when it waits 0 seconds |
| `body_data_set` | Sets the page's font size and the colours &lt;BODY> gave; on the drawing pass outside a frame, also the page's background |

### [document_tags_f1.c](document_tags_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tagAct_121` |  |
| `tagAct_122` |  |
| `tagAct_123` |  |
| `tagAct_124` |  |
| `tagAct_300` |  |
| `tagAct_302` |  |

### [document_tags_f2.c](document_tags_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0057FE60` |  |
| `func_00580BD0` |  |
| `func_00580C00` |  |
| `func_00580C30` |  |
| `func_00580C60` |  |
| `func_00581720` |  |
| `func_00581750` |  |

### [end_of_a_link.c](end_of_a_link.c)

| Function | What it does |
|---|---|
| `Html_TagAEnd` | &lt;A ...>'s ">" |
| `Html_TagEndA` | &lt;/A>: lays out the link's text without its trailing spaces and ends the link |

### [form_tags.c](form_tags.c)

| Function | What it does |
|---|---|
| `tagAct_065` | &lt;/FORM>: as &lt;DL>, but in a table only when the innermost part open is a cell |
| `tagAct_132` | &lt;FORM ...>'s ">": on the drawing pass outside a frame, starts the form |
| `tagAct_034` | &lt;INPUT ...>: ends the text before it and clears the attributes |
| `tagAct_144` | &lt;INPUT SIZE=...>: 16 characters when it is 0 |
| `Option_tag_close_check` | Ends the &lt;OPTION> that is open, if any: its text becomes an entry of the list |
| `tagAct_163` | &lt;OPTION>: ends the one before it and opens one without a value |
| `tagAct_162` | &lt;OPTION ...>: ends the one before it, opens one and clears the attributes |
| `Html_AttrOptionSelected` | &lt;OPTION SELECTED> |
| `tagAct_202` | &lt;/OPTION>: its text becomes an entry of the list |
| `tagAct_203` | &lt;SELECT>: ends the text before it and starts a list without a name |
| `tagAct_037` | &lt;SELECT ...>: ends the text before it and clears the attributes |
| `tagAct_200` | Opens the drop-down list |
| `tagAct_201` | &lt;/SELECT>: ends the last option and the list |
| `input_type_clear` | Clears &lt;INPUT>'s attributes: 256 characters at the most, 30 by 30 dots |

### [form_tags_f1.c](form_tags_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tagAct_133` |  |
| `tagAct_130` |  |
| `tagAct_131` |  |
| `tagAct_141` |  |
| `tagAct_142` |  |
| `tagAct_143` |  |
| `tagAct_1401` |  |
| `tagAct_1402` |  |
| `tagAct_1403` |  |
| `tagAct_1404` |  |
| `tagAct_160` |  |
| `tagAct_150` |  |

### [form_tags_f2.c](form_tags_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00580CB0` |  |
| `func_00580CF0` |  |
| `func_00580D20` |  |
| `func_00580DC0` |  |
| `func_00580DF0` |  |
| `func_00580E30` |  |
| `func_00580E60` |  |
| `func_00580FA0` |  |
| `func_00580FD0` |  |
| `func_00581010` |  |
| `func_00581050` |  |
| `func_00581170` |  |
| `func_005811C0` |  |
| `func_00581650` |  |
| `func_00581690` |  |

### [input_checked_f1.c](input_checked_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Html_AttrInputChecked` | &lt;INPUT CHECKED> |
| `Html_TagInputEnd` | &lt;INPUT ...>'s ">" |

### [input_checked_f2.c](input_checked_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Html_AttrInputChecked` | &lt;INPUT CHECKED> |

### [line_and_paragraph_tags.c](line_and_paragraph_tags.c)

| Function | What it does |
|---|---|
| `tagAct_047` | &lt;BR>: ends the line |
| `tagAct_043` | &lt;CENTER>: lays out the text so far and centres what follows, in the table cell or on the page |
| `tagAct_044` | &lt;/CENTER>: lays out the text so far and takes one &lt;CENTER> back |
| `tagAct_060` | &lt;DL>: ends the text before it, with an empty line unless the line above is one |
| `tagAct_063` | &lt;P>: as &lt;DL>, unless a paragraph is open; opens one |
| `tagAct_064` | &lt;/P>: closes the paragraph, then as &lt;DL> |
| `tagAct_041` | &lt;/DL>: ends the text before it and the indent of &lt;DD> |
| `tagAct_045` | &lt;DD>: ends the text before it and indents what follows by 60 dots |
| `tagAct_061` | &lt;DT>: ends the indent of &lt;DD> and the text before it |
| `tagAct_183` | &lt;HR>: a rule 4 dots thick across the page |
| `tagAct_062` | &lt;HR ...>: the same thickness and width until its attributes say otherwise |
| `tagAct_180` | &lt;HR ...>'s ">": draws the rule, centred when a WIDTH was given |
| `tagAct_181` | &lt;HR SIZE=...>: 4 dots at the least |
| `tagAct_182` | &lt;HR WIDTH=...>: 2 dots at the least |
| `Html_TagPre` | &lt;PRE> |
| `Html_TagEndPre` | &lt;/PRE> |
| `tagAct_604` | &lt;DIV>: one deeper, with no ALIGN yet; the text so far is laid out |
| `Html_AttrDivAlign` | &lt;DIV ALIGN=...> |
| `Html_TagEndDiv` | &lt;/DIV> |

### [line_and_paragraph_tags_f1.c](line_and_paragraph_tags_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tagAct_030` |  |

### [line_and_paragraph_tags_f2.c](line_and_paragraph_tags_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0057FE80` |  |
| `func_00580670` |  |

### [link_and_image_tags.c](link_and_image_tags.c)

| Function | What it does |
|---|---|
| `tagAct_105` | &lt;IMG>: laid out at once |
| `Html_TagImgEnd` | &lt;IMG ...>'s ">": the image is laid out |
| `tagAct_700` | &lt;MAP NAME=...> |
| `tagAct_701` | &lt;/MAP>: clears the name |
| `Html_TagAreaEnd` | &lt;AREA ...>'s ">": a rectangle is added to the map |
| `tagAct_031` | &lt;A ...>: puts out the text before the link |
| `tagAct_171` | &lt;A HREF=...>: a place in this page when it starts with "#", else another page |
| `tagAct_172` | &lt;A NAME=...>: marks a place in the page that links can go to |
| `Init_Image` | Clears &lt;IMG>'s attributes: 30 by 30 dots until WIDTH and HEIGHT say otherwise |

### [link_and_image_tags_f1.c](link_and_image_tags_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tagAct_046` |  |
| `tagAct_100` |  |
| `tagAct_101` |  |
| `tagAct_102` |  |
| `tagAct_104` |  |
| `tagAct_106` |  |
| `tagAct_710` |  |
| `tagAct_711` |  |
| `tagAct_713` |  |
| `tagAct_714` |  |

### [link_and_image_tags_f2.c](link_and_image_tags_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005806C0` |  |
| `func_005806F0` |  |
| `func_00580720` |  |
| `func_00580760` |  |
| `func_005807E0` |  |
| `func_00580890` |  |
| `func_005808C0` |  |
| `func_00580AD0` |  |

### [table_tags.c](table_tags.c)

| Function | What it does |
|---|---|
| `tagAct_050` | &lt;TABLE ...> |
| `tagAct_318` | &lt;TABLE> |
| `tagAct_310` | &lt;TABLE ...>'s ">": sets the new table up from the attributes read and places it |
| `tagAct_311` | &lt;TABLE BORDER=...>, read on the measuring pass: one dot wider than given, unless it is 0 |
| `tagAct_317` | &lt;TABLE BORDERCOLOR=...>, read on the measuring pass |
| `Html_TagEndTable` | &lt;/TABLE> |
| `tagAct_051` | &lt;TR ...>: opens a row |
| `tagAct_324` | &lt;TR>: the same without attributes |
| `tagAct_320` | &lt;TR ...>'s ">": sets the new row up from its table and places it; while measuring, also keeps where its cells start in the page |
| `tagAct_323` | &lt;TR BGCOLOR=...> |
| `Html_TagEndTr` | &lt;/TR> |
| `tagAct_052` | &lt;TH ...>: opens a heading cell, in bold |
| `tagAct_339` | &lt;TH>: the same without attributes |
| `tagAct_053` | &lt;TD ...>: opens a cell |
| `tagAct_349` | &lt;TD>: the same without attributes |
| `tagAct_348` | &lt;TD NOWRAP>, &lt;TH NOWRAP>, read on the measuring pass |
| `Html_TagEndTd` | &lt;/TD>, &lt;/TH> |
| `init_table_data` | Clears &lt;TABLE>'s attributes: no colours, 2 dots between cells |
| `init_tr_data` | Clears &lt;TR>'s attributes: no alignment, no colour |
| `init_td_data` | Clears &lt;TD>'s and &lt;TH>'s attributes: no colour, wrapping on |
| `set_valign_data` | Sets the y offset of the cell's text: 0 for VALIGN=TOP (2) and in a &lt;PRE> cell, at the bottom for BOTTOM (3), else in the middle (1) |

### [table_tags_f1.c](table_tags_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tagAct_312` |  |
| `tagAct_313` |  |
| `tagAct_314` |  |
| `tagAct_315` |  |
| `tagAct_316` |  |
| `tagAct_319` |  |
| `tagAct_321` |  |
| `tagAct_322` |  |
| `tagAct_341` |  |
| `tagAct_342` |  |
| `tagAct_343` |  |
| `tagAct_344` |  |
| `tagAct_345` |  |
| `tagAct_346` |  |
| `tagAct_347` |  |
| `tagAct_3401` |  |

### [table_tags_f2.c](table_tags_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005821D0` |  |
| `func_00582220` |  |
| `func_00582270` |  |
| `func_00582300` |  |
| `func_00582350` |  |
| `func_00582410` |  |
| `func_005828E0` |  |
| `func_00582A00` |  |
| `func_00582A40` |  |
| `func_00582E20` |  |
| `func_00583060` |  |
| `func_005830C0` |  |
| `func_00583120` |  |
| `func_005831B0` |  |
| `func_00583200` |  |
| `func_00583270` |  |
| `func_005832E0` |  |
| `func_00583380` |  |

### [text_tags.c](text_tags.c)

| Function | What it does |
|---|---|
| `tagAct_bon` | &lt;B>, &lt;STRONG>: bold text from here, in the open cell or on the page |
| `Html_TagEndB` | &lt;/B>, &lt;/STRONG> |
| `tagAct_042` | &lt;H1> to &lt;H6>: the font size of the heading's digit, which is just before \*cur; goes on after the tag's ">" |
| `tagAct_193` | &lt;FONT>: back to the normal font size, 3 |
| `tagAct_032` | &lt;FONT ...> |
| `tagAct_190` | &lt;FONT ...>'s ">": uses the colour and size read |
| `tagAct_033` | &lt;/FONT>, &lt;/SMALL>, &lt;/BIG> |
| `tagAct_602` | &lt;SMALL>: the font one size down, 1 at the least |
| `tagAct_603` | &lt;BIG>: the font one size up, 7 at the most |

### [text_tags_f1.c](text_tags_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tagAct_028` |  |
| `tagAct_029` |  |
| `tagAct_038` |  |
| `tagAct_039` |  |
| `func_0057EDF0` |  |
| `tagAct_191` |  |
| `tagAct_192` |  |

### [text_tags_f2.c](text_tags_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00580040` |  |
| `func_00580070` |  |
| `func_005800A0` |  |
| `func_005800D0` |  |
| `func_005802F0` |  |
| `func_00581590` |  |
| `func_005815E0` |  |

Made by `tools/signs.py`.
