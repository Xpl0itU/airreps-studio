# TASK OD — Blood phase 2: RESULTS

Maintainer's order (2026-12-30 17:28): "Build upon the blood work until
confident enough it will work (and then use it on real work), port ae2run
too and same benchmarks." Foundation: RESULTS-NZ.md (Blood v0.0.27 trial).
Shard reports in `od/` beside this file: RESULTS-OD-P1A (census), RESULTS-P1B
(kernels + stability), RESULTS-P1C (widen), RESULTS-P1F (fixes),
RESULTS-OD-P2A (ae2run probes), RESULTS-OD-P2B (ae2run port),
RESULTS-OD-P2C (ae2run root-cause + fix), RESULTS-OD-P3 / RESULTS-P3B /
RESULTS-OD-P3A (graduation + ae2run shadow). Scratch (sources, corpora,
logs): `~/workspace/airreps/nz-scratch/od/`. No production files were
changed by the porting work; nothing was flashed; no package was built.
Fail-closed throughout: no Blood result decided a gate alone — every
real-work use kept the incumbent tool as independent verifier.

## Blood version decision

NZ ran v0.0.27. OD moved to **Blood v0.0.28** (anomalyco/blood, released
2026-12-30; archive sha256 `6722f48e…3365b` verified against the release
SHA256SUMS.txt by three shards independently; installed durably at
`~/workspace/tools/blood-0.0.28`, 0.0.27 intact). Version churn 27→28:
**zero** — every NZ Blood source recompiles under 0.0.28 and the rebuilt
binaries are byte-identical (sha256) to NZ's 0.0.27 builds; all NZ
differential sets re-PASS. blood-anything still refuses >0.0.26, so all OD
ports are hand-written per NZ's method; PR #112 (plan ignores class
methods) remains the one filed PR — OD found no new blood-anything bugs
and filed none.

## Confidence gate and per-tool verdicts

Gate per tool: (a) full contract, byte-identical vs the originals;
(b) corpora ≥10× NZ's + adversarial edges, differential PASS, checker
never tuned; (c) soak ≥20 reps on the largest corpus, zero crash/drift,
peak RSS vs Rust reported; (d) NZ benchmark directions reproduced on a
second occasion.

| Tool | Verdict | Evidence |
|---|---|---|
| census (FULL contract) | **CONFIDENT — USED ON REAL WORK** | Full 16-aggregate contract over the real nested ledger, byte-identical vs Python AND Rust (real, 10× = 116,500 rec, empty/single/missing/bigstring/dupkey edges); translate mode 16,667 addresses byte-identical. Soak 20/20 zero drift; peak RSS ~62 MiB vs Rust ~370 MiB (10×). Shadow 9/9 on real ledgers; real job below. |
| fn_diff (case_outcome + tally) | **CONFIDENT — USED ON REAL WORK** (after one fix) | Scale 2,025,000 pairs identical; edge 8/8; soak 20/20 (RSS 544 MB vs Rust 1,405 MB; Rust SIGKILLed 7/20 under box memory pressure, Blood never). P3 shadow convicted a one-byte defect (missing trailing newline) → P1F fixed it → P3B re-shadow byte-identical 105/105 and the real job ran. |
| _section_size | **CONFIDENT — USED ON REAL WORK**, one named boundary | Scale 83.4 MB PASS; soak 20/20. P1b convicted two port bugs (tab-separated fields read as 0; non-hex size silently 0) → P1F fixed both (whitespace-normalised split; parse_hex crash-parity, rc 101). Named boundary, not fixed: a size field >u64 traps `integer_overflow` where Python returns a bignum — real objdump sizes are nowhere near it. Stability: the sectionsize-hit direction flipped to Rust (was a 1.1× near-tie for Blood in NZ); scan stays Rust-fastest. |
| harness pure parts | **GATE CLEARED after fix — NOT used on real work (scope, not confidence)** | Scale 40+40 MiB PASS; soak 20/20. P1b convicted a below-base clamp divergence (Python 0 bytes; Blood and Rust returned 16) → P1F fixed the Blood port to exact Python slice semantics (16/16 edges == Python). Its real inputs are firmware images, which are out of scope as Blood inputs — graduation stops there by the standing rule. NOTE: the Rust harness port still carries this bug; the Blood port is now strictly more correct on that edge. |
| MW kernels (gate_report validate/measure, ledger_row render, nv_merge) | **CONFIDENT — USED ON REAL WORK** | P1c differential PASS on real + edge inputs; P3 shadow doubled as scale/soak: 1,957 real gate records, 40 payloads, 2 nv_merge cases (incl. the guard-fail case), soak 20/20 each zero drift; real job below. |
| Widened kernels (P1c: fi2, nvdm checksum, diff_ranges, mp3 frames, crc8, fota mover hashes, bootregion parse family, rename tokenizer, ghidra crosscheck, text kernels) | **Trial-plus: differential PASS, not graduated in OD** | All 41 files of NZ's unattempted populations inventoried; every pure kernel found was ported and differential-PASSed vs Python. Not shadow/real-used in this task. Named unported-but-present pure kernels per file in RESULTS-P1C.md. |
| ae2run daemon | **PORTED; shadow-consistent after one fix — switch decision is the maintainer's** | See the ae2run section below. Shadow-only by the brief; it does NOT replace the production daemon on this evidence alone. |

