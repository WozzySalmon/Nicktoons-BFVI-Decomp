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


# The game's few C files, whose code is in main.dol. They are C, not C++: the
# strings of a table are written in reverse, and memset with a constant size is
# called without a prototype. Their globals sit in each file's own .bss and .sbss,
# not in the common area, so the original had -fno-common for C (g++ never uses it).
cflags_game_c = [
    "-O2",
    "-ffast-math",
    "-fno-common",
    "-Iinclude",
    f"-Ibuild/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]


def GameCLib(lib_name: str, objects: List[Object], category: str = "game", section: str = ".text") -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": PRODG_VERSION,
        "cflags": cflags_game_c,
        "progress_category": category,
        "rename_sections": {".text": section},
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
            Object(Matching, "game/ASoundData.cpp"),
            Object(Matching, "game/SoundFunctions.cpp"),
            Object(Matching, "game/ASoundManager.cpp"),
            Object(Matching, "game/ASoundList.cpp"),
            Object(Matching, "game/ASoundReverb.cpp"),
            Object(Matching, "game/ASoundReverbPresets.cpp"),
            Object(Matching, "game/ASoundBank.cpp"),
            Object(Matching, "game/AApplication.cpp"),
            Object(Matching, "game/AAssetStreaming.cpp"),
            Object(Matching, "game/AMainThreadJob.cpp"),
            Object(Matching, "game/ACharacterFile.cpp"),
            Object(Matching, "game/ACharacterFiles.cpp"),
            Object(Matching, "game/ACharacterStreamer.cpp"),
            Object(Matching, "game/AApplicationStart.cpp"),
            Object(Matching, "game/Unk80043D30.cpp"),
            Object(Matching, "game/AInputHelper.cpp"),
            Object(Matching, "game/AInputHelperGC.cpp"),
            Object(Matching, "game/AInputButtons.cpp"),
            Object(Matching, "game/AInputManager2.cpp"),
            Object(Matching, "game/AConsoleVar.cpp"),
            Object(Matching, "game/ASoundBankFSB.cpp"),
            Object(Matching, "game/MemoryPools.cpp"),
            Object(Matching, "game/OnOutOfMemory.cpp"),
            Object(Matching, "game/AMemoryScreen.cpp"),
            Object(Matching, "game/ACheatManager.cpp"),
            Object(Matching, "game/TurnMatrices.cpp"),
            Object(Matching, "game/AGUIFourRectangles.cpp"),
            Object(Matching, "game/A2GUIRenderer.cpp"),
            Object(Matching, "game/AHealthBar.cpp"),
            Object(Matching, "game/AMessageBox.cpp"),
            Object(Matching, "game/APlayerHudPanel.cpp"),
            Object(Matching, "game/APlayerHud.cpp"),
            Object(Matching, "game/ALocationIcon.cpp"),
            Object(Matching, "game/APlayerHudCounter.cpp"),
            Object(Matching, "game/APlayerHudCounterData.cpp"),
            Object(Matching, "game/ACoconukeAmmoHud.cpp"),
            Object(Matching, "game/ABonusLevelTimer.cpp"),
            Object(Matching, "game/AUsePrompt.cpp"),
            Object(Matching, "game/AUsePromptManager.cpp"),
            Object(Matching, "game/AEntityIcon.cpp"),
            Object(Matching, "game/AEntityIconManager.cpp"),
            Object(Matching, "game/ACollisionHitPool.cpp"),
            Object(Matching, "game/ACollisionHitSweep.cpp"),
            Object(Matching, "game/ACollisionMasks.cpp"),
            Object(Matching, "game/ACollisionManager2.cpp"),
            Object(Matching, "game/ACollisionModel.cpp"),
            Object(Matching, "game/ACollisionModelInstance.cpp"),
            Object(Matching, "game/ACollisionObject.cpp"),
            Object(Matching, "game/ATerrainLODBlock.cpp"),
            Object(Matching, "game/ATerrainVISGroup.cpp"),
            Object(Matching, "game/ALevelEffects.cpp"),
            Object(Matching, "game/AShadow.cpp"),
            Object(Matching, "game/AShadowModel.cpp"),
            Object(Matching, "game/AShadowModelManager.cpp"),
            Object(Matching, "game/ACharacterEffects.cpp"),
            Object(Matching, "game/AFXCompositionCommand.cpp"),
            Object(Matching, "game/AFXCompositionInstance.cpp"),
            Object(Matching, "game/AFXCompositionManager.cpp"),
            Object(Matching, "game/TGenericParticles.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/TGenericParticlesSettings.cpp"),
            Object(Matching, "game/TKeyframeParticles.cpp"),
            Object(Matching, "game/TParticleAffector.cpp"),
            Object(Matching, "game/TParticleAffectorCappedSpeedDrag.cpp"),
            Object(Matching, "game/TParticleAffectorDrag.cpp"),
            Object(Matching, "game/TParticleAffectorForce.cpp"),
            Object(Matching, "game/TParticleAffectorPhysics.cpp"),
            Object(Matching, "game/TParticleAffectorPushPull.cpp"),
            Object(Matching, "game/TParticleAffectorRandomForce.cpp"),
            Object(Matching, "game/TParticleAffectorRotateAroundEmitterX.cpp"),
            Object(Matching, "game/TParticleAffectorRotateAroundEmitterY.cpp"),
            Object(Matching, "game/TParticleAffectorRotateAroundEmitterZ.cpp"),
            Object(Matching, "game/TParticleAffectorVelocityRotate.cpp"),
            Object(Matching, "game/TParticleEffect.cpp"),
            Object(Matching, "game/TParticleEffectInstance.cpp"),
            Object(Matching, "game/TParticleEffectManager.cpp"),
            Object(Matching, "game/TParticleInit.cpp"),
            Object(Matching, "game/TParticleInitColour.cpp"),
            Object(Matching, "game/TParticleInitFloat.cpp"),
            Object(Matching, "game/TParticleInitInt32.cpp"),
            Object(Matching, "game/TParticleInitV2.cpp"),
            Object(Matching, "game/TParticleInitV3.cpp"),
            Object(Matching, "game/TParticleInitV4.cpp"),
            Object(Matching, "game/TParticleKeyframe.cpp"),
            Object(Matching, "game/TParticleKeyframeColour.cpp"),
            Object(Matching, "game/TParticleKeyframeEventRandomiseVelDirs.cpp"),
            Object(Matching, "game/TParticleKeyframeEventReverseVelDirs.cpp"),
            Object(Matching, "game/TParticleKeyframeMass.cpp"),
            Object(Matching, "game/TParticleKeyframeSize.cpp"),
            Object(Matching, "game/TParticleKeyframeTimeline.cpp"),
            Object(Matching, "game/TParticleKeyframeUV.cpp"),
            Object(Matching, "game/TParticleMaterial.cpp"),
            Object(Matching, "game/TParticleMaterialManager.cpp"),
            Object(Matching, "game/TParticleMesh.cpp"),
            Object(Matching, "game/TParticleModelManager.cpp"),
            Object(Matching, "game/TParticles.cpp"),
            Object(Matching, "game/TParticleSystem.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/ASubtitle.cpp"),
            Object(Matching, "game/ASubtitleManager.cpp"),
            Object(Matching, "game/ABonusGame.cpp"),
            Object(Matching, "game/ACostumeManager.cpp"),
            Object(Matching, "game/AGndMotorComponent.cpp"),
            Object(Matching, "game/AEntityComponent.cpp"),
            Object(Matching, "game/AEntityData.cpp"),
            Object(Matching, "game/AEntityFactory.cpp"),
            Object(Matching, "game/AEntityFramework.cpp"),
            Object(Matching, "game/AEntityHash.cpp"),
            Object(Matching, "game/AEntityPackets.cpp"),
            Object(Matching, "game/ATRBResource.cpp"),
            Object(Matching, "game/ATriggerUtil.cpp"),
            Object(Matching, "game/AEnemyBehaviour.cpp"),
            Object(Matching, "game/AEnemySchedule.cpp"),
            Object(Matching, "game/AEnemyManager.cpp"),
            Object(Matching, "game/ASandMonsterBehaviour.cpp"),
            Object(Matching, "game/ASandMonsterSchedule.cpp"),
            Object(Matching, "game/ASandGruntBehaviour.cpp"),
            Object(Matching, "game/ASandGruntSchedule.cpp"),
            Object(Matching, "game/ASandGruntMissileBehaviour.cpp"),
            Object(Matching, "game/ASandGruntMissileSchedule.cpp"),
            Object(Matching, "game/AInsectGuardBehaviour.cpp"),
            Object(Matching, "game/AInsectGuardSchedule.cpp"),
            Object(Matching, "game/ACrustyArmouredBehaviour.cpp"),
            Object(Matching, "game/ACrustyArmouredSchedule.cpp"),
            Object(Matching, "game/AVegieBruteBehaviour.cpp"),
            Object(Matching, "game/AVegieBruteSchedule.cpp"),
            Object(Matching, "game/APlayer.cpp"),
            Object(Matching, "game/AFollowPositions.cpp"),
            Object(Matching, "game/APlayerManager.cpp"),
            Object(Matching, "game/APlayerSchedule.cpp"),
            Object(Matching, "game/AAINavigator.cpp"),
            Object(Matching, "game/AAIPathFinder.cpp"),
            Object(Matching, "game/AAISteer.cpp"),
            Object(Matching, "game/ATeleportSearch.cpp"),
            Object(Matching, "game/APathfindingComponent.cpp"),
            Object(Matching, "game/AAIClimb.cpp"),
            Object(Matching, "game/AAIJumpTrajectory.cpp"),
            Object(Matching, "game/AAIMoveProbe.cpp"),
            Object(Matching, "game/AIMoveGoal.cpp"),
            Object(Matching, "game/AAINetwork.cpp"),
            Object(Matching, "game/AAINode.cpp"),
            Object(Matching, "game/AAINodeHash.cpp"),
            Object(Matching, "game/AAIPath.cpp"),
            Object(Matching, "game/AAIConstants.cpp"),
            Object(Matching, "game/AAIWaypoint.cpp"),
            Object(Matching, "game/AModelProjectile.cpp"),
            Object(Matching, "game/AProjectileManager.cpp"),
            Object(Matching, "game/AProjectilePool.cpp"),
            Object(Matching, "game/AAIBehaviour.cpp"),
            Object(Matching, "game/AAISchedule.cpp"),
            Object(Matching, "game/AAIScheduleList.cpp"),
            Object(Matching, "game/AAIScheduleManager.cpp"),
            Object(Matching, "game/AEntityModelComponent.cpp"),
            Object(Matching, "game/TVibrator.cpp"),
            Object(Matching, "game/T2GUI.cpp"),
            Object(Matching, "game/T2GUIElement.cpp"),
            Object(Matching, "game/T2GUIFont.cpp"),
            Object(Matching, "game/T2GUIPolygon.cpp"),
            Object(Matching, "game/T2GUIRectangle.cpp"),
            Object(Matching, "game/T2GUIRenderer.cpp"),
            Object(Matching, "game/T2GUITextBox.cpp"),
            Object(Matching, "game/T2GUITextureSectionManager.cpp"),
            Object(Matching, "game/T2GUITransform.cpp"),
            Object(Matching, "game/T2Locale.cpp"),
            Object(Matching, "game/TLoadingCallback.cpp"),
            Object(Matching, "game/TCollision.cpp"),
            Object(Matching, "game/TCompress.cpp"),
            Object(Matching, "game/TDLL.cpp"),
            Object(Matching, "game/TNullFile.cpp"),
            Object(Matching, "game/TISOFileSystem.cpp"),
            Object(Matching, "game/TNativeFile.cpp"),
            Object(Matching, "game/TRenderAdapter.cpp"),
            Object(Matching, "game/TModelHAL.cpp"),
            Object(Matching, "game/TRenderCaptureGC.cpp"),
            Object(Matching, "game/TBufferedReader.cpp"),
            Object(Matching, "game/TRenderCapture.cpp"),
            Object(Matching, "game/AProjectileVolcanicGrunt.cpp"),
            Object(Matching, "game/TApplication.cpp"),
            Object(Matching, "game/TDebug.cpp"),
            Object(Matching, "game/TDList.cpp"),
            Object(Matching, "game/TGenericEmitter.cpp"),
            Object(Matching, "game/TFreeList.cpp"),
            Object(Matching, "game/THashTable.cpp"),
            Object(Matching, "game/THPTimer.cpp"),
            Object(Matching, "game/TLogFile.cpp"),
            Object(Matching, "game/TMath.cpp"),
            Object(Matching, "game/TMatrix44.cpp"),
            Object(Matching, "game/TObject.cpp"),
            Object(Matching, "game/TQuaternion.cpp"),
            Object(Matching, "game/TMutexLock.cpp"),
            Object(Matching, "game/TTRB.cpp"),
            Object(Matching, "game/TTSFI.cpp"),
            Object(Matching, "game/AClearedObject.cpp"),
            Object(Matching, "game/TUtil.cpp"),
            Object(Matching, "game/TVector2.cpp"),
            Object(Matching, "game/TVector3.cpp"),
            Object(Matching, "game/TVector4.cpp"),
            Object(Matching, "game/TKernelInterface.cpp"),
            Object(Matching, "game/T2GenericDList.cpp"),
            Object(Matching, "game/T2DynamicStack.cpp"),
            Object(Matching, "game/T2GenericDynamicVector.cpp"),
            Object(Matching, "game/T2GenericObjectPool.cpp"),
            Object(Matching, "game/T2GenericRedBlackTree.cpp"),
            Object(Matching, "game/TFile.cpp"),
            Object(Matching, "game/TFileStream.cpp"),
            Object(Matching, "game/TFileManagerGC.cpp"),
            Object(Matching, "game/TMemory.cpp"),
            Object(Matching, "game/TPString16.cpp"),
            Object(Matching, "game/TPString8.cpp"),
            Object(Matching, "game/TString16.cpp"),
            Object(Matching, "game/TString8.cpp"),
            Object(Matching, "game/TSemaphore.cpp"),
            Object(Matching, "game/TThread.cpp"),
            Object(Matching, "game/StringFunctionsGC.cpp"),
            Object(Matching, "game/GCInit.cpp"),
            Object(Matching, "game/TResetMonitor.cpp"),
            Object(Matching, "game/TResetThread.cpp"),
            Object(Matching, "game/TSkeleton.cpp"),
            Object(Matching, "game/TOrderTable.cpp"),
            Object(Matching, "game/TGCBuffer.cpp"),
            Object(Matching, "game/AInputManager2GC.cpp"),
            Object(Matching, "game/AInputMap.cpp"),
            Object(Matching, "game/AInputMapGC.cpp"),
            Object(Matching, "game/AVibrationManager.cpp"),
            Object(Matching, "game/ADiscErrorScreen.cpp"),
            Object(Matching, "game/ACoconukeAmmoModels.cpp"),
            Object(Matching, "game/LinkAllClasses.cpp"),
            Object(Matching, "game/GameMain.cpp"),
            Object(Matching, "game/AMoviePlayer.cpp"),
            Object(Matching, "game/ABINKMoviePlayer.cpp"),
            Object(Matching, "game/Unk80044198.cpp"),
            Object(Matching, "game/ARandom.cpp"),
            Object(Matching, "game/AMusicManager.cpp"),
            Object(Matching, "game/ASimpleVOManager.cpp"),
            Object(Matching, "game/ADebrisSoundData.cpp"),
            Object(Matching, "game/ASoundDebugState.cpp"),
            Object(Matching, "game/AModelLoader.cpp"),
            Object(Matching, "game/AModelLoaderFile.cpp"),
            Object(Matching, "game/AModelLoaderSkin.cpp"),
            Object(Matching, "game/AModelLoaderWorld.cpp"),
            Object(Matching, "game/AAnimationPose.cpp"),
            Object(Matching, "game/ABreakpointComponent.cpp"),
            Object(Matching, "game/AModel.cpp"),
            Object(Matching, "game/AModelFactory.cpp"),
            Object(Matching, "game/AModelInstance.cpp"),
            Object(Matching, "game/ASoundBreakpointComponent.cpp"),
            Object(Matching, "game/TModelAnimInterface.cpp"),
            Object(Matching, "game/RenderModelInstance.cpp"),
            Object(Matching, "game/ACamera.cpp"),
            Object(Matching, "game/AGameCamera.cpp"),
            Object(Matching, "game/AScriptedCamera.cpp"),
            Object(Matching, "game/ARenderer.cpp"),
            Object(Matching, "game/TMatrixStack.cpp"),
            Object(Matching, "game/ARendererGC.cpp"),
            Object(Matching, "game/ATextureLibraryManager.cpp"),
            Object(Matching, "game/AT2TextureNode.cpp"),
            Object(Matching, "game/ATwoBuffers.cpp"),
            Object(Matching, "game/AXYZViewportManager.cpp"),
            Object(Matching, "game/TMaterialLibrary.cpp"),
            Object(Matching, "game/AMaterialManager.cpp"),
            Object(Matching, "game/AUVAnimation.cpp"),
            Object(Matching, "game/ASky.cpp"),
            Object(Matching, "game/AWorldLight.cpp"),
            Object(Matching, "game/AMesh.cpp"),
            Object(Matching, "game/ASysShader.cpp"),
            Object(Matching, "game/ASysShaderHAL.cpp"),
            Object(Matching, "game/ASpriteShader.cpp"),
            Object(Matching, "game/ASpriteShaderHAL.cpp"),
            Object(Matching, "game/ALineShaderHAL.cpp"),
            Object(Matching, "game/ASkinShader.cpp"),
            Object(Matching, "game/ASkinShaderHAL.cpp"),
            Object(Matching, "game/AWorldShader.cpp"),
            Object(Matching, "game/AWorldShaderHAL.cpp"),
            Object(Matching, "game/AStaticInstanceShader.cpp"),
            Object(Matching, "game/AAppInitState.cpp"),
            Object(Matching, "game/AOBBTestState.cpp"),
            Object(Matching, "game/AConfirmationState.cpp"),
            Object(Matching, "game/AEndLevelWaitState.cpp"),
            Object(Matching, "game/AFlythroughState.cpp"),
            Object(Matching, "game/ADebugMenuState.cpp"),
            Object(Matching, "game/AScriptedSequenceState.cpp"),
            Object(Matching, "game/AGameState.cpp"),
            Object(Matching, "game/AGameStateController.cpp"),
            Object(Matching, "game/AArtMenuState.cpp"),
            Object(Matching, "game/AAudioSettingsMenuState.cpp"),
            Object(Matching, "game/AControllerHelpMenuState.cpp"),
            Object(Matching, "game/ACountdownState.cpp"),
            Object(Matching, "game/ACreditsMenuState.cpp"),
            Object(Matching, "game/ACutSceneBrowserState.cpp"),
            Object(Matching, "game/AEndLevelMenuState.cpp"),
            Object(Matching, "game/AFailedAutosaveMenuState.cpp"),
            Object(Matching, "game/AHealthMenuState.cpp"),
            Object(Matching, "game/AInGameLeaveState.cpp"),
            Object(Matching, "game/AInGameQuitState.cpp"),
            Object(Matching, "game/AMenuBackground.cpp"),
            Object(Matching, "game/AOptionsMenuState.cpp"),
            Object(Matching, "game/ASaveLoadStartAppState.cpp"),
            Object(Matching, "game/ATestLevelSelectState.cpp"),
            Object(Matching, "game/ATrophyViewerState.cpp"),
            Object(Matching, "game/AAct1MenuState.cpp"),
            Object(Matching, "game/AAct2MenuState.cpp"),
            Object(Matching, "game/AArtistMenuState.cpp"),
            Object(Matching, "game/ABonus1MenuState.cpp"),
            Object(Matching, "game/AConfirmCreateSaveGameMenuState.cpp"),
            Object(Matching, "game/AFrontEndNewGameLoad.cpp"),
            Object(Matching, "game/AFrontEndNewGameSave.cpp"),
            Object(Matching, "game/AFrontEndLoadGameLoad.cpp"),
            Object(Matching, "game/ABonusLevelResultsMenuState.cpp"),
            Object(Matching, "game/ABonusLevelSucceedTimeMenuState.cpp"),
            Object(Matching, "game/ABonusLevelTimes.cpp"),
            Object(Matching, "game/ATrophyBonusLevels.cpp"),
            Object(Matching, "game/ABonusLevelRounds.cpp"),
            Object(Matching, "game/ATimeText.cpp"),
            Object(Matching, "game/ATrophyPicture.cpp"),
            Object(Matching, "game/ATrophyCostumes.cpp"),
            Object(Matching, "game/ACheatsMenuState.cpp"),
            Object(Matching, "game/ACheckAutosaveMenuState.cpp"),
            Object(Matching, "game/AFullScreenPicture.cpp"),
            Object(Matching, "game/AFontManager.cpp"),
            Object(Matching, "game/GUIHelpers.cpp"),
            Object(Matching, "game/AGUIManager.cpp"),
            Object(Matching, "game/AAnimatedValue.cpp"),
            Object(Matching, "game/AGUIUnderline.cpp"),
            Object(Matching, "game/AGUIAnimatedPicture.cpp"),
            Object(Matching, "game/AGUIPolygon.cpp"),
            Object(Matching, "game/AGUIPicture.cpp"),
            Object(Matching, "game/AGUIScaleAnimation.cpp"),
            Object(Matching, "game/AGUIText.cpp"),
            Object(Matching, "game/ALoadingText.cpp"),
            Object(Matching, "game/AGUIFadeAnimation.cpp"),
            Object(Matching, "game/AGUIAnimation.cpp"),
            Object(Matching, "game/AGUICirclingPictures.cpp"),
            Object(Matching, "game/AGUIButton.cpp"),
            Object(Matching, "game/AButtonSign.cpp"),
            Object(Matching, "game/AButtonPrompt.cpp"),
            Object(Matching, "game/AButtonPromptBar.cpp"),
            Object(Matching, "game/AButtonPromptManager.cpp"),
            Object(Matching, "game/AGUIToggle.cpp"),
            Object(Matching, "game/AGUIColourAnimation.cpp"),
            Object(Matching, "game/AGUIPictureElement.cpp"),
            Object(Matching, "game/AGUIValueList.cpp"),
            Object(Matching, "game/AGUIMenu.cpp"),
            Object(Matching, "game/AGUIMenuToggle.cpp"),
            Object(Matching, "game/AGUISaveSlot.cpp"),
            Object(Matching, "game/AGUIMenuChoice.cpp"),
            Object(Matching, "game/AGUIMenuEntry.cpp"),
            Object(Matching, "game/AGUIMenuSlider.cpp"),
            Object(Matching, "game/AGUIMenuList.cpp"),
            Object(Matching, "game/AGUITable.cpp"),
            Object(Matching, "game/AGUIHorizontalList.cpp"),
            Object(Matching, "game/AGUIRotateAnimation.cpp"),
            Object(Matching, "game/AGUIPages.cpp"),
            Object(Matching, "game/AGUISlider.cpp"),
            Object(Matching, "game/AGUIMessageMenu.cpp"),
            Object(Matching, "game/AGUITimedMenu.cpp"),
            Object(Matching, "game/AGUIDoubleText.cpp"),
            Object(Matching, "game/AGUIVerticalList.cpp"),
            Object(Matching, "game/ACheatCode.cpp"),
            Object(Matching, "game/ACheatKeypad.cpp"),
            Object(Matching, "game/ACheatPanel.cpp"),
            Object(Matching, "game/ALevelFindsBox.cpp"),
            Object(Matching, "game/AMedalDisplay.cpp"),
            Object(Matching, "game/ALevelPickupsBox.cpp"),
            Object(Matching, "game/APickupCount.cpp"),
            Object(Matching, "game/ACostumeCostMessage.cpp"),
            Object(Matching, "game/AFindTable.cpp"),
            Object(Matching, "game/ACheatsEntryMenuState.cpp"),
            Object(Matching, "game/ATrophyMedals.cpp"),
            Object(Matching, "game/ATrophyLevels.cpp"),
            Object(Matching, "game/ACreditsLine.cpp"),
            Object(Matching, "game/AMenuVortex.cpp"),
            Object(Matching, "game/AGUIFrame.cpp"),
            Object(Matching, "game/AViewportBorders.cpp"),
            Object(Matching, "game/A2GUIMaterial.cpp"),
            Object(Matching, "game/AOBBTests.cpp"),
            Object(Matching, "game/ACollisionSurfaces.cpp"),
            Object(Matching, "game/AVisibleOnlyFunctor.cpp"),
            Object(Matching, "game/AFloorFunctor.cpp"),
            Object(Matching, "game/AMaterialLibraryManagerList.cpp"),
            Object(Matching, "game/AMaterialLibrary.cpp"),
            Object(Matching, "game/ALocaleEnumMap.cpp"),
            Object(Matching, "game/ALocaleManager.cpp"),
            Object(Matching, "game/AGameEventManager.cpp"),
            Object(Matching, "game/LevelLossCount.cpp"),
            Object(Matching, "game/ABudgetDisplay.cpp"),
            Object(Matching, "game/ATerrainSection.cpp"),
            Object(Matching, "game/TTestParticles.cpp"),
            Object(Matching, "game/ASavedGame.cpp"),
            Object(Matching, "game/ASaveFile.cpp"),
            Object(Matching, "game/SaveLoad.cpp"),
            Object(Matching, "game/ATPLFile.cpp"),
            Object(Matching, "game/GCCheckCardState.cpp"),
            Object(Matching, "game/GCFindFileState.cpp"),
            Object(Matching, "game/GCMessageState.cpp"),
            Object(Matching, "game/GCDeleteFileState.cpp"),
            Object(Matching, "game/GCFormatCardState.cpp"),
            Object(Matching, "game/GCLoadFileState.cpp"),
            Object(Matching, "game/GCFinishedState.cpp"),
            Object(Matching, "game/GCQuestionState.cpp"),
            Object(Matching, "game/GCCardRemovedState.cpp"),
            Object(Matching, "game/GCSaveFileState.cpp"),
            Object(Matching, "game/GCSaveFinishedState.cpp"),
            Object(Matching, "game/GCSaveLoadState.cpp"),
            Object(Matching, "game/ASyncAutosaveState.cpp"),
            Object(Matching, "game/ABaseEntity.cpp"),
            Object(Matching, "game/ACharEntity.cpp"),
            Object(Matching, "game/AEntityLoader.cpp"),
            Object(Matching, "game/AEntityOctree.cpp"),
            Object(Matching, "game/AEntityParams.cpp"),
            Object(Matching, "game/AGndMotorManager.cpp"),
            Object(Matching, "game/AInvisibleEntity.cpp"),
            Object(Matching, "game/AMoveHelper.cpp"),
            Object(Matching, "game/AProp.cpp"),
            Object(Matching, "game/AWaypointData.cpp"),
            Object(Matching, "game/AEnemy.cpp"),
            Object(Matching, "game/AEnemyClasses.cpp"),
            Object(Matching, "game/ASandMonster.cpp"),
            Object(Matching, "game/ASandGrunt.cpp"),
            Object(Matching, "game/ASandGruntMelee.cpp"),
            Object(Matching, "game/ASandGruntMeleeBehaviour.cpp"),
            Object(Matching, "game/ASandGruntMeleeSchedule.cpp"),
            Object(Matching, "game/ASandGruntMissile.cpp"),
            Object(Matching, "game/ATurfGrunt.cpp"),
            Object(Matching, "game/ATurfGruntMelee.cpp"),
            Object(Matching, "game/ATurfGruntMeleeBehaviour.cpp"),
            Object(Matching, "game/ATurfGruntMeleeSchedule.cpp"),
            Object(Matching, "game/ATurfMonster.cpp"),
            Object(Matching, "game/ARockMonster.cpp"),
            Object(Matching, "game/ARockMonsterBehaviour.cpp"),
            Object(Matching, "game/ARockMonsterSchedule.cpp"),
            Object(Matching, "game/AVolcanicGruntMelee.cpp"),
            Object(Matching, "game/AVolcanicGruntMeleeBehaviour.cpp"),
            Object(Matching, "game/AVolcanicGruntMeleeSchedule.cpp"),
            Object(Matching, "game/AVolcanicGruntMissile.cpp"),
            Object(Matching, "game/AVolcanicGruntMissileBehaviour.cpp"),
            Object(Matching, "game/AVolcanicGruntMissileSchedule.cpp"),
            Object(Matching, "game/AInsectGuard.cpp"),
            Object(Matching, "game/AFuriousFlora.cpp"),
            Object(Matching, "game/AFuriousFloraBehaviour.cpp"),
            Object(Matching, "game/AFuriousFloraSchedule.cpp"),
            Object(Matching, "game/ACrustyArmoured.cpp"),
            Object(Matching, "game/ADamnBird.cpp"),
            Object(Matching, "game/ADamnBirdBehaviour.cpp"),
            Object(Matching, "game/ADamnBirdEgg.cpp"),
            Object(Matching, "game/ADamnBirdSchedule.cpp"),
            Object(Matching, "game/AEnemyWrapper.cpp"),
            Object(Matching, "game/AOozeSandGrunt.cpp"),
            Object(Matching, "game/AOozeSandGruntBehaviour.cpp"),
            Object(Matching, "game/AOozeSandGruntSchedule.cpp"),
            Object(Matching, "game/AOozeTurfGrunt.cpp"),
            Object(Matching, "game/AOozeTurfGruntBehaviour.cpp"),
            Object(Matching, "game/AOozeTurfGruntSchedule.cpp"),
            Object(Matching, "game/AGreatCarapace.cpp"),
            Object(Matching, "game/AGreatCarapaceHead.cpp"),
            Object(Matching, "game/ASavageCabbage.cpp"),
            Object(Matching, "game/ASavageCabbageLeaves.cpp"),
            Object(Matching, "game/ASavageCabbageTentacle.cpp"),
            Object(Matching, "game/AFairy.cpp"),
            Object(Matching, "game/APlayerEntity.cpp"),
            Object(Matching, "game/APlayerDebugDisplay.cpp"),
            Object(Matching, "game/ADanny.cpp"),
            Object(Matching, "game/APatrick.cpp"),
            Object(Matching, "game/ABob.cpp"),
            Object(Matching, "game/ATimmy.cpp"),
            Object(Matching, "game/ASandy.cpp"),
            Object(Matching, "game/ASam.cpp"),
            Object(Matching, "game/ATucker.cpp"),
            Object(Matching, "game/AWanda.cpp"),
            Object(Matching, "game/ABubbleStreams.cpp"),
            Object(Matching, "game/ASamPeelerSuit.cpp"),
            Object(Matching, "game/APickupableComponent.cpp"),
            Object(Matching, "game/AShakerComponent.cpp"),
            Object(Matching, "game/APropCatapult.cpp"),
            Object(Matching, "game/APropCheckpoint.cpp"),
            Object(Matching, "game/APropClimbable.cpp"),
            Object(Matching, "game/APropInteractable.cpp"),
            Object(Matching, "game/APropQuicksand.cpp"),
            Object(Matching, "game/APropSwitch.cpp"),
            Object(Matching, "game/APropTramp.cpp"),
            Object(Matching, "game/APropTrigger.cpp"),
            Object(Matching, "game/APropTurret.cpp"),
            Object(Matching, "game/APropTurretBase.cpp"),
            Object(Matching, "game/APropVolume.cpp"),
            Object(Matching, "game/APropWater.cpp"),
            Object(Matching, "game/APropLever.cpp"),
            Object(Matching, "game/APropAIBarrier.cpp"),
            Object(Matching, "game/APropWaterSoak.cpp"),
            Object(Matching, "game/APropTeleportBlocker.cpp"),
            Object(Matching, "game/APropStamper2.cpp"),
            Object(Matching, "game/APropHUBBuilding.cpp"),
            Object(Matching, "game/APropGenerator.cpp"),
            Object(Matching, "game/APropCoconukeTree.cpp"),
            Object(Matching, "game/APropCoconuke.cpp"),
            Object(Matching, "game/APropSpawnPoint.cpp"),
            Object(Matching, "game/APickupManager.cpp"),
            Object(Matching, "game/APickupStatsDisplay.cpp"),
            Object(Matching, "game/APickupData.cpp"),
            Object(Matching, "game/APickupSolid.cpp"),
            Object(Matching, "game/GetPickupType.cpp"),
            Object(Matching, "game/APickupParrotFeather.cpp"),
            Object(Matching, "game/APickupParrotFeatherGolden.cpp"),
            Object(Matching, "game/APickupDamageBoost.cpp"),
            Object(Matching, "game/APickupSamPowerSuit.cpp"),
            Object(Matching, "game/RandomVelocity.cpp"),
            Object(Matching, "game/MovePlayers.cpp"),
            Object(Matching, "game/AWildBoar.cpp"),
            Object(Matching, "game/AParrot.cpp"),
            Object(Matching, "game/ADirectionalLight.cpp"),
            Object(Matching, "game/ALight.cpp"),
            Object(Matching, "game/ALightManager.cpp"),
            Object(Matching, "game/APointLight.cpp"),
            Object(Matching, "game/AAmbientSound.cpp"),
            Object(Matching, "game/AAINetworkCreationState.cpp"),
            Object(Matching, "game/AProjectileDebris.cpp"),
            Object(Matching, "game/AProjectileEctoBolt.cpp"),
            Object(Matching, "game/AProjectileGenOoze.cpp"),
            Object(Matching, "game/AProjectileOozeGroundEruption.cpp"),
            Object(Matching, "game/AProjectilePeeler.cpp"),
            Object(Matching, "game/AProjectileRipZipper.cpp"),
            Object(Matching, "game/AProjectileSeedPod.cpp"),
            Object(Matching, "game/AProjectileThrowingStar.cpp"),
            Object(Matching, "game/AProjectileTurretMissile.cpp"),
            Object(Matching, "game/AProjectileVortexOozeBall.cpp"),
            Object(Matching, "game/AProjectileWandaStar.cpp"),
            Object(Matching, "game/AGenericProjectile.cpp"),
            Object(Matching, "game/AAIBaseSchedules.cpp"),
            Object(Matching, "game/AProjectileTurretFish.cpp"),
            Object(Matching, "game/AProjectileVegieBruteSeedPod.cpp"),
            Object(Matching, "game/TRandom.cpp"),
            Object(Matching, "game/TScheduler.cpp"),
            Object(Matching, "game/TStringManager.cpp"),
            Object(Matching, "game/TTask.cpp"),
            Object(Matching, "game/TCameraObject.cpp"),
            Object(Matching, "game/TModelSceneObject.cpp"),
            Object(Matching, "game/TManagedModel.cpp"),
            Object(Matching, "game/TIndexFactoryResourceInterface.cpp"),
            Object(Matching, "game/TIndexPoolResourceInterface.cpp"),
            Object(Matching, "game/TLightingNode.cpp"),
            Object(Matching, "game/TModel.cpp"),
            Object(Matching, "game/TRenderContext.cpp"),
            Object(Matching, "game/TRenderInterface.cpp"),
            Object(Matching, "game/TResource.cpp"),
            Object(Matching, "game/TScene.cpp"),
            Object(Matching, "game/TSceneObject.cpp"),
            Object(Matching, "game/TShader.cpp"),
            Object(Matching, "game/TTextureFactory.cpp"),
            Object(Matching, "game/TTextureResource.cpp"),
            Object(Matching, "game/TTransformObject.cpp"),
            Object(Matching, "game/TVertexFactoryResourceInterface.cpp"),
            Object(Matching, "game/TVertexPoolResourceInterface.cpp"),
            Object(Matching, "game/TViewport.cpp"),
            Object(Matching, "game/AWorldVis.cpp"),
            Object(Matching, "game/TIndexFactoryResource.cpp"),
            Object(Matching, "game/TIndexPoolResource.cpp"),
            Object(Matching, "game/TRenderContextGC.cpp"),
            Object(Matching, "game/TRenderGCInterface.cpp"),
            Object(Matching, "game/TTextureResourceHAL.cpp"),
            Object(Matching, "game/TVertexFactoryResource.cpp"),
            Object(Matching, "game/TVertexPoolResource.cpp"),
            Object(Matching, "game/TViewportGC.cpp"),
            Object(Matching, "game/TInputDevice.cpp"),
            Object(Matching, "game/TInputDeviceController.cpp"),
            Object(Matching, "game/TInputDeviceKeyboard.cpp"),
            Object(Matching, "game/TInputDeviceMouse.cpp"),
            Object(Matching, "game/TInputInterface.cpp"),
            Object(Matching, "game/TInputGCDeviceController.cpp"),
            Object(Matching, "game/TInputGCInterface.cpp"),
            Object(Matching, "game/AConfirmLoadLevelState.cpp"),
            Object(Matching, "game/APropDoor.cpp"),
            Object(Matching, "game/ALevelInput.cpp"),
            Object(Matching, "game/AFXPreviewState.cpp"),
            Object(Matching, "game/AInGamePopUpState.cpp"),
            Object(Matching, "game/AInGameState.cpp"),
            Object(Matching, "game/ALoadLevelState.cpp"),
            Object(Matching, "game/AModelViewerState.cpp"),
            Object(Matching, "game/AMovieState.cpp"),
            Object(Matching, "game/AInGamePauseState.cpp"),
            Object(Matching, "game/AProjectile.cpp"),
            Object(Matching, "game/ANoUsedSlotsMenuState.cpp"),
            Object(Matching, "game/ABonusLevelObjectiveMenuState.cpp"),
            Object(Matching, "game/ABonus2MenuState.cpp"),
            Object(Matching, "game/ASaveGameMenuState.cpp"),
            Object(Matching, "game/AInGameMenuState.cpp"),
            Object(Matching, "game/AAct3MenuState.cpp"),
            Object(Matching, "game/AVideoMenuState.cpp"),
            Object(Matching, "game/APreNewGameMenuState.cpp"),
            Object(Matching, "game/ANewGameSaveMenuState.cpp"),
            Object(Matching, "game/ACreateSaveGameMenuState.cpp"),
            Object(Matching, "game/AConfirmSaveGameMenuState.cpp"),
            Object(Matching, "game/ANewGameMenuState.cpp"),
            Object(Matching, "game/ANewGameRestartMenuState.cpp"),
            Object(Matching, "game/ALoadGameMenuState.cpp"),
            Object(Matching, "game/APreLoadGameMenuState.cpp"),
            Object(Matching, "game/AInGameEnableAutosaveState.cpp"),
            Object(Matching, "game/AInGameDisableAutosaveState.cpp"),
            Object(Matching, "game/AChangedMemCardConfirmSaveMenuState.cpp"),
            Object(Matching, "game/AExtrasMenuState.cpp"),
            Object(Matching, "game/AReturnToBaseCampState.cpp"),
            Object(Matching, "game/ASquidward.cpp"),
            Object(Matching, "game/ACosmo.cpp"),
            Object(Matching, "game/APropDestination.cpp"),
            Object(Matching, "game/APropMusic.cpp"),
            Object(Matching, "game/APropTriggerVO.cpp"),
            Object(Matching, "game/APropTriggerReverb.cpp"),
            Object(Matching, "game/APropBonusLevelFinish.cpp"),
            Object(Matching, "game/APropSky.cpp"),
            Object(Matching, "game/APropHUBCheckpoint.cpp"),
            Object(Matching, "game/APickupAmmo.cpp"),
            Object(Matching, "game/APickupHealth.cpp"),
            Object(Matching, "game/APickupBonusLevel.cpp"),
            Object(Matching, "game/APickupBonusLevelTime.cpp"),
            Object(Matching, "game/APickupSpeedBoost.cpp"),
            Object(Matching, "game/APickupInvulnerability.cpp"),
            Object(Matching, "game/APickupGeneric.cpp"),
            Object(Matching, "game/AProjectileTurretOoze.cpp"),
            Object(Matching, "game/ASandGruntBall.cpp"),
            Object(Matching, "game/AProjectileTurretCrystal.cpp"),
            Object(Matching, "game/APropTeleport.cpp"),
            Object(Matching, "game/APropPlayerTeleport.cpp"),
            Object(Matching, "game/APropFX.cpp"),
            Object(Matching, "game/AEndOfGameState.cpp"),
            Object(Matching, "game/AChoosePlayersState.cpp"),
            Object(Matching, "game/ACollectiblesMenuState.cpp"),
            Object(Matching, "game/AAutosaveWaitState.cpp"),
            Object(Matching, "game/APickupStatsViewer.cpp"),
            Object(Matching, "game/AEndLevelSaveState.cpp"),
            Object(Matching, "game/APropRipZipper.cpp"),
            Object(Matching, "game/AMainMenuState.cpp"),
            Object(Matching, "game/ASplashScreenState.cpp"),
            Object(Matching, "game/ABonusLevelFailMenuState.cpp"),
            Object(Matching, "game/ABonusLevelPlayerReadyState.cpp"),
            Object(Matching, "game/ATextMovieState.cpp"),
            Object(Matching, "game/ATerrainLoadingStallState.cpp"),
            Object(Matching, "game/ACounter.cpp"),
            Object(Matching, "game/ALineShader.cpp"),
            Object(Matching, "game/AAmbientLight.cpp"),
            Object(Matching, "game/AProjectileGroundEruption.cpp"),
            Object(Matching, "game/AProjectileSavageCabbageOoze.cpp"),
            Object(Matching, "game/AProjectileCoconutNuke.cpp"),
            Object(Matching, "game/AAIHint.cpp"),
            Object(Matching, "game/APlayerDeathState.cpp"),
            Object(Matching, "game/ABaseMenuState.cpp"),
            Object(Matching, "game/AModelFXBreakpointComponent.cpp"),
            Object(Matching, "game/APlayerTrail.cpp"),
            Object(Matching, "game/APlayerBehaviour.cpp"),
            Object(Matching, "game/ABounceMatComponent.cpp"),
            Object(Matching, "game/AAIMoveSolver.cpp"),
            Object(Matching, "game/ASandGruntBall2.cpp"),
            Object(Matching, "game/AProjectileOozeSpit.cpp"),
            Object(Matching, "game/AFreeCamera.cpp"),
            Object(Matching, "game/SaveLoadSKU.cpp"),
            Object(Matching, "game/GCStartTextState.cpp"),
            Object(Matching, "game/AAutosaveState.cpp"),
            Object(Matching, "game/AVisibleEntity.cpp"),
            Object(Matching, "game/APropSwitchPressure.cpp"),
            Object(Matching, "game/APropStamper.cpp"),
            Object(Matching, "game/APropDeathZone.cpp"),
            Object(Matching, "game/APropDecoration.cpp"),
            Object(Matching, "game/APropTriggerEnemyGroup.cpp"),
            Object(Matching, "game/APropTriggerConstantEnemy.cpp"),
            Object(Matching, "game/AMovePCCamera.cpp"),
            Object(Matching, "game/AVegieBrute.cpp"),
            Object(Matching, "game/AWildBoarBehaviour.cpp"),
            Object(Matching, "game/AWildBoarSchedule.cpp"),
            Object(Matching, "game/APropHunting.cpp"),
            Object(Matching, "game/APropCrustyShell.cpp"),
            Object(Matching, "game/AProjectileCrustyBoomerang.cpp"),
            Object(Matching, "game/APropWalkTo.cpp"),
            Object(Matching, "game/ATurretBob.cpp"),
            Object(Matching, "game/APropWindZone.cpp"),
            Object(Matching, "game/APropFXSurface.cpp"),
            Object(Matching, "game/APropHint.cpp"),
            Object(Matching, "game/APropPlatform.cpp"),
            Object(Matching, "game/AProjectileSavageCabbage.cpp"),
            Object(Matching, "game/ABuildPathJob.cpp"),
            Object(Matching, "game/AProjectileBubble.cpp"),
            Object(Matching, "game/AJob.cpp"),
            Object(Matching, "game/AJobQueue.cpp"),
            Object(Matching, "game/AInstanceRenderer.cpp"),
            Object(Matching, "game/AKeyFrameLibraryManager.cpp"),
            Object(Matching, "game/AEntityPoseController.cpp"),
            Object(Matching, "game/AEntityStateComponent.cpp"),
            Object(Matching, "game/AFXBreakpointComponent.cpp"),
            Object(Matching, "game/AAttackMessage.cpp"),
            Object(Matching, "game/ASandBreath.cpp"),
            Object(Matching, "game/ATurfGruntBehaviour.cpp"),
            Object(Matching, "game/AVortexLookAt.cpp"),
            Object(Matching, "game/APickup.cpp"),
            Object(Matching, "game/AEnemyTestState.cpp"),
            Object(Matching, "game/ATestState.cpp"),
            Object(Matching, "game/AFrontEndMovieState.cpp"),
            Object(Matching, "game/AGreatCarapaceBack.cpp"),
            Object(Matching, "game/AVortexMonster.cpp"),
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
    GameCLib("startup", [Object(Matching, "game/initvm.c")]),
    # Code that the linker script puts after the other .text (config/GU6E78/ldscript.ld).
    GameCLib("startup_text", [Object(Matching, "game/DiscErrorText.c")], section=".text2"),
    GameCLib("tgfx", [Object(Matching, "toshi/TGFX_GC.c")], category="toshi", section=".text2"),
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
