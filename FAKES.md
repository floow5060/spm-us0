# Source quality and known issues

A binary match establishes what the compiler emitted. It cannot establish the original source or prove that every input is safe. A **fakematch** uses code such as a dummy branch or artificial stack padding solely to force a binary match. A compiler-specific idiom or unusual bitmask needs context before it can be classified.

## Resolved

| US0 functions | What changed |
|---|---|
| [`evtStop` and `evtStart`](src/evtmgr.c) | Removed the [inherited no-op branches](https://github.com/SeekyCt/spm-decomp/commit/f9426210c342a75e5a345b58ec899537158b503a) that suppressed recursive inlining. The loop now skips inactive entries and entries whose `brotherEntry` points elsewhere before recursing. Both functions retain their original call sites. |
| [`pouchInit` and `pouchReInit`](src/mario_pouch.c) | Their shared helper now accesses the second pouch through `wp2` throughout. The old pointer and getter referred to the same storage. |
| [`pouchSetHp`](src/mario_pouch.c) | Reads the maximum with `pouchGetMaxHp` and applies both bounds through one pouch pointer. The flip timer still depends on the requested HP. |

All five retained their US0 instructions and relocations. The previous pouch accesses referred to the same storage. Their presence alone does not establish a fakematch.

## Open questions

| US0 functions | Evidence and limits |
|---|---|
| [`mapSetMaterialFog` and `mapSetMaterialFogMapObj`](src/mapdrv.c) | The blended path in `blendMapFog` initializes RGB and leaves alpha unset. The callers copy all four bytes. `GXSetFog` uses only RGB, but passing a partly initialized color by value remains a C++ concern. Explicitly setting alpha changed both functions. |
| [`fn_801C8FB0`](src/npcdrv.c) | US0 checks the addresses of animation members embedded in the NPC and its parts. These checks are redundant for valid objects and cannot protect an invalid parent. Removing them changes the instructions. The caller in relF section 1 at offset `0xEAE0` passes the NPC and its embedded animation. Other callers may have different constraints. |

Other examples worth reviewing include [NAND alignment and inlining](src/nandmgr.c) and the [interpolation helper boundaries](src/system.c). These examples do not establish artificial matching.

To report a concern, include the function, US0 location, relevant source and any compiler or caller evidence. Explain what remains uncertain. See [Contributing](CONTRIBUTING.md) for the verification steps.
