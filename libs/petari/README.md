# Petari library sources

The heap and audio code comes from [SMGCommunity/Petari at 84776bd](https://github.com/SMGCommunity/Petari/tree/84776bd22b65e31280525f4bcbf3331662d20e68) under its [CC0 dedication](LICENSE). File-level notices are retained. See [component credits](../../NOTICE.md) for attribution and AI assistance.

- **Heap.** The US0 layout follows `src/RVL_SDK/mem/mem_expHeap.c` and its headers. The adaptation adds an incomplete-unit warning, replaces unused fast-cast assembly in os.h with declarations and keeps OSFastCast.h as a stub. This partial comparison uses GC/3.0a5.2. The OGWS heap copy is inactive.
- **Audio.** The implementation uses `src/RVL_SDK/os/OSAudioSystem.c`, the DSP register declaration from `libs/RVL_SDK/include/private/flipper.h` and the existing mem.h declaration of memcpy. DSPInitCode refers to an external 128-byte symbol. No DSP microcode is included. This unlinked unit retains the original hardware addresses, register accesses and timing loops.
