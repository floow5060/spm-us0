# Where to contribute

[Overall coverage](../README.md#coverage) · [Source quality](../FAKES.md) · [Contributing](../CONTRIBUTING.md)

**Open bytes** are the bytes in mapped functions that still lack a strict match. Research notes can document callers, field layouts or file boundaries without a code change.

<!-- us0-progress:start -->
![Distribution of SPM game code, detailed below](progress/map.svg)

Of 2,724,724 game code bytes, 2,274,356 (83.471060%) are mapped to source units. Of the 1,216,696 strictly matched bytes, 95,100 link from source. The remaining **450,368 unassigned bytes** count toward the game total but have no reliable subsystem assignment.

Each row covers only the mapped part of a subsystem. A row can reach 100% while other functions in that subsystem remain unassigned.

| Mapped subsystem | Mapped bytes | Strict bytes | Within mapped | Open bytes | Linked bytes |
|---|---:|---:|---:|---:|---:|
| NPCs and enemies | 624,836 | 224,476 | 35.93% | 400,360 | 0 |
| Character and Pixl movement | 416,160 | 217,520 | 52.27% | 198,640 | 0 |
| Animation, images and display | 474,620 | 326,152 | 68.72% | 148,468 | 5,696 |
| Menus and HUD | 142,872 | 63,164 | 44.21% | 79,708 | 0 |
| Maps, doors and switches | 164,804 | 90,496 | 54.91% | 74,308 | 2,568 |
| Dialogue and guidance | 93,120 | 35,416 | 38.03% | 57,704 | 3,944 |
| Sequences and system services | 105,076 | 50,824 | 48.37% | 54,252 | 25,168 |
| Items, inventory and shop | 86,516 | 68,976 | 79.73% | 17,540 | 21,768 |
| Events and scripts | 61,976 | 49,628 | 80.08% | 12,348 | 29,124 |
| Action commands | 51,160 | 43,632 | 85.29% | 7,528 | 0 |
| Collision and case triggers | 44,732 | 40,652 | 90.88% | 4,080 | 6,832 |
| Dungeon REL | 8,484 | 5,760 | 67.89% | 2,724 | 0 |
<!-- us0-progress:end -->

See [how to refresh the figures](../README.md#refresh-the-progress-display). The [grouping script](../tools/coverage_table.py) checks mapped, matched and linked totals and rejects provisional references. It assigns each translation unit to one row. The [category rules](../verify.py) count relF as game code and classify libraries by address range. These boundaries may change with new evidence.
