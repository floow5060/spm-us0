# Super Paper Mario · US0

This independent, AI-assisted research project builds on the code, headers and research from **[SeekyCt/spm-decomp](https://github.com/SeekyCt/spm-decomp)**. It targets the North American Wii release of Super Paper Mario (US0, R8PE01, disc 0, revision 0).

Studying the source and contributing research do not require a disc. Rebuilding and verifying the game require your own US0 inputs and an authorized toolchain.

[Subsystem coverage](docs/COVERAGE.md) · [Contribute](CONTRIBUTING.md) · [Review policy](docs/SCREENING.md) · [Credits and licenses](NOTICE.md) · [Security](SECURITY.md)

## Coverage

<!-- us0-progress:start -->
[![Overall strict 60.00%](docs/progress/overall.svg)](docs/COVERAGE.md) [![SPM strict 57.63%](docs/progress/game.svg)](docs/COVERAGE.md) [![Overall linked 4.13%](docs/progress/linked.svg)](docs/COVERAGE.md) [![Strict functions 7,317 / 10,182](docs/progress/functions.svg)](docs/COVERAGE.md)

The whole program includes game and library code. Each row uses its own byte total.

| Code | Strict matched bytes | Strict coverage | Linked coverage |
|---|---:|---:|---:|
| Whole program | 2,122,480 / 3,537,380 | 60.001470% | 4.126105% |
| SPM game code | 1,570,344 / 2,724,724 | 57.633140% | 3.490262% |
| SDK | 192,260 / 312,040 | 61.613896% | 5.333932% |
| Runtime | 55,064 / 84,612 | 65.078239% | 17.779984% |
| Middleware | 304,812 / 416,004 | 73.271411% | 4.607648% |

Of 10,182 functions, 7,317 match, including 5,371 of 6,842 game functions. The build links 145,956 bytes across 598 functions from complete source units. No provisional matches are counted.
<!-- us0-progress:end -->

- **Strict matching** counts functions with an exact objdiff result that pass the project’s instruction and relocation checks. A partial source file can contain matching functions.
- **Linked coverage** counts code from complete source units used in the final build. The build still uses original objects for incomplete units.

A binary match can still involve an uncertain type or a compiler workaround. See [FAKES.md](FAKES.md) for the event and pouch fixes, open fog and NPC questions, and reporting instructions.

## Start without game data

The [coverage map](docs/COVERAGE.md) summarizes mapped code by subsystem. Contributions can include [research notes](CONTRIBUTING.md) about callers or uncertain fields.

From a trusted checkout, use Python 3.10 or later to run the offline tests and scan a source file. Substitute your own file for `src/mario.c`.

```powershell
python -I -B tests/test_review.py
python -I -B tests/test_progress.py
python -I -B .agents/skills/spm-us0-source-quality/scripts/quality.py --details src/mario.c
```

The tests exercise the screening policy and progress tools. The scanner flags potential source issues for review. Binary verification requires the local build below. Never run untrusted PR code or workflows on a personal machine.

## Reproduce the build on Windows

Use Git, Python 3.10 or later and 64-bit Windows. Open PowerShell in a clean, trusted checkout with a short path without spaces. US0 is the only supported target.

1. Create a virtual environment and keep it active for the remaining steps.

   ```powershell
   python -m venv .venv
   .\.venv\Scripts\Activate.ps1
   python -m pip install ninja pyelftools==0.32
   ```

2. Work from a copy of your own US0 disc. Choose one input method.
   - **Extracted files** — Supply `orig/US0/sys/main.dol` and the decompressed REL at `orig/US0/files/rel/relF/nlzss`. This is the method used to verify the results above.
   - **RVZ** — Place a copy at `orig/US0/R8PE01.rvz`. The wrapper checks the header and DTK prepares the inputs. This path was not tested for this revision of the project.

3. Supply the three MSL headers listed in [private-headers.json](private-headers.json) from an authorized local copy of [SeekyCt/spm-decomp at 07bef6d](https://github.com/SeekyCt/spm-decomp/tree/07bef6d34fe8ae6db793adbd46769501d551928e). Pass the directory containing `spm-headers/include/msl/`. For a neighboring checkout, run

   ```powershell
   python tools/import_headers.py "..\spm-decomp"
   ```

   The helper normalizes line endings and checks the SHA-256 hashes before copying. Keep these headers private.

4. Install the tools below at the indicated paths. The wrapper does not download them.

| Local path | Dependency |
|---|---|
| `build/tools/dtk.exe` | [decomp-toolkit](https://github.com/encounter/decomp-toolkit/releases/tag/v1.8.0) 1.8.0 |
| `build/tools/objdiff-cli.exe` | [objdiff CLI](https://github.com/encounter/objdiff/releases/tag/v3.5.1) 3.5.1 |
| `build/tools/objdiff.exe` | Optional objdiff GUI |
| `build/tools/sjiswrap.exe` | [sjiswrap](https://github.com/encounter/sjiswrap/releases/tag/v1.2.2) 1.2.2 |
| `build/binutils/` | [GC/Wii binutils](https://github.com/encounter/gc-wii-binutils/releases) 2.42-1, including powerpc-eabi-nm.exe and powerpc-eabi-as.exe |
| `build/compilers/GC/` | MWCC directories `2.7`, `3.0a3`, `3.0a5`, `3.0a5.2`, with companion DLLs and 3.0a5.2 mwldeppc.exe. Configuration reference tag 20251118. |

### Build and verify

```powershell
python us0.py diagnostics
python verify.py
python tools/coverage_table.py
```

The first command builds the comparison objects, generates the objdiff report, checks hashes, runs DTK diff and audits imports. The verifier regenerates the report, checks the final bytes, instructions and relocations, and writes `.us0/metrics.json`. The last command checks subsystem totals and prints the table.

| Output | Reference SHA-1 |
|---|---|
| `build/US0/main.dol` | `4669c63d8365dfdced78e5c1518fe2a3f915a0c6` |
| `build/US0/relF/relF.rel` | `bcbc0bcd790d8399a5778507e949574441fe56a7` |

Use a fresh build with Python assertions enabled for verification. Check local addresses and high/low relocation pairs independently. Never trust a submitted build directory. Keep inputs, logs, generated headers and outputs private.

For day-to-day work, use `python us0.py build`, `python us0.py progress` or `python us0.py objdiff`. The progress command reports raw objdiff results before independent verification.

### Refresh the progress display

On a trusted local build, run `python tools/update_progress.py --check` to compare the published figures with the build or `python tools/update_progress.py --write` to refresh them. Both commands run US0 diagnostics, independent verification and the subsystem checks. Only the write option updates the README, badges and [coverage map](docs/COVERAGE.md). Review the generated diff before committing. PR screening does not calculate coverage.

## Credits and scope

[NOTICE.md](NOTICE.md) lists upstream revisions, licenses and the scope of AI assistance. This project is independent of Nintendo and Intelligent Systems. It distributes no game binaries, extracted assets, firmware, SDK packages or compiler binaries. The project licenses grant no rights to the game.
