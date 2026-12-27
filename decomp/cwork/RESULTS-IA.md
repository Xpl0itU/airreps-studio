# RESULTS-IA — xtensa-rs: Rust port of the Xtensa DSP0 core (phase-4 tooling item 1)

Port of `emulator/xtensa.ts` (2,316 lines) + `emulator/xtensaAssumptions.ts`
to Rust, per Task HZ's ranked plan (item 1). The TS core remains the
semantics of record; the port was differentially proven against it and is
wired as the audio-loop harness's optional backend behind an ae2run-style
admission gate. Interpreter only — no block cache/JIT (HZ: only on profile
evidence; the measured profile does not demand one, see §3).

Crate: `decomp/tools/xtensa-rs/` (std-only, zero external dependencies).
Layout: `src/xtensa.rs` (memory model + decoder + interpreter + cycle
model), `src/assumptions.rs` (A1–A6, same labels, default-off),
`src/drives.rs` (the drive.ts recipe, parameterised by assumption set),
`src/digest.rs` (full-state digest), `src/main.rs` (CLI: `drives`,
`decode`, `bench-boot`, plus parity debug modes), `parity/` (TS gate
scripts), `build.sh`, `xtensa_rs_host.py` (resolver + admission),
`admission-pinned.json` (the TS-pinned admission record).

## §1 Parity gate — PASS

### Drives differential (bit-exact)
Recipe: `parity/parity-drives.ts` first asserts its parameterised copy of
the drive.ts recipe reproduces the real `runFirmwareDrives()` field-for-
field (it does), then emits records for three assumption specs; the Rust
binary runs the same recipe (`parity/compare.py` diffs):

| spec | fields compared | result |
|---|---|---|
| defaults (A1–A6 on) | 57 | 57/57 equal |
| off (no assumptions) | 57 | 57/57 equal |
| variant densR8=zext16, densR9=sext16 | 57 | 57/57 equal |

Every field includes all six drive outcomes (status, returnValue,
instructions, cycles, fault pc/addr/mnemonic, streamInit
workBufferGuard), the assumption execution counts (4/3/1/0/1/2/10 under
defaults — matching `baseline-stock.json`), and **both full-state
digests**. The digest (definition in `src/digest.rs`, mirrored in the TS
script) is FNV-1a-64 over a canonical stream of: all register files
(ar/fr/br/sr/ur), pc/cycles/instructions, loop/window/TLB scalars, the
complete call log (9,327 records after boot alone; 14,267 on core A,
9,457 on core B), TLB-write and external-register logs, the MMIO log and
first-touch table, the three MMIO stores, and **every allocated memory
page byte-for-byte** (2,897 pages per core). A digest match is therefore
a whole-machine-state equality proof for each drive path, not a sample.

All pinned baseline values reproduce exactly (boot 541,424 insns fault
at 0xFFFFFFF1; anc_init 4,020 to the `ill` fault; stream_init returns 1
at 278,932; PEQ 577; ANC gain 784; process entry stops at 232 insns,
fault address 1 — the A5 wall, unchanged).

### Decoder differential (100%)
Linear sweep over the segment's XIP view, both cores decoding every
instruction and printing (addr, size, raw, name, r/s/t, imm, target,
literalAddress, sr): **259,082 instructions, byte-identical output TS vs
Rust, with assumptions OFF and with defaults ON.** (HZ cites 85,107 for
the TS-vs-Ghidra stream; this sweep is larger because it covers the
whole XIP view linearly rather than the Ghidra function set.)

### Divergences found and fixed — both in the port, never the reference
1. **MAC operand family for op2=2.** First sweep run: 364 lines differed
   — TS `famByOp2` maps op2 2→3 (`dd`), the port had 2→2 (`da`). Fixed
   in `mac_family`; sweep and drives both green after.
2. **Call-record returnValue.** The TS core creates non-stubbed call
   records with `returnValue: null` and never back-fills them; an early
   digest-encoder draft on the TS side treated `null` as a present 0.
   The encoder was corrected (null = absent); the Rust side already
   matched the TS semantics. Call logs verified identical as text
   (9,327/9,327 lines after boot).

