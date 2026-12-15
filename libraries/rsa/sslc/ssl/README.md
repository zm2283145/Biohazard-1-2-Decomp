# Ssl

**You are in:** [start](../../../README.md) > [libraries](../../..) > [rsa](../..) > [sslc](..) > **ssl**

**This folder:** The SSL and TLS protocol: contexts, connections, handshakes.

Built into NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [s2_cipher.c](s2_cipher.c) | Both games |  |
| [s2_clnt.c](s2_clnt.c) | Both games |  |
| [s2_clnt_get_server_hello.c](s2_clnt_get_server_hello.c) | Both games |  |
| [s2_clnt_set_certificate.c](s2_clnt_set_certificate.c) | Both games |  |
| [s2_enc.c](s2_enc.c) | Both games |  |
| [s2_lib.c](s2_lib.c) | Both games | `ssl2_default_timeout` |
| [s2_lib_buf.c](s2_lib_buf.c) | Both games |  |
| [s2_lib_cipher.c](s2_lib_cipher.c) | Both games |  |
| [s2_lib_keymat.c](s2_lib_keymat.c) | Both games |  |
| [s2_lib_new.c](s2_lib_new.c) | Both games |  |
| [s2_mac.c](s2_mac.c) | Both games |  |
| [s2_pkt.c](s2_pkt.c) | Both games |  |
| [s2_pkt_write.c](s2_pkt_write.c) | Both games |  |
| [s3_both.c](s3_both.c) | Both games |  |
| [s3_both_bufs.c](s3_both_bufs.c) | Both games |  |
| [s3_both_cert.c](s3_both_cert.c) | Both games |  |
| [s3_both_cert_scan.c](s3_both_cert_scan.c) | Both games |  |
| [s3_both_cert_ssl_verify_alarm_type.c](s3_both_cert_ssl_verify_alarm_type.c) | Both games |  |
| [s3_both_output_cert_chain.c](s3_both_output_cert_chain.c) | Both games |  |
| [s3_clnt.c](s3_clnt.c) | Both games |  |
| [s3_clnt_connect.c](s3_clnt_connect.c) | Both games |  |
| [s3_clnt_get_server_certificate.c](s3_clnt_get_server_certificate.c) | Both games |  |
| [s3_clnt_send_client_key_exchange.c](s3_clnt_send_client_key_exchange.c) | Both games |  |
| [s3_enc.c](s3_enc.c) | Both games |  |
| [s3_enc_cipher_state.c](s3_enc_cipher_state.c) | Both games |  |
| [s3_enc_enc.c](s3_enc_enc.c) | Both games |  |
| [s3_enc_generate_master_secret.c](s3_enc_generate_master_secret.c) | Both games |  |
| [s3_enc_mac.c](s3_enc_mac.c) | Both games |  |
| [s3_enc_scan.c](s3_enc_scan.c) | Both games |  |
| [s3_enc_setup_key_block.c](s3_enc_setup_key_block.c) | Both games |  |
| [s3_enc_ssl3_alert_code.c](s3_enc_ssl3_alert_code.c) | Both games |  |
| [s3_lib.c](s3_lib.c) | Both games | `ssl3_default_timeout`, `sslv3_base_method`, `ssl3_num_ciphers` |
| [s3_lib_choose_cipher.c](s3_lib_choose_cipher.c) | Both games |  |
| [s3_lib_cipher.c](s3_lib_cipher.c) | Both games |  |
| [s3_lib_clear.c](s3_lib_clear.c) | Both games |  |
| [s3_lib_ctrl.c](s3_lib_ctrl.c) | Both games |  |
| [s3_lib_ctx_ctrl.c](s3_lib_ctx_ctrl.c) | Both games |  |
| [s3_lib_get_cipher_by_char.c](s3_lib_get_cipher_by_char.c) | Both games |  |
| [s3_lib_new.c](s3_lib_new.c) | Both games |  |
| [s3_lib_write.c](s3_lib_write.c) | Both games |  |
| [s3_pkt.c](s3_pkt.c) | Both games |  |
| [s3_pkt_read_bytes.c](s3_pkt_read_bytes.c) | Both games |  |
| [s3_rbuf.c](s3_rbuf.c) | Both games |  |
| [s23_clnt.c](s23_clnt.c) | Both games |  |
| [s23_lib.c](s23_lib.c) | Both games | `ssl_return_zero`, `ssl23_default_timeout` |
| [s23_pkt.c](s23_pkt.c) | Both games |  |
| [ssl_cert_type.c](ssl_cert_type.c) | Both games |  |
| [ssl_cert_verify.c](ssl_cert_verify.c) | Both games |  |
| [ssl_ciph.c](ssl_ciph.c) | Both games |  |
| [ssl_ciph_create_cipher_list.c](ssl_ciph_create_cipher_list.c) | Both games |  |
| [ssl_ciph_description.c](ssl_ciph_description.c) | Both games |  |
| [ssl_ciph_scan.c](ssl_ciph_scan.c) | Both games |  |
| [ssl_clear.c](ssl_clear.c) | Both games |  |
| [ssl_clear_internal.c](ssl_clear_internal.c) | Both games |  |
| [ssl_connect_state.c](ssl_connect_state.c) | Both games |  |
| [ssl_evp.c](ssl_evp.c) | Both games | `SSL_EVP_PKEY_bits`, `SSL_EVP_PKEY_missing_parameters`, `SSL_EVP_PKEY_key_type` |
| [ssl_lib.c](ssl_lib.c) | Both games |  |
| [ssl_lib_access.c](ssl_lib_access.c) | Both games |  |
| [ssl_lib_appvfy.c](ssl_lib_appvfy.c) | Both games |  |
| [ssl_lib_cache.c](ssl_lib_cache.c) | Both games |  |
| [ssl_lib_ciplist.c](ssl_lib_ciplist.c) | Both games |  |
| [ssl_lib_ctrl.c](ssl_lib_ctrl.c) | Both games |  |
| [ssl_lib_ctrl_ctrl.c](ssl_lib_ctrl_ctrl.c) | Both games |  |
| [ssl_lib_ctx.c](ssl_lib_ctx.c) | Both games |  |
| [ssl_lib_ctx_ctx_new.c](ssl_lib_ctx_ctx_new.c) | Both games |  |
| [ssl_lib_ctxctrl.c](ssl_lib_ctxctrl.c) | Both games |  |
| [ssl_lib_ctxctrl_ctx_ctrl.c](ssl_lib_ctxctrl_ctx_ctrl.c) | Both games |  |
| [ssl_lib_dsa.c](ssl_lib_dsa.c) | Both games | `SSL_enable_DSA`, `SSL_enable_DH` |
| [ssl_lib_exidx.c](ssl_lib_exidx.c) | Both games |  |
| [ssl_lib_feature.c](ssl_lib_feature.c) | Both games | `SSL_feature_reset` |
| [ssl_lib_hshake.c](ssl_lib_hshake.c) | Both games |  |
| [ssl_lib_io.c](ssl_lib_io.c) | Both games |  |
| [ssl_lib_ok.c](ssl_lib_ok.c) | Both games |  |
| [ssl_lib_setvfy.c](ssl_lib_setvfy.c) | Both games |  |
| [ssl_lib_time.c](ssl_lib_time.c) | Both games | `SSL_enable_time` |
| [ssl_lib_version.c](ssl_lib_version.c) | Both games |  |
| [ssl_rsa_ctx_cert_file.c](ssl_rsa_ctx_cert_file.c) | Both games |  |
| [ssl_sess.c](ssl_sess.c) | Both games |  |
| [ssl_sess_clear_bad.c](ssl_sess_clear_bad.c) | Both games |  |
| [ssl_sess_get_new_session.c](ssl_sess_get_new_session.c) | Both games |  |
| [ssl_sess_get_prev_session.c](ssl_sess_get_prev_session.c) | Both games |  |
| [ssl_sess_session_new.c](ssl_sess_session_new.c) | Both games | `SSL_SESSION_new` |
| [ssl_sess_timeout.c](ssl_sess_timeout.c) | Both games |  |
| [ssl_set_pkey.c](ssl_set_pkey.c) | Both games |  |
| [t1_enc.c](t1_enc.c) | Both games |  |
| [t1_enc_change_cipher_state.c](t1_enc_change_cipher_state.c) | Both games |  |
| [t1_enc_enc.c](t1_enc_enc.c) | Both games |  |
| [t1_enc_key_block.c](t1_enc_key_block.c) | Both games |  |
| [t1_enc_mac.c](t1_enc_mac.c) | Both games |  |
| [t1_enc_master_secret.c](t1_enc_master_secret.c) | Both games |  |
| [t1_enc_scan.c](t1_enc_scan.c) | Both games |  |
| [t1_enc_scan2.c](t1_enc_scan2.c) | Both games |  |
| [t1_enc_scan3.c](t1_enc_scan3.c) | Both games |  |
| [t1_enc_setup_key_block.c](t1_enc_setup_key_block.c) | Both games |  |
| [t1_enc_tls1_alert_code.c](t1_enc_tls1_alert_code.c) | Both games |  |
| [t1_lib.c](t1_lib.c) | Both games | `tls1_default_timeout`, `tlsv1_base_method` |

Made by `tools/signs.py`.
