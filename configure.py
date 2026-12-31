#!/usr/bin/env python3

# Based on dtk-template b0eff0abd44be06aa857e62368fc9986bcb3a86d

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 5
VERSIONS = [
    "EU0",  # 0
    "EU1",  # 1
    "JP0",  # 2
    "JP1",  # 3
    "KR0",  # 4
    "US0",  # 5
    "US1",  # 6
    "US2",  # 7
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=["US0"],
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk or Path("build/tools/dtk.exe")
config.objdiff_path = args.objdiff or Path("build/tools/objdiff-cli.exe")
config.binutils_path = args.binutils or Path("build/binutils")
config.compilers_path = args.compilers or Path("build/compilers")
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap or Path("build/tools/sjiswrap.exe")
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Assembly is disabled for matching builds.
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-1"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.0"
config.objdiff_tag = "v3.5.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = None

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
    f"--defsym VERSION_{config.version}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")
if args.map:
    config.ldflags.append("-mapunused")

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
DECOMPME_PRESET_DOL = 74
DECOMPME_PRESET_REL = 75
config.scratch_preset_id = DECOMPME_PRESET_DOL

SPM_HEADERS = "spm-headers"

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions on",
    "-W all,error",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-enc SJIS",
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",

    # spm-headers
    "-DDECOMP",
    f"-DSPM_{config.version.upper()}",
    f"-i {SPM_HEADERS}/include",
    f"-i {SPM_HEADERS}/decomp",
]

# Debug flags
if args.debug:
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# SPM dol flags
cflags_dol = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-lang c++",
    "-fp fmadd", # TODO: needed?
    "-str pool,reuse,readonly",
    "-ipa file",
    "-inline all",
    "-sdata 4",
    "-sdata2 4",
    "-sym on", # Enable line numbers in objdiff
]

# REL flags
cflags_rel = [
    *cflags_dol,
    "-sdata 0",
    "-sdata2 0",
]

config.linker_version = "GC/3.0a5.2"


# Helper functions for libraries

def Runtime(*objects: Object) -> Dict[str, Any]:
    return {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "objects": objects,
    }

def Dol(*objects: Object) -> Dict[str, Any]:
    return {
        "lib": "dol",
        "src_dir": "src",
        "mw_version": config.linker_version,
        "cflags": cflags_dol,
        "objects": objects,
    }


def Rel(*objects: Object) -> Dict[str, Any]:
    return {
        "lib": "rel",
        "src_dir": "rel",
        "mw_version": config.linker_version,
        "cflags": cflags_rel,
        "objects": objects,
        "scratch_preset_id": DECOMPME_PRESET_REL,
    }


