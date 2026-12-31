# SUMMARY-E — Phase 2 Worker E: OJ daemon adoption re-run — BLOCKED at Step 1 (build pin refusal)

**Verdict: BLOCKED, adoption not executed.** Step 1's build
refused its own output, exactly as designed. Per the brief's
stop rule ("build.sh refuses a wrong md5 by design; if it
refuses, STOP and report — do not work around the pin"),
Steps 2–3 were not run. No production state changed: nothing
was installed, no admission was attempted, `admitted.json`
was never created in os-wt. The blocker is a source-content
error in the tree, fully diagnosed below with a one-step fix
for the coordinator to land.

Blanket authorization on record (the maintainer, 2026-12-29):
"I authorize everything, there are no execution risks at
all" — no runtime gate halted this run; the stop is the
brief's own fail-closed rule.

## Tree verification (as briefed, all confirmed)

- Worktree `~/workspace/airreps/os-wt`, branch `os-work`,
  HEAD `48e27b5629b80a29091a5a099833a93855e3fd64`.
- `decomp/tools/ae2run-blood/build.sh` pin:
  `EXPECTED_MD5=3244bc5e4d067de62ddc5fd1552c4347`.
- OJ's binary: `~/workspace/airreps/ok-wt/decomp/tools/ae2run/target-blood/release/ae2run`,
  md5 `3244bc5e4d067de62ddc5fd1552c4347`, 1,996,480 B.
- `decomp/tools/ae2run-blood/main.blood` md5
  `840c6bb61fb0a4b852d99d3cc9bc09be` — matches the brief's
  stated value. **The brief's identification of that md5 as
  "OJ's built source" is wrong; see Diagnosis.**
- os-wt crate was fresh: no `target-blood/`, no
  `admitted.json`. gv_admit corpora (fp-band1/fv) present
  untracked, as briefed.
- Vendored Unicorn seeded from oh-wt's harvest into
  `ae2run-blood/vendor/lib/`; md5s match build.sh's pins
  exactly (`a331cde7…` libunicorn_static.a, `0e029d5c…`
  libarm-softmmu.a, `96824a90…` libunicorn-common.a), so
  build.sh took its no-harvest path and its own checks
  passed.

## Step 1 — BUILD: REFUSED by build.sh (fail-closed working)

Command: `./build.sh` in `decomp/tools/ae2run-blood/`
(40 s wall). Full log: `E/build.log`. Verbatim tail:

```
=== blood build --release ===
ok: built ae2run.main -> ae2run
binary hash drift: got 49a1eb8e8a109655f680bd8d696bbef8, expected 3244bc5e4d067de62ddc5fd1552c4347 — not installed
```

exit 1. The built binary is `49a1eb8e…` — the OH canonical
(pristine-source) binary — not the OJ pin `3244bc5e…`.
build.sh installed nothing: `decomp/tools/ae2run/target-blood/`
does not exist, no stamp was written, `admitted.json` does
not exist. The pin did its job.

## Diagnosis — the correction commit carried the pristine source again

The md5 chain, all measured this run:

| artefact | md5 |
|---|---|
| os-wt `main.blood` (working tree + HEAD) | `840c6bb6…` |
| `origin/main:decomp/tools/ae2run-blood/main.blood` | `840c6bb6…` |
| `oj-blood-candaddr:decomp/tools/ae2run-blood/main.blood` (the correction's source) | `840c6bb6…` |
| `oj-scratch/blood-pristine/main.blood` | `840c6bb6…` |
| `oj-scratch/blood-candaddr/main.blood` (scratch copy; patch never applied to it — RESULTS-OJ §5) | `840c6bb6…` |
| **`oj-scratch/verify/main.blood` — OJ's actual built source** | **`a17d337c901bcdf1a752f2dad46c3e77`** |

- `grep -c cand_addr` on os-wt's `main.blood` = **0**. The
  file in the tree is the pristine OH source; it contains
  neither the cand_addr hunks nor the tail-exec hunks.
  Building it necessarily yields `49a1eb8e…`.
- OJ never committed the patched source as `main.blood` on
  `oj-blood-candaddr`; that branch carries the change as
  `decomp/cwork/oj/blood-candaddr.patch` only. The Phase 2
  correction commit copied the branch's committed
  `main.blood` — pristine — believing it to be the patched
  source. This is the same failure mode as the ok-adopt
  commit it corrected (which carried `a17d337c`'s absence
  in the other direction: OK's RESULTS-OK §1 records the
  patched durable-home source as `a17d337c…`, cmp clean
  against `oj-scratch/verify/main.blood`).
- **Proof of the fix (run in /tmp only, tree untouched):**
  applying `oj-blood-candaddr:decomp/cwork/oj/blood-candaddr.patch`
  (116 lines) to os-wt's current `main.blood` applies
  cleanly (dry-run + real) and yields md5
  `a17d337c901bcdf1a752f2dad46c3e77` — byte-identical to
  OJ's built source, 13 `cand_addr` references.
  Evidence copy: `/tmp/osE/verify/main.blood`,
  `/tmp/osE/blood-candaddr.patch`.

**Coordinator fix (one step, not done here — landing is the
coordinator's):** replace os-wt's
`decomp/tools/ae2run-blood/main.blood` with the patched
source (md5 `a17d337c…`), obtained either by applying
`blood-candaddr.patch` to the current file or by copying
`oj-scratch/verify/main.blood`; verify md5 `a17d337c…`,
then re-dispatch Worker E from Step 1. Every later step's
expectations are unchanged: the `a17d337c` source is the
one whose build OJ and OK both proved byte-identical to
`3244bc5e…` / 1,996,480 B.

## Steps 2–3 — NOT RUN, and why

Admission (Step 2) and proofs (a)–(f) (Step 3) are proofs
of an effected switch. The build produced no installable
binary, the resolver was never invoked, and running the
proof legs against the refused `49a1eb8e…` artefact or a
manually pinned binary would manufacture evidence for a
state production must not enter (the RESULTS-OK precedent).
Production state in os-wt is exactly as found: no
`target-blood/`, no `admitted.json`, no stamp. The only
filesystem residue is build scratch inside
`decomp/tools/ae2run-blood/` (`./ae2run`, the refused
`49a1eb8e…` build product, gitignored) and the seeded
`vendor/lib/` (hash-verified, untracked).

## Deviations

- One deviation from the brief's premises, load-bearing:
  the brief states main.blood md5 `840c6bb6…` "=
  OJ's built source". It is the pristine source. OJ's
  built source is `a17d337c…`. Everything else in the
  brief's tree description verified exactly.
- No other deviations. No other worktree touched
  (oh-wt read only for the vendor harvest copy; ok-wt and
  oj-scratch read only). ledger.json, v5, JV4 trees
  untouched. Nothing committed or pushed.