Effect-bound update (P1c probes, verbatim in RESULTS-P1C.md): NZ's
"effect-bound" framing is partly stale on 0.0.28 — subprocess spawn, FS
write/mkdir/list, env access, clock, SHA-256, regex and xz (FORMAT_XZ)
all PROVEN working in Blood. Demonstrated absent: LZMA1 FORMAT_ALONE
(xz.Error), `std.crypto.AesCbc` (unbound name), first-party capstone /
unicorn packages (moot — the FFI route below).

## Updated benchmark table (NZ format)

Route-1 medians, seconds, interleaved ≥7 reps, output equality asserted
every rep, unless a route is named. Box load was high throughout (15–50);
route-2 / CPU-route figures are the reliable comparisons.

| workload | phase | Python | Rust | Blood |
|---|---|---|---|---|
| fn_diff | startup | 0.5913 | 0.0150 | 0.0297 |
| fn_diff | steady (202,500 pairs) | 7.5077 | 3.4924 | 0.7797 |
| census FULL | startup (empty ledger) | 0.2206 | 0.0191 | **0.0078** |
| census FULL | steady (real ledger, 11,650 rec) | 0.6474 | 0.2584 | **0.1892** |
| census FULL | steady (10×, 116,500 rec) | 13.8969 | 13.7175 | **2.8983** |
| sectionsize-hit | steady (8.34 MB) | 1.1047 | **0.1925** † | 0.2173 |
| sectionsize-scan | steady (8.34 MB) | 1.2769 | **0.395** (route 2) | 0.8949 |
| harness-diff | steady (4 MiB + 4 MiB) | 6.8912 | 5.494 (route 2) | **2.4101** |

† Direction flip vs NZ (NZ: Blood fastest by 1.1×, a near-tie; OD re-run:
Rust fastest on both routes). All other steady-state directions reproduced
(P1b stability leg): fn_diff Blood fastest (route-2 7.0× vs Python, NZ had
6.5×), census Blood fastest, sectionsize-scan Rust fastest, harness-diff
Blood fastest (route-2 ratios match NZ: 2.9× / 3.3×).

The census rows are NEW — the full contract replaces NZ's flagged
reduced-contract row (0.0318 s). Honest like-for-like: full-contract Blood
census is 0.1892 s on the real ledger — still fastest, by 3.4× vs Python
and 1.4× vs Rust (10× corpus: 4.8× / 4.7×) — not NZ's 41×. The only ≥10×
cell in the new census rows is startup vs Python (28× route 1, 7.3×
route 2; a spawn-only phase on a 2-byte input — nothing to skip; audited
in RESULTS-OD-P1A.md). No steady-state cell is ≥10×, so no skipped-work
audit was triggered there. P1b scale spot-check at 2,025,000 fn_diff
pairs (one rep under load): Blood 5.30 s vs Rust 14.48 vs Python 22.92.

### ae2run benchmarks (NZ method; CPU time is the load-independent route)

NZ job = 94,814,272 guest instructions per pass; the full NZ workload
pass is 474,071,360 guest instructions.

