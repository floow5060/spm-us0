# Provenance and redistribution

This project builds on [SeekyCt/spm-decomp](https://github.com/SeekyCt/spm-decomp) and the community work credited below. AI assistance was used for source reconstruction, symbol and file boundary research, library adaptations, documentation and tooling. Compiler comparisons check binary output. They cannot establish original authorship or intent.

The [root CC0 dedication](LICENSE) applies to original project work where contributors can grant those rights. Component-specific terms take precedence. Retain the applicable notices when reusing code.

| Paths | Source and terms |
|---|---|
| src, rel, config/US0, build conventions | [SeekyCt/spm-decomp and contributors](https://github.com/SeekyCt/spm-decomp/tree/07bef6d34fe8ae6db793adbd46769501d551928e) under CC0, with local US0 changes and the exceptions below. See the upstream history for individual contributions. |
| spm-headers/include and decomp | [SeekyCt/spm-headers](https://github.com/SeekyCt/spm-headers/tree/362e1352de5d31dc8519f8d95b2565a97390754a) with US0 edits. Retain both [include MIT](spm-headers/include/LICENSE.md) and [decomp MIT](spm-headers/decomp/LICENSE.md) notices. Some NW4R declarations credit kiwi515 and OGWS. Mod and linker trees are omitted. |
| TTYD-derived portions | [doldecomp/ttyd at 62131fc](https://github.com/doldecomp/ttyd/tree/62131fc31866f85a12e4817a8dc37f0c25eb5f8c). Preserve the [NWPlayer123 MIT notice](LICENSE-ttyd.txt) and inline attribution, including pliplupp. See source comments in animdrv, hitdrv, icondrv, mapdrv, mobjdrv, msgdrv, offscreen, shadowdrv, system and winmgr. |
| libs/forecast | [Forecast source revision and adaptations](libs/forecast/README.md), [CC0](libs/forecast/LICENSE), Broadcom and Android Open Source Project notices where present. |
| libs/ogws | [OGWS source revision and adaptations](libs/ogws/README.md), [CC0](libs/ogws/LICENSE), embedded Sun fdlibm permissions and Broadcom terms. Retain credits to Dolphin for DSP mailbox constants and AX command IDs. These are protocol definitions. WUD.c excludes firmware and installation data. Only external declarations remain, and the partial object is never linked. |
| libs/petari | [Petari source revision and adaptations](libs/petari/README.md), [CC0](libs/petari/LICENSE). No DSP microcode is supplied. |
| configure.py and tools | Upstream project tooling based on [dtk-template b0eff0a](https://github.com/encounter/dtk-template/tree/b0eff0abd44be06aa857e62368fc9986bcb3a86d), CC0. Google ninja_syntax.py and applicable BTE sources retain [Apache 2.0](LICENSES/Apache-2.0.txt) and the component NOTICE files. |
| US0 verification, review policy, skill and documentation | Original project tooling and documentation under CC0. |

The upstream project also credits PistonMiner, Zephiles, Jdaster64, Jasper, NWPlayer123, Malleo, SolidifiedGaming, Diagamma, the Paper Mario decompilation community, asm-differ, decomp-toolkit and dtk-template contributors. See [coverage](README.md#coverage) for the US0 results.

Three MSL headers with open_rvl and Xenoblade references are excluded because redistribution rights are unclear. Use only authorized local copies of inputs and tools. These licenses do not cover Nintendo content. The game's names and marks remain with their owners. Report attribution or rights issues through [SECURITY.md](SECURITY.md).
