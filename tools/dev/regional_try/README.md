# Scratch tools for US and PAL functions

These helped to match the last US and PAL functions. They are not checked or maintained. They read your own disc files under
`orig/` and hold no game data.

They expect two folders beside the clone, `../sdata/` (these scripts) and `../sdata/draft/` (a working copy of the source
you are changing), and they run from the clone with its virtual environment active. The clone's results are read from
`config/progress/`.

| Script | What it does |
|---|---|
| `modt.py MODULE [-s SOURCE] [-r DISC]` | Compiles each source of a small program and lists what every open function fits or comes nearest to |
| `var.py DISC SOURCE FUNC=ADDRESS FILE` | Tries the variants in FILE (`=== name`, then Python calls `f(old, new)`) and prints how many instructions differ. 0 fits |
| `gvar.py VERSION SOURCE FUNC=ADDRESS FILE` | The same for the main program and for ee-gcc sources |
| `perm2.py DISC SOURCE FUNC=ADDRESS [-t SECONDS]` | Tries orders of the declarations |
| `ap2.py "HEAD {" FILE VARIANT SOURCE` | Writes the chosen variant into the source |
| `genrows.py VERSION SOURCE...` | Finds where a `regional/` source's functions are on a disc and prints the rows its address list needs |
| `measure.py entry\|names\|literal` | Runs `region_objects.py` with one rule changed and lists what it gains and loses |
| `literal.patch` | The third of those changes, with its test. `measure.py literal` wants the patched file as `../sdata/region_objects_all.py` |

`gvar.py` and `genrows.py` need `tools/compilers` in the draft; `genrows.py` also needs `orig`. Links to the clone's are enough.
