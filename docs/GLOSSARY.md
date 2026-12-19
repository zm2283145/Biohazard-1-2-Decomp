# Glossary

One word per thing. Names in code, comments and docs use the word on the left; the words on the right are older names
still found in the code, and go as files are rewritten. docs/types.md says which header describes each type.

| Word | Means | Old words it replaces |
|---|---|---|
| actor | anything that stands in a room and is run and drawn each frame: a character, an NPC or an enemy | object, obj, entity |
| character | one of the people the players and the computer partners play (`Character`) | DrawObjFull, player object, Char (as a type) |
| player | a person playing; their character is "the player's character" | |
| partner | a character the computer runs for a missing player (single-player and offline) | AI |
| offline mode | playing without a network session: File 1's SINGLE.BIN and File 2's single player; code and names still say "single" in places (the results screen, the item requests) | |
| ad-lib | one of the short calls a character says or answers with, picked by number (the player calls one with the ad-lib command; a partner queues one for the talk code) | |
| NPC | a survivor or other person the scenario places, not playable (`Npc`) | auxiliary actor |
| enemy | a zombie or other monster the room's enemy sets place (`Enemy`) | Thing, em, actor (for enemies), monster |
| enemy type | the kind of enemy (zombie, dog, licker...), `Enemy.kind`; Capcom's ID for it is eNN (include/enemy_types.h) | enemy kind, actor family, actor_6c / actor_6d style names |
| enemy set | a place an enemy can appear and what is remembered about it while it is away (`EnemySet`, table `D_0071A030`) | roster, EnemySlot, placement record, NetRecord, SnapshotRec |
| full-screen fade | the cover of one colour over the whole picture that black-outs use (`gFullscreenFade`) | |
| area fade | a colour whose alpha moves toward a target inside a rectangle taken from the fade table (`gAlphaFade`) | |
| level fade | the second full-screen cover, driven by a level between 0 and 1, that room changes use (`gLevelFade`) | |
| letterbox bars | the two black bars at the top and bottom of the picture that fade in and out (`gLetterbox`) | |
| backdrop | the rectangle behind messages, in the colour the message's colour keys give (`gBackdropRect`) | |
| message | a short scripted cutscene that plays when players change rooms (`MsgWork`, `Msg_Play`) | |
| timed text | a line of the game's text file shown at the bottom of the screen for a number of frames, such as a lock-pick message (`TimedText_Request`) | |
| draw list | the list of GS packets a frame builds before it is queued for the graphics chip; the main list and a second one | |
| action | what an actor is doing, `act[0]` with its steps `act[1]` and `act[2]` | state, primary/secondary state, substate, mode |
| motion | an animation the model plays | animation, anim |
| motion track | one motion being played on an actor, with its frame and weight (`MotionTrack`) | layer, ThingLayer, ObjLayer, animation track |
| hit | damage done to an actor, and its reaction | |
| item | anything a character can carry, use or find in the room | pickup, object (for items) |
| weapon | an item that attacks | |
| room | one area loaded at a time, with its floor, walls, doors and enemy sets | stage, area, map (for one room) |
| scenario | one of the game's stories (each File has five; File 2's lists also hold the training ground and the elimination and showdown modes), named by the number in its file names (include/scenarios.h) | scene, stage (for a scenario) |
| File 1, File 2 | the two games (`VERSION_F1`, `VERSION_F2`) | outbreak 1/2, F1/F2 in prose |
| keyboard | the on-screen keyboard of the online lobby, typed on with the controller or a USB keyboard (`SoftKeyboard`, `lpSKey`) | soft keyboard, SK, kbd |
| plaza | the lobby server's top level (its requests are 0x62xx, its screen text says area, and much of File 2's code still says class or floor): ten of them, each with its own settings | |
| lobby | the second level, inside a plaza (requests 0x63xx) | |
| online room | the third level, inside a lobby, where players gather before a game (requests 0x64xx); not the loaded game room | |

## Short forms in names

Many function, file and variable names are Capcom's own, or a library's, and use short forms. The tables below say what
they mean. Most rows give an example name that you can search for.

What the letters stand for is not known for yn_, Ncm_, Bs, To_, fl, pl, mfl, Cp, Cng, Cn, mcsls_, AQ, skb and kh_. For
those, the tables only say what the code does.

## Game and engine tags

