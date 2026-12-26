# Toshi engine and Battle for Volcano Island conventions

Durable engine-level patterns for Blue Tongue's Toshi engine in
*Nicktoons: Battle for Volcano Island* (`GU6E78`, internal name `Nicktoons06`).

See [`prodg_notes.md`](prodg_notes.md) for ProDG (GCC 2.95) compiler rules and
[`unit_notes.md`](unit_notes.md) for per-unit notes.

## Reference Toshi repositories

- **Nicktoons Unite!** (`/root/projects/Nicktoons_Unite_Decomp`, GameCube/ProDG,
  `GNOE78`, 2005): closest sibling codebase — same Blue Tongue Toshi engine,
  same SN ProDG (GCC 2.95, `libsn` 58), and many shared `T*`/`A*` classes.
  Always verify member offsets and behavior against `GU6E78`'s own disassembly
  since classes can gain or drop fields between games.
  `tools/unitematch.py [UNIT] [--summary]` lists which unwritten functions here
  look like one Unite has source for; run it before writing a unit.
- **OpenBarnyard** (`/root/tools/OpenBarnyard`, *Barnyard* 2006, PC/MSVC,
  Toshi 2.0): large Toshi engine coverage with matching `T*` / `A*` naming.
- **OpenJPOG** (`/root/tools/OpenJPOG`, *Jurassic Park: Operation Genesis* 2003,
  PC/MSVC, Toshi 1.0): older engine lineage.
- **OpenToshi** (`/root/tools/OpenToshi`, *de Blob* 2008, PC/MSVC): the best
  source for this game. Its classes often match function for function, in the
  same order, with the same names. Two trees:
  - `Toshi/Source/`: the engine (particles, `TParticleSystem`).
  - `OpenBlob/Source/`: the game classes: entities, components, AI, enemies,
    pickups, platforms, jobs, animation, sounds, cameras, menus and memory
    card. Every file it shares with this game has been used.
- **OpenBarnyard** also has the terrain (`ATerrainInterface`, `ATerrainVIS`),
  the world (`World/`), `T2Array`, `T2SortedVector` and the asset jobs.
  What differs here: squads and leaders of enemies, climbing and teleporting
  are only in this game (or in Nicktoons Unite!).

## Toshi RTTI / class registration (`TClass`)

Units that register a Toshi class construct a static `TClass` object
(`ms_oClass`, size `0x30`) in their static initialiser and start with:
`GetClass`, the two create functions, and static `InitialiseClass` /
`DeinitialiseClass`.

- **Core addresses in `GU6E78`:**
  - `TClass::TClass(...)`: `0x7F16DB98`
  - `TClass::~TClass(int)`: `0x7F16DBFC`
  - `TObject::ms_oClass`: `0x800CFE10`
  - `TObject::~TObject(int)`: `0x7F16E098`
  - `TMalloc`: `0x7F176A30`
  - `TFree`: `0x7F176A08`
  - `__pure_virtual`: `0x800116DC`
- **Macros** (`include/toshi/TObject.h`):
  - `TDECLARE_CLASS()` declares the registration boilerplate inside the class.
  - `TDEFINE_CLASS_NORUNTIME` defines them with create functions returning `TNULL`.
  - `TDEFINE_CLASS` defines them with `new` and placement `new`.
- **Inspection:** `tools/class_units.py [--simple] [UNIT]` lists each unit's
  class, parent, version argument, and vtable slots.
- **Version word:** `TClass`'s version argument is `(major << 16) | minor`
  (usually `0x10000`; `0x20000` for `TObject`).
- **`GetClass` constness:** `GetClass` is `const` (`GetClass__C...`).
- **`.rodata` layout:** For a registered class, the vtable appears first in
  `.rodata` after `"bad_alloc"`, followed by the class name string.
- **Class tests:** Write `p->IsA(&T::ms_oClass)` (the inline `TObject::IsA`),
  not `p->GetClass()->IsA(...)`.

## Generated class stubs (`tools/gen_class_stubs.py`)

`tools/gen_class_stubs.py` generates `NonMatching` placeholder sources for
Toshi-class units; remaining stubs are tracked in `config/GU6E78/class_stubs.txt`.
Use `--regen` to regenerate existing stubs.

When replacing a stub with real source:
1. Take the unit off the list with `tools/unstub.py UNIT` (`land.py` does it for
   swarm patches, and the pre-commit hook stops a commit that forgets it).
