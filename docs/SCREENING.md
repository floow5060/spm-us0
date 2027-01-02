# Pull request screening

Check **`us0/screen` on the latest PR commit**. The `ready-for-review` label helps reviewers find submissions that passed static checks. Human reviewers still need to assess safety, readability, licensing and binary equivalence.

## Accepted changes

- Use UTF-8 text and simple ASCII paths. Source and public headers may use `.c`, `.cpp`, `.h` or `.hpp` under `src/`, `rel/`, `spm-headers/include/` or `spm-headers/decomp/`. Private headers are excluded. Notes use `notes/<name>.md` with lowercase letters, digits, hyphens or underscores.
- Keep changes within 32 files, 512 KiB per file, 2 MiB of old and new content combined and 2,048 characters per line. The gate blocks deletions, executable modes, links, submodules and other paths.
- Open an issue for changes to tools, workflows, licenses, tests, configuration or metrics.

## Owner releases

The project owner can submit larger updates from a branch in this repository. The gate checks
the owner's GitHub account ID, the PR author, the event sender and the source repository.
It applies the exception when the owner opens, updates, reopens or marks their own PR ready.
Forks and contributor PRs always use the limits above.

Owner updates may include US0 main and REL splits, main symbols, headers in `include/rel/`,
build configuration, coverage groups, published figures and the project's MWCC inlining directives.
The 512 KiB file limit still applies except for `config/US0/symbols.txt` (4 MiB). A top-level
`.c` file in `src/` or `rel/` can be deleted only when the same update removes its entry from
the corresponding split list.

The scanner recognizes C comparisons such as `i < script->count` in owner source changes.
It still checks comments and strings for scripts. Workflows, screening code, verification
scripts and reference hashes remain protected. Coverage requires independent verification.

## Interpreting results

The [policy](../ci/policy.py) compares old and new [scanner findings](../.agents/skills/spm-us0-source-quality/SKILL.md) and checks for payloads split across literals. Explain new warnings in the PR. If a check seems wrong, open an issue with a safe example. Keep the source readable.

| Signal | How the gate responds |
|---|---|
| Assembly substitutes, encoded instructions, matching switches, forced placement, barriers or stack padding | Blocks the change |
| Binary signatures, suspicious payloads, scripts, credentials, private paths, unsafe includes or submitted results | Blocks the change |
| Constant arrays with 24–512 integers in a bounded arithmetic progression, or the exact RFCOMM CRC-8 table | Flags the table for review. Other dense tables may be blocked. |
| Recognized alignment, packing and diagnostic annotations | Flags compiler and ABI effects for review. Unknown, combined or section attributes may be blocked. |
| Metric names in plain research prose | Flags terminology for review. Submitted results and numerical coverage claims may be blocked. |
| Volatile access, addresses, offsets, casts, temporaries or unusual control flow | Flags hardware access, layout and compiler behavior for review. |

Static checks can miss macro indirection, split literals and undefined behavior. Preserve warnings about possible artificial matches, such as those in [GX attribute handling](../libs/ogws/src/revolution/GX/GXAttr.c), until evidence resolves them. [FAKES.md](../FAKES.md) distinguishes resolved cases from open questions. A byte match alone cannot establish the original expression.

For related guidance, see the [SMS project](https://github.com/doldecomp/sms/blob/main/AGENTS.md) and [Zelda decompilation guide](https://github.com/zeldaret/mm/blob/main/docs/tutorial/beginning_decomp.md).

## Trust boundary

The [workflow](../.github/workflows/review.yml) runs trusted base code under [pull_request_target](https://docs.github.com/en/actions/reference/security/securely-using-pull_request_target) with a pinned checkout action. Only the read-only screening job inspects proposed blobs. It checks ancestry, [complete Git trees](https://docs.github.com/en/rest/git/trees), modes, lengths and object IDs. It never imports, builds or runs submitted files. Two separate jobs manage the status and label. No job needs game inputs.

The [gate](../ci/gate.py) compares final trees. Review the entire diff and squash changes to avoid importing intermediate history. Updates, closure, drafts and failures invalidate readiness. Cancellations, stale heads and API errors can interrupt label cleanup. Verify the exact head and repeat screening if needed. Follow [independent verification](../CONTRIBUTING.md#independent-verification) before crediting a match.
