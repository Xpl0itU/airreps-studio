# W3-TAILEXEC-PROOFS — tail-exec Rust ae2run daemon, PQ worktree

**VERDICT: ADMITTED. Control IDENTICAL [a:35]. Shadow 94/94 ALL EQUAL.**

Worktree: `~/workspace/airreps/pq-wt`, branch `pq-revert`.
Source commit: `40fef8651` (runner.rs only, see §1).
Blanket authorization on record (the maintainer, 2026-12-29):
"I authorize everything, there are no execution risks at all" —
no gate halted this run.

## 0. DIAGNOSIS — which side was wrong at 0x081cb500

Main's stock runner was the WRONG side. It abstracted the
tail arrival at 0x081cb500's exit and reported PASS where
direct execution of the stock bytes FAILs the candidate.
The oc-fix runner executes the tail body; its admission
parity line for 0x081cb500 passes against the mirror (§3),
which is the agreement proof.

### 0.1 The record, stock bytes (disassembled in-tree)

Stock image: `~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`,
flash base of raw0 `0x08122000` (cprobe.FLASH_OF_RAW0).
Record `0x081cb500`, capstone Thumb disassembly, verbatim:

```
0x081cb500: ldrb     r0, [r1, #1]                 ; 4878
0x081cb502: ldrb     r1, [r1]                     ; 0978
0x081cb504: cbz      r1, #0x81cb50c               ; 11b1
0x081cb506: movs     r1, #0                       ; 0021
0x081cb508: b.w      #0x81cb310                   ; fff702bf
0x081cb50c: b.w      #0x81cb3e8                   ; fff76cbf
```

The record is 12 bytes and has NO call exit and NO return:
both paths leave by a non-call tail branch — `b.w #0x81cb310`
(r1 != 0 path) or `b.w #0x81cb3e8` (cbz path). Those arrivals
are the tail-arrival seam: the target bodies execute and
their effects decide the result. The `0x81cb310` body, stock
bytes, verbatim head:

```
0x081cb310: push     {r0, r1, r2, r4, r5, r6, r7, lr} ; f7b5
0x081cb312: ldr      r3, [pc, #0xac]              ; 2b4b
0x081cb314: ldrb     r3, [r3, r0]                 ; 1b5c
0x081cb316: cmp      r3, #2                       ; 022b
0x081cb318: mov      r4, r0                       ; 0446
0x081cb31a: beq      #0x81cb32c                   ; 07d0
0x081cb31c: ldr      r1, [pc, #0xa4]              ; 2949
0x081cb31e: movs     r2, #0x89                    ; 8922
0x081cb320: add.w    r0, r1, #0x31                ; 01f13100
0x081cb324: bl       #0x8267e20                   ; 9cf07cfd
0x081cb328: add      sp, #0xc                     ; 03b0
0x081cb32a: pop      {r4, r5, r6, r7, pc}         ; f0bd
```

It computes the returned r0. Abstracting the arrival
(apply call model, PC := LR) skips exactly this computation.

### 0.2 Case 1, in full

gv_admit leg 1 runs the mirror (Python ground truth,
`ae2_probe._run_vma`) against the daemon on 128 seeded input
cases per record. The mirror maps the FULL stock image with
the candidate span overlaid and executes the stock bytes
directly — its `orig` leg IS stock execution, so the orig
values below are stock-anchored evidence, not a model's
opinion. W1's admission run of the tail-blind main build
recorded the mismatch verbatim (W1-REVERT-PROOFS.md §4;
identical text in RESULTS-OS.md proof (i)/(ii)):

```
parity mismatch at 0x081cb500: py=('FAIL', 'case 1: r0 differs (orig r0=0x0600048B cand r0=0x0000007A)') rs=('PASS', '128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)')
```

Reading: on seeded case 1, executing the STOCK bytes
produces `orig r0=0x0600048B` — the value the tail body at
0x081cb310 computes. The candidate produces
`cand r0=0x0000007A`, so the pair FAILs. The tail-blind
runner reported PASS for the same pair because it
abstracted the tail arrival in both legs and never executed
the body that sets r0. The mirror was right; the stock
runner was wrong. With the tail-exec runner (§1), both
sides execute the tail and the parity line passes (§3).

