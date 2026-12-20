# Where to contribute

[Overall coverage](../README.md#coverage) · [Source quality](../FAKES.md) · [Contributing](../CONTRIBUTING.md)

**Open bytes** are the bytes in mapped functions that still lack a strict match. Research notes can document callers, field layouts or file boundaries without a code change.

<!-- us0-progress:start -->
![Distribution of SPM game code, detailed below](progress/map.svg)

Of 2,724,724 game code bytes, 1,037,864 (38.090610%) are mapped to source units. Of the 510,180 strictly matched bytes, 95,100 link from source. The remaining **1,686,860 unassigned bytes** count toward the game total but have no reliable subsystem assignment.

Each row covers only the mapped part of a subsystem. A row can reach 100% while other functions in that subsystem remain unassigned.

| Mapped subsystem | Mapped bytes | Strict bytes | Within mapped | Open bytes | Linked bytes |
|---|---:|---:|---:|---:|---:|
| NPCs and enemies | 224,452 | 72,184 | 32.16% | 152,268 | 0 |
| Character and Pixl movement | 201,556 | 90,116 | 44.71% | 111,440 | 0 |
| Maps, doors and switches | 162,792 | 83,620 | 51.37% | 79,172 | 2,568 |
| Menus and HUD | 65,276 | 24,828 | 38.04% | 40,448 | 0 |
| Animation, images and display | 76,484 | 36,692 | 47.97% | 39,792 | 5,696 |
| Items, inventory and shop | 86,516 | 48,832 | 56.44% | 37,684 | 21,768 |
| Dialogue and guidance | 46,460 | 17,972 | 38.68% | 28,488 | 3,944 |
| Action commands | 51,160 | 33,312 | 65.11% | 17,848 | 0 |
| Collision and case triggers | 44,732 | 34,660 | 77.48% | 10,072 | 6,832 |
| Sequences and system services | 40,828 | 33,080 | 81.02% | 7,748 | 25,168 |
| Dungeon REL | 8,484 | 5,760 | 67.89% | 2,724 | 0 |
| Events and scripts | 29,124 | 29,124 | 100.00% | 0 | 29,124 |
<!-- us0-progress:end -->

See [how to refresh the figures](../README.md#refresh-the-progress-display). The [grouping script](../tools/coverage_table.py) checks mapped, matched and linked totals and rejects provisional references. It assigns each translation unit to one row. The [category rules](../verify.py) count relF as game code and classify libraries by address range. These boundaries may change with new evidence.
