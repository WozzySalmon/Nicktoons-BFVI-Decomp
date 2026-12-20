# Per-unit decompilation notes

Active `NonMatching` unit notes live under [`docs/units/`](units/README.md),
one small file per unit mirroring `src/`:

- `src/game/AFoo.cpp` -> `docs/units/game/AFoo.md`
- `src/toshi/TBar.cpp` -> `docs/units/toshi/TBar.md`

Run `python3 tools/unit_dossier.py <UNIT>` to view a unit's metadata and notes
in one shot.

## Updating notes

- Prefer `config/GU6E78/attempts.tsv` (`tools/attempts.py add ...`), inline
  source comments (e.g. `// FRAMEGAP:`), and commit messages for attempt
  history.
- Only edit `docs/units/<UNIT>.md` when recording durable open blockers,
  layout discoveries, or non-obvious split notes for a `NonMatching` unit.
- Once a unit links `Matching`, delete its `docs/units/<UNIT>.md` file.
