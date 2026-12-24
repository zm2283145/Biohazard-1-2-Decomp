# Rcom

**You are in:** [start](../../README.md) > [libraries](../..) > [rsa](..) > **rcom**

**This folder:** RSA's certificates and encryption.

Built into NETHTTP.BIN, NETDNAS.BIN, the disc check installer (File 2). A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [copy_in_insdnas/](copy_in_insdnas) | The copy of this library that is built into the disc check installer (File 2) | 512 |
| [copy_in_netdnas/](copy_in_netdnas) | The copy of this library that is built into NETDNAS.BIN | 223 |
| [lent_to_disc_check/](lent_to_disc_check) | RCOM files listed with the secure web program that the disc check builds from (config/<ELF>/netdnas.lib.txt) | 356 |

## Files here

| File | Game | Functions |
|---|---|---|
| [R_free.c](R_free.c) | Both games | `R_free` |
| [R_free_locked.c](R_free_locked.c) | Both games | `R_free_locked` |
| [R_malloc.c](R_malloc.c) | Both games | `R_malloc` |
| [R_malloc_locked.c](R_malloc_locked.c) | Both games | `R_malloc_locked` |
| [R_realloc.c](R_realloc.c) | Both games | `R_realloc` |
| [R_time_cmp.c](R_time_cmp.c) | Both games | `R_time_cmp` |
| [R_time_export.c](R_time_export.c) | Both games | `R_time_export` |
| [R_time_import.c](R_time_import.c) | Both games | `R_time_import`, `R_time` |
| [R_time_offset.c](R_time_offset.c) | Both games | `R_time_offset` |
| [ber_cmp_tag.c](ber_cmp_tag.c) | Both games | `BER_ITEM_cmp_tag` |
| [ber_get_long.c](ber_get_long.c) | Both games | `BER_ITEM_get_long` |
| [ber_item.c](ber_item.c) | Both games | `ber_header_len` |
| [ber_item_items_encode.c](ber_item_items_encode.c) | Both games | `BER_ITEMS_encode`, `ber_header_write` |
| [ber_item_items_recalc_length.c](ber_item_items_recalc_length.c) | Both games | `BER_ITEMS_recalc_length` |
| [ber_parse.c](ber_parse.c) | Both games | `BER_parse` |
| [ber_read.c](ber_read.c) | Both games | `BER_ITEMS_SK_init` |
| [ber_read_item.c](ber_read_item.c) | Both games | `BER_read_item` |
| [ber_read_item_set_data.c](ber_read_item_set_data.c) | Both games | `BER_ITEM_set_data`, `BER_ITEMS_SK_get` |
| [ber_set_long.c](ber_set_long.c) | Both games | `BER_ITEM_set_long` |
| [ber_sk_free.c](ber_sk_free.c) | Both games | `BER_ITEMS_SK_free` |
| [ber_sk_grow.c](ber_sk_grow.c) | Both games | `BER_ITEMS_SK_grow` |
| [bn_bnme.c](bn_bnme.c) | Both games | `BN_bnme_get_info`, `BN_bnme_delete`, `BN_bnme_clear`, `BN_bnme_set`, `BN_library_init` |
| [bn_bnme_get.c](bn_bnme_get.c) | Both games | `BN_bnme_get` |
| [bn_bnme_scan.c](bn_bnme_scan.c) | Both games | `BN_bnme_insert` |
| [bn_div.c](bn_div.c) | Both games |  |
| [bn_div_words.c](bn_div_words.c) | Both games | `bn_div_words` |
| [bn_frommont.c](bn_frommont.c) | Both games |  |
| [bn_frommont2.c](bn_frommont2.c) | Both games |  |
| [bn_genexp.c](bn_genexp.c) | Both games |  |
| [bn_lib_free.c](bn_lib_free.c) | Both games |  |
| [bn_me_ctx.c](bn_me_ctx.c) | Both games | `BN_ME_CTX_free` |
| [bn_me_modexp.c](bn_me_modexp.c) | Both games |  |
| [bn_me_word.c](bn_me_word.c) | Both games | `BN_ME_METH_word` |
| [bn_me_word_mont_ctx_set_word.c](bn_me_word_mont_ctx_set_word.c) | Both games | `bn_mont_ctx_set_word` |
| [bn_modexp_mont.c](bn_modexp_mont.c) | Both games |  |
| [bn_modexp_word.c](bn_modexp_word.c) | Both games |  |
| [bn_modinv_word.c](bn_modinv_word.c) | Both games |  |
| [bn_modmulmont.c](bn_modmulmont.c) | Both games |  |
| [bn_mont_useit.c](bn_mont_useit.c) | Both games | `bn_mont_ctx_useit` |
| [bn_mont_word.c](bn_mont_word.c) | Both games |  |
| [bn_rand.c](bn_rand.c) | Both games |  |
| [bn_word_arith.c](bn_word_arith.c) | Both games |  |
| [cert.c](cert.c) | Both games | `sslcert_set_clear` |
| [cert_SSLCERT_set_field.c](cert_SSLCERT_set_field.c) | Both games |  |
| [cert_oid.c](cert_oid.c) | Both games |  |
| [cert_oid_SSLCERT_OID_to_string.c](cert_oid_SSLCERT_OID_to_string.c) | Both games |  |
| [cert_scan.c](cert_scan.c) | Both games |  |
| [cert_setup.c](cert_setup.c) | Both games |  |
| [cert_setup_sslcert_get_serialnumber_helper.c](cert_setup_sslcert_get_serialnumber_helper.c) | Both games |  |
| [cert_sslcert_get_serialnumber_info.c](cert_sslcert_get_serialnumber_info.c) | Both games |  |
| [func_00BA15D0.c](func_00BA15D0.c) | Both games | `BER_ITEM_set_all` |
| [func_00BA1248.c](func_00BA1248.c) | Both games | `BER_ITEMS_append` |
| [func_00BA1638.c](func_00BA1638.c) | Both games | `BER_ITEM_set_header` |
| [func_00BA1678.c](func_00BA1678.c) | Both games | `BER_ITEM_set_prefix_byte` |
| [func_00BAE3B8_1.c](func_00BAE3B8_1.c) | Both games | `R_rand_lib_cleanup` |
| [func_00BB8D78.c](func_00BB8D78.c) | Both games | `OP_CTX_init` |
| [func_00BB8D78_1.c](func_00BB8D78_1.c) | Both games | `OP_CTX_init_read` |
| [func_00BB91F8.c](func_00BB91F8.c) | Both games | `OP_CTX_decode` |
| [func_00BB9048.c](func_00BB9048.c) | Both games | `OP_CTX_init_meth` |
| [func_00BB9120.c](func_00BB9120.c) | Both games | `OP_CTX_reset` |
| [func_00BB9180.c](func_00BB9180.c) | Both games | `OP_CTX_encode` |
| [func_00BBA0A0.c](func_00BBA0A0.c) | Both games | `OP_decode` |
| [func_00BBA190.c](func_00BBA190.c) | Both games | `OP_encode` |
| [func_00BBFA58.c](func_00BBFA58.c) | Both games | `R_EITEM_new` |
| [func_00BBFA58_1.c](func_00BBFA58_1.c) | Both games | `R_EITEMS_new` |
| [func_00BC0AB0.c](func_00BC0AB0.c) | Both games | `R_remalloc` |
| [func_00BC0AE8.c](func_00BC0AE8.c) | Both games | `R_mtime` |
| [func_00BC0B68.c](func_00BC0B68.c) | Both games | `R_mtime_offset` |
| [func_00BC0C18.c](func_00BC0C18.c) | Both games | `R_mtime_cmp` |
| [func_00BC0CC8.c](func_00BC0CC8.c) | Both games | `R_mtime_import` |
| [func_00BC0D28.c](func_00BC0D28.c) | Both games | `R_mtime_export` |
| [func_00BC0EA0.c](func_00BC0EA0.c) | Both games | `R_rand_new` |
| [func_00BC05D8.c](func_00BC05D8.c) | Both games | `R_lock_num` |
| [func_00BC5F68.c](func_00BC5F68.c) | Both games | `R_rand_meth_sha1` |
| [func_00BC09C0.c](func_00BC09C0.c) | Both games | `R_get_locked_mem_functions` |
| [func_00BC0418.c](func_00BC0418.c) | Both games | `R_lockid_new` |
| [func_00BC0538.c](func_00BC0538.c) | Both games | `R_lockids_free` |
| [func_00BC0778.c](func_00BC0778.c) | Both games | `R_locked_add` |
| [func_00BC0850.c](func_00BC0850.c) | Both games | `R_thread_id` |
| [func_00BC0910.c](func_00BC0910.c) | Both games | `R_set_mem_functions` |
| [func_00BC0988.c](func_00BC0988.c) | Both games | `R_get_mem_functions` |
| [func_00BC1030.c](func_00BC1030.c) | Both games | `R_rand_entropy_count` |
| [func_00BC1128.c](func_00BC1128.c) | Both games | `R_DIAG_check_stack` |
| [func_00BC1160.c](func_00BC1160.c) | Both games | `R_DIAG_get_stack_low_water_mark` |
| [func_00BC1228.c](func_00BC1228.c) | Both games | `R_time_new` |
| [func_00195960.c](func_00195960.c) | Both games | `R_lock_set_cb` |
| [func_00195960_1.c](func_00195960_1.c) | Both games | `R_locked_add_set_cb` |
| [func_00195960_2.c](func_00195960_2.c) | Both games | `R_thread_id_set_cb` |
| [obj_0015A2E0.gcc.c](obj_0015A2E0.gcc.c) | Both games | `OP_rsa_pkcs1_private_key_decode`, `RSA_set_verify_cb` |
| [obj_0015A2E0.gcc_1.c](obj_0015A2E0.gcc_1.c) | Both games | `OP_rsa_pkcs1_public_key_decode`, `RSA_set_ASN1_OCTET_verify_cb` |
| [obj_00147B40.gcc.c](obj_00147B40.gcc.c) | Both games | `R_lock_get_cb` |
| [obj_00147B40.gcc_1.c](obj_00147B40.gcc_1.c) | Both games | `R_locked_add_get_cb` |
| [obj_00190CA0.gcc.c](obj_00190CA0.gcc.c) | Both games | `op_label`, `OP_all_funcs` |
| [obj_00190CA0.gcc_1.c](obj_00190CA0.gcc_1.c) | Both games | `OP_read_funcs` |
| [obj_001530E0.gcc_15.c](obj_001530E0.gcc_15.c) | Both games | `OP_rsa_pkcs1_public_key_encode` |
| [obj_00146550.gcc.c](obj_00146550.gcc.c) | Both games | `RSA_set_sign_cb` |
| [obj_00146550.gcc_1.c](obj_00146550.gcc_1.c) | Both games | `RSA_set_ASN1_OCTET_sign_cb` |
| [obj_00157780.gcc.c](obj_00157780.gcc.c) | Both games | `R_time_set_func`, `R_time_free` |
| [obj_00157780.gcc_1.c](obj_00157780.gcc_1.c) | Both games | `R_time_set_offset_func` |
| [obj_00157780.gcc_2.c](obj_00157780.gcc_2.c) | Both games | `R_time_set_cmp_func` |
| [obj_00157780.gcc_3.c](obj_00157780.gcc_3.c) | Both games | `R_time_set_import_func` |
| [obj_00157780.gcc_4.c](obj_00157780.gcc_4.c) | Both games | `R_time_set_export_func` |
| [op.c](op.c) | Both games | `op_call` |
| [op_asn1_check.c](op_asn1_check.c) | Both games | `op_asn1_check` |
| [op_asn1_encode.c](op_asn1_encode.c) | Both games | `op_asn1_encode` |
| [op_asn1_get.c](op_asn1_get.c) | Both games | `op_asn1_get` |
| [op_ctx_code.c](op_ctx_code.c) | Both games | `OP_CTX_free` |
| [op_ctx_code2.c](op_ctx_code2.c) | Both games | `OP_CTX_code` |
| [op_ctx_decode.c](op_ctx_decode.c) | Both games | `OP_CTX_run` |
| [op_default_cb.c](op_default_cb.c) | Both games | `OP_default_callback` |
| [op_finish.c](op_finish.c) | Both games | `op_finish` |
| [op_if.c](op_if.c) | Both games |  |
| [op_if_if.c](op_if_if.c) | Both games | `op_if` |
| [op_if_maths.c](op_if_maths.c) | Both games | `op_maths` |
| [op_if_scan.c](op_if_scan.c) | Both games |  |
| [op_load.c](op_load.c) | Both games | `op_push_pop` |
| [op_load_load.c](op_load_load.c) | Both games | `op_load`, `op_push`, `op_pop` |
| [op_mark.c](op_mark.c) | Both games |  |
| [op_mark_mark.c](op_mark_mark.c) | Both games | `op_mark` |
| [op_scan.c](op_scan.c) | Both games |  |
| [pk.c](pk.c) | Both games | `PK_phase1`, `PK_phase2` |
| [pk_dh.c](pk_dh.c) | Both games | `pk_dh_sslc_init` |
| [pk_dh_cleanup.c](pk_dh_cleanup.c) | Both games | `pk_dh_sslc_cleanup` |
| [pk_dh_compute.c](pk_dh_compute.c) | Both games | `pk_dh_sslc_final` |
| [pk_dh_compute_dh_sslc_compute_key.c](pk_dh_compute_dh_sslc_compute_key.c) | Both games | `pk_dh_sslc_compute_key`, `pk_dh_sslc_get` |
| [pk_dh_generate.c](pk_dh_generate.c) | Both games | `pk_dh_sslc_generate_key` |
| [pk_get_eitem.c](pk_get_eitem.c) | Both games | `PK_get_eitem` |
| [pk_get_info.c](pk_get_info.c) | Both games | `PK_get_info` |
| [pk_meth_rsa.c](pk_meth_rsa.c) | Both games | `PK_encode_pkcs1_digest` |
| [pk_priv_enc.c](pk_priv_enc.c) | Both games | `PK_priv_enc` |
| [pk_pub_dec.c](pk_pub_dec.c) | Both games | `PK_pub_dec` |
| [pk_pub_enc.c](pk_pub_enc.c) | Both games | `PK_pub_enc` |
| [pk_rsa.c](pk_rsa.c) | Both games |  |
| [pk_rsa_cleanup.c](pk_rsa_cleanup.c) | Both games | `pk_rsa_sslc_cleanup` |
| [pk_rsa_crt.c](pk_rsa_crt.c) | Both games | `pk_rsa_crt_sslc` |
| [pk_rsa_get.c](pk_rsa_get.c) | Both games | `pk_rsa_get` |
| [pk_rsa_init.c](pk_rsa_init.c) | Both games | `pk_rsa_sslc_init` |
| [pk_rsa_pk_rsa_sslc.c](pk_rsa_pk_rsa_sslc.c) | Both games | `pk_rsa_sslc` |
| [pk_rsa_privdec.c](pk_rsa_privdec.c) | Both games | `pk_rsa_private_decrypt_sslc` |
| [pk_rsa_privdec_scan.c](pk_rsa_privdec_scan.c) | Both games | `pk_rsa_public_encrypt_sslc` |
| [pk_rsa_privenc.c](pk_rsa_privenc.c) | Both games | `pk_rsa_private_encrypt_sslc` |
| [pk_rsa_pubdec.c](pk_rsa_pubdec.c) | Both games | `pk_rsa_public_decrypt_sslc` |
| [pk_scan.c](pk_scan.c) | Both games | `PK_CTX_set` |
| [pk_sign.c](pk_sign.c) | Both games | `PK_sign` |
| [pk_unimplemented.c](pk_unimplemented.c) | Both games | `pk_unimplemented` |
| [r_diag.c](r_diag.c) | Both games | `R_DIAG_set_stack_datum`, `R_DIAG_get_stack_datum`, `R_DIAG_print_stack_depth` |
| [r_eitem.c](r_eitem.c) | Both games | `R_EITEM_init`, `R_EITEM_set`, `R_EITEMS_dup`, `R_EITEM_free` |
| [r_eitem_copy.c](r_eitem_copy.c) | Both games | `R_EITEM_copy`, `R_EITEMS_check_list` |
| [r_eitem_items.c](r_eitem_items.c) | Both games | `r_eitems_expand`, `R_EITEMS_add_item` |
| [r_eitem_ops.c](r_eitem_ops.c) | Both games | `R_EITEMS_delete` |
| [r_eitems_add.c](r_eitems_add.c) | Both games | `R_EITEMS_add` |
| [r_eitems_find.c](r_eitems_find.c) | Both games | `R_EITEMS_compact` |
| [r_eitems_find_item.c](r_eitems_find_item.c) | Both games | `R_EITEMS_find_item` |
| [r_eitems_free.c](r_eitems_free.c) | Both games | `R_EITEMS_free` |
| [r_lock.c](r_lock.c) | Both games | `r_lock_get_name_unsafe`, `R_lock_get_name`, `R_lock_ctrl`, `R_thread_get_id_cb` |
| [r_lock_f2.c](r_lock_f2.c) | File 2 only | `R_lockid_new` |
| [r_lock_2_f2.c](r_lock_2_f2.c) | File 2 only | `R_lockids_free` |
| [r_mem.c](r_mem.c) | Both games | `R_set_locked_mem_functions` |
| [r_mem_ctrl.c](r_mem_ctrl.c) | Both games | `R_mem_ctrl` |
| [r_mem_scan.c](r_mem_scan.c) | Both games |  |
| [r_mtime.c](r_mtime.c) | Both games | `R_mtime_set_all` |
| [r_mtime_set.c](r_mtime_set.c) | Both games | `R_mtime_set` |
| [r_rand.c](r_rand.c) | Both games | `R_rand_set_default`, `R_rand_seed`, `R_rand_bytes`, `R_rand_free`, `R_rand_add_entropy` |
| [r_rand_def.c](r_rand_def.c) | Both games | `R_rand_get_default` |
| [r_time.c](r_time.c) | Both games | `R_time_get_offset_func`, `R_time_to_int`, `R_time_get_cmp_func`, `R_time_get_import_func`, `R_time_get_export_func` |
| [r_time_func.c](r_time_func.c) | Both games | `R_time_size` |
| [r_time_scan.c](r_time_scan.c) | Both games | `R_time_from_int` |
| [rc2_enc.c](rc2_enc.c) | Both games |  |
| [rc2_enc_cbc.c](rc2_enc_cbc.c) | Both games |  |
| [rsa_pk1.c](rsa_pk1.c) | Both games | `rsa_padding_add_pkcs1_type_1` |
| [rsa_pk1_check1.c](rsa_pk1_check1.c) | Both games | `rsa_padding_check_pkcs1_type_1` |
| [rsa_pk1_type2.c](rsa_pk1_type2.c) | Both games | `rsa_padding_add_pkcs1_type_2`, `rsa_padding_check_pkcs1_type_2` |
| [rsa_ssl.c](rsa_ssl.c) | Both games | `rsa_padding_add_SSLv23` |
| [rsa_ssl_check.c](rsa_ssl_check.c) | Both games | `rsa_padding_check_SSLv23` |
| [sio_retry.c](sio_retry.c) | Both games | `SIO_fd_non_fatal_error` |
| [sio_retry_1.c](sio_retry_1.c) | Both games | `SIO_sock_non_fatal_error` |
| [time_mi.c](time_mi.c) | Both games | `time_mi_cmp` |
| [time_mi_export.c](time_mi_export.c) | Both games |  |
| [time_mi_import.c](time_mi_import.c) | Both games |  |
| [time_mi_import_mi_import.c](time_mi_import_mi_import.c) | Both games |  |
| [time_mi_import_scan.c](time_mi_import_scan.c) | Both games |  |
| [time_mi_loffset.c](time_mi_loffset.c) | Both games | `time_mi_loffset` |
| [time_mi_offset.c](time_mi_offset.c) | Both games | `time_mi_offset` |
| [time_mi_time.c](time_mi_time.c) | Both games |  |

Made by `tools/signs.py`.
