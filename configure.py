#!/usr/bin/env python3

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
import hashlib
import subprocess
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
DEFAULT_VERSION = 0
VERSIONS = [
    "GU6E78",  # 0: Nicktoons: Battle for Volcano Island (USA)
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
    choices=VERSIONS,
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
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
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
# The game was built with SN Systems ProDG (GCC), and most of its code lives in
# files/vmtext.bin. Upstream decomp-toolkit can't handle either, so the build uses
# a patched copy made by tools/build_dtk.sh (see tools/dtk-prodg.patch).
DTK_PRODG = args.build_dir / "tools" / "dtk-prodg"
config.dtk_path = args.dtk or DTK_PRODG
if args.dtk is None and not DTK_PRODG.exists():
    sys.exit(f"{DTK_PRODG} not found. Run tools/build_dtk.sh first.")
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.9.1"  # Unused: see DTK_PRODG above
config.objdiff_tag = "v3.8.3"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.2.0"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
# The DOL is linked with the SN linker (ngcld) and a GNU-style linker script.
# Metrowerks' linker can't reproduce the layout (.vmtext at 0x7F004000, and
# .sdata2 reached through r13).
config.prodg_ldscript = Path("config") / config.version / "ldscript.ld"
config.ldflags = []

# The build works on a combined DOL: main.dol plus files/vmtext.bin (its code as
# .vmtext, and its .ctors/.dtors lists). Make it from the disc files if it is
# missing, or if it doesn't have the hash config.yml expects (an older layout).
orig_dir = Path("orig") / config.version
combined_dol = orig_dir / "main_vm.dol"
expected_hash = next(
    line.split()[1] for line in open(config.config_path) if line.startswith("hash:")
)
if not combined_dol.exists() or hashlib.sha1(combined_dol.read_bytes()).hexdigest() != expected_hash:
    main_dol, vmtext = orig_dir / "sys" / "main.dol", orig_dir / "files" / "vmtext.bin"
    if not main_dol.exists() or not vmtext.exists():
        sys.exit(f"Put the disc's sys/main.dol and files/vmtext.bin in {orig_dir}/ (see README.md)")
    subprocess.run([sys.executable, "tools/vmdol.py", "merge", main_dol, vmtext, combined_dol], check=True)

# After linking, split the combined DOL back into main.dol and vmtext.bin.
# build.sha1 checks those two files against the retail ones.
build_out = config.build_dir / config.version
config.custom_build_rules = [
    {
        "name": "vmdol_split",
        "command": "$python tools/vmdol.py split $in $out",
        "description": "SPLIT $in",
    },
]
config.custom_build_steps = {
    "post-build": [
        {
            "rule": "vmdol_split",
            "inputs": build_out / "main_vm.dol",
            "outputs": [build_out / "main.dol", build_out / "vmtext.bin"],
            "implicit": Path("tools/vmdol.py"),
        },
    ],
}

# Use for any additional files that should cause a re-configure when modified
# configure.py reads class_stubs.txt to list the stub units.
config.reconfig_deps = [Path("config/GU6E78/class_stubs.txt")]

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Flags for the game code, compiled with SN Systems ProDG (ngccc, GCC 2.95).
# See docs/compiler.md.
cflags_game = [
    "-O2",
    # The whole game was built with it (the evidence is in docs/compiler.md).
    "-ffast-math",
    # Without this, vtables go to .gnu.linkonce.d.* (writable data) and inline
    # functions to .gnu.linkonce.t.*; the game has its vtables in .rodata.
    "-fno-weak",
    # Template repository: each template instance is emitted once, as a global
    # function, in the unit the original link step chose (see tools/prodg_cc.py).
    "-frepo",
    # An inline template function the repository didn't give this unit is an
    # external reference, not a local copy.
    "-fno-implicit-inline-templates",
    "-Iinclude",
    f"-Ibuild/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Without the template repository, for units whose template static data members
# are common symbols with a sentry counter in their static initialiser.
cflags_game_norepo = [flag for flag in cflags_game if flag != "-frepo"]

# Metrowerks flags, for Nintendo's SDK (built by Nintendo with CodeWarrior).
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# Version of the ProDG compiler used for the game code.
# libsn in main.dol reports version 58. See docs/compiler.md.
PRODG_VERSION = "ProDG/3.9.3"
config.linker_version = PRODG_VERSION


# Helper function for the game's own code (ProDG)
# Game code goes in vmtext.bin, which the linker script builds from .vmtext
# sections, so the compiled .text is renamed to .vmtext.
def GameLib(lib_name: str, objects: List[Object], category: str = "game") -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": PRODG_VERSION,
        "cflags": cflags_game,
        "progress_category": category,
        "rename_sections": {".text": ".vmtext"},
        "objects": objects,
    }


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
# Add objects here as units get source files (unit names are in
# config/GU6E78/splits.txt). Everything else is built from the original bytes.
config.libs = [
    GameLib(
        "game",
        [
            # Ported Toshi engine units and seeded game units (kept under game/Unk*.cpp until split/linked).
            Object(Matching, "game/Unk7F014BB4.cpp"),
            Object(Matching, "game/Unk7F0158A8.cpp"),
            Object(Matching, "game/Unk7F01610C.cpp"),
            Object(Matching, "game/Unk7F01C094.cpp"),
            Object(Matching, "game/Unk7F01C5A0.cpp"),
            Object(Matching, "game/Unk7F01C6B8.cpp"),
            Object(Matching, "game/Unk7F01F6B4.cpp"),
            Object(Matching, "game/Unk7F004000.cpp"),
            Object(Matching, "game/AAssetStreaming.cpp"),
            Object(Matching, "game/AMainThreadJob.cpp"),
            Object(Matching, "game/Unk7F006554.cpp"),
            Object(Matching, "game/ACharacterFiles.cpp"),
            Object(Matching, "game/TUnk7F0079CC.cpp"),
            Object(Matching, "game/Unk7F00872C.cpp"),
            Object(Matching, "game/Unk80043D30.cpp"),
            Object(Matching, "game/AInputHelper.cpp"),
            Object(Matching, "game/Unk7F00976C.cpp"),
            Object(Matching, "game/AInputButtons.cpp"),
            Object(Matching, "game/AInputManager2.cpp"),
            Object(Matching, "game/Unk7F0110B0.cpp"),
            Object(Matching, "game/Unk7F020990.cpp"),
            Object(Matching, "game/Unk7F020FAC.cpp"),
            Object(Matching, "game/Unk7F021144.cpp"),
            Object(Matching, "game/Unk7F0211C4.cpp"),
            Object(Matching, "game/Unk7F0214AC.cpp"),
            Object(Matching, "game/Unk7F021DE4.cpp"),
            Object(Matching, "game/Unk7F021F64.cpp"),
            Object(Matching, "game/Unk7F074D34.cpp"),
            Object(Matching, "game/Unk7F076038.cpp"),
            Object(Matching, "game/Unk7F076314.cpp"),
            Object(Matching, "game/Unk7F076BCC.cpp"),
            Object(Matching, "game/Unk7F077878.cpp"),
            Object(Matching, "game/Unk7F0785C0.cpp"),
            Object(Matching, "game/Unk7F078F7C.cpp"),
            Object(Matching, "game/Unk7F079A38.cpp"),
            Object(Matching, "game/Unk7F079A98.cpp"),
            Object(Matching, "game/Unk7F079B34.cpp"),
            Object(Matching, "game/Unk7F07A048.cpp"),
            Object(Matching, "game/Unk7F07A4C8.cpp"),
            Object(Matching, "game/Unk7F07A9E0.cpp"),
            Object(Matching, "game/Unk7F07B17C.cpp"),
            Object(Matching, "game/Unk7F07B414.cpp"),
            Object(Matching, "game/Unk7F07B6C0.cpp"),
            Object(Matching, "game/Unk7F07BFFC.cpp"),
            Object(Matching, "game/Unk7F07DE98.cpp"),
            Object(Matching, "game/Unk7F081E20.cpp"),
            Object(Matching, "game/Unk7F082750.cpp"),
            Object(Matching, "game/Unk7F08EB40.cpp"),
            Object(Matching, "game/Unk7F08EFCC.cpp"),
            Object(Matching, "game/Unk7F090168.cpp"),
            Object(Matching, "game/Unk7F090298.cpp"),
            Object(Matching, "game/Unk7F090A98.cpp"),
            Object(Matching, "game/Unk7F090B58.cpp"),
            Object(Matching, "game/Unk7F090D4C.cpp"),
            Object(Matching, "game/Unk7F091798.cpp"),
            Object(Matching, "game/Unk7F0933C8.cpp"),
            Object(Matching, "game/Unk7F0940CC.cpp"),
            Object(Matching, "game/Unk7F09427C.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/Unk7F09E480.cpp"),
            Object(Matching, "game/Unk7F09EC88.cpp"),
            Object(Matching, "game/Unk7F09EED8.cpp"),
            Object(Matching, "game/Unk7F09F010.cpp"),
            Object(Matching, "game/Unk7F09F15C.cpp"),
            Object(Matching, "game/Unk7F09F24C.cpp"),
            Object(Matching, "game/Unk7F09F450.cpp"),
            Object(Matching, "game/Unk7F09F514.cpp"),
            Object(Matching, "game/Unk7F09F680.cpp"),
            Object(Matching, "game/Unk7F09F98C.cpp"),
            Object(Matching, "game/Unk7F09FA54.cpp"),
            Object(Matching, "game/Unk7F09FAFC.cpp"),
            Object(Matching, "game/Unk7F09FBCC.cpp"),
            Object(Matching, "game/Unk7F09FC5C.cpp"),
            Object(Matching, "game/Unk7F09FD08.cpp"),
            Object(Matching, "game/Unk7F0A012C.cpp"),
            Object(Matching, "game/Unk7F0A06DC.cpp"),
            Object(Matching, "game/Unk7F0A090C.cpp"),
            Object(Matching, "game/Unk7F0A0CA0.cpp"),
            Object(Matching, "game/Unk7F0A0EE0.cpp"),
            Object(Matching, "game/Unk7F0A103C.cpp"),
            Object(Matching, "game/Unk7F0A10D4.cpp"),
            Object(Matching, "game/Unk7F0A116C.cpp"),
            Object(Matching, "game/Unk7F0A29F4.cpp"),
            Object(Matching, "game/Unk7F0A2C98.cpp"),
            Object(Matching, "game/Unk7F0A2F8C.cpp"),
            Object(Matching, "game/Unk7F0A31DC.cpp"),
            Object(Matching, "game/Unk7F0A3258.cpp"),
            Object(Matching, "game/Unk7F0A3350.cpp"),
            Object(Matching, "game/Unk7F0A35B8.cpp"),
            Object(Matching, "game/Unk7F0A3A90.cpp"),
            Object(Matching, "game/Unk7F0A3B10.cpp"),
            Object(Matching, "game/Unk7F0A3CA0.cpp"),
            Object(Matching, "game/Unk7F0A3DEC.cpp"),
            Object(Matching, "game/Unk7F0A404C.cpp"),
            Object(Matching, "game/Unk7F0A42D4.cpp"),
            Object(Matching, "game/Unk7F0A4938.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/Unk7F0AE88C.cpp"),
            Object(Matching, "game/Unk7F0AED7C.cpp"),
            Object(Matching, "game/Unk7F0AF39C.cpp"),
            Object(Matching, "game/Unk7F0B070C.cpp"),
            Object(Matching, "game/Unk7F0BE9A4.cpp"),
            Object(Matching, "game/Unk7F0C4B38.cpp"),
            Object(Matching, "game/Unk7F0C4BA0.cpp"),
            Object(Matching, "game/Unk7F0C50AC.cpp"),
            Object(Matching, "game/Unk7F0C6230.cpp"),
            Object(Matching, "game/Unk7F0C6820.cpp"),
            Object(Matching, "game/Unk7F0C72B0.cpp"),
            Object(Matching, "game/Unk7F0CB4CC.cpp"),
            Object(Matching, "game/Unk7F0CB7D4.cpp"),
            Object(Matching, "game/Unk7F0CF19C.cpp"),
            Object(Matching, "game/Unk7F0D2C6C.cpp"),
            Object(Matching, "game/AEnemyManager.cpp"),
            Object(Matching, "game/Unk7F0D93E4.cpp"),
            Object(Matching, "game/Unk7F0D98B4.cpp"),
            Object(Matching, "game/Unk7F0DA858.cpp"),
            Object(Matching, "game/Unk7F0DA93C.cpp"),
            Object(Matching, "game/Unk7F0DC700.cpp"),
            Object(Matching, "game/Unk7F0DCA70.cpp"),
            Object(Matching, "game/Unk7F0E1DAC.cpp"),
            Object(Matching, "game/Unk7F0E20F8.cpp"),
            Object(Matching, "game/Unk7F0E5820.cpp"),
            Object(Matching, "game/Unk7F0E5E88.cpp"),
            Object(Matching, "game/Unk7F0FC3DC.cpp"),
            Object(Matching, "game/Unk7F0FC8CC.cpp"),
            Object(Matching, "game/Unk7F0FE0AC.cpp"),
            Object(Matching, "game/Unk7F10C694.cpp"),
            Object(Matching, "game/Unk7F10D2DC.cpp"),
            Object(Matching, "game/Unk7F10F4CC.cpp"),
            Object(Matching, "game/Unk7F1462A8.cpp"),
            Object(Matching, "game/Unk7F1476D4.cpp"),
            Object(Matching, "game/Unk7F148E00.cpp"),
            Object(Matching, "game/Unk7F14A068.cpp"),
            Object(Matching, "game/Unk7F14AA7C.cpp"),
            Object(Matching, "game/Unk7F14ADCC.cpp"),
            Object(Matching, "game/Unk7F14B740.cpp"),
            Object(Matching, "game/Unk7F14D294.cpp"),
            Object(Matching, "game/Unk7F14E61C.cpp"),
            Object(Matching, "game/Unk7F14E714.cpp"),
            Object(Matching, "game/Unk7F151F70.cpp"),
            Object(Matching, "game/Unk7F152690.cpp"),
            Object(Matching, "game/Unk7F152F7C.cpp"),
            Object(Matching, "game/Unk7F1537D0.cpp"),
            Object(Matching, "game/Unk7F158A78.cpp"),
            Object(Matching, "game/Unk7F15DDE0.cpp"),
            Object(Matching, "game/Unk7F15EB88.cpp"),
            Object(Matching, "game/Unk7F15ED1C.cpp"),
            Object(Matching, "game/Unk7F1603B0.cpp"),
            Object(Matching, "game/Unk7F161D44.cpp"),
            Object(Matching, "game/Unk7F161D58.cpp"),
            Object(Matching, "game/Unk7F161E30.cpp"),
            Object(Matching, "game/Unk7F18B6C0.cpp"),
            Object(Matching, "game/Unk7F18B994.cpp"),
            Object(Matching, "game/Unk7F18BC70.cpp"),
            Object(Matching, "game/Unk7F18C78C.cpp"),
            Object(Matching, "game/Unk7F18D968.cpp"),
            Object(Matching, "game/Unk7F18DC14.cpp"),
            Object(Matching, "game/Unk7F18DEBC.cpp"),
            Object(Matching, "game/Unk7F18DF4C.cpp"),
            Object(Matching, "game/Unk7F18E2CC.cpp"),
            Object(Matching, "game/Unk7F18E8F0.cpp"),
            Object(Matching, "game/Unk7F18EB20.cpp"),
            Object(Matching, "game/Unk7F18ED8C.cpp"),
            Object(Matching, "game/Unk7F18EDFC.cpp"),
            Object(Matching, "game/Unk7F18FCB0.cpp"),
            Object(Matching, "game/Unk7F1901C0.cpp"),
            Object(Matching, "game/Unk7F190270.cpp"),
            Object(Matching, "game/Unk7F1906D8.cpp"),
            Object(Matching, "game/Unk7F191AE0.cpp"),
            Object(Matching, "game/Unk7F192538.cpp"),
            Object(Matching, "game/Unk7F192660.cpp"),
            Object(Matching, "game/Unk7F192AB8.cpp"),
            Object(Matching, "game/Unk7F192BF0.cpp"),
            Object(Matching, "game/Unk7F192FC0.cpp"),
            Object(Matching, "game/Unk7F168878.cpp"),
            Object(Matching, "game/Unk7F1688EC.cpp"),
            Object(Matching, "game/Unk7F168B10.cpp"),
            Object(Matching, "game/Unk7F168BD4.cpp"),
            Object(Matching, "game/Unk7F168CAC.cpp"),
            Object(Matching, "game/Unk7F168EA4.cpp"),
            Object(Matching, "game/Unk7F168FC4.cpp"),
            Object(Matching, "game/Unk7F169434.cpp"),
            Object(Matching, "game/Unk7F169554.cpp"),
            Object(Matching, "game/Unk7F16995C.cpp"),
            Object(Matching, "game/Unk7F16C6FC.cpp"),
            Object(Matching, "game/Unk7F16DB28.cpp"),
            Object(Matching, "game/Unk7F16E1F4.cpp"),
            Object(Matching, "game/Unk7F1705D4.cpp"),
            Object(Matching, "game/Unk7F170644.cpp"),
            Object(Matching, "game/Unk7F171050.cpp"),
            Object(Matching, "game/Unk7F171860.cpp"),
            Object(Matching, "game/Unk7F171978.cpp"),
            Object(Matching, "game/Unk7F171DD4.cpp"),
            Object(Matching, "game/Unk7F171FAC.cpp"),
            Object(Matching, "game/Unk7F172254.cpp"),
            Object(Matching, "game/Unk7F172F40.cpp"),
            Object(Matching, "game/Unk7F1733A0.cpp"),
            Object(Matching, "game/Unk7F173460.cpp"),
            Object(Matching, "game/Unk7F17367C.cpp"),
            Object(Matching, "game/Unk7F1739E0.cpp"),
            Object(Matching, "game/Unk7F173A5C.cpp"),
            Object(Matching, "game/Unk7F1741A4.cpp"),
            Object(Matching, "game/Unk7F175528.cpp"),
            Object(Matching, "game/Unk7F175768.cpp"),
            Object(Matching, "game/Unk7F175A30.cpp"),
            Object(Matching, "game/Unk7F176DF4.cpp"),
            Object(Matching, "game/Unk7F176ED8.cpp"),
            Object(Matching, "game/TString16.cpp"),
            Object(Matching, "game/TString8.cpp"),
            Object(Matching, "game/Unk7F1788C8.cpp"),
            Object(Matching, "game/TThread.cpp"),
            Object(Matching, "game/Unk7F17910C.cpp"),
            Object(Matching, "game/Unk7F1792D0.cpp"),
            Object(Matching, "game/Unk7F17940C.cpp"),
            Object(Matching, "game/Unk7F179538.cpp"),
            Object(Matching, "game/Unk7F179638.cpp"),
            Object(Matching, "game/Unk7F183824.cpp"),
            Object(Matching, "game/Unk7F184240.cpp"),
            Object(Matching, "game/Unk7F00A754.cpp"),
            Object(Matching, "game/AInputMap.cpp"),
            Object(Matching, "game/Unk7F00B400.cpp"),
            Object(Matching, "game/AVibrationManager.cpp"),
            Object(Matching, "game/ADiscErrorScreen.cpp"),
            Object(Matching, "game/Unk80043EC4.cpp"),
            Object(Matching, "game/Unk7F00DAF8.cpp"),
            Object(Matching, "game/Unk7F00FCE8.cpp"),
            Object(Matching, "game/AMoviePlayer.cpp"),
            Object(Matching, "game/ABINKMoviePlayer.cpp"),
            Object(Matching, "game/Unk80044198.cpp"),
            Object(Matching, "game/ARandom.cpp"),
            Object(Matching, "game/Unk7F011A28.cpp"),
            Object(Matching, "game/ASimpleVOManager.cpp"),
            Object(Matching, "game/Unk7F013714.cpp"),
            Object(Matching, "game/ASoundDebugState.cpp"),
            Object(Matching, "game/AModelLoader.cpp"),
            Object(Matching, "game/Unk7F024474.cpp"),
            Object(Matching, "game/Unk7F0245EC.cpp"),
            Object(Matching, "game/Unk7F024790.cpp"),
            Object(Matching, "game/AAnimationPose.cpp"),
            Object(Matching, "game/ABreakpointComponent.cpp"),
            Object(Matching, "game/AModel.cpp"),
            Object(Matching, "game/AModelFactory.cpp"),
            Object(Matching, "game/AModelInstance.cpp"),
            Object(Matching, "game/Unk7F0278BC.cpp"),
            Object(Matching, "game/Unk7F0285E0.cpp"),
            Object(NonMatching, "game/Unk7F0289B8.cpp"),
            Object(Matching, "game/ACamera.cpp"),
            Object(Matching, "game/Unk7F02A738.cpp"),
            Object(Matching, "game/Unk7F02E5D8.cpp"),
            Object(Matching, "game/ARenderer.cpp"),
            Object(Matching, "game/TMatrixStack.cpp"),
            Object(Matching, "game/ARendererGC.cpp"),
            Object(Matching, "game/ATextureLibraryManager.cpp"),
            Object(Matching, "game/AT2TextureNode.cpp"),
            Object(Matching, "game/TUnk7F031BE0.cpp"),
            Object(Matching, "game/AXYZViewportManager.cpp"),
            Object(Matching, "game/Unk7F032660.cpp"),
            Object(Matching, "game/AMaterialManager.cpp"),
            Object(Matching, "game/AUVAnimation.cpp"),
            Object(Matching, "game/Unk7F032FE4.cpp"),
            Object(Matching, "game/Unk7F033410.cpp"),
            Object(Matching, "game/AMesh.cpp"),
            Object(Matching, "game/Unk7F03373C.cpp"),
            Object(Matching, "game/Unk7F034004.cpp"),
            Object(Matching, "game/Unk7F034D04.cpp"),
            Object(Matching, "game/Unk7F0366B4.cpp"),
            Object(Matching, "game/Unk7F037284.cpp"),
            Object(Matching, "game/Unk7F037874.cpp"),
            Object(Matching, "game/ASkinShaderHAL.cpp"),
            Object(Matching, "game/Unk7F039B30.cpp"),
            Object(Matching, "game/AWorldShaderHAL.cpp"),
            Object(Matching, "game/Unk7F03C004.cpp"),
            Object(Matching, "game/Unk7F03C388.cpp"),
            Object(Matching, "game/Unk7F03CEA8.cpp"),
            Object(Matching, "game/Unk7F03CF5C.cpp"),
            Object(Matching, "game/Unk7F03DB88.cpp"),
            Object(Matching, "game/Unk7F03E00C.cpp"),
            Object(Matching, "game/Unk7F043934.cpp"),
            Object(Matching, "game/Unk7F043B3C.cpp"),
            Object(Matching, "game/Unk7F0451D4.cpp"),
            Object(Matching, "game/AGameStateController.cpp"),
            Object(Matching, "game/AArtMenuState.cpp"),
            Object(Matching, "game/Unk7F047360.cpp"),
            Object(Matching, "game/Unk7F04872C.cpp"),
            Object(Matching, "game/Unk7F0492D8.cpp"),
            Object(Matching, "game/Unk7F0499D8.cpp"),
            Object(Matching, "game/Unk7F04A278.cpp"),
            Object(Matching, "game/Unk7F04ACD4.cpp"),
            Object(Matching, "game/Unk7F04D05C.cpp"),
            Object(Matching, "game/Unk7F04DDCC.cpp"),
            Object(Matching, "game/Unk7F04E468.cpp"),
            Object(Matching, "game/Unk7F04F94C.cpp"),
            Object(Matching, "game/Unk7F050228.cpp"),
            Object(Matching, "game/Unk7F051150.cpp"),
            Object(Matching, "game/Unk7F051BBC.cpp"),
            Object(Matching, "game/Unk7F05228C.cpp"),
            Object(Matching, "game/Unk7F0526EC.cpp"),
            Object(Matching, "game/Unk7F0541A0.cpp"),
            Object(Matching, "game/Unk7F0547A8.cpp"),
            Object(Matching, "game/Unk7F05517C.cpp"),
            Object(Matching, "game/Unk7F05562C.cpp"),
            Object(Matching, "game/Unk7F055FDC.cpp"),
            Object(Matching, "game/Unk7F056D40.cpp"),
            Object(Matching, "game/Unk7F056F40.cpp"),
            Object(Matching, "game/Unk7F058590.cpp"),
            Object(Matching, "game/Unk7F05A2B0.cpp"),
            Object(Matching, "game/Unk7F05AB7C.cpp"),
            Object(Matching, "game/Unk7F05B768.cpp"),
            Object(Matching, "game/Unk7F05BB40.cpp"),
            Object(Matching, "game/Unk7F05CBA8.cpp"),
            Object(Matching, "game/Unk7F05CF7C.cpp"),
            Object(Matching, "game/Unk7F05D300.cpp"),
            Object(Matching, "game/Unk7F05DADC.cpp"),
            Object(Matching, "game/Unk7F064728.cpp"),
            Object(Matching, "game/Unk7F064ED4.cpp"),
            Object(Matching, "game/Unk7F065C84.cpp"),
            Object(Matching, "game/Unk7F0664BC.cpp"),
            Object(Matching, "game/Unk7F0665A4.cpp"),
            Object(Matching, "game/Unk7F067140.cpp"),
            Object(Matching, "game/Unk7F0676F4.cpp"),
            Object(Matching, "game/Unk7F067E14.cpp"),
            Object(Matching, "game/Unk7F067F80.cpp"),
            Object(Matching, "game/Unk7F07016C.cpp"),
            Object(Matching, "game/Unk7F0703CC.cpp"),
            Object(Matching, "game/Unk7F070970.cpp"),
            Object(Matching, "game/Unk7F071B74.cpp"),
            Object(Matching, "game/Unk7F06FFA8.cpp"),
            Object(Matching, "game/Unk7F06F378.cpp"),
            Object(Matching, "game/Unk7F069FD0.cpp"),
            Object(Matching, "game/Unk7F067CF4.cpp"),
            Object(Matching, "game/Unk7F068314.cpp"),
            Object(Matching, "game/Unk7F068F84.cpp"),
            Object(Matching, "game/Unk7F0691A0.cpp"),
            Object(Matching, "game/Unk7F0694B0.cpp"),
            Object(Matching, "game/Unk7F0697A0.cpp"),
            Object(Matching, "game/Unk7F069934.cpp"),
            Object(Matching, "game/Unk7F069CF4.cpp"),
            Object(Matching, "game/Unk7F072524.cpp"),
            Object(Matching, "game/Unk7F06A3F4.cpp"),
            Object(Matching, "game/Unk7F06B4D4.cpp"),
            Object(Matching, "game/Unk7F06CD00.cpp"),
            Object(Matching, "game/Unk7F06CE24.cpp"),
            Object(Matching, "game/Unk7F06DE8C.cpp"),
            Object(Matching, "game/Unk7F06E174.cpp"),
            Object(Matching, "game/Unk7F06EA74.cpp"),
            Object(Matching, "game/Unk7F06F088.cpp"),
            Object(Matching, "game/Unk7F06F588.cpp"),
            Object(Matching, "game/Unk7F06FAE0.cpp"),
            Object(Matching, "game/Unk7F0705DC.cpp"),
            Object(Matching, "game/Unk7F070B68.cpp"),
            Object(Matching, "game/Unk7F071360.cpp"),
            Object(Matching, "game/Unk7F07237C.cpp"),
            Object(Matching, "game/Unk7F072588.cpp"),
            Object(Matching, "game/Unk7F0726C4.cpp"),
            Object(Matching, "game/Unk7F0728C4.cpp"),
            Object(Matching, "game/Unk7F05E8C0.cpp"),
            Object(Matching, "game/Unk7F05F168.cpp"),
            Object(Matching, "game/Unk7F05FBD0.cpp"),
            Object(Matching, "game/Unk7F060120.cpp"),
            Object(Matching, "game/Unk7F06147C.cpp"),
            Object(Matching, "game/Unk7F0625B8.cpp"),
            Object(Matching, "game/Unk7F062698.cpp"),
            Object(Matching, "game/Unk7F062ED0.cpp"),
            Object(Matching, "game/Unk7F0637FC.cpp"),
            Object(Matching, "game/Unk7F06439C.cpp"),
            Object(Matching, "game/Unk7F061548.cpp"),
            Object(Matching, "game/Unk7F0601D8.cpp"),
            Object(Matching, "game/Unk7F07209C.cpp"),
            Object(Matching, "game/Unk7F072E50.cpp"),
            Object(Matching, "game/Unk7F07347C.cpp"),
            Object(Matching, "game/Unk7F0748AC.cpp"),
            Object(Matching, "game/Unk7F074B54.cpp"),
            Object(Matching, "game/Unk7F085F78.cpp"),
            Object(Matching, "game/ACollisionSurfaces.cpp"),
            Object(Matching, "game/Unk7F086C6C.cpp"),
            Object(Matching, "game/Unk7F086CEC.cpp"),
            Object(Matching, "game/AMaterialLibraryManagerList.cpp"),
            Object(Matching, "game/AMaterialLibrary.cpp"),
            Object(Matching, "game/ALocaleEnumMap.cpp"),
            Object(Matching, "game/ALocaleManager.cpp"),
            Object(Matching, "game/Unk7F087AD0.cpp"),
            Object(Matching, "game/Unk7F08C204.cpp"),
            Object(Matching, "game/Unk7F08C21C.cpp"),
            Object(Matching, "game/Unk7F08C314.cpp"),
            Object(Matching, "game/Unk7F0A75D8.cpp"),
            Object(Matching, "game/Unk7F0A7938.cpp"),
            Object(Matching, "game/Unk7F0A7C28.cpp"),
            Object(Matching, "game/Unk7F0A8194.cpp"),
            Object(Matching, "game/Unk7F0A8F68.cpp"),
            Object(Matching, "game/Unk7F0A9044.cpp"),
            Object(Matching, "game/Unk7F0AA100.cpp"),
            Object(Matching, "game/Unk7F0AA8D4.cpp"),
            Object(Matching, "game/Unk7F0AA9D4.cpp"),
            Object(Matching, "game/Unk7F0AAF6C.cpp"),
            Object(Matching, "game/Unk7F0AB6AC.cpp"),
            Object(Matching, "game/Unk7F0ABB1C.cpp"),
            Object(Matching, "game/Unk7F0ABE3C.cpp"),
            Object(Matching, "game/Unk7F0AC1E4.cpp"),
            Object(Matching, "game/Unk7F0AC32C.cpp"),
            Object(Matching, "game/Unk7F0ACA44.cpp"),
            Object(Matching, "game/Unk7F0ACCE0.cpp"),
            Object(Matching, "game/Unk7F0AE6A4.cpp"),
            Object(Matching, "game/Unk7F0C1DC4.cpp"),
            Object(Matching, "game/Unk7F0C2A84.cpp"),
            Object(Matching, "game/Unk7F0C73AC.cpp"),
            Object(Matching, "game/Unk7F0C7868.cpp"),
            Object(Matching, "game/Unk7F0C8D90.cpp"),
            Object(Matching, "game/Unk7F0C91E0.cpp"),
            Object(Matching, "game/AInvisibleEntity.cpp"),
            Object(Matching, "game/Unk7F0C9AA0.cpp"),
            Object(Matching, "game/AProp.cpp"),
            Object(Matching, "game/Unk7F0CC468.cpp"),
            Object(Matching, "game/Unk7F0CC5C4.cpp"),
            Object(Matching, "game/Unk7F0D7710.cpp"),
            Object(Matching, "game/Unk7F0D78AC.cpp"),
            Object(Matching, "game/Unk7F0D9C64.cpp"),
            Object(Matching, "game/Unk7F0DAEA4.cpp"),
            Object(Matching, "game/Unk7F0DB674.cpp"),
            Object(Matching, "game/Unk7F0DB938.cpp"),
            Object(Matching, "game/Unk7F0DBA30.cpp"),
            Object(Matching, "game/Unk7F0DCEC8.cpp"),
            Object(Matching, "game/Unk7F0DD324.cpp"),
            Object(Matching, "game/Unk7F0DD94C.cpp"),
            Object(Matching, "game/Unk7F0DDC88.cpp"),
            Object(Matching, "game/Unk7F0DDD48.cpp"),
            Object(Matching, "game/Unk7F0DE2E8.cpp"),
            Object(Matching, "game/Unk7F0DF6CC.cpp"),
            Object(Matching, "game/Unk7F0DFC54.cpp"),
            Object(Matching, "game/Unk7F0E0678.cpp"),
            Object(Matching, "game/Unk7F0E0B0C.cpp"),
            Object(Matching, "game/Unk7F0E0DD0.cpp"),
            Object(Matching, "game/Unk7F0E0EC8.cpp"),
            Object(Matching, "game/Unk7F0E12EC.cpp"),
            Object(Matching, "game/Unk7F0E15B0.cpp"),
            Object(Matching, "game/Unk7F0E16A8.cpp"),
            Object(Matching, "game/Unk7F0E23D4.cpp"),
            Object(Matching, "game/Unk7F0E31D0.cpp"),
            Object(Matching, "game/Unk7F0E35B8.cpp"),
            Object(Matching, "game/Unk7F0E36A4.cpp"),
            Object(Matching, "game/Unk7F0E6664.cpp"),
            Object(Matching, "game/Unk7F0E6F68.cpp"),
            Object(Matching, "game/Unk7F0E722C.cpp"),
            Object(Matching, "game/Unk7F0E7804.cpp"),
            Object(Matching, "game/Unk7F0E7890.cpp"),
            Object(Matching, "game/Unk7F0E7CCC.cpp"),
            Object(Matching, "game/Unk7F0E80E4.cpp"),
            Object(Matching, "game/Unk7F0E83A8.cpp"),
            Object(Matching, "game/Unk7F0E84A0.cpp"),
            Object(Matching, "game/Unk7F0E8CA4.cpp"),
            Object(Matching, "game/Unk7F0E8F68.cpp"),
            Object(Matching, "game/Unk7F0E8FF4.cpp"),
            Object(Matching, "game/Unk7F0EE004.cpp"),
            Object(Matching, "game/Unk7F0F23F4.cpp"),
            Object(Matching, "game/Unk7F0F758C.cpp"),
            Object(Matching, "game/Unk7F0F8280.cpp"),
            Object(Matching, "game/Unk7F0FCB9C.cpp"),
            Object(Matching, "game/Unk7F0FEF50.cpp"),
            Object(Matching, "game/Unk7F110A9C.cpp"),
            Object(Matching, "game/Unk7F110EAC.cpp"),
            Object(Matching, "game/Unk7F111BDC.cpp"),
            Object(Matching, "game/Unk7F112FAC.cpp"),
            Object(Matching, "game/Unk7F114A70.cpp"),
            Object(Matching, "game/Unk7F115954.cpp"),
            Object(Matching, "game/Unk7F116E94.cpp"),
            Object(Matching, "game/Unk7F1183D8.cpp"),
            Object(Matching, "game/Unk7F1188B0.cpp"),
            Object(NonMatching, "game/Unk7F119B44.cpp"),
            Object(Matching, "game/Unk7F11A78C.cpp"),
            Object(Matching, "game/Unk7F11B5E0.cpp"),
            Object(Matching, "game/Unk7F11C058.cpp"),
            Object(Matching, "game/Unk7F11C888.cpp"),
            Object(Matching, "game/Unk7F11EDF4.cpp"),
            Object(Matching, "game/Unk7F11F0D0.cpp"),
            Object(Matching, "game/Unk7F1208D4.cpp"),
            Object(Matching, "game/Unk7F1266BC.cpp"),
            Object(Matching, "game/Unk7F12762C.cpp"),
            Object(Matching, "game/Unk7F1285E4.cpp"),
            Object(Matching, "game/Unk7F128AD0.cpp"),
            Object(Matching, "game/Unk7F12A6A4.cpp"),
            Object(Matching, "game/Unk7F12C39C.cpp"),
            Object(Matching, "game/Unk7F12C6D0.cpp"),
            Object(Matching, "game/Unk7F12CCEC.cpp"),
            Object(Matching, "game/Unk7F12F718.cpp"),
            Object(Matching, "game/Unk7F130194.cpp"),
            Object(Matching, "game/Unk7F13040C.cpp"),
            Object(Matching, "game/Unk7F1318C8.cpp"),
            Object(Matching, "game/Unk7F131AFC.cpp"),
            Object(Matching, "game/Unk7F134D3C.cpp"),
            Object(Matching, "game/Unk7F136790.cpp"),
            Object(Matching, "game/Unk7F138104.cpp"),
            Object(Matching, "game/Unk7F138700.cpp"),
            Object(Matching, "game/Unk7F139580.cpp"),
            Object(Matching, "game/APickupManager.cpp"),
            Object(Matching, "game/Unk7F13BCD0.cpp"),
            Object(Matching, "game/APickupData.cpp"),
            Object(Matching, "game/APickupSolid.cpp"),
            Object(Matching, "game/Unk7F13CB74.cpp"),
            Object(Matching, "game/Unk7F13CE1C.cpp"),
            Object(Matching, "game/Unk7F13D6BC.cpp"),
            Object(Matching, "game/Unk7F13FD6C.cpp"),
            Object(Matching, "game/Unk7F140ACC.cpp"),
            Object(Matching, "game/Unk7F140DF0.cpp"),
            Object(Matching, "game/Unk7F1413B4.cpp"),
            Object(Matching, "game/Unk7F141604.cpp"),
            Object(Matching, "game/Unk7F14394C.cpp"),
            Object(Matching, "game/Unk7F144698.cpp"),
            Object(Matching, "game/Unk7F144914.cpp"),
            Object(Matching, "game/Unk7F144F04.cpp"),
            Object(Matching, "game/Unk7F145128.cpp"),
            Object(Matching, "game/Unk7F14584C.cpp"),
            Object(Matching, "game/Unk7F153938.cpp"),
            Object(Matching, "game/Unk7F157910.cpp"),
            Object(Matching, "game/Unk7F157C88.cpp"),
            Object(Matching, "game/Unk7F157F78.cpp"),
            Object(Matching, "game/Unk7F15909C.cpp"),
            Object(Matching, "game/Unk7F159264.cpp"),
            Object(Matching, "game/Unk7F159554.cpp"),
            Object(Matching, "game/Unk7F15AB5C.cpp"),
            Object(Matching, "game/Unk7F15B1A8.cpp"),
            Object(Matching, "game/Unk7F15B498.cpp"),
            Object(Matching, "game/Unk7F15BB6C.cpp"),
            Object(Matching, "game/Unk7F15C114.cpp"),
            Object(Matching, "game/Unk7F15C404.cpp"),
            Object(Matching, "game/Unk7F15FFE8.cpp"),
            Object(Matching, "game/Unk7F1682B8.cpp"),
            Object(Matching, "game/Unk7F1686A8.cpp"),
            Object(Matching, "game/Unk7F16EC74.cpp"),
            Object(Matching, "game/Unk7F16F128.cpp"),
            Object(Matching, "game/Unk7F16FA2C.cpp"),
            Object(Matching, "game/Unk7F170158.cpp"),
            Object(Matching, "game/Unk7F17B6A8.cpp"),
            Object(Matching, "game/Unk7F17BC10.cpp"),
            Object(Matching, "game/Unk7F17C300.cpp"),
            Object(Matching, "game/Unk7F17C508.cpp"),
            Object(Matching, "game/Unk7F17C6E8.cpp"),
            Object(Matching, "game/Unk7F17C8E0.cpp"),
            Object(Matching, "game/Unk7F17CE28.cpp"),
            Object(Matching, "game/Unk7F17DBBC.cpp"),
            Object(Matching, "game/Unk7F17E67C.cpp"),
            Object(Matching, "game/Unk7F17F70C.cpp"),
            Object(Matching, "game/Unk7F17FB7C.cpp"),
            Object(Matching, "game/Unk7F17FE5C.cpp"),
            Object(Matching, "game/Unk7F180328.cpp"),
            Object(Matching, "game/Unk7F180948.cpp"),
            Object(Matching, "game/Unk7F180CA4.cpp"),
            Object(Matching, "game/Unk7F180E3C.cpp"),
            Object(Matching, "game/Unk7F181474.cpp"),
            Object(Matching, "game/Unk7F1816E8.cpp"),
            Object(Matching, "game/Unk7F1818E0.cpp"),
            Object(Matching, "game/Unk7F1820B0.cpp"),
            Object(Matching, "game/Unk7F183024.cpp"),
            Object(Matching, "game/Unk7F183294.cpp"),
            Object(Matching, "game/Unk7F18499C.cpp"),
            Object(Matching, "game/Unk7F184F78.cpp"),
            Object(Matching, "game/Unk7F185760.cpp"),
            Object(Matching, "game/Unk7F186B9C.cpp"),
            Object(Matching, "game/Unk7F186E0C.cpp"),
            Object(NonMatching, "game/Unk7F187468.cpp"),
            Object(Matching, "game/Unk7F187A54.cpp"),
            Object(Matching, "game/Unk7F188200.cpp"),
            Object(Matching, "game/Unk7F188DC0.cpp"),
            Object(Matching, "game/Unk7F189CD4.cpp"),
            Object(Matching, "game/Unk7F189FE8.cpp"),
            Object(Matching, "game/Unk7F18A844.cpp"),
            Object(Matching, "game/Unk7F18B414.cpp"),
            Object(Matching, "game/Unk7F03D404.cpp"),
            Object(Matching, "game/Unk7F120160.cpp"),
            Object(Matching, "game/Unk7F03FFA4.cpp"),
            Object(Matching, "game/Unk7F03E53C.cpp"),
            Object(Matching, "game/Unk7F03ED30.cpp"),
            Object(Matching, "game/Unk7F03F09C.cpp"),
            Object(Matching, "game/Unk7F040280.cpp"),
            Object(Matching, "game/Unk7F04229C.cpp"),
            Object(Matching, "game/Unk7F042780.cpp"),
            Object(Matching, "game/Unk7F04EAB4.cpp"),
            Object(Matching, "game/Unk7F15DC9C.cpp"),
            Object(Matching, "game/Unk7F058C0C.cpp"),
            Object(Matching, "game/Unk7F059958.cpp"),
            Object(Matching, "game/Unk7F055C9C.cpp"),
            Object(Matching, "game/Unk7F05185C.cpp"),
            Object(Matching, "game/Unk7F04E7C0.cpp"),
            Object(Matching, "game/Unk7F054CCC.cpp"),
            Object(Matching, "game/Unk7F053D5C.cpp"),
            Object(Matching, "game/Unk7F057EDC.cpp"),
            Object(Matching, "game/Unk7F0578C4.cpp"),
            Object(Matching, "game/Unk7F0567F4.cpp"),
            Object(Matching, "game/Unk7F056474.cpp"),
            Object(Matching, "game/Unk7F057188.cpp"),
            Object(Matching, "game/Unk7F057594.cpp"),
            Object(Matching, "game/Unk7F05877C.cpp"),
            Object(Matching, "game/Unk7F058F0C.cpp"),
            Object(Matching, "game/Unk7F065688.cpp"),
            Object(Matching, "game/Unk7F0653B8.cpp"),
            Object(Matching, "game/Unk7F065944.cpp"),
            Object(Matching, "game/Unk7F04CD1C.cpp"),
            Object(Matching, "game/Unk7F051490.cpp"),
            Object(Matching, "game/Unk7F1181C4.cpp"),
            Object(Matching, "game/Unk7F1185EC.cpp"),
            Object(Matching, "game/Unk7F136474.cpp"),
            Object(Matching, "game/Unk7F134184.cpp"),
            Object(Matching, "game/Unk7F130678.cpp"),
            Object(Matching, "game/Unk7F12E2AC.cpp"),
            Object(Matching, "game/Unk7F137E34.cpp"),
            Object(Matching, "game/Unk7F12FE58.cpp"),
            Object(Matching, "game/Unk7F120690.cpp"),
            Object(Matching, "game/Unk7F13DBC0.cpp"),
            Object(Matching, "game/Unk7F13E260.cpp"),
            Object(Matching, "game/Unk7F13E924.cpp"),
            Object(Matching, "game/Unk7F13EFB8.cpp"),
            Object(Matching, "game/Unk7F13F6AC.cpp"),
            Object(Matching, "game/Unk7F14042C.cpp"),
            Object(Matching, "game/Unk7F13D8F8.cpp"),
            Object(Matching, "game/Unk7F168488.cpp"),
            Object(Matching, "game/Unk7F168020.cpp"),
            Object(Matching, "game/Unk7F168098.cpp"),
            Object(Matching, "game/Unk7F128080.cpp"),
            Object(Matching, "game/Unk7F139820.cpp"),
            Object(Matching, "game/Unk7F130970.cpp"),
            Object(Matching, "game/Unk7F04C94C.cpp"),
            Object(Matching, "game/Unk7F047E60.cpp"),
            Object(Matching, "game/Unk7F0482CC.cpp"),
            Object(Matching, "game/Unk7F03CAF8.cpp"),
            Object(Matching, "game/Unk7F03D8DC.cpp"),
            Object(Matching, "game/Unk7F03D944.cpp"),
            Object(Matching, "game/Unk7F139114.cpp"),
            Object(Matching, "game/Unk7F04FCFC.cpp"),
            Object(Matching, "game/Unk7F051D5C.cpp"),
            Object(Matching, "game/Unk7F059390.cpp"),
            Object(Matching, "game/Unk7F059C64.cpp"),
            Object(Matching, "game/Unk7F043D8C.cpp"),
            Object(Matching, "game/Unk7F043F4C.cpp"),
            Object(Matching, "game/Unk7F11E940.cpp"),
            Object(Matching, "game/Unk7F036ED4.cpp"),
            Object(Matching, "game/Unk7F144148.cpp"),
            Object(Matching, "game/Unk7F158224.cpp"),
            Object(Matching, "game/Unk7F15A74C.cpp"),
            Object(Matching, "game/Unk7F156850.cpp"),
            Object(Matching, "game/Unk7F145D7C.cpp"),
            Object(Matching, "game/Unk7F043448.cpp"),
            Object(Matching, "game/Unk7F0449E0.cpp"),
            Object(Matching, "game/Unk7F1648D0.cpp"),
            Object(Matching, "game/Unk7F165750.cpp"),
            Object(Matching, "game/Unk7F165BF8.cpp"),
            Object(Matching, "game/Unk7F166FE4.cpp"),
            Object(Matching, "game/Unk7F16740C.cpp"),
            Object(Matching, "game/Unk7F167CB0.cpp"),
            Object(Matching, "game/Unk7F167D28.cpp"),
            Object(Matching, "game/Unk7F029C54.cpp"),
            Object(Matching, "game/Unk7F0A83A0.cpp"),
            Object(Matching, "game/Unk7F0ADAC0.cpp"),
            Object(Matching, "game/Unk7F0ADCD0.cpp"),
            Object(Matching, "game/Unk7F0CBD78.cpp"),
            Object(Matching, "game/Unk7F127964.cpp"),
            Object(Matching, "game/Unk7F126C48.cpp"),
            Object(Matching, "game/Unk7F11F360.cpp"),
            Object(Matching, "game/Unk7F1344F4.cpp"),
            Object(Matching, "game/Unk7F129480.cpp"),
            Object(Matching, "game/Unk7F137578.cpp"),
            Object(Matching, "game/Unk7F02E010.cpp"),
            Object(Matching, "game/Unk7F0FB9F4.cpp"),
            Object(Matching, "game/Unk7F142298.cpp"),
            Object(Matching, "game/Unk7F1424D4.cpp"),
            Object(Matching, "game/Unk7F1430BC.cpp"),
            Object(Matching, "game/Unk7F12E5FC.cpp"),
            Object(Matching, "game/Unk7F156D28.cpp"),
            Object(Matching, "game/Unk7F130E24.cpp"),
            Object(Matching, "game/Unk7F118F90.cpp"),
            Object(Matching, "game/Unk7F12D094.cpp"),
            Object(Matching, "game/Unk7F1355AC.cpp"),
            Object(Matching, "game/Unk7F133234.cpp"),
            Object(Matching, "game/Unk7F123C34.cpp"),
            Object(Matching, "game/Unk7F159954.cpp"),
            Object(Matching, "game/ABuildPathJob.cpp"),
            Object(Matching, "game/AProjectileBubble.cpp"),
            Object(Matching, "game/AJob.cpp"),
            Object(Matching, "game/AJobQueue.cpp"),
            Object(Matching, "game/Unk7F022458.cpp"),
            Object(Matching, "game/AKeyFrameLibraryManager.cpp"),
            Object(Matching, "game/Unk7F162148.cpp"),
            Object(Matching, "game/Unk7F162610.cpp"),
            Object(Matching, "game/Unk7F162774.cpp"),
            Object(Matching, "game/Unk7F1636E4.cpp"),
            Object(Matching, "game/Unk7F163754.cpp"),
            Object(Matching, "game/Unk7F164580.cpp"),
            Object(Matching, "game/AVortexLookAt.cpp"),
            Object(Matching, "game/Unk7F139C48.cpp"),
            Object(Matching, "game/Unk7F044260.cpp"),
            Object(Matching, "game/ATestState.cpp"),
            Object(Matching, "game/Unk7F04D3CC.cpp"),
            Object(Matching, "game/Unk7F0ECF50.cpp"),
            Object(Matching, "game/Unk7F0EE7E8.cpp"),
            # Stub sources with only the class registration (tools/gen_class_stubs.py).
            *[
                Object(NonMatching, line.strip())
                for line in open("config/GU6E78/class_stubs.txt")
                if line.strip() and not line.startswith("#")
            ],
        ],
    ),
    GameLib(
        "toshi",
        [
            # Toshi engine units (tools/link_unit.py inserts here).
        ],
        category="toshi",
    ),
]


# Optional extra categories for progress tracking
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("toshi", "Toshi Engine"),
    ProgressCategory("sdk", "SDK Code"),
    ProgressCategory("libs", "Middleware (FMOD, Bink)"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Count a function only when every relocation points at the same symbol and
    # address, and referenced data has the same value.
    "--config",
    "functionRelocDiffs=all",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
