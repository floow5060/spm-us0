"""Summarize mapped SPM units in a freshly verified local report."""
import json
from collections import defaultdict
from pathlib import Path

GROUPS = {
    "Character and Pixl movement": "mario mario_hit mario_motion mario_sbr mario_fairy evt_mario evt_fairy",
    "NPCs and enemies": "npcdrv evt_npc",
    "Collision and case triggers": "hitdrv casedrv evt_hit evt_case",
    "Maps, doors and switches": "mapdrv mobjdrv swdrv evt_map evt_mobj evt_door seq_mapchange",
    "Animation, images and display": "animdrv shadowdrv offscreen evt_img evt_cam evt_paper evt_offscreen evt_frame",
    "Events and scripts": "evtmgr evtmgr_cmd",
    "Dialogue and guidance": "msgdrv guide evt_guide evt_msg",
    "Items, inventory and shop": "itemdrv item_event_data mario_pouch evt_item evt_pouch evt_shop",
    "Menus and HUD": "charpixlitemwin hud winmgr windowdrv icondrv",
    "Sequences and system services": "main seq_title seqdef seqdrv system dvdmgr debug filemgr memory spmario wpadmgr relmgr nandmgr",
    "Dungeon REL": "dan",
}
names = {s: label for label, group in GROUPS.items() for s in group.split()}
totals = defaultdict(lambda: [0, 0, 0, 0])
report = json.loads(Path("build/US0/report.json").read_bytes())
metrics = json.loads(Path(".us0/metrics.json").read_bytes())["groups"]
if metrics["total"]["provisional_bytes"]:
    raise ValueError("Classify provisional references before publishing new rows")
for unit in report["units"]:
    path = unit["metadata"].get("source_path", "")
    if not path.startswith(("src/", "rel/")):
        continue
    name = Path(path).stem
    category = "Action commands" if name.startswith("ac_") or name == "acdrv" else names[name]
    row = totals[category]
    for f in unit.get("functions", []):
        length = int(f["size"])
        row[0] += length
        row[1] += length if f.get("fuzzy_match_percent") == 100 else 0
        row[2] += length if unit["metadata"].get("complete") else 0
        row[3] += 1

for index, key in enumerate(("source_span_bytes", "strict_bytes", "linked_bytes", "source_span_functions")):
    if sum(row[index] for row in totals.values()) != metrics["SPM"][key]:
        raise ValueError("Coverage map out of date")
for label, (span, matched, linked, _) in sorted(totals.items(), key=lambda item: item[1][1]-item[1][0]):
    print(f"| {label} | {span:,} | {matched:,} | {100*matched/span:.2f}% | {span-matched:,} | {linked:,} |")
