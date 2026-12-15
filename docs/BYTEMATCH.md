# Retail progress

| Title | Release | ByteMatch | Files |
| --- | --- | --- | ---: |
| Biohazard Outbreak | Japan 1.04 | [SLPM_654.28](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_654.28) | 9 |
| Resident Evil Outbreak | USA 1.01 | [SLUS_207.65_v1.01](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_207.65_v1.01) | 10 |
| Resident Evil Outbreak | USA 2.00 | [SLUS_207.65_v2.00](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_207.65_v2.00) | 10 |
| Resident Evil Outbreak | Europe / Australia 1.01 | [SLES_515.89](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLES_515.89) | 5 |
| Biohazard Outbreak File #2 | Japan 1.03 | [SLPM_656.92](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_656.92) | 10 |
| Resident Evil Outbreak File #2 | USA 1.05 | [SLUS_209.84](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_209.84) | 10 |
| Resident Evil Outbreak File #2 | Europe 1.02 | [SLES_533.19](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLES_533.19) | 15 |

The Japanese builds share C. A function earns credit only in a target that linked it and
rebuilt the full retail file byte for byte.

The US and PAL reports track the main executable and every program overlay on each disc.
Both US revisions of the first game share a serial. Their version suffixes keep them separate.
The US gameplay links use existing matching C. A function earns its own code size only after
linking at its US address and passing a comparison of the complete unpacked gameplay overlay.
The original disc files are checked separately. Bytes carried over from retail earn no credit.
Both PAL releases still show measured sizes only. The PAL release of File #2 includes five
language overlays.

For these versions, the main executable's text ends at the first VU program. The rest of
the file-backed load segment counts as data. Overlay sizes come from the MWo3 headers
after decompression. The pairs in `config/bytematch.json` list code and data bytes in that order.
Run `python -I tools/region_progress.py --verify` with the five discs' program files under
`orig/<version>/` to check every SHA-1 and size against that inventory.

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

The US function inventory covers the gameplay overlay only. It uses direct jump and call
targets, aligned starts after returns and tail calls, and verified link addresses. Unnamed
ranges may include padding or more than one function. Treat those counts as provisional.
The code and data bars still cover all modules. A US source file earns fully linked credit
only if every known gameplay function in its Japanese source inventory also links in the US
revision. Data and unlinked instructions always stay outside that credit.

Choose an executable or overlay to see its code and data together. Game code, Sony SDK,
middleware, runtime and subsystem filters use source paths and symbol families. Mixed files
use the most common classification in the unit. These are estimates. The filters overlap,
so adding their totals would double-count code. Shared and reused library filters show where
the measured code comes from. The same library can occupy bytes in several different overlays.

## Updating Japanese progress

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

## Updating US gameplay

After staging Japanese progress, place each US program file under its own version in
`orig/`. Use the same Linux environment and compiler installation as the Japanese build.

```sh
python -I tools/us_gameplay.py
python -I tools/region_progress.py --stage-us
python -I tools/region_progress.py
```

Keep the Japanese gameplay overlay and main executable under `orig/` as well. The verifier
checks their hashes and uses them to identify US call destinations and tables when a single
caller supplies an address. Without those files, functions that need this evidence stay
uncredited. The verifier checks the linked US bytes and the source object for every credited
function. Identifying a call destination or a table awards no credit by itself.

The first command builds each gameplay overlay and writes private results under
`build/us/<version>/`. Staging verifies the US discs and records only function metadata
and hashes in the three US CSVs and `config/progress/us.json`. Review these with the
source changes. Run the last command without discs to reproduce the three US and two
PAL reports from the metadata. Use `--verify` to check the five discs as well.

For a fresh WSL build of both Japanese games and all three US gameplay overlays, use
`bash tools/verify_retail.sh --us`. It copies the private reports back to the checkout.
Run `python tools/bytematch.py stage` followed by `python tools/region_progress.py --stage-us`
there to refresh both sets of progress files.

## Continuous integration

On a push to this fork's `main`, GitHub Actions checks the metadata against the inputs,
regenerates the Japanese objdiff v2 JSON and compares both SHA-256 hashes with the local results.
CI has no discs and cannot independently verify the retail link. It checks the three US reports
against their hashes, generates the two PAL reports from their inventories and uploads only
`report.json` in each of seven `<version>_report` artifacts, following the
[ByteMatch artifact format](https://bytematch.dev/docs/getting-started). A stale source digest,
unexpected fields, overlapping functions or a changed report hash stop publication.
