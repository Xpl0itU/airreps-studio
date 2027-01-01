# RESULTS-P1-W0 — PQ tail-exec daemon source + resolver flip landed in oz-v8, pin proven in-worktree

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`.

## HEADLINE: PIN PROVEN IN OZ-WT

## 1. Landing (cherry-pick, clean, no conflicts)

PQ's two origin/main commits cherry-picked onto oz-v8,
applied cleanly, nothing else touched:

- `bf58989c1` → oz-v8 `cf51fafcb` (runner.rs tail-exec)
- `8ab23b485` → oz-v8 `79de54502` (resolver flip)

Files changed (md5 before → after):

| file | before | after |
|---|---|---|
| `decomp/tools/ae2run/src/runner.rs` | be526bd56f06e9e660fd78d97ca07195 | 13cbcc3729ba0e9f6fb90a6577e1c3d2 |
| `decomp/tools/gl/ae2run_host.py` | 828feba86820e51074e6ad2687857d30 | 28f9d406d61ac35e16f262fbcda56a62 |
| `decomp/tools/gl/ae2run_client.py` | ddab372498535d7f8301df1232f23baa | b453860e6bc1f04d34e38857839d7fa2 |

All three git blob hashes at oz-v8 HEAD are identical to
origin/main `8ab23b485`'s (runner.rs f5fde3635…, host
adad59488…, client 9820f8100…).

Other ae2run sources verified: every other file under
`decomp/tools/ae2run/src/` (compare.rs, cover.rs,
formed.rs, main.rs, mt.rs, probe.rs) is blob-identical
between oz-v8 HEAD (pre-landing) and origin/main — PQ's
claim holds for oz-wt, no exception. One out-of-scope
difference named and left untouched, per brief:
`decomp/tools/gl/ae2run_formed.py` differs between oz-v8
and origin/main (not an ae2run/src file, not part of PQ's
two commits).

Resolver form after landing: `ae2run_host.py` `flavour()`
default `"rust"` (`os.environ.get("AE2RUN_DAEMON",
"rust")`); `ae2run_client.py` `_CANONICAL_BIN` =
`decomp/tools/ae2run/target-v2/release/ae2run`.

## 2. In-worktree rebuild

`./build.sh --v2` in `decomp/tools/ae2run`, exit 0
(log `p1w0-build.log`). Produced binary:

- Path: `decomp/tools/ae2run/target-v2/release/ae2run`
- Size: 2,372,584 B
- md5: **32ef6f1f67b95a773cbee8759916a6a1** — exact pin match
- sha256: 28ca1ff160290cf098bddf1c53017f4d809531521dccfc08ba7f9715e1b1797c
  (also matches PQ §2)
- Stamp (`ae2run.hostsig.json`):
  `{"variant": "v2", "required_flags": ["pni", "ssse3", "sse4_1", "sse4_2", "popcnt"], "md5": "32ef6f1f67b95a773cbee8759916a6a1", "hostsig": "ce3fd0536697590d", "built_at": "2027-01-01T14:39:11+0000"}`

## 3. Resolver proof (no AE2RUN_DAEMON set)

Interpreter: decomp-tools venv python
(`~/workspace/airreps/decomp-tools/venv/bin/python`,
capstone 5.0.7), per PQ's caveat.

- First `ae2run_host.py ensure` run was interrupted by a
  runtime/VM restart with no effect (admitted.json
  unchanged, no process alive); re-run from scratch.
- Re-run: exit 0, served
  `/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/target-v2/release/ae2run`
  in 264.483 s — the time is a FRESH gv_admit admission
  of the v2 binary (parity + fail probe inside the ensure
  route), recorded in `decomp/tools/ae2run/admitted.json`:
  `{"md5": "32ef6f1f67b95a773cbee8759916a6a1", "hostsig": "999f08362a63de18", "variant": "v2", "at": "2027-01-01T14:47:24+0000"}`.
  Note: the admission hostsig `999f08362a63de18` is this
  (post-restart) host's signature; it differs from PQ's
  `ce3fd0536697590d`, which remains the build stamp's
  hostsig. The binary md5 is the pin either way.
- Second `ensure` (admission cached): same target-v2
  path served in 0.020 s, exit 0. No Blood binary was
  served at any point; no env var was set.

## 4. Control

Standing control on this daemon in oz-wt, no
AE2RUN_DAEMON / NY_C_OPT / NY_C_EXTRA set:
`fn_diff_test.py 0x0834615c --corpora a,b,c`
(exit 0, `p1w0-control.json` / `p1w0-control.log`):

**0x0834615c IDENTICAL [a:35 b:62 c:untestable: no harvest
file supplied]** — comparable 97, divergent 0,
joint_fail 0. Exactly the `bfndiff-control.json` form
and numbers.

## 5. Guard-blob check (report only)

`decomp/tools/build_segment.py` blob at oz-v8 HEAD after
the landing: **6105afbb41b2d012883a4cd5084e6fc22b0dad61**
— NOT 3543eb2c91bf1002cf136efa7d25f591b19e325b. It is a
descendant: blob 3543eb2c… is the file as of commits
05f1ef5c3 / c76b8a064 on this line; the current file is
that file plus the JV4 machinery additions (546 diff
lines, all additive JV4 blocks / call-site wiring; full
diff in `p1w0-guard-diff.txt`). No diff hunk touches the
guard code. The PH union was verified from the current
code, not assumed:

- Contained-entry guard victim set = every census entry,
  unfiltered by form or ledger state
  (`contained_entry_violations`, L934ff): "A victim is
  ANY census entry strictly inside an accepted Rust
  entry's audited span (Task MS-F: any form — converted,
  asm/STAY, or no ledger row; … Task OZ-P30: Rust
  candidates included — guard A covers only the attempted
  ones, so excluding all Rust candidates left the
  non-attempted ones unprotected, Task PH Item 2)"; the
  pair sweep iterates `census_addrs = sorted(census)`
  with no filtering.
- TRUNCATE victim set unfiltered (call site, ~L1690):
  `all_victims = [v for v in sorted(cg_census) if
  e["addr"] < v < e["addr"] + espan0]`, `G =
  all_victims[0] - e["addr"]`, with comments "G is set by
  the first victim of ANY form" / "Rust candidates count
  too"; the standing-refusal recovery gate
  (`standing_placement_refusal`) still blocks TRUNCATE.
- Guard A (displacement, ~L1598ff): victims are
  `placed_addrs` (the census-span sweep over the
  non-Rust/promoted set) `plus every other Rust
  candidate` — `hit += [a["addr"] for a in rentries …]`
  — and the contained-entry guard above it covers the
  non-attempted Rust candidates guard A cannot see, so
  the two guards' victim sets union to every census
  entry (comment L840–858: "the two guards' victim sets
  now union to every census entry").

Verdict: PH union HOLDS in the oz-v8 HEAD file.

## 6. Commits on oz-v8

- `cf51fafcb` — cherry-pick of bf58989c1 (runner.rs)
- `79de54502` — cherry-pick of 8ab23b485 (resolver flip)
- This report + evidence files (`p1w0-build.log`,
  `p1w0-ensure.log`, `p1w0-control.json`,
  `p1w0-control.log`, `p1w0-guard-diff.txt`) in the
  closing commit naming the source commits and the
  verified md5s (runner.rs 13cbcc37…, binary
  32ef6f1f…).

Skipped: nothing in the brief. Not done by design:
ae2run_formed.py divergence (named, left), Step 3
segment build (later task; §5 is its precondition check
only).

Token-savers: rtk 10 calls, ctx 0 calls
