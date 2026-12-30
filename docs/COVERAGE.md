# Where to contribute

[Overall coverage](../README.md#coverage) · [Source quality](../FAKES.md) · [Contributing](../CONTRIBUTING.md)

**Open bytes** are the bytes in mapped functions that still lack a strict match. Research notes can document callers, field layouts or file boundaries without a code change.

<!-- us0-progress:start -->
![Distribution of SPM game code, detailed below](progress/map.svg)

Of 2,724,724 game code bytes, 1,704,340 (62.550923%) are mapped to source units. Of the 864,436 strictly matched bytes, 95,100 link from source. The remaining **1,020,384 unassigned bytes** count toward the game total but have no reliable subsystem assignment.

Each row covers only the mapped part of a subsystem. A row can reach 100% while other functions in that subsystem remain unassigned.

| Mapped subsystem | Mapped bytes | Strict bytes | Within mapped | Open bytes | Linked bytes |
|---|---:|---:|---:|---:|---:|
| Character and Pixl movement | 412,696 | 183,656 | 44.50% | 229,040 | 0 |
| NPCs and enemies | 224,452 | 81,176 | 36.17% | 143,276 | 0 |
| Animation, images and display | 314,068 | 179,744 | 57.23% | 134,324 | 5,696 |
| Menus and HUD | 142,872 | 48,392 | 33.87% | 94,480 | 0 |
| Maps, doors and switches | 164,484 | 89,556 | 54.45% | 74,928 | 2,568 |
| Dialogue and guidance | 93,120 | 32,772 | 35.19% | 60,348 | 3,944 |
| Sequences and system services | 100,740 | 48,136 | 47.78% | 52,604 | 25,168 |
| Events and scripts | 61,016 | 41,984 | 68.81% | 19,032 | 29,124 |
| Items, inventory and shop | 86,516 | 68,976 | 79.73% | 17,540 | 21,768 |
| Action commands | 51,160 | 43,632 | 85.29% | 7,528 | 0 |
| Collision and case triggers | 44,732 | 40,652 | 90.88% | 4,080 | 6,832 |
| Dungeon REL | 8,484 | 5,760 | 67.89% | 2,724 | 0 |
<!-- us0-progress:end -->

See [how to refresh the figures](../README.md#refresh-the-progress-display). The [grouping script](../tools/coverage_table.py) checks mapped, matched and linked totals and rejects provisional references. It assigns each translation unit to one row. The [category rules](../verify.py) count relF as game code and classify libraries by address range. These boundaries may change with new evidence.