| Tag | Means and example |
|---|---|
| Scr_, script_op_ | one command of a room's script; "op" is the command's number (Scr_LoopStart) |
| Coll_ | collision: walls, floors and what blocks what (Coll_GetFloorHeight) |
| Nav_ | the route nodes a room has for finding a way across it (Nav_GetNextNode) |
| fl | Capcom's shared low-level library: maths, graphics, memory (flSinCos) |
| flPS2 | the part of fl that drives the PS2's own hardware (flPS2DmaAddEndTag) |
| flmat, flvec | fl's matrix and vector maths (flmatSetTrans, flvecRotY) |
| pl | another of Capcom's shared libraries: messages, memory copies, model and motion files (plAHIGetModelNum) |
| plmem, mfl, fms | memory allocators: blocks by handle, the engine's system memory, a frame's memory (plmemInit) |
| FullFade_, AreaFade_, LevelFade_, Letterbox_, Backdrop_ | the five covers over the picture; the word is the glossary word (LevelFade_ToColour) |
| DrawCb_, DrawList_, Sprite2D_ | the draw-callback pool, the frame's draw lists, and flat or textured 2D rectangles and triangles (DrawCb_AddByDepth, DrawList_PublishMain, Sprite2D_DrawRectScreen) |
| Gs_ | screen set-up and drawing on the PS2's graphics chip (Gs_InitRenderState) |
| Vu1Pkt_ | builds a packet of drawing work for the PS2's vector unit, VU1 (Vu1Pkt_Fade) |
| Tex_, Pal_ | textures and their palettes (Tex_Swizzle4, Pal_Upload) |
| Sdr | calls to the sound driver, Tamsoft's TSNDDRV (SdrSeReq) |
| McAct, mc_ | memory card jobs (McActInit) and the steps inside them (mc_sync) |
| usbkbdm_, UsbKb_ | starting up and reading a USB keyboard (UsbKb_StartLibrary) |

## Online and menu tags

| Tag | Means and example |
|---|---|
| sk_ | the soft keyboard: the on-screen one (sk_pltchange: change its palette) |
| hk_ | the hard keyboard: a real USB keyboard (hk_key_f1: its F1 key) |
| cmd_ | a command of the Japanese typing (cmd_next_bun: go to the next clause) |
| yn_, Yn_ | the network settings screens; on the keyboard, checks on a typed name (yn_title_font, sk_yn_check) |
| Ncm_ | the layer the network screens share: what is drawn and which messages show (Ncm_spr_kill) |
| Bs | the lobby's small web browser (BsRequestCancelHtml) |
| bs_ | in web_pages, the browser too (bs_request_queue_add); in the Japanese typing, a clause (bs_prefix) |
| To_ | sends the browser to one of its steps (To_QuitMain_Init) |
| Lb_ | lobby code from Monster Hunter; its name may not fit the job here (Lb_mix_init_member closes the chat window) |
| tagAct_ | handles one HTML tag of a web page; the number picks which (start_heading_tag) |
| cnLBS_ | asks the lobby server something; LBS is the lobby server (cnLBS_Read_RoomNamePermission) |
| __cnet_SendReq_ | sends one request message to the lobby server (__cnet_SendReq_DlData) |
| _cnet_RecvFromLbs_ | handles one message from the lobby server (_cnet_RecvFromLbs_AnswerSearchUser) |
| Cnet_, cnetGet_, cnLbc_ | more of the lobby client, the game's side of that talk (cnetGet_Login_DecideUserID) |
| CpInet | the game's network layer: TCP, dial-up, Ethernet and addresses (CpInetPppStart) |
| Ave_ | calls into the AVE TCP network module on the second processor, the IOP (Ave_TcpRecv) |
| Cng, CngNet_, CCnNetMsg_ | Capcom's network library: the in-game session and its messages (CngNet_MSG_Write) |
| CnInet | network start-up and receiving the session's packets (CnInetStreamRecv) |
| mcsls_ | the session layer that keeps the players of an online game in step (mcsls_move) |
| AQ | the online game's queue of packets, sorted by time (AQGetFreeNode) |

## Short words inside names

