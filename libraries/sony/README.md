# Sony

**You are in:** [start](../README.md) > [libraries](..) > **sony**

**This folder:** Sony: the PlayStation 2 libraries and online services.

Built into the main executable, NETWK.BIN, NETHTTP.BIN, NETDNAS.BIN, the disc check installer (File 2). A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [dnas/](dnas) | Sony's online disc check (DNAS) | 54 |
| [libcdvd/](libcdvd) | The disc drive | 32 |
| [libdbc/](libdbc) | Controller ports | 26 |
| [libdev/](libdev) | The vector units' debug access | 50 |
| [libdma/](libdma) | Moving data by DMA | 31 |
| [libgraph/](libgraph) | The graphics synthesiser | 23 |
| [libhttp/](libhttp) | Sony's web pages library (HTTP) | 167 |
| [libipu/](libipu) | The image processing unit | 7 |
| [libkernl/](libkernl) | The PlayStation 2 kernel: threads, interrupts, modules, files | 301 |
| [libmc/](libmc) | Memory cards | 10 |
| [libmc2/](libmc2) | Memory cards, the second library, with its file system | 150 |
| [libmpeg/](libmpeg) | Sony's MPEG video | 132 |
| [libnetcnfif/](libnetcnfif) |  | 38 |
| [libpad2/](libpad2) | Controllers, the second library | 12 |
| [libscf/](libscf) | The console's own settings: language, clock | 14 |
| [libusbkb/](libusbkb) | USB keyboards | 36 |
| [libvib/](libvib) | Controller vibration | 1 |
| [libvu0/](libvu0) | Vector maths on the vector unit | 64 |
| [loadfile/](loadfile) | Loading modules | 2 |
| [medius/](medius) | Sony's online game library | 1 |
| [netgui/](netgui) | Sony's network settings screens and network configuration library (netcnfif) | 21 |
| [not_identified/](not_identified) | Sony code whose library nobody has worked out | 79 |

## Files here

| File | Game | Functions |
|---|---|---|
| [sdk_runtime_tables_f1.c](sdk_runtime_tables_f1.c) | File 1 only |  |
| [sdk_runtime_tables_f2.c](sdk_runtime_tables_f2.c) | File 2 only |  |

Made by `tools/signs.py`.
