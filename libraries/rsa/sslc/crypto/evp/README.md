# Evp

**You are in:** [start](../../../../README.md) > [libraries](../../../..) > [rsa](../../..) > [sslc](../..) > [crypto](..) > **evp**

**This folder:** EVP: one interface to the ciphers and digests.

Built into NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [e_cbc_3d.c](e_cbc_3d.c) | Both games | `EVP_des_ede_cbc` |
| [e_cbc_d.c](e_cbc_d.c) | Both games |  |
| [e_cbc_r2.c](e_cbc_r2.c) | Both games |  |
| [e_null.c](e_null.c) | Both games | `EVP_rc4` |
| [e_rc4.c](e_rc4.c) | Both games | `EVP_rc4_40` |
| [encode.c](encode.c) | Both games |  |
| [evp_bytes_to_key.c](evp_bytes_to_key.c) | Both games |  |
| [evp_enc2.c](evp_enc2.c) | Both games |  |
| [evp_enc_ctxnew.c](evp_enc_ctxnew.c) | Both games | `EVP_CIPHER_CTX_new` |
| [evp_enc_dec.c](evp_enc_dec.c) | Both games |  |
| [evp_encrypt_update.c](evp_encrypt_update.c) | Both games |  |
| [evp_key.c](evp_key.c) | Both games | `EVP_get_pw_prompt` |
| [evp_lib.c](evp_lib.c) | Both games |  |
| [evp_lib_iv.c](evp_lib_iv.c) | Both games |  |
| [evp_lib_scan.c](evp_lib_scan.c) | Both games |  |
| [evp_md.c](evp_md.c) | Both games |  |
| [evp_md_ctx_new.c](evp_md_ctx_new.c) | Both games | `EVP_MD_CTX_new` |
| [evp_md_init.c](evp_md_init.c) | Both games |  |
| [names.c](names.c) | Both games | `EVP_OBJ_cleanup` |
| [p_lib.c](p_lib.c) | Both games |  |
| [p_sign.c](p_sign.c) | Both games |  |
| [p_verify.c](p_verify.c) | Both games |  |

Made by `tools/signs.py`.
