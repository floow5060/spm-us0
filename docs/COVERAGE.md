# Where to contribute

[Overall coverage](../README.md#coverage) · [Source quality](../FAKES.md) · [Contributing](../CONTRIBUTING.md)

**Open bytes** are the bytes in mapped functions that still lack a strict match. Research notes can document callers, field layouts or file boundaries without a code change.

<!-- us0-progress:start -->
![Distribution of SPM game code, detailed below](progress/map.svg)

Of 2,724,724 game code bytes, 2,431,148 (89.225478%) are mapped to source units. Of the 1,570,344 strictly matched bytes, 95,100 link from source. The remaining **293,576 unassigned bytes** count toward the game total but have no reliable subsystem assignment.

Each row covers only the mapped part of a subsystem. A row can reach 100% while other functions in that subsystem remain unassigned.

| Mapped subsystem | Mapped bytes | Strict bytes | Within mapped | Open bytes | Linked bytes |
|---|---:|---:|---:|---:|---:|
| NPCs and enemies | 631,220 | 350,068 | 55.46% | 281,152 | 0 |
| Animation, images and display | 507,244 | 361,524 | 71.27% | 145,720 | 5,696 |
| Character and Pixl movement | 416,160 | 275,892 | 66.29% | 140,268 | 0 |
| Menus and HUD | 142,872 | 65,696 | 45.98% | 77,176 | 0 |
| Maps, doors and switches | 164,804 | 91,120 | 55.29% | 73,684 | 2,568 |
| Dialogue and guidance | 93,120 | 37,952 | 40.76% | 55,168 | 3,944 |
| Sequences and system services | 105,076 | 56,880 | 54.13% | 48,196 | 25,168 |
| Items, inventory and shop | 86,516 | 70,956 | 82.01% | 15,560 | 21,768 |
| Events and scripts | 61,976 | 50,528 | 81.53% | 11,448 | 29,124 |
| Action commands | 51,160 | 45,116 | 88.19% | 6,044 | 0 |
| Collision and case triggers | 44,732 | 41,068 | 91.81% | 3,664 | 6,832 |
| Dungeon REL | 8,484 | 5,760 | 67.89% | 2,724 | 0 |
| Map scripts, dialogue and battles (REL) | 10,912 | 10,912 | 100.00% | 0 | 0 |
| Stage effects and animation (REL) | 19,760 | 19,760 | 100.00% | 0 | 0 |
| Platforms, doors and switches (REL) | 11,224 | 11,224 | 100.00% | 0 | 0 |
| Player, Pixl and camera events (REL) | 14,932 | 14,932 | 100.00% | 0 | 0 |
| Stage and minigame callbacks (REL) | 6,820 | 6,820 | 100.00% | 0 | 0 |
| Stage NPCs and poses (REL) | 12,844 | 12,844 | 100.00% | 0 | 0 |
| Minecarts and stage transitions (REL) | 10,256 | 10,256 | 100.00% | 0 | 0 |
| Ending credits (REL) | 1,480 | 1,480 | 100.00% | 0 | 0 |
| Boo and falling item minigames (REL) | 16,132 | 16,132 | 100.00% | 0 | 0 |
| Arcade games and scoring (REL) | 13,424 | 13,424 | 100.00% | 0 | 0 |
<!-- us0-progress:end -->

See [how to refresh the figures](../README.md#refresh-the-progress-display). The [grouping script](../tools/coverage_table.py) checks mapped, matched and linked totals and rejects provisional references. It assigns each translation unit to one row. The [category rules](../verify.py) count relF as game code and classify libraries by address range. These boundaries may change with new evidence.
