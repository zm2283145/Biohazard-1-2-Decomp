# Rsa

**You are in:** [start](../../../../README.md) > [libraries](../../../..) > [rsa](../../..) > [sslc](../..) > [crypto](..) > **rsa**

**This folder:** RSA keys and signatures, and the default RSA and Diffie-Hellman methods.

Built into NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [pk_default_dh.c](pk_default_dh.c) | Both games | `DH_new`, `DH_set_default_meth` |
| [pk_default_rsacb.c](pk_default_rsacb.c) | Both games | `RSA_sign_ASN1_OCTET_STRING`, `RSA_verify_ASN1_OCTET_STRING` |
| [rsa_obj.c](rsa_obj.c) | Both games | `RSA_new`, `RSA_set_default_meth`, `RSA_get`, `RSA_size` |
| [rsa_obj_crypt.c](rsa_obj_crypt.c) | Both games | `RSA_public_encrypt`, `RSA_private_encrypt`, `RSA_public_decrypt` |
| [rsa_obj_new.c](rsa_obj_new.c) | Both games | `RSA_new_meth` |
| [rsa_obj_sign.c](rsa_obj_sign.c) | Both games | `RSA_sign` |
| [rsa_obj_verify.c](rsa_obj_verify.c) | Both games | `RSA_verify` |
| [rsa_pk.c](rsa_pk.c) | Both games | `RSA_flags`, `rsa_get_pk_ctx` |
| [rsa_pk_scan.c](rsa_pk_scan.c) | Both games | `RSA_dup` |

Made by `tools/signs.py`.