## §2 What was NOT changed
No TS file was modified except the harness backend selection
(`dsp-emu/audio-loop/harness.ts`, additive, default path untouched) and
the new `dsp-emu/audio-loop/drive-rs.ts`. The TS core, drive.ts and the
pinned baseline are byte-unchanged; the standing gate
`emulator/audioLoop.test.ts` passes 14/14 after the wiring.

## §3 Benchmarks (measured on this box, current load)
HZ's TS baselines (2.79 Minsn/s boot; 4.35 s full harness) did **not**
reproduce under today's load — the paired same-run figures are the
honest comparison:

| measurement | TS | Rust | ratio |
|---|---|---|---|
| boot path, 5 boots, 2,707,120 insns (boot() call timed) | 3.11 s → 0.87 Minsn/s | 0.45 s → 5.95 Minsn/s | **6.8×** |
| full harness run (wall, incl. node startup + resolver) | 12.0 s | 4.9 s | 2.4× |
| `drives` subprocess alone (both paths, all drives) | ≈16 s (in-process TS, from the parity run) | ≈1.2 s | ≈13× |

No extrapolated speedups; all numbers from the runs recorded above.
6.8× on the core with a plain interpreter clears the phase-4a need
(cost-axis iterations); no block cache was built (ponytail: the profile
does not demand it).

## §4 Wiring (fail-closed)
- `harness.ts runCandidate`: `XTENSA_RS=1` selects
  `runFirmwareDrivesRs` (drive-rs.ts); unset = TS core, unchanged.
- drive-rs.ts resolves the binary **only** through
  `xtensa_rs_host.py` (ae2run/GV conventions): build stamp
  (`<binary>.hostsig.json`, md5 + required ISA flags) checked before
  first spawn; resolution order native → v2 → on-host rebuild under
  flock; **admission gate** per (binary md5, host signature): the
  binary's `drives` record on the stock segment must equal
  `admission-pinned.json` (generated from the TS core) in full —
  outcomes, counts and both digests — and a one-byte-flipped segment
  must produce a different record (fail probe). Admissions cached in
  `admitted.json`.
- Any failure throws. There is no fallback to the TS core from the RS
  path; TS stays selectable explicitly by leaving XTENSA_RS unset.
- Verified end-to-end: RS harness record is **zero-delta** against both
  a same-day TS record and the pinned `baseline-stock.json`
  (0 nonzero leaves, both deltas).

### Refusal/recovery evidence (all exercised, not just coded)
- Tampered native binary (one byte appended → stamp md5 mismatch):
  resolver fell back to the v2 binary, admitted it fresh, returned it.
- Restored binary: resolver returned the native binary again (cached
  admission).
- Corrupted admission pin (boot.instructions +1, cache cleared):
  native, v2, and both on-host rebuilds all failed admission
  (`record differs from the TS pin in ['boot']`); resolver raised
  RuntimeError and exited 1 — loud refusal, no substitute run.
  Pin restored afterwards; resolver re-admitted and is healthy.

## §5 Gates checklist (Ship-It pattern)
- (a) Parity evidence from raw outputs: §1 (compare.py field diff,
  decode sweep diff, call-log text diff) — all reproduced in this run.
- (b) Counts re-derived: 171/171 fields; 259,082/259,082 sweep lines ×2
  specs; 9,327/9,327 call-log lines.
- (c) Sources build as a set: `cargo build --release` clean (warnings
  only: API-parity methods unused by the CLI); build.sh native + --v2
  both exercised.
- (d) Name scrub: 0 matches for the maintainer's personal name across
  all new files.
- (e) Wiring verified on the real harness: zero-delta records (§4) +
  `audioLoop.test.ts` 14/14.

## §6 State left
- Binaries built and admitted on this host: native
  (`target/release/xtensa-rs`) and v2 (`target-v2/release/xtensa-rs`),
  stamps written; `admitted.json` holds both admissions.
- Default backend remains the TS core; `XTENSA_RS=1` opts into Rust.
- Next per HZ's ranking: fw-opt (item 2) builds on this backend;
  trace-prof (item 4) is specified against it.
