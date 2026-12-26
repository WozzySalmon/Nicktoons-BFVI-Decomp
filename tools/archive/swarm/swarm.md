# Swarm: cheap models on small functions

The swarm runs many coding agents at once (the `pi` coding agent with
OpenCode Go models) on functions that are small and not yet matching. Each
agent works in its own git worktree. A gate script judges what it changed,
and a person or lead agent reviews every accepted patch before it lands on
`main`.

Scripts: `tools/swarm/` (this repo). Data: `BFVI_SWARM_DATA`, default
`/root/projects/bfvi-swarm/fn` (job folders, worker worktrees, queues, patches,
logs; outside git, several GB).

## Running it

1. Refresh the fncmp snapshots: `ninja && tools/fncmp_snapshot.py --stale`.
2. Pick jobs: `tools/swarm/select_jobs.py [--tier free|paid --model M] [MAXSIZE] [MAXFN] [MINSIZE] [SUFFIX]`
   writes `queue[SUFFIX].jsonl` in the data folder: one job per unit with
   source, listing up to MAXFN functions of at most MAXSIZE bytes that fncmp
   says differ or are missing. Functions that already match in fncmp are left
   out: naming their labels is a chore for `tools/backlog.py`'s group B, not
   for a model. The attempts log (`tools/attempts.py`) makes a ladder: a
   `free` queue (the default) skips functions any model or lead already failed
   on, a `paid` queue skips those a paid model or lead failed on, and parked
   functions go to nobody. A paid queue needs `--model M` (its jobs only run on
   a runner started with `--queue`/`--jobs` for them) and defaults to SUFFIX
   `_paid`. Job ids that already ran are skipped by the runner, so use a new
   SUFFIX for a new round.
3. Start a runner as a systemd unit, not with `nohup`/`setsid` (stopping a
   session can kill agents started that way):
   ```
   mkdir -p /root/projects/bfvi-swarm/fn
   systemd-run --unit=bfvi-fn --working-directory=/root/projects/bfvi-swarm/fn \
     --setenv=PATH="$PATH" --setenv=HOME=/root \
     --property=StandardOutput=append:/root/projects/bfvi-swarm/fn/fnswarm.log \
     /usr/bin/python3 /root/projects/Nicktoons_BFVI_Decomp/tools/swarm/fnswarm.py --slots 10
   ```
   `--first K` starts its slots at K (for a second runner), `--queue FILE`
   and `--jobs REGEX` run another queue (jobs that name a `model` only run
   when asked for this way), `--model M` prefers M. A job whose model is
   rate-limited waits; the others go on. `touch $BFVI_SWARM_DATA/STOP` drains:
   no new jobs start.
4. Review: `tools/swarm/next.sh N` waits for N accepted jobs and shows them
   (`show.sh ID...` shows any). Land one with `tools/swarm/land.py ID`, or
   apply the patch in main, fix it by hand and run `land.py ID --as-is` (if a
   check fails, the hand edits stay in the working tree to fix and retry).

## Testing a model first

Before a model gets real jobs, test it on functions already matched:
`tools/swarm/calibrate.py make MODEL [N] [--seed S]` writes a queue of N test
jobs, each with one matched function of an unlinked unit emptied in the
worker's copy. Run them with `fnswarm.py --queue queue_cal_<model>.jsonl --jobs '^cal_<model>_s<seed>_'`,
then `calibrate.py report MODEL` counts how many it wrote back to a match and
flags any job that looked at git history or main (`LOOKED`). Test jobs never
land and aren't logged as attempts.

## What the gate checks (`tools/swarm/gate.py`)

1. Paths: only `src/UNIT.cpp`, `include/`, `config/GU6E78/symbols.txt` and
   `docs/units/UNIT.md` (or `docs/unit_notes.md`); anything else is reverted.
2. Hack scan of added lines (comments and strings left out): `volatile`,
   `register`, any `asm`/`__asm__` except a declaration's `__asm__("label")`,
   `#pragma`, `noinline`/`__attribute__`, `goto`, `do { } while (0)`, leftover
   `VARIANT` blocks, functions that take the object as `a_pThis`.
3. Build: `configure.py` and `ninja` exit 0 and both `: OK` lines print, then
   `tools/check_link.py`.
4. `tools/report_diff.py`: no function that was at 100% got worse. In the job's
   own unit a function may stop counting when the unit's matched code goes up
   (new code moved its constants; step 5 checks its code). If another unit got
   worse and the job changed headers, the gate tries again without the header
   changes and keeps the rest of the patch.
5. The unit's `fncmp --all -q`, compared by original address: nothing that was
   VERIFIED is lost, and at least one function is newly VERIFIED.
6. When headers changed: `fncmp --all -q` of every other unit that includes
   them, before and after the change; no VERIFIED function may be lost.

`land.py` builds main without the change first (its baseline), then repeats
the build, `check_link`, `report_diff`, and the VERIFIED checks against main as
it is now, logs the newly VERIFIED functions in `config/GU6E78/attempts.tsv`,
commits with an explicit path list, and refreshes those units' snapshots. After
a run, `tools/attempts.py import-swarm` logs the jobs' failures too.

## Review checklist (what to check in every accepted patch)

The gate can't see these; look for them in every accepted patch:

- Dummy locals, unused temporaries or iterators, padding variables that only
  move the stack frame.
- Pointer or reference aliases to a member (`T *p = &m_x;`): usually an
  existing inline getter/setter or helper.
- Byte-offset casts (`*(int *)((char *)this + 0x40)`) instead of members.
- A per-unit `#define` that changes a shared class, or a shared inline body
  changed to fit one function.
- Free functions standing in for member functions; constructors or destructors
  called as plain functions with a flag.
- Invented descriptive names with no evidence in the code: keep address names.
- A unit's own constants in a struct under its `lbl_` name, or `.rodata`
  function-pointer tables instead of a class.
- Hand-written reference counting instead of `TRef`; `operator new` in headers;
  `static TSTRIPPED` free functions to force a vtable.
- Duplicate classes: grep `include/` for every new class first.

## Operating lessons

- Worker worktrees get real copies of `build/{tools,compilers,binutils,GU6E78}`
  (`cp -a`), not hard links. `common.sync_mtimes` copies main's mtimes so the
  first build in a slot recompiles nothing.
- Each slot needs its own `TMP`: ProDG's temp files clash between worktrees and
  hang `ngcas`.
- Never `git stash` in main while slots exist (the stash is shared by all
  worktrees); compare with `git show HEAD:path`.
- Gate on `ninja`'s exit status as well as the OK lines.
- Rate limits: HTTP 429 marks `RATELIMITED.<model>.<account>` for 30 minutes
  and requeues the cut-off job.
- OpenCode Go keys live in `~/.pi/agent/opencode-go.{first,second}-account.json`.
