# RESULTS-NBS2 — Task NB-S2 (Programme NB Stage 2): Rust port of 0x081e672c

Date: 2026-12-29. Worktree `nb-s2-wt`, branch `nb-s2` (from
origin/main). Payload: `decomp/cwork/adjudication-nbs2.json`
(no ledger edits; the coordinator integrates).

Outcome: **PORTED** — the Rust port at
`decomp/src/rust/fn_081e672c.rs` (480 B candidate text vs
the C candidate's 436 B and the stock span's 290 B)
reproduces NB1's C verdict shape exactly on the
harvested-state differential: **9 comparable, 0 failures,
coverage 23/23**. The formed chain yields 0 comparable,
as expected (the GJ ceiling); the proof rests on the
harvested-state route, exactly as NB1's C proof did.

## 1. The port

Written to idiom standard v2 from the NB1 C-semantic
keep (`src/app/081e/app_fn_081e672c.c`, verified
byte-identical from `#include` on to NB1's source of
record `cwork/fp-band1/sim/fn_081e672c__081e672c.c`):
`MaybeUninit` 2048-byte frame, first 1024 bytes zeroed
by an explicit volatile loop in one scoped block (the
C zeroes exactly those bytes — no more, no less); all
access through the shared JD volatile helpers; each
FFI call in its own scoped block; control flow in safe
code. No chain-refused idiom (no copy_from_slice, no
fill, no dynamic slice indexing, no unwrap, no
zero-init array literal, no get_unchecked). The final
free call's trailing arguments are tracked in
arg1/arg2/arg3 at exactly the points the C rewrites
its argument registers, so every callee sees the same
arguments the C candidate presents.

## 2. Daemon

Built in-worktree via `decomp/tools/ae2run/build.sh
--v2` → md5 **51ad2e046334ba7131a94dbae42a9a86**
(byte-identical to NB1's v2 build), pinned at the
non-canonical scratch path `decomp/cwork/nb2/ae2run-v2`
(`AE2RUN_BIN`, `AE2RUN_HOST_OFF=1`). The host currently
has no avx512f in /proc/cpuinfo, hence the v2 build; no
SIGILL occurred during this run. The iv4-wt binary was
never pinned. Cross-validation before gating:

```
$ fn_diff_test.py 0x0834615c --corpora a        (v2 daemon)
0x0834615c IDENTICAL [a:35]
```

— exactly the RESULTS-LZ section 3.1 figure.

## 3. Gate — harvested-state differential (nb2_run.py)

Same route as NB1: the 3 genuine-SoC boot snapshots in
`decomp/cwork/nb1/harvest-soc3.json` plus the 6
modelled-callee variants (alloc-fail: ext_081e6234
returns 0; strcmp-eq: ext_081cb170 returns 0), C and
Rust legs on the same case ids, coverage via the
chain's own `verify_band._run_cov`. Fresh output
(`decomp/cwork/nb2/nb2-final.log`), quoted as printed:

```
cand_len: C=436 RS=480
c-trace-0-cycle34280006 C:pass RS:pass o=7308/7308 c=16501 rs=12486
c-trace-1-cycle34293037 C:pass RS:pass o=7002/7002 c=16119 rs=12188
c-trace-2-cycle34304068 C:pass RS:pass o=7300/7300 c=16491 rs=12478
c-trace-0-alloc-fail C:pass RS:pass o=137/137 c=7388 rs=5310
c-trace-1-alloc-fail C:pass RS:pass o=137/137 c=7388 rs=5310
c-trace-2-alloc-fail C:pass RS:pass o=137/137 c=7388 rs=5310
c-trace-0-strcmp-eq C:pass RS:pass o=7312/7312 c=16506 rs=12490
c-trace-1-strcmp-eq C:pass RS:pass o=926/926 c=8386 rs=6119
c-trace-2-strcmp-eq C:pass RS:pass o=7300/7300 c=16491 rs=12478
0x081e672c trace: C comparable=9 fail=0 blocks=23/23 | RS comparable=9 fail=0 blocks=23/23 (5.1s)
```

Gate check against the keep rule: comparable 9 ≥
baseline 9 (the NB1 C verdict), failures 0, full block
coverage 23/23, tier C-semantic → Rust.

## 4. Formed leg (fw_opt_driver_rs.py)

```
{"address": "0x081e672c", "verdict": "no-comparable", "formed_verdict": "no-comparable", "byte_identical": false, "comparable": 0, "failures": 0, "fail_detail": null, "blocks_total": 23, "blocks_covered": 0, "cand_text_bytes": 480, "orig_bytes": 290, "secs": 65.8, "secs_adjudicate": 45.8}
```

0 comparable is the expected GJ ceiling (the formed
seeder cannot form the 600-entry typed table), not a
failure of the port.

## 5. Instruction counts (Stage 4 snapshot input)

Per-case executed instructions on the harvested
corpus, candidate side (the daemon's opt-in counting,
Task IU shape; the stock side counts are identical on
both legs per case, as printed above). Emulator
numbers.

| case | C | RS |
|---|---|---|
| c-trace-0-cycle34280006 | 16501 | 12486 |
| c-trace-1-cycle34293037 | 16119 | 12188 |
| c-trace-2-cycle34304068 | 16491 | 12478 |
| c-trace-0-alloc-fail | 7388 | 5310 |
| c-trace-1-alloc-fail | 7388 | 5310 |
| c-trace-2-alloc-fail | 7388 | 5310 |
| c-trace-0-strcmp-eq | 16506 | 12490 |
| c-trace-1-strcmp-eq | 8386 | 6119 |
| c-trace-2-strcmp-eq | 16491 | 12478 |
| **total** | **112658** | **84169** |

RS/C total ratio 0.7471.

## 6. Artefacts

- `decomp/src/rust/fn_081e672c.rs` — the port.
- `decomp/cwork/adjudication-nbs2.json` — payload.
- `decomp/cwork/tools/nb2_run.py` — the gate driver
  (nb1_run's route, both candidate legs, counting).
- `decomp/cwork/nb2/nb2-final.json` / `nb2-final.log` —
  the gate run.
- `decomp/cwork/nb2/formed-rs.json` — the formed leg.
- `decomp/cwork/nb2/xval-0834615c.json` — daemon
  cross-validation run.
- `decomp/cwork/nb2/daemon-build.log` — daemon build
  (the pinned binary itself is scratch, not committed).
