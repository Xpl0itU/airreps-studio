# W1-REVERT-PROOFS — Rust ae2run daemon (x86-64-v2), PQ worktree

**VERDICT: ADMISSION FAILED — STOP (job step 2 rule). Control and
shadow NOT run. Resolver NOT edited. No flip landed by this worker.**

Worktree: `~/workspace/airreps/pq-wt`, branch `pq-revert`, base
`origin/main 193fe2378`. Blanket authorization on record (the
maintainer, 2026-12-29): "I authorize everything, there are no
execution risks at all" — no gate halted this run.

## 1. BUILD — PASS

Command: `cd decomp/tools/ae2run && ./build.sh --v2` (exit 0,
cargo `Finished release profile in 5m 30s`; full log
`decomp/cwork/pq/build.log` in this worktree, untracked).
No `--pgo`, no native build. Build log tail, verbatim:

```
warning: `ae2run` (bin "ae2run") generated 2 warnings (run `cargo fix --bin "ae2run" -p ae2run` to apply 2 suggestions)
    Finished `release` profile [optimized] target(s) in 5m 30s
CMakeCache: /home/hatch/workspace/airreps/pq-wt/decomp/tools/ae2run/target-v2/release/../release/build/unicorn-engine-sys/60bb8745888d5932/out/build/CMakeCache.txt
CMAKE_C_COMPILER:STRING=/home/hatch/workspace/airreps/pq-wt/decomp/tools/ae2run/build-flags/cc-v2
-rwxrwx--- 2 root nogroup 2371976 Jan  1 13:22 /home/hatch/workspace/airreps/pq-wt/decomp/tools/ae2run/target-v2/release/ae2run
c5e6a0ff64a81e9cc23ff500632632c8  /home/hatch/workspace/airreps/pq-wt/decomp/tools/ae2run/target-v2/release/ae2run
{"variant": "v2", "required_flags": ["pni", "ssse3", "sse4_1", "sse4_2", "popcnt"], "md5": "c5e6a0ff64a81e9cc23ff500632632c8", "hostsig": "ce3fd0536697590d", "built_at": "2027-01-01T13:22:07+0000"}
EXIT:0
```

New Rust binary (the pin candidate):

- Path: `/home/hatch/workspace/airreps/pq-wt/decomp/tools/ae2run/target-v2/release/ae2run`
- Size: `2371976` bytes
- md5: `c5e6a0ff64a81e9cc23ff500632632c8`
- sha256: `72235ebab7fef169087ef22888053da5c3f6cb2494c19081afdfa531f50d81c6`
- Full build stamp JSON (`ae2run.hostsig.json`), verbatim:

```json
{
 "variant": "v2",
 "required_flags": [
  "pni",
  "ssse3",
  "sse4_1",
  "sse4_2",
  "popcnt"
 ],
 "md5": "c5e6a0ff64a81e9cc23ff500632632c8",
 "hostsig": "ce3fd0536697590d",
 "built_at": "2027-01-01T13:22:07+0000"
}
```

## 2. Resolver state — before and after (UNCHANGED)

This worker did not edit `ae2run_host.py` or `ae2run_client.py`;
before == after, verbatim from the sources in this worktree:

| Item | Before | After |
|---|---|---|
| `ae2run_host.flavour()` default | `os.environ.get("AE2RUN_DAEMON", "blood")` → `"blood"` | same |
| Flavour switch | `AE2RUN_DAEMON=rust` selects Rust route | same |
| `ae2run_host.V2_BIN` | `CRATE / "target-v2" / "release" / "ae2run"` | same |
| `ae2run_host.BLOOD_BIN` | `CRATE / "target-blood" / "release" / "ae2run"` | same |
| `ae2run_host.NATIVE_BIN` | `CRATE / "target" / "release" / "ae2run"` | same |
| `ae2run_client._CANONICAL_BIN` | `DECOMP / "tools" / "ae2run" / "target-blood" / "release" / "ae2run"` | same |
| `ae2run_client.BIN` | `Path(os.environ.get("AE2RUN_BIN", str(_CANONICAL_BIN)))` | same |
| `admitted.json` in pq-wt crate | absent before | absent after (admission failed; nothing recorded) |

## 3. Outgoing production binary (read-only, oz-wt)