## 1. SOURCE — single file, byte-verified

- Copied `oc-wt/decomp/tools/ae2run/src/runner.rs` (branch
  oc-fix, commits `264e47f35` + `9649c1f5a`) over
  pq-wt's `decomp/tools/ae2run/src/runner.rs`.
- Post-copy md5: `13cbcc3729ba0e9f6fb90a6577e1c3d2` —
  matches the oc-wt source exactly. Before:
  `be526bd56f06e9e660fd78d97ca07195` (main, tail-blind).
- `git diff --stat`: ONLY `decomp/tools/ae2run/src/runner.rs`
  changed in src/ (+102/−6). All other ae2run/src files
  byte-identical between oc-wt and pq-wt (coordinator-verified).
- Committed as its own commit on pq-revert: `40fef8651`,
  provenance in the message.
- Unit tests (v2 target config: cc-v2/cxx-v2 wrappers,
  `CARGO_TARGET_X86_64_UNKNOWN_LINUX_GNU_RUSTFLAGS="-C target-cpu=x86-64-v2"`,
  `cargo test --release`): **4 passed** (1 suite, 0.00 s) —
  the runner's arrival-decode tests.

## 2. BUILD — PASS

Command: `cd decomp/tools/ae2run && ./build.sh --v2`
(x86-64-v2 stamp only; exit 0 on the clean run — a first
attempt's stamp step raced a second invocation's
`cargo clean` and failed on the missing binary; the binary
below is from the single clean re-run).

