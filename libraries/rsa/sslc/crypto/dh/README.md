# Dh

**You are in:** [start](../../../../README.md) > [libraries](../../../..) > [rsa](../../..) > [sslc](../..) > [crypto](..) > **dh**

**This folder:** Diffie-Hellman key exchange.

Built into NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [dh_meth_new.c](dh_meth_new.c) | Both games | `DH_new_meth` |
| [dh_obj.c](dh_obj.c) | Both games | `DH_set`, `DH_get`, `DH_compute_key`, `DH_params_dup` |
| [dh_size.c](dh_size.c) | Both games | `DH_size` |

Made by `tools/signs.py`.
