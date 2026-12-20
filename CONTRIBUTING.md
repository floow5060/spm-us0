# Contributing to US0

Contributions target **R8PE01 revision 0**. A change can cover a research note, a header correction or a single function. Check the [subsystem table](docs/COVERAGE.md) and existing issues before starting.

## Submit a focused change

1. Branch from `main`. Use `src/` or `rel/` for game code and `spm-headers/include/` or `spm-headers/decomp/` for public headers. For a note, choose a path such as `notes/collision.md`. Propose changes to build files, symbols, splits, vendor code, tools or metrics in an issue. See [accepted changes](docs/SCREENING.md#accepted-changes).
2. Describe what you observed, where you found it and what remains uncertain. For example, give the US0 address or REL section offset, name the callers you checked and explain which field accesses support your interpretation.
3. For code, follow the [source-quality guide](.agents/skills/spm-us0-source-quality/SKILL.md), `.editorconfig` and `.clang-format`. Run the [offline checks](README.md#start-without-game-data) on your work and explain new findings separately from inherited ones.
4. Fill in the [PR template](.github/pull_request_template.md). Include tests, limitations, AI assistance, borrowed code, revisions, changes and [licensing](NOTICE.md). Submit only material you can redistribute. Keep binaries, disassembly dumps, extracted data, leaked sources, credentials, private logs and generated reports out of PRs.

Check `us0/screen` on your latest commit. A pass means the change is ready for human review. If you couldn’t test a build, say so. A research note needs no build or match claim.

See also the [upstream conventions](https://github.com/SeekyCt/spm-decomp/blob/07bef6d34fe8ae6db793adbd46769501d551928e/CONTRIBUTING.md) and [header guide](https://github.com/SeekyCt/spm-headers/blob/362e1352de5d31dc8519f8d95b2565a97390754a/CONTRIBUTING.md).

## Independent verification

Review diffs as text. Never run untrusted PR code on personal hardware or expose private inputs to CI. Test reviewed changes in a disposable, offline, credential-free environment with trusted tools and a [clean US0 build](README.md#reproduce-the-build-on-windows).

Before crediting a match, compare all previously matched functions by module, address, name and size. Inspect the affected objdiff units and instructions outside relocations. Verify branch targets, symbol identities, literals, high/low pairs, tables, SDA and REL records. Check complete object sections and data before changing link status. Verify both binaries, DTK diff and imports. Assess readability, attribution and matching separately.