- Path: `/home/hatch/workspace/airreps/pq-wt/decomp/tools/ae2run/target-v2/release/ae2run`
- Size: `2372584` bytes
- md5: `32ef6f1f67b95a773cbee8759916a6a1`
- sha256: `28ca1ff160290cf098bddf1c53017f4d809531521dccfc08ba7f9715e1b1797c`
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
 "md5": "32ef6f1f67b95a773cbee8759916a6a1",
 "hostsig": "ce3fd0536697590d",
 "built_at": "2027-01-01T13:37:05+0000"
}
```

Cross-check: this md5 is exactly the OC daemon's md5
(`32ef6f1f…`) quoted throughout RESULTS-OS.md — the pq-wt
build of the oc-fix source is byte-identical to the daemon
OC built and OS differentially verified (8/8 admission-sample
agreement, proof (i)).

## 3. ADMISSION (fresh gv_admit, repaired mirror) — ADMITTED

Setup, exactly as W1: pq-wt's `decomp/cwork/fp-band1` + `fv`
provisioned by copying from
`~/workspace/airreps/os-wt/decomp/cwork/` (53 → 102 files,
no-clobber); copies removed after the run; restored file
list diffs clean against the pre-copy list
(`decomp/cwork/pq/precopied-corpora-list-w3.txt`).

Command:

```
PYTHONPATH=/home/hatch/.local/lib/python3.12/site-packages python3 decomp/tools/gl/gv_admit.py /home/hatch/workspace/airreps/pq-wt/decomp/tools/ae2run/target-v2/release/ae2run
```

Full verdict output, verbatim (log
`decomp/cwork/pq/gv_admit-w3.log`):

```
parity 0x0828e88e ok
parity 0x082ba8f8 ok
parity 0x081cb500 ok
parity 0x081cba16 ok
parity 0x081cb512 ok
parity 0x081cbca4 ok
parity 0x081cb26c ok
parity 0x081cb2d4 ok
fail probe ok: 36 comparisons, 0 mismatches
gv_admit: ADMITTED /home/hatch/workspace/airreps/pq-wt/decomp/tools/ae2run/target-v2/release/ae2run
```

Exact tallies:

- Parity: **8/8 records ok** — including `0x081cb500 ok`,
  the record that rejected the tail-blind build in W1.
- Fail probe: **36 comparisons, 0 mismatches**.
- Exit code: `0`.

## 4. CONTROL — PASS

Explicit-binary route (`AE2RUN_BIN` = the new v2 binary,
the harness's own env route in `ae2run_client.py`):

```
AE2RUN_BIN=/home/hatch/workspace/airreps/pq-wt/decomp/tools/ae2run/target-v2/release/ae2run PYTHONPATH=/home/hatch/.local/lib/python3.12/site-packages python3 decomp/cwork/tools/fn_diff_test.py 0x0834615c --corpora a
```

Verdict, verbatim (log `decomp/cwork/pq/control-w3.log`):

```
0x0834615c IDENTICAL [a:35]
```

Exit code: `0`. Matches OS's control leg
(`IDENTICAL [a:35]`, RESULTS-OS.md Phase 2 (b)).

## 5. SHADOW — PASS, 94/94 ALL EQUAL

Method: OS's shadow method/tooling (RESULTS-OS.md Phase 2
(d)) — P3A's `real-stream.jsonl` (init + 94 jobs: default
22, cover 22, pair 22, pair_batch 22, probe 6; 22 records)
driven fresh-daemon-per-job (`drive2.py`, 4 retries) under
BOTH binaries, compared with P3A `compare.py`. Unlike OS's
run, the two sides here are the candidate itself vs the
outgoing production binary (per this task's brief):

- Side A (candidate): pq-wt `target-v2/release/ae2run`,
  md5 `32ef6f1f67b95a773cbee8759916a6a1`.
- Side B (outgoing): oz-wt `target-blood/release/ae2run`,
  md5 `3244bc5e4d067de62ddc5fd1552c4347` — re-verified
  immediately before use.
- `llvm-nm` shim (os-wt E2/bin) on PATH for both sides, as
  in OS's run; no elapsed_ms-class exception was needed.

Replies: `decomp/cwork/pq/shadow-rust-w3.jsonl` (94),
`decomp/cwork/pq/shadow-blood-w3.jsonl` (94). Both drives
exit 0. Compare output tail, verbatim:

```
rust replies: 94, blood replies: 94
RESULT: ALL EQUAL
```

Compare exit code: `0`. **94/94 jobs identical, every job
raw-identical** (compare.py's per-job lines all read
`EQUAL (raw-identical)`), including all 5 jobs for
0x081cb500 (default/cover/pair/pair_batch/probe). Zero
divergences.

## 6. Resolver state (before, unchanged by this worker)

From W1-REVERT-PROOFS.md §2, re-stated: this worker did NOT
edit `ae2run_host.py` / `ae2run_client.py` (the coordinator
lands the flip).

| Item | State |
|---|---|
| `ae2run_host.flavour()` default | `os.environ.get("AE2RUN_DAEMON", "blood")` → `"blood"` |
| `ae2run_client._CANONICAL_BIN` | `DECOMP / "tools" / "ae2run" / "target-blood" / "release" / "ae2run"` |
| Outgoing production binary | oz-wt `target-blood/release/ae2run`, md5 `3244bc5e4d067de62ddc5fd1552c4347`, sha256 `b1540270ab5ca28ea19ad962c0e3012c55519f81d8e6928a57c764b4773e95b6`, 1,996,480 B (md5 re-verified before shadow use) |

## 7. Bottom line for consumers (Task PR)

- The tail-exec Rust daemon `32ef6f1f67b95a773cbee8759916a6a1`
  (sha256 `28ca1ff160290cf098bddf1c53017f4d809531521dccfc08ba7f9715e1b1797c`)
  is ADMITTED under the repaired mirror: parity 8/8
  (0x081cb500 included), fail probe 36/0, exit 0.
- The 0x081cb500 divergence is resolved on the merits:
  main's stock runner was wrong (tail abstraction), the
  mirror/stock execution was right (§0). The candidate fix
  is the oc-fix runner, byte-identical build to OC's
  verified daemon.
- Control: `IDENTICAL [a:35]`. Shadow vs the outgoing
  production daemon: 94/94, `RESULT: ALL EQUAL`, exit 0 (§5).
