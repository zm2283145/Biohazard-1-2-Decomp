# Ask kana kanji

**You are in:** [start](../../README.md) > [libraries](../..) > [access](..) > **ask kana kanji**

**This folder:** ACCESS's ASK: turning typed kana into kanji.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [ask_kana_kanji_engine_short.c](ask_kana_kanji_engine_short.c) | Both games | `alloc_base_from_comp_pool`, `alloc_temp_suffix_path` |
| [ask_kana_kanji_engine_small.c](ask_kana_kanji_engine_small.c) | Both games | `kwin_length`, `AskRom_SetDictionary`, `FAskRom_Open` |
| [ime_nm.c](ime_nm.c) | Both games | `tmp_getsyn`, `srch_pword`, `insert_extended_by_length`, `func_0059FBE0`, `func_0059FD00` and 13 more |
| [ime_word.c](ime_word.c) | Both games |  |
| [imeb.c](imeb.c) | Both games | `unify_khmem`, `select_tostr` |
| [imeb_2.c](imeb_2.c) | Both games | `disp_select`, `select_subtostr` |
| [imec.c](imec.c) | Both games | `prev_learn`, `wd_learn` |
| [imed.c](imed.c) | Both games | `clear_prevwd`, `add_prevwd`, `raw_newwd`, `apiask_19_Henkan`, `apiask_20_PrevKouho` and 11 more |
| [imed_2.c](imed_2.c) | Both games | `nwin_length`, `init_roman` |
| [imee.c](imee.c) | Both games | `into_editing` |
| [imef.c](imef.c) | Both games | `FAskRom_Close`, `to_zenkaku_spec`, `ext_jis`, `can_daku`, `can_handaku` and 6 more |
| [imeg.c](imeg.c) | Both games | `dic_close` |
| [imeh.c](imeh.c) | Both games | `exist_synref`, `next_wd`, `main_getsyn`, `get1wd`, `getallwd` and 4 more |
| [imeh_2.c](imeh_2.c) | Both games | `dic_getsyn`, `dic_get1wd`, `dic_getallwd`, `dic_learn`, `clear_rtime` |
| [imei.c](imei.c) | Both games | `end_page`, `shiftpage` |
| [imei_2.c](imei_2.c) | Both games | `dic_delete` |
| [imej.c](imej.c) | Both games | `dic_freeentid`, `ask_strncmp`, `page_fix`, `calc_pulen`, `prefix` and 15 more |
| [imej_2.c](imej_2.c) | Both games | `dic_tmptouroku`, `dic_newlearn`, `isnum`, `dic_getgaku`, `dic_get1num` and 34 more |
| [imek.c](imek.c) | Both games | `setkbuflen`, `setkbuf`, `getkbuflen`, `getkbuf`, `iskanji` and 10 more |
| [imek_2.c](imek_2.c) | Both games | `update_nowtmp` |
| [imen.c](imen.c) | Both games | `make_bsmem`, `unify_bsmem`, `save_fst_bslen` |
| [imen_2.c](imen_2.c) | Both games | `bunsetu_len` |
| [imeo.c](imeo.c) | Both games | `is_kuten`, `first_kouho`, `init_kouho`, `free_kouholists`, `null_kouho` and 10 more |
| [imeo_2.c](imeo_2.c) | Both games | `not_bhead`, `all_kouho`, `get_kouholist`, `khmem_raw`, `kh_mergesort` and 4 more |
| [imep.c](imep.c) | Both games | `kouho_set_num`, `kouho_makedisp`, `jiritu_makedisp`, `is_jis`, `is_kanji` and 1 more |
| [imep_2.c](imep_2.c) | Both games | `inc_gun`, `next_gun`, `back_gun` |
| [imeq.c](imeq.c) | Both games | `change_kind`, `shiftlen`, `sstrtom`, `to_ucode`, `is_jisknj` and 2 more |
| [imer.c](imer.c) | Both games | `alloc_bsmem`, `alloc_khmem`, `free_pwmemlist`, `free_chmemlist`, `free_bsmemlist` and 4 more |
| [imer_2.c](imer_2.c) | Both games | `init_univmem`, `alloc_mem`, `free_mem`, `alloc_klmem`, `free_klmemlist` |
| [imes.c](imes.c) | Both games | `bs_prefix`, `bs_ctd`, `ignore_syn`, `setu_point`, `josi_match` |
| [imeu.c](imeu.c) | Both games | `kh_priority`, `is_alphanum`, `is_num`, `is_alpha`, `is_paren` |
| [imev.c](imev.c) | Both games | `ToUpper`, `getrda2`, `func_005A3EC0` |
| [imew.c](imew.c) | Both games | `add_kana_buf`, `bytesin_kana_buf`, `count_byte_kana_buf`, `api_funcent` |
| [imex.c](imex.c) | Both games | `api_henkan`, `get_kouhostr`, `api_movekh`, `api_moveblk`, `api_allfix` and 4 more |
| [imey.c](imey.c) | Both games | `syn_2to3`, `apis_dicname` |
| [imey_2.c](imey_2.c) | Both games | `api_khlong`, `api_khshort`, `api_backbunsetu`, `api_nextbunsetu`, `api_khhenkan` and 1 more |
| [kana_reset.c](kana_reset.c) | Both games | `func_0059A980` |
| [romaji.c](romaji.c) | Both games | `convert_command_text_to_external_two_byte_romanization` |
| [synonym.c](synonym.c) | Both games | `larger`, `func_0059BD30` |
| [synref.c](synref.c) | Both games | `set_synref` |

Made by `tools/signs.py`.