Matching = True                   # Object matches and should be linked
NonStarted = False                # Object has no source file created
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    Dol(
        Object(Matching, "main.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "ac_shake_timing.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "ac_pendulum_crane_timing.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "ac_scissor.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "ac_crane_timing.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "ac_signal_timing.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "ac_target_row.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "ac_timing_button.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "ac_timing_hold.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "item_event_data.c"),
        Object(NonStarted, "map_data.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "setup_data.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "mobjdrv.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "msgdrv.c"),
        Object(Matching if config.version == "US0" else NonStarted, "offscreen.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "shadowdrv.c"),
        Object(Matching, "swdrv.c"),
        Object(NonMatching, "windowdrv.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "winmgr.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "acdrv.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "animdrv.c"),
        Object(NonStarted, "bgdrv.c"),
        Object(NonStarted, "cam_road.c"),
        Object(NonStarted, "cam_shift.c"),
        Object(NonStarted, "camdrv.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "casedrv.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "dispdrv.c"),
        Object(NonStarted, "eff_sub.c"),
        Object(NonStarted, "effdrv.c"),
        Object(NonStarted, "envdrv.c"),
        Object(NonStarted, "extdrv.c"),
        Object(NonStarted, "fadedrv.c"),
        Object(NonStarted, "framedrv.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "hitdrv.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "icondrv.c"),
        Object(NonStarted, "imgdrv.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "itemdrv.c"),
        Object(NonStarted, "lightdrv.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "mapdrv.c"),
        Object(NonStarted, "eff_spm_recovery.c"),
        Object(NonStarted, "eff_zunbaba.c"),
        Object(NonStarted, "eff_spm_use.c"),
        Object(NonStarted, "eff_spm_get.c"),
        Object(NonStarted, "eff_spm_hit.c"),
        Object(NonStarted, "eff_map_water.c"),
        Object(NonStarted, "eff_pure_heart.c"),
        Object(NonStarted, "eff_map_bubble.c"),
        Object(NonStarted, "eff_map_wind.c"),
        Object(NonStarted, "eff_spm_spindash.c"),
        Object(NonStarted, "eff_spm_sweat.c"),
        Object(NonStarted, "eff_event_3dget.c"),
        Object(NonStarted, "eff_event_guide.c"),
        Object(NonStarted, "eff_spm_explosion.c"),
        Object(NonStarted, "eff_robo_vacuum.c"),
        Object(NonStarted, "eff_robo_press.c"),
        Object(NonStarted, "eff_ddtas_kaiten.c"),
        Object(NonStarted, "eff_dmen_lockon.c"),
        Object(NonStarted, "eff_kamere_flash.c"),
        Object(NonStarted, "eff_dmen_magic.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_jigen_darkness.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_jigen_darkness_target.c"),
        Object(NonStarted, "eff_jigen_time.c"),
        Object(NonStarted, "eff_jigen_paralysis.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_shinigami_breath.c"),
        Object(NonStarted, "eff_map_cloud.c"),
        Object(NonStarted, "eff_map_shipwater.c"),
        Object(NonStarted, "eff_dmen_explosion.c"),
        Object(NonStarted, "eff_map_whirl.c"),
        Object(NonStarted, "eff_event_zunbaba.c"),
        Object(NonStarted, "eff_dmen_warp.c"),
        Object(NonStarted, "eff_spm_get_coin.c"),
        Object(NonStarted, "eff_item_fire.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_item_blizzard.c"),
        Object(NonStarted, "eff_item_thunder.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_item_star.c"),
        Object(NonStarted, "eff_item_speed.c"),
        Object(NonStarted, "eff_dot_hit.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_event_fire.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_event_tamara1.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_event_tamara2.c"),
        Object(NonStarted, "eff_event_tamara3.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_robo_beam.c"),
        Object(NonStarted, "eff_robo_antenna.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_robo_burner.c"),
        Object(NonStarted, "eff_item_pow.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_item_jiwajiwa.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_item_biribiri.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_map_water_mini.c"),
        Object(NonStarted, "eff_event_fly.c"),
        Object(NonStarted, "eff_event_hammer.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_shinigami_break.c"),
        Object(NonStarted, "eff_kamek_magic.c"),
        Object(NonStarted, "eff_item_stop.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_ddtas_block.c"),
        Object(NonStarted, "eff_event_enmagic.c"),
        Object(NonStarted, "eff_chaos.c"),
        Object(NonStarted, "eff_dot_kirakira.c"),
        Object(NonStarted, "eff_smra_fight.c"),
        Object(NonStarted, "eff_spm_levelup.c"),
        Object(NonStarted, "eff_pure_heart_use.c"),
        Object(NonStarted, "eff_pure_heart_get.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_clear.c"),
        Object(NonStarted, "eff_pure_heart_dance.c"),
        Object(NonStarted, "eff_item_katikati.c"),
        Object(NonStarted, "eff_item_tuyotuyo.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_map_fall_manager.c"),
        Object(NonStarted, "eff_stage_clear.c"),
        Object(NonStarted, "eff_pansy_attack.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_kirakira.c"),
        Object(NonStarted, "eff_pansy_onpu.c"),
        Object(NonStarted, "eff_mage_magic.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_map_fall.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_map_fall_c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_map_fall_stg6.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_map_fall_stg7.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_map_fall_stg8.c"),
        Object(NonStarted, "eff_item_exe.c"),
        Object(NonStarted, "eff_event_ddtas.c"),
        Object(NonStarted, "eff_samurai_voice.c"),
        Object(NonStarted, "eff_event_quiz.c"),
        Object(NonStarted, "eff_levelup_particles.c"),
        Object(NonStarted, "eff_spm_dimension.c"),
        Object(NonStarted, "eff_map_block_del.c"),
        Object(NonStarted, "eff_dmen_eye.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_map_darkness_bg.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_3d_switch.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_pakflwr_ice.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_pakflwr_poison.c"),
        Object(NonStarted, "eff_stage_start.c"),
        Object(NonStarted, "eff_shinigami_cannon.c"),
        Object(NonStarted, "eff_jigen_guard.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_walk_kemuri.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_land_kemuri.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_push_kemuri.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_damage_star.c"),
        Object(NonStarted, "eff_event_charm.c"),
        Object(NonStarted, "eff_event_flash.c"),
        Object(NonStarted, "eff_map_sos.c"),
        Object(NonStarted, "eff_event_cage.c"),
        Object(NonStarted, "eff_ac_stopwatch.c"),
        Object(NonStarted, "eff_map_cooking.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_shinigami_cannon_sub.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_kachikochi_breath.c"),
        Object(NonStarted, "eff_event_bamagic.c"),
        Object(NonStarted, "eff_koura_shoot.c"),
        Object(NonStarted, "eff_pansy_kirakira.c"),
        Object(NonStarted, "eff_dmen_box.c"),
        Object(NonStarted, "eff_zunbaba_weak_p.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_small_star.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mario_balloon.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_small_star_burst.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mizutama.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_nice.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_sheep.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_updown.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_ultra_mario.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_ultra_mario2.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_audience.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_counter.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_tamara.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_event_fire_burst.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_score.c"),
        Object(NonStarted, "evt_snd.c"),
        Object(NonStarted, "evt_sub.c"),
        Object(Matching, "evtmgr.c"),
        Object(Matching, "evtmgr_cmd.c"),
        Object(NonStarted, "evt_ac.c"),
        Object(NonStarted, "evt_bg.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "evt_cam.c"),
        Object(Matching if config.version == "US0" else NonStarted, "evt_case.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "evt_door.c"),
        Object(NonStarted, "evt_eff.c"),
        Object(NonStarted, "evt_env.c"),
        Object(NonStarted, "evt_ext.c"),
        Object(NonStarted, "evt_fade.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "evt_fairy.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "evt_frame.c"),
        Object(Matching if config.version == "US0" else NonStarted, "evt_guide.c"),
        Object(Matching if config.version == "US0" else NonStarted, "evt_hit.c"),
        Object(Matching if config.version == "US0" else NonStarted, "evt_img.c"),
        Object(Matching if config.version == "US0" else NonStarted, "evt_item.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "evt_map.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "evt_mario.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "evt_mobj.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "evt_msg.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "evt_npc.c"),
        Object(Matching if config.version == "US0" else NonStarted, "evt_offscreen.c"),
        Object(Matching, "evt_paper.c"),
        Object(Matching if config.version == "US0" else NonStarted, "evt_pouch.c"),
        Object(NonStarted, "evt_seq.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "evt_shop.c"),
        Object(NonStarted, "mot_stay.c"),
        Object(NonStarted, "mot_swim.c"),
        Object(NonStarted, "mot_mega_star.c"),
        Object(NonStarted, "mot_walk.c"),
        Object(NonStarted, "mot_crouch.c"),
        Object(NonStarted, "mot_spring.c"),
        Object(NonStarted, "mot_ladder.c"),
        Object(NonStarted, "fairy.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "guide.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "mario.c"),
        Object(NonStarted, "mario_acrobat.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "mario_fairy.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "mario_hit.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "mario_hit_effect.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "mario_motion.c"),
        Object(Matching, "mario_pouch.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "mario_sbr.c"),
        Object(NonStarted, "mario_status.c"),
        Object(NonStarted, "mot_damage.c"),
        Object(NonStarted, "mot_fairy_enemy.c"),
        Object(NonStarted, "mot_fairy_mario.c"),
        Object(NonStarted, "mot_fairy_other.c"),
        Object(NonStarted, "mot_jabara.c"),
        Object(NonStarted, "mot_jump.c"),
        Object(NonStarted, "mot_hit.c"),
        Object(NonStarted, "mot_peach_float.c"),
        Object(NonStarted, "mot_slit.c"),
        Object(NonStarted, "seq_gameover.c"),
        Object(NonStarted, "seq_logo.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "seq_mapchange.c"),
        Object(Matching, "seq_title.c"),
        Object(Matching, "seqdef.c"),
        Object(Matching, "seqdrv.c"),
        Object(NonStarted, "seq_load.c"),
        Object(NonStarted, "seq_game.c"),
        Object(NonStarted, "seq_load_sub.c"),
        Object(NonStarted, "levelupwindow.c"),
        Object(NonStarted, "charmwindow.c"),
        Object(NonStarted, "nameent.c"),
        Object(NonStarted, "pausewin.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "charpixlitemwin.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "hud.c"),
        Object(NonStarted, "treasuremap.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "sptexture.c"),
        Object(NonMatching, "system.c"),
        Object(Matching, "dvdmgr.c"),
        Object(Matching, "debug.c"),
        Object(Matching, "filemgr.c"),
        Object(NonStarted, "fontmgr.c"),
        Object(NonStarted, "gxsub.c"),
        Object(NonStarted, "himo.c"),
        Object(Matching, "memory.c"),
        Object(NonStarted, "parse.c"),
        Object(NonStarted, "romfont.c"),
        Object(NonMatching, "spmario.c"),
        Object(NonStarted, "DEMOInit.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npcdrv.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801d0e18.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801d1c5c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801d293c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801d383c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801d4cec.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801d578c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80213fbc.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_802142cc.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80214434.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80215240.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80215468.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80225624.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8022c314.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8022ca68.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8022dc98.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8022df9c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8022e810.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80230e94.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8023113c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80216d70.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8021ba80.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8021d6e8.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8021e510.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8021ed24.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801d638c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801d6b74.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801d6ebc.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801d79ec.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801d8c4c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801e01fc.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801e146c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801e20d4.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801e3b48.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801e6e9c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801ec988.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801eeab0.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801ef24c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801f180c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_802160d0.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80216c28.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8021f1d4.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8021f648.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8021fcec.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801f1948.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801f34fc.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801f4eec.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801f5678.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801f5e84.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801f6f38.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801f9430.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801f9740.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801f9a80.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801fa1f0.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801fd3b4.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801fe018.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801fec10.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801ff19c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801ff504.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_801ff7bc.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80200a94.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_802014c8.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80201908.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80202460.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80202ee0.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80204664.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80204908.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80204d7c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_802058a8.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80206f18.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80207178.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80208008.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8020cf50.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8020fac8.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80222298.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8022080c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80220f1c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80221490.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8020fbb4.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80210b8c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8021204c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80212ec4.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80213e8c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80221e8c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80222348.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80222460.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80223234.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80223e3c.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80224984.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80225530.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80225918.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80225b10.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_8022b870.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_802314e4.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80233208.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80233408.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80234110.c"),
        Object(NonMatching, "wpadmgr.c"),
        Object(NonStarted, "spmario_snd.c"),
        Object(Matching, "relmgr.c"),
        Object(Matching, "nandmgr.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "ac_shake.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "evt_nand.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "homebuttondrv.c"),
        Object(NonStarted, "search.c"),
        Object(NonStarted, "evt_search.c"),
        # US0 callback groups by action-command slot. Original filenames unknown.
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_802485f8.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "npc_80249118.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "ac_17.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "ac_18.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_annasearch_kirakira.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_item_dokan.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_score.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_time_up.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_power_up.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_life_1.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_roundstart.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_roundclear.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_shot.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_luigi_pose.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_luigi_jump.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_chaos_end.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_barrier_hit.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_fairyn_get.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_manera_warp.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_manera_transform.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_manera_money.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_kuppa_breathhit.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_sundale_support.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_ddtas_pose.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_ddtas_hungry.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_robo_pcfont.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_robo_pcitem_get.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_robo_pcitem.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_robo_pcbarrier.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_robo_short_beam_hit.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_robo_short_beam_flush.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_robo_short_beam.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_totalscore.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_result.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_gameover.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_gameend.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_gameclear.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_water.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_mini_spin.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_item_delete.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_search_cancel.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_event_tamara0.c"),
        Object(NonMatching if config.version == "US0" else NonStarted, "eff_cheri_shell.c"),
    ),
    Rel(
        Object(NonMatching, "dan.c"),
    ),
    Runtime(
        Object(NonMatching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
        Object(NonMatching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
    ),
]


# Isolated reference libraries. Keep their ABI, include paths and notices separate.
if config.version == "US0":
    library_flags = [
        '-nodefaults',
        '-proc gekko',
        '-align powerpc',
        '-enum int',
        '-fp hardware',
        '-Cpp_exceptions off',
        '-O4,p',
        '-inline auto',
        '-pragma "cats off"',
        '-pragma "warn_notinlined off"',
        '-maxerrors 1',
        '-nosyspath',
        '-RTTI off',
        '-fp_contract off',
        '-str reuse',
        '-DNDEBUG',
        '-DREVOLUTION',
        '-DNW4R_BIG_ENDIAN',
        '-DNW4R_DISABLE_MAPFILE',
        '-DNW4R_PRODUCT',
        '-DNW4R_VERSION=20070608',
        '-DVERSION_US0',
        '-i libs/ogws/include',
        '-i libs/ogws/include/MSL',
        '-i libs/ogws/include/MSL/internal',
        '-i libs/ogws/include/nw4r',
    ]
    config.libs.append({
        "lib": "MSL",
        "src_dir": "libs/ogws/src",
        "mw_version": "GC/3.0a3",
        "cflags": [
            *library_flags,
            '-use_lmw_stmw on',
            '-str reuse,pool,readonly',
            '-D_IEEE_LIBM',
        ],
        "objects": [
            Object(Matching, "MSL/e_acos.c"),
            Object(Matching, "MSL/e_atan2.c"),
            Object(Matching, "MSL/e_fmod.c"),
            Object(NonMatching, "MSL/e_pow.c"),
            Object(Matching, "MSL/e_rem_pio2.c"),
            Object(Matching, "MSL/e_sqrt.c"),
            Object(Matching, "MSL/k_cos.c"),
            Object(Matching, "MSL/k_rem_pio2.c"),
            Object(Matching, "MSL/k_sin.c"),
            Object(Matching, "MSL/k_tan.c"),
            Object(Matching, "MSL/s_atan.c"),
            Object(Matching, "MSL/s_copysign.c"),
            Object(Matching, "MSL/s_cos.c"),
            Object(Matching, "MSL/s_floor.c"),
            Object(Matching, "MSL/s_frexp.c"),
            Object(Matching, "MSL/s_ldexp.c"),
            Object(Matching, "MSL/s_sin.c"),
            Object(Matching, "MSL/s_tan.c"),
        ],
    })
    config.libs.append({
        "lib": "RVL and NW4R",
        "src_dir": "libs/ogws/src",
        "mw_version": "GC/3.0a5.2",
        "cflags": [
            *library_flags,
            '-enc SJIS',
            '-ipa file',
            '-ir libs/ogws/include/revolution/BTE',
        ],
        "objects": [
            Object(NonMatching, "revolution/ARC/arc.c"),
            Object(NonMatching, "revolution/AX/AXAlloc.c"),
            Object(Matching, "revolution/AX/AXAux.c"),
            Object(NonMatching, "revolution/AX/AXCL.c"),
            Object(NonMatching, "revolution/AX/AXOut.c"),
            Object(Matching, "revolution/AX/AXSPB.c"),
            Object(NonMatching, "revolution/AX/AXVPB.c"),
            Object(NonMatching, "revolution/DSP/dsp.c"),
            Object(NonMatching, "revolution/DSP/dsp_task.c"),
            Object(NonMatching, "revolution/DVD/dvd.c"),
            Object(Matching, "revolution/DVD/dvderror.c"),
            Object(NonMatching, "revolution/DVD/dvdfs.c"),
            Object(Matching, "revolution/DVD/dvdqueue.c"),
            Object(Matching, "revolution/EUART/euart.c"),
            Object(NonMatching, "revolution/EXI/EXICommon.c"),
            Object(Matching, "revolution/EXI/EXIUart.c"),
            Object(NonMatching, "revolution/FS/fs.c"),
            Object(NonMatching, "revolution/GX/GXLight.c"),
            Object(NonMatching, "revolution/GX/GXTransform.c"),
            Object(NonMatching, "revolution/MTX/quat.c"),
            Object(NonMatching, "revolution/GX/GXAttr.c"),
            Object(NonMatching, "revolution/GX/GXBump.c"),
            Object(Matching, "revolution/GX/GXDisplayList.c"),
            Object(NonMatching, "revolution/GX/GXGeometry.c"),
            Object(NonMatching, "revolution/IPC/ipcclt.c"),
            Object(NonMatching, "revolution/IPC/ipcProfile.c"),
            Object(Matching, "revolution/IPC/memory.c"),
            Object(NonMatching, "revolution/MEM/mem_frameHeap.c"),
            Object(Matching, "revolution/MEM/mem_heapCommon.c"),
            Object(NonMatching, "revolution/MTX/mtx44.c"),
            Object(NonMatching, "revolution/NAND/nand.c"),
            Object(NonMatching, "revolution/NAND/NANDOpenClose.c"),
            Object(NonMatching, "revolution/NdevExi2AD/DebuggerDriver.c"),
            Object(Matching, "revolution/NdevExi2AD/exi2.c"),
            Object(NonMatching, "revolution/OS/OSAlloc.c"),
            Object(NonMatching, "revolution/OS/OSError.c"),
            Object(Matching, "revolution/OS/OSFatal.c"),
            Object(NonMatching, "revolution/OS/OSMessage.c"),
            Object(NonMatching, "revolution/OS/OSMutex.c"),
            Object(NonMatching, "revolution/OS/OSReset.c"),
            Object(NonMatching, "revolution/OS/OSRtc.c"),
            Object(Matching, "revolution/OS/OSStateFlags.c"),
            Object(NonMatching, "revolution/OS/OSStateTM.c"),
            Object(NonMatching, "revolution/OS/OSThread.c"),
            Object(NonMatching, "revolution/OS/OSUtf.c"),
            Object(NonMatching, "revolution/SC/scapi.c"),
            Object(NonMatching, "revolution/SC/scapi_prdinfo.c"),
            Object(Matching, "revolution/TPL/TPL.c"),
            Object(Matching, "revolution/WENC/wenc.c"),
            Object(NonMatching, "revolution/WUD/WUD.c"),
            Object(NonMatching, "nw4r/lyt/lyt_animation.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_arcResourceAccessor.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_common.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_group.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_layout.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_material.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_pane.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_picture.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_texMap.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_textBox.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_window.cpp"),
            Object(NonMatching, "nw4r/ut/ut_CharWriter.cpp"),
            Object(NonMatching, "nw4r/ut/ut_DvdFileStream.cpp"),
            Object(NonMatching, "nw4r/ut/ut_ResFont.cpp"),
            Object(NonMatching, "nw4r/ut/ut_ResFontBase.cpp"),
            Object(NonMatching, "revolution/BTE/gki/common/gki_buffer.c"),
            Object(NonMatching, "revolution/BTE/gki/common/gki_time.c"),
            Object(NonMatching, "revolution/GX/GXPixel.c"),
            Object(NonMatching, "revolution/NAND/NANDCore.c"),
            Object(NonMatching, "revolution/OS/OSFont.c"),
            Object(NonMatching, "revolution/SC/scsystem.c"),
        ],
    })

    config.libs.append({
        "lib": "Forecast MetroTRK 2.7",
        "src_dir": "libs/forecast/src",
        "mw_version": "GC/2.7",
        "cflags": [
            '-nodefaults',
            '-proc gekko',
            '-align powerpc',
            '-enum int',
            '-fp hardware',
            '-O4,p',
            '-inline auto',
            '-pragma "cats off"',
            '-pragma "warn_notinlined off"',
            '-maxerrors 1',
            '-nosyspath',
            '-RTTI off',
            '-DVERSION_US0',
            '-i libs/forecast/include',
            '-i libs/forecast/include/MSL_C/include',
            '-i libs/forecast/include/decomp',
            '-Cpp_exceptions off',
            '-inline deferred,auto',
            '-fp_contract on',
            '-str reuse,readonly',
            '-use_lmw_stmw on',
            '-sdata 0',
            '-sdata2 0',
            '-i libs/forecast/include/MetroTRK',
            '-DMETRO_TRK',
            '-D__REGISTER=register',
            '-D__OSInterruptHandler=OSInterruptHandler',
        ],
        "objects": [
            Object(Matching, "MetroTRK/debugger/embedded/MetroTRK/Portable/support.c"),
            Object(NonMatching, "MetroTRK/gamedev/cust_connection/utils/common/CircleBuffer.c"),
            Object(NonMatching, "MetroTRK/debugger/embedded/MetroTRK/Portable/dispatch.c"),
            Object(NonMatching, "MetroTRK/debugger/embedded/MetroTRK/Portable/mainloop.c"),
            Object(NonMatching, "MetroTRK/debugger/embedded/MetroTRK/Portable/msgbuf.c"),
            Object(NonMatching, "MetroTRK/debugger/embedded/MetroTRK/Portable/msghndlr.c"),
            Object(NonMatching, "MetroTRK/debugger/embedded/MetroTRK/Portable/mutex_TRK.c"),
            Object(NonMatching, "MetroTRK/debugger/embedded/MetroTRK/Portable/notify.c"),
            Object(NonMatching, "MetroTRK/debugger/embedded/MetroTRK/Portable/nubevent.c"),
            Object(NonMatching, "MetroTRK/debugger/embedded/MetroTRK/Portable/nubinit.c"),
            Object(NonMatching, "MetroTRK/debugger/embedded/MetroTRK/Portable/serpoll.c"),
            Object(NonMatching, "MetroTRK/debugger/embedded/MetroTRK/Os/dolphin/target_options.c"),
            Object(NonMatching, "MetroTRK/debugger/embedded/MetroTRK/Os/dolphin/usr_put.c"),
        ],
    })

    config.libs.append({
        "lib": "Forecast MSL_C 3.0a3",
        "src_dir": "libs/forecast/src",
        "mw_version": "GC/3.0a3",
        "cflags": [
            '-nodefaults',
            '-proc gekko',
            '-align powerpc',
            '-enum int',
            '-fp hardware',
            '-O4,p',
            '-inline auto',
            '-pragma "cats off"',
            '-pragma "warn_notinlined off"',
            '-maxerrors 1',
            '-nosyspath',
            '-RTTI off',
            '-DVERSION_US0',
            '-i libs/forecast/include',
            '-i libs/forecast/include/MSL_C/include',
            '-i libs/forecast/include/decomp',
            '-str reuse,pool,readonly',
            '-enc SJIS',
            '-ipa file',
            '-use_lmw_stmw on',
        ],
        "objects": [
            Object(NonMatching, "MSL_C/FILE_POS.c"),
            Object(NonMatching, "MSL_C/bsearch.c"),
            Object(NonMatching, "MSL_C/alloc.c"),
            Object(NonMatching, "MSL_C/string.c"),
            Object(NonMatching, "MSL_C/ansi_fp.c"),
            Object(NonMatching, "MSL_C/direct_io.c"),
            Object(Matching, "MSL_C/mem_funcs.c"),
            Object(NonMatching, "MSL_C/strtoul.c"),
        ],
    })

    config.libs.append({
        "lib": "Forecast MSL_C 3.0a5",
        "src_dir": "libs/forecast/src",
        "mw_version": "GC/3.0a5",
        "cflags": [
            '-nodefaults',
            '-proc gekko',
            '-align powerpc',
            '-enum int',
            '-fp hardware',
            '-O4,p',
            '-inline auto',
            '-pragma "cats off"',
            '-pragma "warn_notinlined off"',
            '-maxerrors 1',
            '-nosyspath',
            '-RTTI off',
            '-DVERSION_US0',
            '-i libs/forecast/include',
            '-i libs/forecast/include/MSL_C/include',
            '-i libs/forecast/include/decomp',
            '-str reuse,pool,readonly',
            '-enc SJIS',
            '-ipa file',
            '-use_lmw_stmw on',
        ],
        "objects": [
            Object(NonMatching, "MSL_C/scanf.c"),
        ],
    })

    config.libs.append({
        "lib": "Forecast MSL_C 3.0a5.2",
        "src_dir": "libs/forecast/src",
        "mw_version": "GC/3.0a5.2",
        "cflags": [
            '-nodefaults',
            '-proc gekko',
            '-align powerpc',
            '-enum int',
            '-fp hardware',
            '-O4,p',
            '-inline auto',
            '-pragma "cats off"',
            '-pragma "warn_notinlined off"',
            '-maxerrors 1',
            '-nosyspath',
            '-RTTI off',
            '-DVERSION_US0',
            '-i libs/forecast/include',
            '-i libs/forecast/include/MSL_C/include',
            '-i libs/forecast/include/decomp',
            '-str reuse,pool,readonly',
            '-enc SJIS',
            '-ipa file',
            '-use_lmw_stmw on',
        ],
        "objects": [
            Object(NonMatching, "MSL_C/printf.c"),
        ],
    })

    config.libs.append({
        "lib": "Forecast revolution 3.0a5.2",
        "src_dir": "libs/forecast/src",
        "mw_version": "GC/3.0a5.2",
        "cflags": [
            '-nodefaults',
            '-proc gekko',
            '-align powerpc',
            '-enum int',
            '-fp hardware',
            '-O4,p',
            '-inline auto',
            '-pragma "cats off"',
            '-pragma "warn_notinlined off"',
            '-maxerrors 1',
            '-nosyspath',
            '-RTTI off',
            '-DVERSION_US0',
            '-i libs/forecast/include',
            '-i libs/forecast/include/MSL_C/include',
            '-i libs/forecast/include/decomp',
            '-Cpp_exceptions off',
            '-str reuse',
            '-ir libs/forecast/include/revolution/BTE',
            '-DREVOLUTION',
            '-DNDEBUG=1',
            '-enc SJIS',
            '-fp_contract off',
            '-ipa file',
        ],
        "objects": [
            Object(NonMatching, "revolution/AXFX/AXFXReverbHiExp.c"),
            Object(NonMatching, "revolution/BTE/bta/dm/bta_dm_act.c"),
            Object(NonMatching, "revolution/BTE/bta/dm/bta_dm_api.c"),
            Object(NonMatching, "revolution/BTE/bta/dm/bta_dm_pm.c"),
            Object(NonMatching, "revolution/BTE/bta/hh/bta_hh_act.c"),
            Object(NonMatching, "revolution/BTE/bta/hh/bta_hh_api.c"),
            Object(NonMatching, "revolution/BTE/bta/hh/bta_hh_main.c"),
            Object(Matching, "revolution/BTE/bta/hh/bta_hh_utils.c"),
            Object(NonMatching, "revolution/BTE/rvl/gki_ppc.c"),
            Object(NonMatching, "revolution/BTE/stack/btm/btm_acl.c"),
            Object(NonMatching, "revolution/BTE/stack/btm/btm_devctl.c"),
            Object(NonMatching, "revolution/BTE/stack/btm/btm_inq.c"),
            Object(NonMatching, "revolution/BTE/stack/btm/btm_pm.c"),
            Object(NonMatching, "revolution/BTE/stack/btm/btm_sco.c"),
            Object(NonMatching, "revolution/BTE/stack/btm/btm_sec.c"),
            Object(Matching, "revolution/BTE/stack/btu/btu_hcif.c"),
            Object(Matching, "revolution/BTE/stack/btu/btu_task.c"),
            Object(NonMatching, "revolution/BTE/stack/gap/gap_conn.c"),
            Object(NonMatching, "revolution/BTE/stack/gap/gap_utils.c"),
            Object(NonMatching, "revolution/BTE/stack/hcic/hcicmds.c"),
            Object(Matching, "revolution/BTE/stack/hid/hidd_pm.c"),
            Object(NonMatching, "revolution/BTE/stack/hid/hidh_api.c"),
            Object(Matching, "revolution/BTE/stack/hid/hidh_conn.c"),
            Object(NonMatching, "revolution/BTE/stack/l2cap/l2c_api.c"),
            Object(NonMatching, "revolution/BTE/stack/l2cap/l2c_csm.c"),
            Object(NonMatching, "revolution/BTE/stack/l2cap/l2c_link.c"),
            Object(NonMatching, "revolution/BTE/stack/l2cap/l2c_main.c"),
            Object(NonMatching, "revolution/BTE/stack/l2cap/l2c_utils.c"),
            Object(NonMatching, "revolution/BTE/stack/rfcomm/port_rfc.c"),
            Object(NonMatching, "revolution/BTE/stack/rfcomm/port_utils.c"),
            Object(NonMatching, "revolution/BTE/stack/rfcomm/rfc_l2cap_if.c"),
            Object(NonMatching, "revolution/BTE/stack/rfcomm/rfc_mx_fsm.c"),
            Object(NonMatching, "revolution/BTE/stack/rfcomm/rfc_port_fsm.c"),
            Object(NonMatching, "revolution/BTE/stack/rfcomm/rfc_port_if.c"),
            Object(NonMatching, "revolution/BTE/stack/rfcomm/rfc_ts_frames.c"),
            Object(NonMatching, "revolution/BTE/stack/rfcomm/rfc_utils.c"),
            Object(NonMatching, "revolution/BTE/stack/sdp/sdp_api.c"),
            Object(Matching, "revolution/BTE/stack/sdp/sdp_db.c"),
            Object(NonMatching, "revolution/BTE/stack/sdp/sdp_discovery.c"),
            Object(NonMatching, "revolution/BTE/stack/sdp/sdp_main.c"),
            Object(NonMatching, "revolution/BTE/stack/sdp/sdp_server.c"),
            Object(NonMatching, "revolution/BTE/stack/sdp/sdp_utils.c"),
            Object(NonMatching, "revolution/GX/GXFifo.c"),
            Object(NonMatching, "revolution/GX/GXFrameBuf.c"),
            Object(NonMatching, "revolution/GX/GXInit.c"),
            Object(NonMatching, "revolution/GX/GXMisc.c"),
            Object(NonMatching, "revolution/GX/GXPerf.c"),
            Object(NonMatching, "revolution/GX/GXTev.c"),
            Object(NonMatching, "revolution/SI/SIBios.c"),
            Object(NonMatching, "revolution/GX/GXDraw.c"),
            Object(NonMatching, "revolution/GX/GXTexture.c"),
            Object(NonMatching, "revolution/KPAD/KPAD.c"),
            Object(Matching, "revolution/MEM/mem_unitHeap.c"),
            Object(NonMatching, "revolution/USB/usb.c"),
            Object(NonMatching, "revolution/VI/i2c.c"),
            Object(NonMatching, "revolution/VI/vi.c"),
            Object(NonMatching, "revolution/VI/vi3in1.c"),
            Object(NonMatching, "revolution/WPAD/WPAD.c"),
        ],
    })

    config.libs.append({
        "lib": "forecast US0 comparisons 3.0a3 group 1",
        "src_dir": "libs/forecast/src",
        "mw_version": "GC/3.0a3",
        "cflags": [
            '-nodefaults',
            '-proc gekko',
            '-align powerpc',
            '-enum int',
            '-fp hardware',
            '-O4,p',
            '-inline auto',
            '-pragma "cats off"',
            '-pragma "warn_notinlined off"',
            '-maxerrors 1',
            '-nosyspath',
            '-RTTI off',
            '-DVERSION_US0',
            '-i libs/forecast/include',
            '-i libs/forecast/include/MSL_C/include',
            '-i libs/forecast/include/decomp',
            '-str reuse,pool,readonly',
            '-enc SJIS',
            '-ipa file',
            '-use_lmw_stmw on',
        ],
        "objects": [
            Object(NonMatching, "MSL_C/file_io.c"),
            Object(NonMatching, "MSL_C/mem.c"),
            Object(NonMatching, "MSL_C/qsort.c"),
        ],
    })

    config.libs.append({
        "lib": "forecast US0 comparisons 3.0a5.2 group 2",
        "src_dir": "libs/forecast/src",
        "mw_version": "GC/3.0a5.2",
        "cflags": [
            '-i libs/forecast/include/nw4r_compat',
            '-nodefaults',
            '-proc gekko',
            '-align powerpc',
            '-enum int',
            '-fp hardware',
            '-O4,p',
            '-inline auto',
            '-pragma "cats off"',
            '-pragma "warn_notinlined off"',
            '-maxerrors 1',
            '-nosyspath',
            '-RTTI off',
            '-DVERSION_US0',
            '-i libs/forecast/include',
            '-i libs/forecast/include/MSL_C/include',
            '-i libs/forecast/include/decomp',
            '-Cpp_exceptions off',
            '-str reuse',
            '-ir libs/forecast/include/revolution/BTE',
            '-DREVOLUTION',
            '-DNDEBUG=1',
            '-enc SJIS',
            '-fp_contract off',
            '-ipa file',
        ],
        "objects": [
            Object(NonMatching, "nw4r/snd/snd_AxManager.cpp"),
            Object(NonMatching, "nw4r/snd/snd_BankFile.cpp"),
            Object(NonMatching, "nw4r/snd/snd_FxReverbHi.cpp"),
            Object(NonMatching, "nw4r/snd/snd_RemoteSpeaker.cpp"),
            Object(NonMatching, "nw4r/snd/snd_SoundArchiveFile.cpp"),
            Object(NonMatching, "nw4r/snd/snd_SoundArchivePlayer.cpp"),
            Object(NonMatching, "nw4r/snd/snd_SoundPlayer.cpp"),
            Object(NonMatching, "nw4r/snd/snd_SoundSystem.cpp"),
            Object(NonMatching, "nw4r/snd/snd_SoundThread.cpp"),
            Object(NonMatching, "nw4r/snd/snd_Util.cpp"),
            Object(NonMatching, "nw4r/snd/snd_WaveFile.cpp"),
            Object(NonMatching, "revolution/HBM/HBMBase.cpp"),
            Object(NonMatching, "revolution/HBM/HBMAnmController.cpp"),
            Object(NonMatching, "revolution/HBM/HBMController.cpp"),
            Object(NonMatching, "revolution/HBM/HBMFrameController.cpp"),
            Object(NonMatching, "revolution/HBM/HBMGUIManager.cpp"),
            Object(NonMatching, "revolution/HBM/HBMRemoteSpk.cpp"),
        ],
    })

    config.libs.append({
        "lib": "Petari US0 comparisons",
        "src_dir": "libs/petari/src",
        "mw_version": "GC/3.0a5.2",
        "cflags": [
            '-nodefaults',
            '-proc gekko',
            '-align powerpc',
            '-enum int',
            '-fp hardware',
            '-Cpp_exceptions off',
            '-O4,p',
            '-inline auto,level=3',
            '-pragma "cats off"',
            '-pragma "warn_notinlined off"',
            '-maxerrors 1',
            '-nosyspath',
            '-RTTI off',
            '-str reuse',
            '-enc SJIS',
            '-ipa file',
            '-sdata 8',
            '-sdata2 8',
            '-DVERSION_US0',
            '-DNDEBUG=1',
            '-DREVOLUTION',
            '-i libs/petari/libs/MSL_C/include',
            '-i libs/petari/libs/RVL_SDK/include',
        ],
        "objects": [
            Object(NonMatching, "revolution/MEM/mem_expHeap.c"),
            Object(NonMatching, "revolution/OS/OSAudioSystem.c"),
        ],
    })

    config.libs.append({
        "lib": "forecast US0 comparisons 3.0a5.2 group 3",
        "src_dir": "libs/forecast/src",
        "mw_version": "GC/3.0a5.2",
        "cflags": [
            '-nodefaults',
            '-proc gekko',
            '-align powerpc',
            '-enum int',
            '-fp hardware',
            '-O4,p',
            '-inline auto',
            '-pragma "cats off"',
            '-pragma "warn_notinlined off"',
            '-maxerrors 1',
            '-nosyspath',
            '-RTTI off',
            '-DVERSION_US0',
            '-i libs/forecast/include',
            '-i libs/forecast/include/MSL_C/include',
            '-i libs/forecast/include/decomp',
            '-Cpp_exceptions off',
            '-str reuse',
            '-ir libs/forecast/include/revolution/BTE',
            '-DREVOLUTION',
            '-DNDEBUG=1',
            '-enc SJIS',
            '-fp_contract off',
            '-ipa file',
        ],
        "objects": [
            Object(NonMatching, "revolution/BTE/bta/dm/bta_dm_main.c"),
            Object(NonMatching, "revolution/BTE/bta/sys/bta_sys_conn.c"),
            Object(NonMatching, "revolution/BTE/bta/sys/bta_sys_main.c"),
            Object(NonMatching, "revolution/BTE/bta/sys/ptim.c"),
            Object(NonMatching, "revolution/BTE/stack/btm/btm_dev.c"),
        ],
    })

    config.libs.append({
        "lib": "ogws US0 comparisons 3.0a5.2 group 4",
        "src_dir": "libs/ogws/src",
        "mw_version": "GC/3.0a5.2",
        "cflags": [
            '-nodefaults',
            '-proc gekko',
            '-align powerpc',
            '-enum int',
            '-fp hardware',
            '-Cpp_exceptions off',
            '-O4,p',
            '-inline auto',
            '-pragma "cats off"',
            '-pragma "warn_notinlined off"',
            '-maxerrors 1',
            '-nosyspath',
            '-RTTI off',
            '-fp_contract off',
            '-str reuse',
            '-DNDEBUG',
            '-DREVOLUTION',
            '-DNW4R_BIG_ENDIAN',
            '-DNW4R_DISABLE_MAPFILE',
            '-DNW4R_PRODUCT',
            '-DNW4R_VERSION=0',
            '-DVERSION_US0',
            '-i libs/ogws/include',
            '-i libs/ogws/include/MSL',
            '-i libs/ogws/include/MSL/internal',
            '-i libs/ogws/include/nw4r',
            '-enc SJIS',
            '-ipa file',
            '-ir libs/ogws/include/revolution/BTE',
        ],
        "objects": [
            Object(NonMatching, "nw4r/snd/snd_AxVoice.cpp"),
            Object(NonMatching, "nw4r/snd/snd_AxVoiceManager.cpp"),
            Object(NonMatching, "nw4r/snd/snd_BasicSound.cpp"),
            Object(NonMatching, "nw4r/snd/snd_DvdSoundArchive.cpp"),
            Object(NonMatching, "nw4r/snd/snd_EnvGenerator.cpp"),
            Object(NonMatching, "nw4r/snd/snd_FrameHeap.cpp"),
            Object(NonMatching, "nw4r/snd/snd_InstancePool.cpp"),
            Object(NonMatching, "nw4r/snd/snd_Lfo.cpp"),
            Object(NonMatching, "nw4r/snd/snd_MemorySoundArchive.cpp"),
            Object(NonMatching, "nw4r/snd/snd_MmlParser.cpp"),
            Object(NonMatching, "nw4r/snd/snd_RemoteSpeakerManager.cpp"),
            Object(NonMatching, "nw4r/snd/snd_SoundArchive.cpp"),
            Object(NonMatching, "nw4r/snd/snd_SoundArchiveLoader.cpp"),
            Object(NonMatching, "nw4r/snd/snd_StrmChannel.cpp"),
            Object(NonMatching, "nw4r/snd/snd_StrmFile.cpp"),
            Object(NonMatching, "nw4r/snd/snd_Voice.cpp"),
            Object(NonMatching, "nw4r/snd/snd_WsdFile.cpp"),
            Object(NonMatching, "nw4r/ut/ut_LinkList.cpp"),
        ],
    })

    config.libs.append({
        "lib": "ogws US0 comparisons 3.0a5.2 group 5",
        "src_dir": "libs/ogws/src",
        "mw_version": "GC/3.0a5.2",
        "cflags": [
            '-nodefaults',
            '-proc gekko',
            '-align powerpc',
            '-enum int',
            '-fp hardware',
            '-Cpp_exceptions off',
            '-O4,p',
            '-inline auto',
            '-pragma "cats off"',
            '-pragma "warn_notinlined off"',
            '-maxerrors 1',
            '-nosyspath',
            '-RTTI off',
            '-fp_contract off',
            '-str reuse',
            '-DNDEBUG',
            '-DREVOLUTION',
            '-DNW4R_BIG_ENDIAN',
            '-DNW4R_DISABLE_MAPFILE',
            '-DNW4R_PRODUCT',
            '-DNW4R_VERSION=20070608',
            '-DVERSION_US0',
            '-i libs/ogws/include',
            '-i libs/ogws/include/MSL',
            '-i libs/ogws/include/MSL/internal',
            '-i libs/ogws/include/nw4r',
            '-enc SJIS',
            '-ipa file',
            '-ir libs/ogws/include/revolution/BTE',
        ],
        "objects": [
            Object(NonMatching, "revolution/OS/OSExec.c"),
            Object(NonMatching, "revolution/WUD/WUDHidHost.c"),
        ],
    })

# Unused dtk-template example. The US0 build keeps the original module link order.
# Linking dummy.c would require a configured Matching or Equivalent object.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects

# Source splits are incomplete. The verifier reports US0 categories separately.
config.progress_categories = []
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

# Custom clangd flags
config.extra_clang_flags = [
    "-fshort-wchar", # 16-bit wchar_t to match CW
    "-Wno-main", # Don't warn for extern C main
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    print("Configuring", args.version)
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    config.progress_each_module = args.verbose
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
