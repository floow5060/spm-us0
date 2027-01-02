"""Summarize mapped SPM units in a freshly verified local report."""
import json
from collections import defaultdict
from pathlib import Path

GROUPS = {
    "Character and Pixl movement": (
        "mario mario_hit mario_motion mario_sbr mario_fairy evt_mario evt_fairy fairy "
        "mario_status mot_flip mot_damage mot_fairy_enemy mot_fairy_mario mot_fairy_other "
        "mot_hammer mot_hipattack mot_jump mot_slit mot_walk mot_mega_star mot_jabara "
        "mot_stay mot_swim mario_acrobat mario_hit_effect"
    ),
    "NPCs and enemies": (
        "npcdrv evt_npc npc_801d0e18 npc_801d1c5c npc_801d293c npc_801d383c npc_801d4cec "
        "npc_801d578c npc_801d638c npc_801d6b74 npc_801d6ebc npc_801d79ec npc_801d8c4c "
        "npc_801e01fc npc_801e146c npc_801e20d4 npc_801e32c8 npc_801e3b48 npc_801e6e9c "
        "npc_801eeab0 npc_801ef24c npc_801f180c npc_801f1948 npc_801f34fc npc_801f4eec "
        "npc_801f5678 npc_801f5e84 npc_801f6f38 npc_801f9008 npc_801f9430 npc_801f9740 "
        "npc_801f9a80 npc_801fa1f0 npc_801fd3b4 npc_801fe018 npc_801fec10 npc_801ff19c "
        "npc_801ff504 npc_801ff7bc npc_80200a94 npc_802014c8 npc_80201908 "
        "npc_80202460 npc_80202ee0 npc_80204664 npc_80204908 npc_80204d7c npc_802058a8 "
        "npc_80206f18 npc_80207178 npc_80208008 npc_8020cf50 npc_8020fac8 npc_8020fbb4 "
        "npc_80210b8c npc_8021204c npc_80212ec4 npc_80213e8c npc_80213fbc npc_802142cc "
        "npc_80214434 npc_80215240 npc_80215468 npc_802160d0 npc_80216c28 npc_80216d70 "
        "npc_8021ba80 npc_8021d6e8 npc_8021e510 npc_8021ed24 npc_8021f1d4 npc_8021f648 "
        "npc_8021fcec npc_8022080c npc_80220f1c npc_80221490 npc_80221e8c npc_80222298 "
        "npc_80222348 npc_80223234 npc_80223e3c npc_80224984 npc_80225530 "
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
        "eff_event_tamara0 eff_event_tamara1 eff_event_tamara2 eff_fairyn_get eff_fire eff_fukidashi "
        "eff_gonbaba_breath eff_kemu_test "
        "eff_item_biribiri "
        "eff_item_blizzard eff_item_delete eff_item_dokan eff_item_jiwajiwa eff_item_star "
        "eff_jigen_darkness eff_jigen_darkness_target eff_kachikochi_breath eff_kirakira "
        "eff_kuppa_breathhit eff_land_kemuri eff_luigi_jump eff_luigi_pose eff_manera_money "
        "eff_manera_transform eff_manera_warp eff_map_darkness_bg eff_map_fall eff_map_fall_c "
        "eff_map_fall_manager eff_map_fall_stg6 eff_map_fall_stg7 eff_map_fall_stg8 "
        "eff_map_water_mini eff_mario_balloon eff_mini_gameclear eff_mini_gameend "
        "eff_mini_gameover eff_mini_life_1 eff_mini_power_up eff_mini_result "
        "eff_mini_roundclear eff_mini_roundstart eff_mini_score eff_mini_shot eff_mini_spin "
        "eff_mini_time_up eff_mini_totalscore eff_mini_water eff_mizutama eff_mobj_broken eff_nice "
        "eff_pakflwr_ice eff_pakflwr_poison eff_push_kemuri eff_robo_beam eff_robo_burner "
        "eff_robo_pcbarrier eff_robo_pcfont eff_robo_pcitem eff_robo_pcitem_get "
        "eff_robo_short_beam eff_robo_short_beam_flush eff_robo_short_beam_hit eff_score "
        "eff_search_cancel eff_sheep eff_shinigami_break eff_shinigami_breath "
        "eff_shinigami_cannon_sub eff_small_star eff_small_star_burst eff_sundale_support "
        "eff_tamara eff_ultra_mario eff_ultra_mario2 eff_updown eff_walk_kemuri sptexture"
    ),
    "Events and scripts": (
        "evtmgr evtmgr_cmd evt_snd evt_sub evt_sub_menu evt_eff evt_search evt_ac evt_nand"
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
    "Platforms, doors and switches (REL)": (
        "catchswitch_10480 catchswitch_10b4c catchswitch_11450 catchswitch_440 catchswitch_7d68 "
        "catchswitch_7f20 catchswitch_804c catchswitch_877c doorstage_122c macdoor_2e0 "
        "macdoor_37c macdoor_d4c platform_1034c platform_10a18 platform_1737c platform_17ca0 "
        "platform_2da3c platform_2e2e0 platform_2e6f8 platform_2efa0 platform_63b40 "
        "platform_8264 platform_e3c4 platform_ff54 stagegn_16db8 stagegn_16fac stagegn_17158 "
        "stagegn_17518 stagegn_175fc stagegn_1769c stagegn_179dc stagegn_17c24 stagegn_184f0 "
        "stagegn_18724 stageview_1a14 stageview_20ee0 stageview_329b8 stageview_4aa4 "
        "stageview_6328"
    ),
    "Player, Pixl and camera events (REL)": (
        "gather_149d4 gather_1a808 gather_1d4a8 gather_20000 heart_36808 heart_368b0 "
        "heart_382c0 player_10244 player_15764 player_16858 player_2d950 player_2db70 "
        "player_2dc5c player_2e548 player_2f134 player_32f18 player_349f8 player_34ae0 "
        "player_34bc8 player_3aa0 player_4f00 player_6eb4 player_84f0 player_9fdc player_a388 "
        "posemap_108fc posemap_16e88 posemap_1b6e0 posemap_1c34 posemap_1e4cc posemap_2a10 "
        "posemap_4774 tower_1498 tower_14ba8 tower_1b20 tower_2dc0 tower_4144 tower_6bc "
        "vortex_14338 vortex_151d8"
    ),
    "Map scripts, dialogue and battles (REL)": (
        "goldfish_3094 goldfish_3564 goldfish_36c0 overlay_13090 overlay_7460 script_162c "
        "script_16c8 script_17754 script_1796c script_18698 script_22054 script_2dd28 "
        "script_38504 script_3df4 script_3f0 script_46a4 script_594 script_60 script_660c "
        "script_6fd0 script_9f68 script_ac84 script_b34 script_ce9c script_d370 script_d580 "
        "script_de8c selection_12de4 selection_12fec selection_1329c selection_13810 "
        "state_27bf4 state_2c710 state_2cdcc state_2cf78 state_3d8c state_dc48"
    ),
    "Stage effects and animation (REL)": (
        "adventure_118ec adventure_119a0 adventure_11c18 adventure_11cdc adventure_12948 "
        "crowd_2f650 crowd_36e64 effect_22144 effect_34974 effect_34f7c effect_352dc "
        "effect_354a0 effect_35b08 effect_3858c effect_387e4 effect_38910 effect_3a884 "
        "effect_5f6c effect_6438 effect_9ea0 effect_b0 effect_cbec effect_d12c effect_df00 "
        "effectarc_30a28 effectarc_34cb0 effectarc_34e94 effectarc_350ac effectarc_353f0 "
        "effectarc_38a9c stageanim_24a7c stageanim_2610 stageanim_45de8 stageanim_a7ec "
        "stagecmd_10088 stagecmd_18448 stagecmd_221f8 stagecmd_26300 stagecmd_31ec4 "
        "stagecmd_38868 stagefx_1aa80 stagefx_1d720 stagefx_20278 stagefx_26850 stagefx_26904 "
        "stagefx_26a98 stagefx_26b4c stagefx_2d2f4 stagefx_2e994 stagefx_2ea38 stagefx_2eda4 "
        "stagefx_32020 stagefx_32304 stagefx_32720 stagefx_327d4 stagefx_32828"
    ),
    "Stage NPCs and poses (REL)": (
        "crowdwa_225b8 npcarea_116a0 npcarea_31928 npcarea_e6a4 sammer_246c0 stageangle_17a78 "
        "stageangle_17f14 stageangle_1856c stagepose_3a484 stagepose_ad74 stagepose_bf70"
    ),
    "Minecarts and stage transitions (REL)": (
        "adventure_12998 cart_1a4f0 cart_1d190 cart_1fce8 cart_reset_1b7a0 cart_reset_1e58c "
        "cartmodel_188f4 cartmodel_1ac5c cartmodel_1da44 track_19038 track_195a8 track_19884"
    ),
    "Stage and minigame callbacks (REL)": (
        "counter_5a56c counter_5d250 counter_63c74 counter_bba4 counter_d2f8 drawcb_452d4 "
        "drawcb_456a8 drawcb_49154 drawcb_9c98 drawcb_9e60 stage_15464 stage_1608 stage_1702c "
        "stage_188c4 stage_1ac2c stage_1da14 stage_21ae0 stage_22344 stage_25480 stage_2e1b8 "
        "stage_2e5d0 stage_37ac stage_3c74 stage_42294 stage_4844 stage_49120 stage_49364 "
        "stage_494c stage_49544 stage_4a18 stage_4bac stage_4df4 stage_4e98 stage_4fe60 "
        "stage_504c0 stage_51dc stage_5743c stage_58024 stage_5a50 stage_5a8d8 stage_5abd4 "
        "stage_5d220 stage_796c stage_eb4c"
    ),
    "Boo and falling item minigames (REL)": (
        "boo_4589c boo_45e94 boo_46e70 boo_47400 boo_47ca0 boo_48638 boo_motion_45f74 "
        "boo_motion_46ccc boo_motion_47280 boo_motion_47b48 booevent_47148 booevent_47800 "
        "booevent_487f0 booturn_48d8c booturn_49398 booturn_4b77c bounds_4ca88 bounds_4f754 "
        "catch_4d34c catch_4d544 catch_4d680 catch_4d7a4 catch_4dd28 catch_4de2c catch_4dfdc "
        "catch_612bc falling_4cd38 falling_4d200 falling_4ee00"
    ),
    "Arcade games and scoring (REL)": (
        "arcade_5de4c arcade_5e144 arcade_5f448 arcade_60c18 arcade_60e88 arcade_622b4 "
        "arcade_62a8c arcade_draw_5b028 arcade_draw_5e198 arcade_draw_5e36c lives_5d5a0 "
        "lives_5d83c lives_5d974 lives_5ddb4 panel_56524 panel_566a8 panel_56828 panel_574a4 "
        "panel_574fc panel_577b0 payout_605d4 pnl_554f0 pnl_55500 points_5df7c points_5dffc "
        "points_60c4c points_60c58 score_5ffe0 score_60350 score_60af4 shell_58058 shell_581b0 "
        "shell_583c0 shell_5a46c shell_5a800 shell_5a90c shell_5b548"
    ),
    "Ending credits (REL)": (
        "credits_3b5a0 credits_3b87c credits_3b95c credits_3b9f0"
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
