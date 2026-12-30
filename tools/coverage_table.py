"""Summarize mapped SPM units in a freshly verified local report."""
import json
from collections import defaultdict
from pathlib import Path

GROUPS = {
    "Character and Pixl movement": (
        "mario mario_hit mario_motion mario_sbr mario_fairy evt_mario evt_fairy fairy "
        "mario_status mot_damage mot_fairy_enemy mot_fairy_mario mot_fairy_other mot_jump "
        "mot_slit mot_walk mot_spring mot_mega_star mot_crouch mot_jabara mot_hit "
        "mot_peach_float mot_stay mot_swim mario_acrobat"
    ),
    "NPCs and enemies": "npcdrv evt_npc",
    "Collision and case triggers": "hitdrv casedrv evt_hit evt_case",
    "Maps, doors and switches": (
        "mapdrv mobjdrv swdrv evt_map evt_mobj evt_door seq_mapchange map_data treasuremap"
    ),
    "Animation, images and display": (
        "animdrv shadowdrv offscreen evt_img evt_cam evt_paper evt_offscreen evt_frame evt_bg "
        "evt_env evt_ext evt_fade effdrv fadedrv envdrv extdrv framedrv gxsub imgdrv eff_sub "
        "romfont cam_road cam_shift camdrv lightdrv bgdrv eff_spm_recovery eff_zunbaba "
        "eff_spm_use eff_spm_get eff_spm_hit eff_map_water eff_pure_heart eff_map_bubble "
        "eff_map_wind eff_spm_spindash eff_spm_sweat eff_event_3dget eff_event_guide "
        "eff_spm_explosion eff_robo_vacuum eff_robo_press eff_ddtas_kaiten eff_dmen_lockon "
        "eff_kamere_flash eff_dmen_magic eff_jigen_time eff_jigen_paralysis eff_map_cloud "
        "eff_map_shipwater eff_dmen_explosion eff_map_whirl eff_event_zunbaba eff_dmen_warp "
        "eff_spm_get_coin eff_item_fire eff_item_thunder eff_item_speed eff_dot_hit "
        "eff_event_tamara3 eff_robo_antenna eff_item_pow eff_event_fly eff_event_hammer "
        "eff_kamek_magic eff_item_stop eff_event_enmagic eff_chaos eff_dot_kirakira "
        "eff_pure_heart_use eff_pure_heart_get eff_pure_heart_dance eff_item_katikati "
        "eff_item_tuyotuyo eff_stage_clear eff_pansy_attack eff_pansy_onpu eff_mage_magic "
        "eff_item_exe eff_event_ddtas eff_event_quiz eff_map_block_del eff_dmen_eye "
        "eff_event_charm eff_event_flash eff_map_sos eff_event_cage eff_ac_stopwatch "
        "eff_map_cooking eff_event_bamagic eff_koura_shoot eff_pansy_kirakira eff_dmen_box "
        "eff_zunbaba_weak_p eff_smra_fight eff_spm_levelup eff_samurai_voice "
        "eff_levelup_particles eff_spm_dimension eff_stage_start eff_shinigami_cannon "
        "eff_jigen_guard"
    ),
    "Events and scripts": (
        "evtmgr evtmgr_cmd evt_snd evt_sub evt_eff evt_search evt_ac"
    ),
    "Dialogue and guidance": (
        "fontmgr msgdrv guide evt_guide evt_msg search"
    ),
    "Items, inventory and shop": "itemdrv item_event_data mario_pouch evt_item evt_pouch evt_shop",
    "Menus and HUD": (
        "levelupwindow charmwindow pausewin charpixlitemwin hud winmgr windowdrv icondrv"
    ),
    "Sequences and system services": (
        "main seq_title seqdef seqdrv evt_seq system dvdmgr debug filemgr memory spmario "
        "wpadmgr relmgr nandmgr seq_load seq_game seq_load_sub seq_logo seq_gameover nameent "
        "parse spmario_snd"
    ),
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