| build | spawn | wall | CPU | insns/s (CPU) |
|---|---|---|---|---|
| Rust (x86-64-v2) — P2b occasion | 13 ms | 8.53 s | 2.87 s | 33.0M |
| Blood — P2b occasion | 3 ms | 29.22 s | 4.25 s | 22.3M |
| Rust (x86-64-v2) — P2c occasion | — | — | 2.07 s | 45.8M |
| Blood (fixed) — P2c occasion | — | — | 2.87 s | 33.0M |

CPU ratio Blood-vs-Rust: 1.48× (P2b) / 1.39× (P2c) — Blood slower, by a
declared mechanism (serial case execution vs Rust's thread parallelism,
fresh Unicorn instances vs pooling, per-instruction Blood hook cost).
Mixed batch (P2b): Rust 4.60 s CPU vs Blood 17.00 s CPU (3.7×). No ≥10×
CPU cell; no ≥50× anywhere; no skipped-work audit triggered. Absolute
figures moved between occasions with host state; the ratio is the stable
figure. Memory runs the other way: in the P3A shadow the Blood daemon
peaked at ~55 MB RSS against the Rust daemon's ~800–900 MB, and Blood
never died while Rust was OOM-killed repeatedly under box contention
(host memory pressure, recovered per-job — not a verdict difference).

## ae2run port record

Probes first (P2a, all on 0.0.28, verbatim in RESULTS-OD-P2A.md): ae2run
is a stdio JSON-lines daemon (kinds cover/pair/pair_batch/probe/default);
no sockets/mmap/channels. Every capability the port needs was PROVEN with
a minimal program, including the real-Unicorn gate probe — hooks firing
per instruction, re-entering FFI, MEM_INVALID demand-paging, mem_map_ptr
shared buffers, uc_ctl via fixed-arity declaration — plus
Shared<Mutex>/Shared<Atomic> threading, subprocess capture, dynamic JSON,
monotonic clock. One boundary, with proven workaround: passing
`std.ffi.Ptr.null()` as hook user_data traps `assertion_failed`; pointer
params typed `MutPtr<u8>` work.

Port (P2b): 2,424 lines main.blood + 991 lines probe.blood + shim.c;
binary 1,995,904 B, statically linked against the vendored libunicorn .a
set (ldd: libm/libc only; runs under `env -i` from any cwd). Layer
account: job protocol, counting/bookkeeping and the emulation core all
ported. Substitutions, all recorded with reasons: pooling / orig-cache /
thread parallelism (fresh instances, serial cases — observationally
identical per the Rust design notes), mem_map_ptr → uc_mem_read,
reg_write_batch → individual writes, the MEM_WRITE img-dirty hook and
ctl_remove_cache (pooled-path hygiene the Rust source itself marks
unused on the fresh path), CLI one-shot modes (daemon-only scope).
Differential: NZ synthetic workload 5/5 raw-identical; 37-job mixed
batch 37/37, final build's literal wire bytes identical. Only reply
differences anywhere: elapsed_ms values, and error-message text for
bad-json / spawn failures (Rust embeds the library/OS message; Blood
emits its own — prefix-compared, documented).

Two findings from the port itself:
1. **Blood Vec storage relocates across allocations** — raw pointers into
   Vec buffers are not stable (proven by a dedicated probe series in
   P2b). The run context lives in C memory (shim.c ctx_alloc/ctx_free).
   Standing rule for future Blood FFI work: C callbacks get C-owned
   memory, never pointers into Blood allocations. A related trap: a hook
   closure capturing a mutable Vec builds but crashes at runtime (SIGILL)
   — hook state goes via user_data.
2. **Host regression (programme-wide):** this host stopped exposing
   AVX512-VBMI mid-task; NZ's `-march=native` libunicorn contains
   `vpermt2b` and now SIGILLs (library bytes verified identical — the
   host changed, not the build). Recovery used the chain's own mechanism:
   reference daemons rebuilt via `build.sh --v2` (x86-64-v2). NZ's
   native-build absolute numbers are not reproducible on this host; the
   NZ method was applied to the v2 pair. Any production daemon use on
   this host should use the v2 build.

