# Japanese retail progress

[File 1](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_654.28) and
[File 2](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_656.92) have separate reports.
One covers nine files and the other covers ten. They share C, but a function earns credit
only in a target that linked it and rebuilt the full retail file byte for byte.

## Reading the bars

* **Code** covers every byte of the configured text ranges. Linked C earns its actual section
  size. Handwritten assembly, drafts, skipped shared definitions, original assembly and gaps
  earn no C bytes. A version-specific C replacement can still match when the shared copy is skipped.
* **Fully linked code** is the subset from source files whose known functions in that target all
  come from matching C. A file with a draft, assembly function or other known fallback gets
  credit for its matching functions but no fully linked bytes. Source files approximate the
  original compilation units. Unknown functions without a source stay in separate units.
* **Data** covers initialized, file-backed data ranges in the split configurations. These include
  some unsplit VU microcode. The current linker takes those sections from retail, so both matched
  and fully linked data are zero. Checking the addresses of jump tables or comparing individual
  constants in NOLOAD sections earns no data credit. Headers, ELF tails and BSS are outside both bars.
* **Functions** includes sized retail labels and additional functions with a verified linked
  section, especially reused HTTPS code in DNAS. The [upstream tables](../PROGRESS.md) count
  sized labels only, exclude the original handwritten routines and treat 37 assembly routines
  in C files in each main executable as C. ByteMatch leaves those routines out of the C numerator.

Choose an executable or overlay to see its code and data together. Game code, Sony SDK,
middleware, runtime and subsystem filters use source paths and symbol families. Mixed files
use the most common classification in the unit. These are estimates. The filters overlap,
so adding their totals would double-count code. Shared and reused library filters show where
the measured code comes from. The same library can occupy bytes in several different overlays.

## Updating progress

With the normal Linux build prerequisites and both Japanese games configured, run from the root
of a clean build environment with the project virtual environment active.

```sh
python configure.py f1 f2 --compilers
python -I tools/bytematch.py build
python -I tools/bytematch.py stage
python -I tools/bytematch.py ci
python -I tests/test_bytematch.py
python -I tools/firewall.py
```

From a Windows checkout, `bash tools/verify_retail.sh` in WSL runs the private build in a
fresh Linux directory and copies the verified results back to `build/bytematch/`. Run
`stage` and `ci` in the checkout using the project's Python environment. Review and commit
the two CSVs and manifest under `config/progress/` with the source changes.

The private build checks all retail SHA-1s and byte comparisons. It records a source digest,
function names, addresses, sizes, source paths, flags and hashes. The draft flag comes from
scanning conditional blocks. It helps locate work and never awards credit. The skip flag
applies to the shared definition even when another source supplies the function.

On a push to this fork's `main`, GitHub Actions checks the metadata against the inputs,
regenerates the objdiff v2 JSON and compares both SHA-256 hashes with the local results.
CI has no discs and cannot independently verify the retail link. It uploads only `report.json`
in each of `SLPM_654.28_report` and `SLPM_656.92_report`, following the
[ByteMatch artifact format](https://bytematch.dev/docs/getting-started). A stale source digest,
unexpected fields, overlapping functions or a changed report hash stop publication.