2. Fix stub limitations before linking:
   - Stub vtables only declare stubbed slots.
   - Stub `_GLOBAL_.I/.D` names assume `GetClass` is the unit's first global
     symbol — wrong whenever another global function precedes `GetClass`.
   - Static initialisers don't pass strict mode until the unit owns its
     `.rodata` (for the class name string).
   - Split any oversized `ms_oClass` label in `symbols.txt` to `size:0x30`
     before linking:
     ```sh
     grep "ms_oClass = .bss" config/GU6E78/symbols.txt | grep -v size:0x30
     ```

## Singletons (`TSingleton<T>`)

- `TSingleton<T>` stores its instance pointer in a template static member
  (`_t10TSingleton1Z<len><Class>.ms_pSingleton`), explicitly initialised to `0`,
  so it lives in `.sdata`.
- Under `-frepo`, it is emitted in the first unit that uses it (normally the
  class's own unit). When `.sdata` has the pointer before the file's statics,
  define an explicit specialisation above the statics:
  `template <> TFoo *TSingleton<TFoo>::ms_pSingleton = TNULL;`.
- Recognising one: a constructor that stores `this` into an `.sdata` word before
  its vtable store or member constructors, and a destructor that zeroes that
  word after member destructors, is a `TSingleton` base.

## `.rodata` boundaries and `"bad_alloc"`

- Most ProDG units start `.rodata` with `"bad_alloc"` because GCC's `<new>`
  defines an inline `bad_alloc::what()` whose string is emitted when the header
  is parsed. Put `#include <new>` (`include/new`) first in the unit to match.
- A source file's `.rodata` runs from its `"bad_alloc"` to just before the next
  file's `"bad_alloc"` (8-byte aligned if the file has a vtable or `double`,
  4-byte aligned otherwise; multi-file units contain multiple `"bad_alloc"`s).

## Core Toshi types and idioms

- **Allocations (`new` / `delete`):** Every `new` inlines Toshi's allocator
  `TMalloc(size, 0, 0, -1)`, and `delete` of a class without a destructor calls
  `TFree` (`include/toshi/TMemory.h`). The size in `li r3, N` must match.
- **`TBOOL` comparisons:** Toshi compares `TBOOL` values explicitly with
  `== TTRUE` (`cmpwi rX, 1`), not plain `if (b)` (`cmpwi rX, 0`).
- **Counted pointers (`TRef<T>`):** Destructor assigns null (`*this = TNULL`);
  `TRef(T *)` stores and increments without null check, copy constructor zeroes
  first.
- **Inline default constructors:** An inline default constructor used only by
  `TDEFINE_CLASS` is still emitted out of line in the unit with the class's
  vtable under `-fno-weak`; declare it `TSTRIPPED` in the class and define it
  `inline` after the class when the original has no out-of-line copy.
- For additional container and idiom notes (`T2DynamicVector`, `TArray`,
  `TQList`, `T2RedBlackTree`, `TPString8`, `TBitField`, `TSortedArray`,
  `T2Vector`), check `/root/projects/Nicktoons_Unite_Decomp/docs/toshi_engine.md`
  and `/root/projects/decomp-vault`.

## Memory card

- `SaveLoadSKU` runs one `GCSaveLoadState` job at a time (`game/SaveLoadJobs.h`);
  a job's `Run` returns the next one. Each job is its own file, as in Nicktoons
  Unite!, whose sources differ in the text numbers, the modes and the menus.
- Subclasses of a menu or save state that keep a placeholder `m_aUnk[0x2D0]`
  for `SaveLoadSKU`'s fields must drop it: the base has its real size now.

## Entity packets

- `HandleEntityIO` takes an `AEntityIOPacket` (a type and a data pointer). It
  has a constructor, and callers pass a temporary:
  `pEntity->HandleEntityIO(this, AEntityIOPacket(28, &oData))`. A named packet
  that is filled in field by field orders the stores differently
  (APropWater, APropQuicksand).
- `g_apPoolBlocks` (`game/PoolBlocks.h`) is an array; as a plain pointer its
  load moves above the store before it.


## Class names taken from OpenToshi, and why

These classes had address names. Each is the same class as OpenToshi's (de Blob,
the engine's next game), shown by its code or numbers, not only by its role.
Method names that are equal there come from the same comparison
(`tools/rename_method.py`): the body does the same, or a virtual function has the
same place and default. Types inside a class there have the class's name in
front here (`AMoveHelperTouchList`).