| Word | Means and example |
|---|---|
| chg | change (sk_daisyo_chg) |
| disp | draw on the screen (disp_keybase2) |
| ck | check: a test that answers yes or no (sk_zenkaku_ck) |
| clr | clear (clr_set_work) |
| eft | effect: sparks, smoke and the like (eft01_set) |
| Se, Bgm | sound effect, background music (SdrSeMasterVol, Bgm_TownUpdate) |
| mot, Mot | motion: an animation a model plays (WeaponMot, MotEvent_Footstep) |
| plt, pal | a palette: a set of colours, or on the keyboard a group of boards (sk_pltchange) |
| skb, softkbd | the on-screen keyboard (sk_skb_exec, softkbd_key_space) |
| pad | the controller (step_pad_settings_screen); in _padF44, unused filling inside a structure |
| Bob | byte-swapped: reads a message's numbers in the other byte order (CCnNetMsgBob_CnReadU16) |
| Move | in Capcom's names, run one step of something (BsWorkMove) |
| Trans | in Capcom's names, draw (BsSoftKbdTrans); in maths names, a translation, or shift (flmatSetTrans) |
| lbs, Lbs | the lobby server (Lbs_RecvServerMsgCb) |
| cb, Cb | callback: a function handed over to be called later (widget_cb_icon_anim) |
| Pkt, Req | packet, request (LobbyPkt_Send, LobbyReq_Level2Leave) |
| work, _w | a structure of values that one part of the program works with (gSysWork, net_common_w) |
| tbl, num | table, number of (yn_spell_tbl_2236, plAMOGetModelNum) |
| lp | in a variable: a pointer, where something is kept (lpSKey, the on-screen keyboard's data) |
| g | in a variable: a value shared by the whole program (gHddJob) |

## Words about the code itself

| In a name | Means and example |
|---|---|
| func_, D_ | a function or a piece of data with no name yet; the number is its address, File 1's if shared (func_001AF000) |
| f2_ | File 2's own, where File 1 uses the same name for something else (f2_func_0057A480) |
| unk | a part of a structure nobody has explained; the number is its position, in hexadecimal (unk54) |
| jtbl_ | jump table: the list of places a switch statement jumps to (jtbl_00219060) |
| a hex number | an address, or a position in a structure (test_actor_signed_fcc_equals_zero reads 0xFCC) |
| tick_ | does one frame's step of something (tick_collection_cursor_blink_countdown) |
| dispatch_ | picks what to run from the current state, and runs it (dispatch_collection_state) |
| adapter | passes a call on to another function in a slightly different form (script_op_flag_value_adapter) |
| thunk | a tiny function that only calls another (policy_cat3_bucket2_thunk) |
| stub, noop | a placeholder that does nothing, or only returns a fixed value (return_one_stub) |
| _candidate | an old ending on a name not yet confirmed; new names must not use it (docs/STYLE.md) |

## Libraries, by their prefix

Code in libraries/ was written by other companies and keeps their names.

| Prefix | Means and example |
|---|---|
| sce | Sony's PS2 library; the next letters name the part, such as Cd for disc or Mc for memory card (sceSifCallRpc) |
| i before a Sony call | the form to use inside an interrupt handler (iSignalSema) |
| ADX, adxm_ | CRI's ADX sound and music playback (ADXT_Stop) |
| PS2RNA_ | the part of ADX that plays the sound on the IOP (PS2RNA_Create) |
| SFD_, sf..._, MWSFD_, mwPly | CRI's Sofdec movie player (SFD_SetCond, mwPlyStartAfs) |
| MPS_, MPV_, M2V_ | splitting a movie stream and decoding its video (MPV_CheckDelim) |
| SFX_, CFT_ | effects on movie frames and colour conversion (SFX_CnvFrmARGB8888) |
| SJ, DTX_, DTR_ | CRI's ways of passing data along, also between the two processors (SJRBF_Create) |
| cvFs, dvCi, htCi, LSC_ | CRI's file reading: the common layer, disc, host computer, a queue of ranges (cvFsGetFileSize) |
| SVM_ | CRI's server manager: locks, error reports and regular jobs (SVM_Lock) |
| SSL_, ssl3_, SSLCERT_ | secure connections, from RSA's SSL-C, which grew out of OpenSSL (SSL_CIPHER_get_id) |
| X509_, ASN1_, d2i_, i2d_ | certificates and their byte encoding: d2i reads it, i2d writes it (d2i_X509) |
| EVP_, BN_, BIO_, ERR_ | OpenSSL-style ciphers, big numbers, data streams and error reports (EVP_DigestInit) |
| sk_ (in ssl and http) | a list in that library, not the soft keyboard (sk_push) |
| B_, AH, AI_, KIT_, CMP_ | RSA's BSAFE encryption; CMP_ is its big numbers (CMP_Move) |
| api_, apiask_, dic_, kh_ | ACCESS's ASK, which turns typed kana into kanji (dic_close) |
| inflate_ | zlib, unpacking compressed data (inflate_blocks) |

## Japanese words in names

The keyboard's function names are Capcom's, from Monster Hunter's symbol list. The Japanese typing also uses ACCESS's
ASK library. Both use romanised Japanese. These names stay as they are.

| Word in a name | Means and example |
|---|---|
| kana, hira, kata | the Japanese sound letters; they come as hiragana and katakana (small_tsu_kata) |
| kanji | the characters taken from Chinese (KanjiEuc2SjisEx) |
| roma | romaji: Japanese typed or written in Latin letters (roma_tbl) |
| moji | a character (sk_moji_input) |
| dakuten, handakuten, maru | the marks that turn one kana sound into another, as は into ぱ (Kana_AddDakuten) |
| daisyo | big and small: small kana or letters against big ones (sk_daisyo_chg) |
| zenkaku, hankaku | full-width and half-width characters (sk_zen_han_chg, Han2zen) |
| eisuu | letters and digits (hk_key_eisuu, the alphanumeric key) |
| kigou | a symbol (sk_set_yn_kigou_f) |
| henkan | converting kana to kanji (hk_key_henkan) |
| muhenkan | not converting: the key that leaves the kana as typed (hk_key_muhenkan) |
| kouho, kouhogun | a candidate, one kanji word offered for the kana typed; kouhogun is the set of them (cmd_next_kouho) |
| bun, bunsetsu | a clause: the part of the kana being converted at a time (cmd_next_bun) |
| kakutei | entering: fixing the letters typed or the candidate chosen into the text (cmd_kakutei_all) |
| reibun | a fixed phrase: a ready-made line from the phrase palette (sk_reibun_input) |
| yomi | a word's reading: how it sounds, written in kana (yomi_buf) |
| tango | a word (tango_buf) |
| hinshi | part of speech, such as noun or verb (hinshi) |
| jiritu | the main word of a clause, apart from the particles after it (jiritu_makedisp) |
| josi | a particle: the short word after another that shows its role (josi_match) |
| touroku | registering: adding a word to the dictionary (dic_touroku) |
| suji | numbers; suji_mode is the style a number is written in (suji_mode) |

## PS2 hardware and memory

| Term | Means and example |
|---|---|
| EE | the PS2's main processor, the Emotion Engine |
| IOP | the second processor, for disc, sound, controllers and network (sceSifResetIop) |
| IRX | a program file that runs on the IOP (gDev9IrxPath) |
| SIF, RPC | the link between the EE and the IOP, and calling a function on the other side (sceSifCallRpc) |
| DMA | hardware that copies data without the processor; a DMA tag says what to copy (flPS2DmaAddEndTag) |
| GS, VRAM | the graphics chip and its memory (gVramBlockCount) |
| VU0, VU1 | two small processors for 3D maths; VU1 prepares what is drawn (Vu1Pkt_Plain) |
| VIF, GIF | the ways into a vector unit and into the GS (flPS2VIF1CodeAddMscnt) |
| IPU | the unit that helps decode movie pictures (sceIpuInit) |
| SPU2 | the sound chip (SdrSetRev) |
| scratchpad | 16 KiB of very fast memory inside the EE (BONE_MATRICES points into it) |
| overlay | a part of the program loaded from disc into a fixed place when needed (load_overlay) |
| quadword, qwc | 16 bytes; qwc is a count of them |
| V-blank | the pause between two pictures on screen, when the game swaps them (read_vblank_counter) |
| sema | semaphore: a signal one thread waits on until another gives it (WaitSema) |
| CLUT | a picture's colour table (Tim2_GetClut) |
| swizzle | reorder pixels into the layout the GS memory uses (Tex_Swizzle4) |
| DEV9 | the connection to the network adapter and hard disk (gDev9IrxPath) |

## Services, text and files

| Term | Means |
|---|---|
| LBS | the lobby server of online play |
| KDDI, MMBB | the Japanese phone company whose service the game logs in through, and its web portal |
| DNAS | Sony's online disc check |
| Obsrv | a fan-run server that lets the games play online today (docs/NETWORK.md) |
| PPP, NDG, DHCP | dial-up connection, Ethernet, and getting a network address automatically |
| Shift-JIS (sjis), EUC | two ways of storing Japanese text as bytes |
| ADX, Sofdec | CRI's sound format and movie format |
| AFS | a large archive file on the disc that holds many files |
| NBD | a bundle of a model and its textures, or of pictures |
| AMO, AHI, AAN | a model file, a skeleton file and a motion file |
| FCV | an animation curve: how one value changes over time |
| TIM2 | Sony's picture file |
| evb, emd, sgl | a room's script, a scenario's enemy list, and the script used offline |

## Short forms in comments

| In a comment | Means |
|---|---|
| // src: | where a function's name or code comes from |
| MH1, MH2, MHG | the decompilations of Monster Hunter, Monster Hunter 2 and Monster Hunter G |
| -SYM | read from a game's symbol table: its own list of names, as in MH1-SYM |
| SF3, MVC2 | decompilations of Street Fighter III: 3rd Strike and Marvel vs. Capcom 2 |
| PAL-SERVER | a guess from the code of the European online server |
| match: | code written in an odd way because only that way gives the original bytes |
| NON_MATCHING | C that does not yet build to the original bytes |
| @bug | a mistake in the original game, left in on purpose (docs/ORIGINAL_BUGS.md) |
