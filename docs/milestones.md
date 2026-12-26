# Milestones

Hand-written entries for the dashboard's log (`tools/dashboard.py` adds the
automatic ones: each 10% of in-scope code matched, each 100 files linked).
One line per entry: `- YYYY-MM-DD: text`.

- 2026-12-26: Finished. The Toshi engine's 146 files have their own folder (`src/toshi`), and the tools and pages that were only for functions without a match are in `tools/archive`.
- 2026-12-26: The first changed game runs: SpongeBob jumps 3.3 m instead of 1.3 m. No address is fixed any more, so code and data can grow.
- 2026-12-26: The game's own data files, public headers and the compiler's alignment explain 124 of the 156 gaps in the classes, and about 3,600 more plain numbers have names. The disc turns out to have the developers' names of all 866 texts.
- 2026-12-25: The last 26 functions, counted as library code until now: `main.dol`'s C files (startup, disc error text, video). 10,969 functions in 694 files, all from source.
- 2026-12-25: The game's variables come from source too (all but 2.8 KB that nothing uses), every class has one definition, and about 1,600 plain numbers (flags, messages, attacks, AI tasks, menus...) have names.
- 2026-12-25: The numbered flags and states get names, checked against the animation lists on the disc.
- 2026-12-25: The rest of the names: 319 global variables, 400 class variables, 59 more functions, and about 570 library functions (Nintendo's, FMOD's, Bink's, the maths library's), and all parameters and local variables.
- 2026-12-25: The last function, `RenderModelInstance`, matches after a look at the PS2 version: all 10,943 functions match and all 689 files are linked from source.
- 2026-12-25: `TViewport::BeginSKU` matches with a find from Nicktoons Unite!: 10,942 of 10,943 functions match and 688 of 689 files are linked from source. One is left.
- 2026-12-24: GPT-6.3 Astra finds the missing piece of `ABubbleStreams::FindHit`: 10,941 of 10,943 functions match and 687 of 689 files are linked from source. Two are left.
- 2026-12-24: 10,940 of 10,943 functions match and 686 of 689 files are linked from source. The last three are understood (docs/units/game) but have no natural source yet.
- 2026-12-24: The functions, classes, source files and about 500 class variables get names; 157 functions, 18 classes and 9 files keep an address.
- 2026-12-23: The compiler turns out to be ProDG 3.9.3, not 3.7; the build uses it now, and no function got worse.
- 2026-12-21: 330 of 335 units have their data ranges, and the first 46 units are linked from source.
- 2026-12-19: Build set up: main.dol and vmtext.bin rebuild byte-identical from split objects; Ghidra symbols, vmtext splits, class stubs, dashboard, and swarm configured.