| Class | Was | Proof |
|---|---|---|
| `AGUIManager` | `TUnk80135224` | `CreateSafeArea` is the same line by line (margins, state mask 0xFD); it loads `guimanagerdata.trb` |
| `AGndMotorComponent`, `AGndMotorManager` | `TUnk7F0BE9A4`, `TUnk80135548` | `AMovementComponentData` is its data there too; Unite!'s binary has the name; the manager's `Update` gives turns the same way |
| `ACheatManager` | `TUnk7F021D00` | 5 cheats of code, text, flag, setter, getter; queue of 10 keys |
| `ASubtitleManager`, `ASubtitle` | `TUnk7F0AED7C`, `TUnk7F0AE88C` | 3 lists, 10 subtitles, buffer of 0x21000; same members in the same order |
| `AInstanceRenderer` | `TUnk7F022458` | 24 models, 30 small and 8 large batches, same structs |
| `AInputManager2`, `AInputMap`, `AInputHelper`, `AInputDeviceHandle` | `TUnk80135098`, `TUnk7F00AB2C`, `TUnk7F008A70` | 10 contexts, the "none" context 11, same map types and methods |
| `AVibrationManager` | `TUnk7F00C870` | 32 requests, 10 scripts, the flags enabled 1 and paused 2 |
| `ACameraManager` | `TUnk80135134` | list of cameras by type, the current one, `Update` |
| `AEntityFactory`, `AEntityTypeData` | `TUnk7F0C54F4`, `TUnk7F0C57D4Type` | the entity list, a stack of 128 types; `AEntityHash` is made with it |
| `AEntityHash` and its ref, bucket and filter | `TUnk80135530` | 512 buckets, 500 results, the ref's five members; Unite!'s binary has the name |
| `AEntityLoader`, `AWaypointData`, `APlatformManager`, `ATriggerUtil` | `TUnk7F0C73AC`, `TUnk80135554`, `TUnk8013559C`, `TUnk7F0CB7D4` | same states, structs and virtual functions |
| `ABreakpointComponent`, `AShadow`, `AKeyLibLoaderJob` | `TUnk7F024FD4`, `TUnk7F090298`, `TUnk7F006274` | same members and methods (the last also in OpenBarnyard) |
| `ACollisionObject`, `ACollisionManager2` | `TUnk7F082750`, `TUnk7F07DB04` | `CollideSweptAABB` has the same ten arguments in the same order |
| `T2GUI`, `T2GUIContext`, `T2GUIElement`, `T2GUIElementNode`, `T2GUIPolygon`, `T2GUIRectangle`, `T2GUITextBox`, `A2GUIRenderer` | `TUnk80135760`, `TUnk7F18BB70`, `TUnk7F18BD34`, ... | the engine's GUI: the same virtual functions in the same order |
| `ACollisionModel`, `ACollisionModelSet`, `ACollisionModelInstance` | `TUnk7F07E208`, `TUnk7F081788`, `TUnk7F081F48` | OpenBarnyard: a mesh as an Opcode tree, a vector of 32 of them, and the instance that asks each mesh in turn; `Create`, `GetCollisionData`, `GetTransformForBone` are the same |
| `AMaterialLibrary`, `AMaterialLibraryManagerList`, `ATexture` | `TUnk7F087270`, `TUnk7F086D6C`, `TUnk7F086EB4Texture` | OpenBarnyard: the `TTL` symbol, `DestroyTextures`, and `List`'s `FindTexture` with its two out arguments (`List` is inside `AMaterialLibraryManager` there) |
| `AGameStateController` | `TUnkStateMgr` | 10 states, `ResetStack`, `PopCurrentState`, the delta time cut to 0.1, the two bars of `SetWidescreen` |
| `TVibrator` | `TUnk7F18B6C0` | all 7 methods, in the same order, with the same two flags |
| `AMemoryScreen` | `TUnk7F0211C4` | the 0.1 s timer and `Tick`; the texts of the memory pools |
| `AMoveHelper` and the functors `MoveHelperFunctor`, `SlideCollisionFunctor` | `fn_7F0C9AA0`, `TUnk7F0CA710`, `TUnk7F0CA7E8` | list of 5 touched objects; `PreFilterSweptAABBPoly` is the same |
| `AEntityFramework` | `fn_7F0C6230`, `fn_7F0C647C`, `fn_7F0C66E0` | `Startup` makes the same systems in the same order |
| `TCollision` | `fn_7F18EDFC` to `fn_7F18F8C0` | the same six box tests in the same order |
| `AFontManager` | `TUnk7F0664BC.h` | takes and gives back three fonts and sets a flag; `GetFont` by number |
| `AOpcodeCache` | `TUnk7F07DFF8` | OpenBarnyard's `ACollisionModel::CreateStaticCache` fills the same caches the same way |

More engine classes with a proof:

| Class | Was | Proof |
|---|---|---|
| `TTextureResourceHAL`, `TTextureFactoryHAL` | `TUnk7F18585C`, `TUnk7F1869B0` | the game has both names as text (no code reads it), and in OpenBarnyard the classes with these names do the same job |
| `T2GenericDynamicStack`, `T2DynamicStack` | `TUnk7F173460` | OpenToshi: the same members in the same order (allocator, item size, items per block, count, vector of blocks) |
| `T2MemoryAllocator` | `TUnk800AEA30` | OpenToshi: the same functions with the same bodies, around one heap |

## Class names that are ours

The disc has class names only for the classes that register a `TClass`. The
others are named after what they are: their data file (`APlayerHud`:
`data/gui/playerhuddata.trb`, `ADebrisSoundData`, `ALocaleEnumMap`), their texts, or
what their code does. Some have a class with the same job in OpenToshi and take
its name, but the code isn't the same: `AMusicManager`, `APlayerManager`, `ASky`.

Less certain than the rest:

- `AGameEventManager`: the files are in `data/GEMData` and a console variable is
  `GEM_auto_end_level`; that GEM means "game event manager" is a guess.
- `ADebugMenuState`: a menu with the level select, the test level select and the
  main menu. `ATextureData`, `TGCImmediateBuffer`, `ASandGruntBall2`: the names only
  tell them from the class next to them.

Of some only a destructor is left; their names say what can be seen (`ATwoBuffers`,
`AGUIFourRectangles`, `AClearedObject`, `AProjectileVolcanicGrunt`). `AMedalDisplay`,
`AShadowModel` and `AShadowModelManager` are after the strings next to them.

## The C files in `main.dol`

`initvm.c` and `TGFX_GC.c` have their original names from their `OSPanic` calls
(`Z:/Nicktoons06/Source/Startup/initvm.c`, `Z:/Toshi/Source/TRender/TGFX_GC.c`);
`DiscErrorText.c` is our name. `TGFX_GC.c` is Nintendo's demo library `DEMOInit.c` with
`TGFX` for `DEMO`, and `TGFXInit` is in a message; its other functions are named after the
`DEMO` ones. The disc error messages of the other languages still ask for the
*Nicktoons Unite!* disc.

The linker script placed their code by hand: the code of `DiscErrorText.c` comes after
`initvm.c`'s, its data before. `splits.txt` gives it another section name (`rename:.text2`), our
dtk patch doesn't order the files by such splits, and `ldscript.ld` puts `.text2` last.

## Library functions: where their names come from

`main.dol` holds Nintendo's library, `vmtext.bin` FMOD, Bink and the C maths library.
None has names on the disc. What we use:

- **Nintendo's library** (about 490): `tools/sdk_match.py` compares each function's
  opcodes with Dolphin's signature database. The rest of what the game calls sits between known ones, in
  the order of the library's files, and the hardware registers it writes fit (`GXSetNumTexGens`
  writes XF register 0x103F). `OSInit` and `__OSThreadInit` keep their address in
  `symbols.txt`: with the names dtk adds symbols that only Nintendo's linker makes.
- **FMOD** (`FSOUND_...`): `ASoundManager` makes the same calls with the same arguments as
  OpenBarnyard's, which has the real names. `FMOD_...` names are ours.
- **Bink**: from the arguments; the maths library: the same code as in Nicktoons Unite!, where
  the source of newlib's `libm` was compared.
- **The C library** (`sprintf`, `wcslen`, ...): named in our source after what they do;
  the symbols keep their address.

`tools/rename_lib.py` applies a list. One trap: GCC knows `sinf` itself, as a function that
reads no memory. `APlayerEntity::PreRenderUpdate` only matches when the call has another name.

## Variables that nothing uses

`m_iUnused18`, `g_iUnusedTerrain0`: the original sets it (or only has room for it) and no
code reads it, so its meaning can't be told. `m_aUnk` arrays are gaps in a layout.

A gap in a structure that comes from a file isn't unknown: the file has the value
(`tools/trbdump.py`). What that showed on 2026-12-26:

- Every settings structure starts with a pointer to its own name (`m_szName`).
- The enemies' settings share one order, so a member that one enemy doesn't read has its name
  from another. Those comments say "not read" and where the name is from. A member without such
  a neighbour stays `m_fUnused...`, with its value in the comment.
- Leftovers of removed features are still there, like the display of the Ripped Zipper's
  ammunition in the players' display.
- Model files: the counts and the radius of a mesh were checked against all of its vertices.

`TVector4`, `TMatrix44` and `TModelLOD` are aligned to 16 bytes, so the compiler leaves gaps
before them and at the end of a class with one. Don't write those as members.
Global variables are named after what they hold; singletons are `ms_pSingleton` of their class
where the class is ours, `g_p...` otherwise. The fonts are named after their font files.
Less certain: `g_iSkipSysMeshes`, `g_iSysStateSet`, `m_bStaysWhenDestroyed` (always off).