- Path: `/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/target-blood/release/ae2run`
- Size: `1996480` bytes
- md5: `3244bc5e4d067de62ddc5fd1552c4347` (matches the brief's
  required value, verified before use)
- sha256: `b1540270ab5ca28ea19ad962c0e3012c55519f81d8e6928a57c764b4773e95b6`
- Its stamp JSON, verbatim:

```json
{
 "variant": "v2",
 "required_flags": [
  "pni",
  "ssse3",
  "sse4_1",
  "sse4_2",
  "popcnt"
 ],
 "md5": "3244bc5e4d067de62ddc5fd1552c4347",
 "hostsig": "45258db9ba7a15ef",
 "built_at": "2026-12-31T19:59:15+0000"
}
```

## 4. ADMISSION (fresh gv_admit, repaired mirror) — REJECTED

Setup: pq-wt's `decomp/cwork/fp-band1` + `fv` were incomplete
(53 files) vs os-wt (102 files). The corpora directories were
provisioned the standing way: copied from
`~/workspace/airreps/os-wt/decomp/cwork/` (`fp-band1`: 27 files
added, `fv`: 22 files added; 0 overlapping files differed).
After admission the copies were removed exactly; the restored
file list diffs clean against the pre-copy list
(`decomp/cwork/pq/precopied-corpora-list.txt`).

Command (fresh, direct gate run, not the resolver's cached
path; `PYTHONPATH` is the standing harness value from
`run_gates_e2.py` — a first attempt without it died on
`ModuleNotFoundError("No module named 'capstone'")`, exit 2,
before any parity work):

```
PYTHONPATH=/home/hatch/.local/lib/python3.12/site-packages python3 decomp/tools/gl/gv_admit.py /home/hatch/workspace/airreps/pq-wt/decomp/tools/ae2run/target-v2/release/ae2run
```

Full verdict output, verbatim (log
`decomp/cwork/pq/gv_admit.log`):

```
parity 0x0828e88e ok
parity 0x082ba8f8 ok
gv_admit: REJECTED /home/hatch/workspace/airreps/pq-wt/decomp/tools/ae2run/target-v2/release/ae2run: parity mismatch at 0x081cb500: py=('FAIL', 'case 1: r0 differs (orig r0=0x0600048B cand r0=0x0000007A)') rs=('PASS', '128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)')
EXIT:2
```

Exact tallies:

- Parity sample: 2 of 8 records passed (`0x0828e88e`,
  `0x082ba8f8`); gate aborted at the 3rd record,
  `0x081cb500` — parity mismatch, py FAIL / rs PASS (above).
- Fail probe: NOT REACHED (gate exits at leg 1). No fail-probe
  tally exists for this binary. Comparisons: n/a, mismatches: n/a.
- Exit code: `2`. `gv_admit: ADMITTED` was NOT printed.

Consistency note: this is the identical rejection text
RESULTS-OS.md proof (ii) recorded for the production Rust v2
binary (`7190f58f…`) under the repaired mirror, and RESULTS-OS
proof (iv) records origin/main's `runner.rs` as tail-blind at
`0x081cb500`'s class. The pq-wt build reproduces it exactly:
the Rust daemon on this main does not execute the exit tail
at `0x081cb500`, the repaired Python mirror does.

## 5. CONTROL — NOT RUN

Standing control (`fn_diff_test.py 0x0834615c --corpora a`,
expected `IDENTICAL [a:35]`) was not run: job step 2 rule —
admission failure = STOP, do not proceed. No control verdict
exists for this binary.

## 6. SHADOW — NOT RUN

Fresh shadow (new Rust binary vs outgoing Blood binary,
md5-verified in §3) was not run, same stop rule. No shadow
N/N, no job list exists for this binary. Any claim of
continuity for the reverted Rust daemon is UNSUPPORTED by
this run.

## 7. Bottom line for consumers (Task PR)

- Do NOT gate on this binary: `c5e6a0ff64a81e9cc23ff500632632c8`
  failed fresh admission under the repaired mirror at
  `0x081cb500` (exit 2, §4 verbatim).
- Production remains the outgoing Blood daemon
  `3244bc5e4d067de62ddc5fd1552c4347` /
  sha256 `b1540270ab5ca28ea19ad962c0e3012c55519f81d8e6928a57c764b4773e95b6`.
- Resolver state is unchanged (§2). The coordinator's flip
  has no admitted Rust binary to flip to on this main.
