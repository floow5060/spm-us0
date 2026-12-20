# OGWS library sources

These files come from [doldecomp/ogws at 61640c9](https://github.com/doldecomp/ogws/tree/61640c9cdf4835bb9b8ac9ac6f43e0b2221e9089) under its [CC0 dedication](LICENSE). Retain file-specific terms, including Sun fdlibm notices, Broadcom [Apache 2.0 terms](include/revolution/BTE/NOTICE) and BTE change histories. US0 additions include GKI comparison warnings and comment clarifications in the marked BTE files.

The adaptations use AI-assisted compiler comparisons. [The build](../../configure.py) uses GC/3.0a3 for MSL and GC/3.0a5.2 for RVL and NW4R. The later upstream SDK configuration is a working hypothesis for US0. SDK build dates differ, and some interfaces remain untested.

## US0 adaptations

- Three frame drawing methods in [lyt_window.cpp](src/nw4r/lyt/lyt_window.cpp) come from [Forecast at 92a5782](https://github.com/doldecomp/forecast/tree/92a5782ad2ffd30b4d84c17ac9777d696b5a2f17) under its [CC0 dedication](../forecast/LICENSE). The controller and cube drawing units use Forecast. The heap comparison uses Petari.
- Assembly-only vector, math and conversion helpers have declarations in the comparison headers. The partial GXLight, GXTransform and MTX sources omit the assembly FIFO writer, its dependent loader, assembly transform helpers and paired-single quaternion implementations. Incomplete units link from original objects.
- GXAttr uses the common GXVtxFmt prototype. GXPixel and OSFont identify fog coefficients, coordinates and packed texel operations. SC names shared asynchronous states. NANDCore uses aligned title IDs and IPC vectors.
- C_QUATMtx and QUATSlerp use the observed US0 interfaces. OSReset and OSStateTM retain the US0 spelling of __OSUnregisterStateEvent. The NW4R layout group lookup calls strcmp. Forecast uses the Pane field order from this library.

[us0-references.json](us0-references.json) is reserved for provisional call and SDA destinations expressed as decimal DOL addresses. Verify each identity independently before adding it to the symbol table.
