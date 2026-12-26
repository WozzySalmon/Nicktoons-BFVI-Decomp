# Documentation index

| File | Scope | How to use |
|---|---|---|
| [`../CLAUDE.md`](../CLAUDE.md) | Durable repo facts, commands, workflow, binary layout, scope, hard rules, local tool paths | Read at session start; keep slim and durable |
| [`../README.md`](../README.md) | Human overview, build/run setup, current status | Update when the numbers change |
| [`../CREDITS.md`](../CREDITS.md) | Full list of tools, reference decomps, docs, people, and thanks | Add new resources or people as we use them |
| [`compiler.md`](compiler.md) | ProDG toolchain, compiler version investigation, confirmed/open flags, external ProDG references | Update when flags or exact ProDG version are confirmed |
| [`prodg_notes.md`](prodg_notes.md) / [`prodg/`](prodg/INDEX.md) | Durable ProDG (GCC 2.95) C++ codegen, ABI, `-frepo`, `TSTRIPPED`, `ngcld`, and `newlib` rules, split into topic files + [`prodg/INDEX.md`](prodg/INDEX.md) | Search `docs/prodg/INDEX.md` first, then read only the matching slice in `docs/prodg/<topic>.md`; add new *general* compiler/linker rules to the matching topic file |
| [`toshi_engine.md`](toshi_engine.md) | Durable Toshi engine conventions (`TClass`, stubs, `TSingleton`, `TRef`, `.rodata`, core types) | Read when working on Toshi/game classes; add new *engine-wide* patterns here |
| [`matching_workflow.md`](matching_workflow.md) | What to do when a change breaks a match, with the tools for it | Read when a function stops matching |
| [`modding.md`](modding.md) | Building a changed game, its limits, and what had fixed addresses | Read before changing what the game does |
| [`dtk/splits.md`](dtk/splits.md) | `splits.txt` format (from `dtk-template`) | Reference for `config/GU6E78/splits.txt` |
| [`dtk/symbols.md`](dtk/symbols.md) | `symbols.txt` format (from `dtk-template`) | Reference for `config/GU6E78/symbols.txt` |
| [`dtk/comment_section.md`](dtk/comment_section.md) | CodeWarrior `.comment` section (from `dtk-template`) | Metrowerks/Nintendo SDK reference only (out of scope for ProDG game code) |
| [`dtk/common_bss.md`](dtk/common_bss.md) | CodeWarrior common BSS (from `dtk-template`) | Metrowerks/Nintendo SDK reference only |

Cross-game compiler, engine, C library, and GameCube notes are also mirrored in
the shared git-backed Obsidian vault at `/root/projects/decomp-vault`
(start from `_Index.md` or search with `rg`).