Shadow (P3A + P2C): no stored verbatim job streams exist, so jobs were
built by the production harness's own construction — 94 real jobs
(default 22, cover 22, pair 22, pair_batch 22, probe 6) over 22 records.
The first shadow pass CONVICTED the port: Blood fault-skipped 5 records'
pair jobs (UC_ERR_READ_UNMAPPED where Rust passes; 6 of the first 26
compared). P2C root-caused it to **one mistranslated Unicorn enum**:
`hook_invalid` dispatched on mem_type 5 / 3‖4, but Unicorn 2.1's
uc_mem_type starts at UC_MEM_READ = 16 — the values delivered are
19 / 20 / 21 — so every out-of-window access fell through to `return
false` instead of demand-mapping the page. Proven two ways: a
Python-Unicorn hook proof at the byte-exact fault address
(0xe518d0fa, mem_type=19), and a targeted flip of only those constants
flipping the verdict. P2b's synthetics missed it because no synthetic
job ever made an out-of-window access — the demand-paging path was never
exercised end-to-end until real formed traffic. Fix: one file
(src/ae2run-blood/main.blood, both hook_invalid branches, values
19‖20 / 21, comment recording the enum), canonical binary now md5
`49a1eb8e…`. Re-verification on the fixed build: NZ workload 5/5
raw-identical, mixed batch 37/37, and the completed shadow **94/94 jobs
identical, 0 divergent**. The Blood daemon is now consistent with the
production daemon on real gate traffic — as shadow evidence. The switch
decision belongs to the maintainer; this task does not take it.

## Real-work adoption record

Every job below: Blood output produced the deliverable; the Python
incumbent independently re-ran the same job as verifier.

| Tool | Real job | Verification |
|---|---|---|
| census (full) | Live census/ledger accounting of the current programme state from the live fork ledger (11,650 records; accounting in RESULTS-OD-P3.md) | Python byte-for-byte identical (sha256 e0e0b067…). Shadow first: 6 real ledgers byte-identical + 3 crash-parity cases. |
| MW ledger_row | Adjudication payload rendering for the nx-wt live-ledger gate record set (863 valid records) | Python parsed-equal (rows + payload). Shadow: 1,957 records / 40 payloads / nv_merge 2 cases, soak 20/20 each. |
| fn_diff | Pre-screen accounting over the real NV cross-validation batch (104 cases) | Python byte-for-byte (2,059 B, sha fd465df9…); also parsed-equal vs the original fn_diff_test.py kernels. Re-shadow after the newline fix: 105/105 byte-identical vs Python AND Rust. |
| _section_size | Section-size accounting for the 865-stock build object set (49 objects, 3,515 cases; .text* total 613,566 B) | Original build_segment._section_size verified every case: 0 mismatches. Shadow: 493 real objdump files, 6,721 cases, Blood == Python == Rust on all. |
| ae2run | Shadow only, by the brief: 94 real gate jobs in parallel with the production daemon | 94/94 identical after the P2C fix (see above). NOT used to decide any job. |

## Closing assessment

The maintainer's NZ question — is Blood credible for this tooling — now
has a graduated answer instead of a trial answer. For the pure-kernel
CLI class (census, fn_diff, section parsing, the gate/ledger kernels),
Blood 0.0.28 is proven at full contract, at 10× scale, under soak, and
has done real, incumbent-verified work in this programme; it is
typically the fastest of the three implementations and by far the
lightest (census RSS ~6× under Rust; fn_diff ~2.6× under). The ae2run
port is real and, after the shadow caught and P2C fixed a one-enum
mistranslation, consistent with the production daemon on all 94 real
gate jobs — at ~1.4× the CPU cost on the NZ job (3.7× on the mixed
batch) and a fraction of the memory. What OD did not prove: Blood under
a future breaking release (0.0.28 broke nothing of NZ's, but the cadence
that NZ recorded — nine releases in eight days — has not slowed), the
porter tools (still refusing the current compiler), and any Blood
result as a sole gate input (fail-closed was never relaxed). The
recorded defects OD leaves behind for others: the Rust harness port's
below-base clamp bug (Blood fixed, Rust not — flagged, out of OD's
scope), and this host's AVX512-VBMI loss (use v2 daemon builds here).
