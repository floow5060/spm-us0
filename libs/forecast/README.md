# Forecast library sources

These files come from [doldecomp/forecast at 92a5782](https://github.com/doldecomp/forecast/tree/92a5782ad2ffd30b4d84c17ac9777d696b5a2f17) under its [CC0 dedication](LICENSE). Retain file-level credits, Broadcom and Bluedroid change histories, license markers and Apache 2.0 notices in [src](src/revolution/BTE/NOTICE) and [include](include/revolution/BTE/NOTICE). US0 edits include comment clarifications in the marked BTE files.

AI-assisted compiler comparisons guided the selection and adaptation of shared library code. The US0 build keeps the upstream C conventions and linkage. See [configure.py](../../configure.py) for the object list and compiler settings.

## US0 adaptations

- MSL C uses MWCC 3.0a3 except for scanf (3.0a5) and printf (3.0a5.2). Revolution uses 3.0a5.2 and MetroTRK uses 2.7. The source subset includes allocation, search, string, CircleBuffer and Home Menu routines. The printf and scanf changes concern object boundaries and jump tables.
- The build omits the artificial end padding in hcicmds.c and uses declarations for unused assembly helpers. The decomp.h compatibility header comes from [OGWS](../ogws/README.md) with the Forecast include guard. Forced retention macros emit nothing.
- SI and GXDraw use the Forecast implementations. Three frame drawing methods also appear in the [OGWS adaptation](../ogws/README.md). The Pane field order follows the [OGWS header](../ogws/include/nw4r/lyt/lyt_pane.h) under CC0.
- WPAD uses eight extension queue slots and 24 standard slots. The store at 0x802CC8A0 sets capacity at offset 0x5F4. Speaker control writes 0x08. The DPD callback copies the pending state without Forecast’s additional flag update.
- VI uses the US0 timing table and video modes. HBM uses the January 31, 2007 version string, a terminated configuration buffer, in-place delimiters and the observed Classic Controller button checks.
- Three SoundPlayer allocators adjust ambient priority before clamping. The inherited names noOp0 and resetVolumeLimits describe routines that return immediately and reset two position components, respectively. Their original intent is uncertain.

[Aliases](us0-aliases.json) help check decoded addresses against canonical US0 names. [Provisional references](../ogws/us0-references.json) require independent evidence before promotion to verified symbols. See [credits](../../NOTICE.md) and [verification requirements](../../CONTRIBUTING.md#independent-verification).