## Parameters and local variables

Named after what the function does with them, or after what the function they are passed to calls
them; the same in every override. `a_iUnused`: this game's code doesn't use it. Nintendo's
functions have the names from its documentation. A search's last number is the mask of
the surface groups it looks at (`a_iGroupMask`; `0x27` is the usual one).

## States and flags

A character's states (`STATE_...`) can be checked against the disc:
`Data/Entities/<Entity>/PoseMap.trb` has one entry per state number (`AEntityPoseController::PoseMap`),
with the animation's name or a pose of `Poses.trb`, which names it. State 63 of Bob plays
`climb_up`, so it is `STATE_ClimbUp`. That showed that climbing up and down, and the sand monster's
turns, had each other's names, and that "wading" is walking in quicksand. `STATE_Unused...`: no
animation, and nothing sets it. Flags are named after what the code that tests them does.

Lists of numbers and where their names come from:

- The game's own: `PICKUPTYPE_` (`GetPickupType` reads them from the level files), the first
  five `CollisionMask_` (a table in `game/ACollisionMasks.cpp`), all 866 of `ALocaleString`
  (`data/locale/enumMap.trb`), `BlendMode_`, `OrderTable_` and `CullMode_` (`AMaterialManager`),
  the `FORMAT_` of `AT2TextureNode` (`Print`), `FMOD_ERR_` (`GetFMODErrorName`), and what is after
  `FIND_` (the pictures' names).
- Nintendo's: `CARD_RESULT_`, `DVD_STATE_`, `GX_`, `VI_`. OpenBarnyard's: `T2GUIATTACHMENT_`,
  `FLAGS_STATIC` and its neighbours.
- Ours, from the code that sets, sends and tests them: `AEntityFlags::FLAG_`,
  `AEntityIOPacket::MESSAGE_` (OpenToshi has a similar list for de Blob), `BASETASK_`,
  `ENEMYTASK_`, `MENU_` and `ENEMYTYPE_` (after the classes) and `AAttackMessage::ATTACK_` (after
  the attackers: each number has one). Also `ATTACKTYPE_`, `RECOIL_`, `REACTION_`, `RESULT_`
  (memory card), `STEP_`, `ANSWER_`, `CHOICE_` (after what the entry opens or its text),
  `ACTION_` and `CONTEXT_` (after the buttons and the screens), `BLENDMODE_` of the shaders (after
  the `BlendMode_` they are made from) and `STAGE_`.

Two static variables of one function lie in memory in the order they are declared. `fncmp.py` says
`VERIFIED` when they are the wrong way round; only the build's checksum and
`tools/layoutcheck.py` show it.

## Function names: whose they are

The disc has no function names (class names are there, as text in each `TClass`).
Where the code is the same as in OpenToshi, OpenBarnyard or OpenJPOG, we use their
name. Those are fan decompilations too: some of their names are the developers' own
(OpenJPOG's game came with the engine in DLLs, which list function names), others
may be their authors'. The rest are ours and say what the function's code does. A
few also needed a caller to make sense of the code, so trust them less:

- `AddHitEnergy`, `AddKillEnergy` (`APlayer`): both add energy; an enemy
  calls them when a player hits or kills it.
- `LoadDemolitionCounts` and the four after it (`APickupManager`): four counters;
  the awards screen shows them as the demolition medals.
- `StartSettingsSave`, `StartEndLevelSave` and the other `Start...` of `SaveLoad`:
  the code only tells a save from a load; which one it is comes from the class that
  calls it (`InGameOptionsTrySavingState`, `AEndLevelSaveState`, ...).
- `GetLostSound` (`APlayerEntity`): a sound's number, played when it is left behind.
- `SendReset` (`AEntityFactory`, `ATriggerUtil`): sends message 10, which puts triggers,
  doors and checkpoints back; a bonus game sends it when a round starts again.
- `IsHitByMonsterJump` (`AEnemyBehaviour`): attack types 20 and 31, the jumps of the sand
  monster and the rock monster. `WorksInSquad`: the enemy types that pick a leader.
- `RestoreAfterRestart`, `RestoreAfterLoad`, `OnLevelInputStart` (`AGameEventManager`):
  after who calls them. `IsInSpecialLevel`: the base camp, a bonus level or level 5.
- `StartHeaderSave`, `StartChangedCardLoad` (`SaveLoadSKU`): from their steps and caller.

Left without a name on purpose: empty functions, functions that only return a
constant, and getters of data whose meaning isn't known.
