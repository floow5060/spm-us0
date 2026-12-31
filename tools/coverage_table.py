"""Summarize mapped SPM units in a freshly verified local report."""
import json
from collections import defaultdict
from pathlib import Path

GROUPS = {
    "Character and Pixl movement": (
        "mario mario_hit mario_motion mario_sbr mario_fairy evt_mario evt_fairy fairy "
        "mario_status mot_damage mot_fairy_enemy mot_fairy_mario mot_fairy_other mot_jump "
        "mot_slit mot_walk mot_spring mot_mega_star mot_crouch mot_jabara mot_hit "
        "mot_peach_float mot_stay mot_swim mario_acrobat mario_hit_effect mot_ladder"
    ),
    "NPCs and enemies": (
        "npcdrv evt_npc npc_801d0e18 npc_801d1c5c npc_801d293c npc_801d383c npc_801d4cec "
        "npc_801d578c npc_801d638c npc_801d6b74 npc_801d6ebc npc_801d79ec npc_801d8c4c "
        "npc_801e01fc npc_801e146c npc_801e20d4 npc_801e3b48 npc_801e6e9c npc_801ec988 "
        "npc_801eeab0 npc_801ef24c npc_801f180c npc_801f1948 npc_801f34fc npc_801f4eec "
        "npc_801f5678 npc_801f5e84 npc_801f6f38 npc_801f9430 npc_801f9740 "
        "npc_801f9a80 npc_801fa1f0 npc_801fd3b4 npc_801fe018 npc_801fec10 npc_801ff19c "
        "npc_801ff504 npc_801ff7bc npc_80200a94 npc_802014c8 npc_80201908 "
        "npc_80202460 npc_80202ee0 npc_80204664 npc_80204908 npc_80204d7c npc_802058a8 "
        "npc_80206f18 npc_80207178 npc_80208008 npc_8020cf50 npc_8020fac8 npc_8020fbb4 "
        "npc_80210b8c npc_8021204c npc_80212ec4 npc_80213e8c npc_80213fbc npc_802142cc "
        "npc_80214434 npc_80215240 npc_80215468 npc_802160d0 npc_80216c28 npc_80216d70 "
        "npc_8021ba80 npc_8021d6e8 npc_8021e510 npc_8021ed24 npc_8021f1d4 npc_8021f648 "
        "npc_8021fcec npc_8022080c npc_80220f1c npc_80221490 npc_80221e8c npc_80222298 "
        "npc_80222348 npc_80222460 npc_80223234 npc_80223e3c npc_80224984 npc_80225530 "
        "npc_80225624 npc_80225918 npc_80225b10 npc_8022b870 npc_8022c314 npc_8022ca68 "
        "npc_8022dc98 npc_8022df9c npc_8022e810 npc_80230e94 npc_8023113c npc_802314e4 "
        "npc_80233208 npc_80233408 npc_80234110 npc_802485f8 npc_80249118"
    ),
    "Collision and case triggers": "hitdrv casedrv evt_hit evt_case",
    "Maps, doors and switches": (
        "mapdrv mobjdrv swdrv evt_map evt_mobj evt_door seq_mapchange map_data treasuremap "
        "setup_data"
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
        "eff_jigen_guard dispdrv eff_3d_switch eff_annasearch_kirakira eff_audience "
        "eff_barrier_hit eff_chaos_end eff_cheri_shell eff_clear eff_counter eff_damage_star "
        "eff_ddtas_block eff_ddtas_hungry eff_ddtas_pose eff_event_fire eff_event_fire_burst "
        "eff_event_tamara0 eff_event_tamara1 eff_event_tamara2 eff_fairyn_get eff_item_biribiri "
        "eff_item_blizzard eff_item_delete eff_item_dokan eff_item_jiwajiwa eff_item_star "
        "eff_jigen_darkness eff_jigen_darkness_target eff_kachikochi_breath eff_kirakira "
        "eff_kuppa_breathhit eff_land_kemuri eff_luigi_jump eff_luigi_pose eff_manera_money "
        "eff_manera_transform eff_manera_warp eff_map_darkness_bg eff_map_fall eff_map_fall_c "
        "eff_map_fall_manager eff_map_fall_stg6 eff_map_fall_stg7 eff_map_fall_stg8 "
        "eff_map_water_mini eff_mario_balloon eff_mini_gameclear eff_mini_gameend "
        "eff_mini_gameover eff_mini_life_1 eff_mini_power_up eff_mini_result "
        "eff_mini_roundclear eff_mini_roundstart eff_mini_score eff_mini_shot eff_mini_spin "
        "eff_mini_time_up eff_mini_totalscore eff_mini_water eff_mizutama eff_nice "
        "eff_pakflwr_ice eff_pakflwr_poison eff_push_kemuri eff_robo_beam eff_robo_burner "
        "eff_robo_pcbarrier eff_robo_pcfont eff_robo_pcitem eff_robo_pcitem_get "
        "eff_robo_short_beam eff_robo_short_beam_flush eff_robo_short_beam_hit eff_score "
        "eff_search_cancel eff_sheep eff_shinigami_break eff_shinigami_breath "
        "eff_shinigami_cannon_sub eff_small_star eff_small_star_burst eff_sundale_support "
        "eff_tamara eff_ultra_mario eff_ultra_mario2 eff_updown eff_walk_kemuri sptexture"
    ),
    "Events and scripts": (
        "evtmgr evtmgr_cmd evt_snd evt_sub evt_eff evt_search evt_ac evt_nand"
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
        "parse spmario_snd homebuttondrv"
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
