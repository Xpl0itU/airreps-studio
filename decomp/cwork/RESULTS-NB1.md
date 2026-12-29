# RESULTS-NB1 — Task NB-A (Programme NB Stage 1): the two boot-entered no-comparable records

Date: 2026-12-29. Worktree `nb-a-wt`, branch `nb-a` (from
origin/main b356a617d). Payload: `decomp/cwork/adjudication-nb1.json`
(no ledger edits; the coordinator integrates).

Targets — the only two no-comparable-cases records in the census
that the CM4 boot trace enters
(`decomp/cwork/trace-prof-cm4-ranking.json`):

| record | size | ledger reason | boot-trace span insns |
|---|---|---|---|
| 0x081e672c | 290 B | no-comparable-cases (formed chain), RESULTS-GJ | 457,602 |
| 0x081e7e66 | 662 B | no-comparable-cases (formed chain), RESULTS-GT | 29,058 |

Outcome: **0x081e672c PROMOTE C-semantic** (9 comparable, 0
failures, coverage 23/23); **0x081e7e66 STAY asm, improved** —
first harvested corpus preserved, and the no-comparable ceiling
is now proven (fragment exited permanently through a
containing-function continuation) instead of the GT seeder-shape
ceiling.

## 1. Method

1. Candidates were already present in the provisioned corpora
   (copied from the main tree per the MS-E/MS-G precedent, never
   via gv_admit): `cwork/fp-band1/sim/fn_081e672c__081e672c.c`
   and `fn_081e7e66__081e7e66.c`, both gen_band sim backend,
   gcc13@-Os (cand_len 436 / 814). No regeneration was needed.
2. Harvest (`emulator/nb_soc_harvest.ts`, the LZ corpus-(c)
   route): a plain `Ab1571Machine` boot never enters either
   record (0 snapshots — `nb1/harvest-boot.json`), so harvesting
   used the genuine-SoC trajectory of `trace-prof`
   (`cm4-boot-hist.ts` configuration: boot region, NVDM evidence
   areas, security registers with 0x1A3 = 0). Phase 1 counts
   entry hits inside `runCycles` (LX section 1 pattern); phase 2
   replays deterministically and accepts a snapshot only when
   the register file exactly equals the phase-1 hit's. Memory
   windows: stack (1280 B), argument pointees, stack-slot
   dereferences, a followed global cell (0x14230370, the table
   pointer 0x081e672c dereferences), and a 2-round pointer
   closure over captured windows restricted to data-RAM ranges.
   The closure matters: without it the walk count at
   `[fp+0x18]` (fp = the per-index struct reached through the
   followed cell) is outside every window and the pair model
   demand-fills it pseudo-randomly, so the original never
   finishes the walk. With it, count reads 600 and the entry
   array is fully captured (137 of 600 entries are 0xfc-typed
   in snapshot 0).
   LX section 1 caveat checked: both functions execute from
   FLASH on this trajectory (entry PCs are the flash VMAs; no
   RAM-copy channel is involved for these two records).
3. Adjudication (`decomp/cwork/tools/nb1_run.py`): formed leg
   via `gi_formed.adjudicate_sized` (the standing driver);
   trace leg via `ft_formed.run_case` / `fn_diff_test.run_pair`
   on the harvested snapshots — registers verbatim, memory from
   the captured windows as pokes, the stack window additionally
   re-based onto the pair model's entry SP (the model
   relativises the frame). Cap 40000 with the chain's own
   cap-300000 retry. Coverage via `verify_band._run_cov` against
   gen_band's block map, the same accounting as
   `adjudicate_sized`. `fn_diff_test.py`'s CLI cannot run these
   records (it requires a Rust port; C-source resolution does
   not find the fp-band1 sim candidates), so the FA section 4
   hand-case route through the same daemon pair runner was
   used, as the brief prescribes.
4. Two modelled-callee variants (Task DZ/GW M1 call models,
   applied identically to both sides) reach the two blocks the
   boot trajectory never takes for 0x081e672c: the allocation
   at 0x081e6234 never fails there (model: return 0), and the
   string compare at 0x081cb170 never returns "equal" there
   (model: return 0). They are environment inputs, declared in
   the payload per record.

## 2. Daemon

Built in-worktree via `decomp/tools/ae2run/build.sh`. The
native build (md5 28db555cf5830b5206031c602b34e7a5) requires
AVX-512 host flags and initially cross-validated exactly
(`fn_diff_test.py 0x0834615c --corpora a` → IDENTICAL [a:35],
matching RESULTS-LZ section 3.1). Mid-run the host CPU mask
changed (avx512f gone from /proc/cpuinfo) and the native
binary began dying with SIGILL on pair jobs — proven by
feeding dumped jobs (a 0x081e672c trace job and the known-good
0x0834615c job) directly to the binary: the init reply
succeeds, the job kills it (exit 132). All "daemon died
mid-job" errors in that window are this, not job defects; one
intermediate report from that window was discarded as invalid.
Rebuilt with `./build.sh --v2` →
`decomp/tools/ae2run/target-v2/release/ae2run`, md5
**51ad2e046334ba7131a94dbae42a9a86** (requires only
pni/ssse3/sse4_1/sse4_2/popcnt). All NB1 gate numbers below
are from the v2 daemon with `AE2RUN_HOST_OFF=1`, after
re-validation:

```
$ fn_diff_test.py 0x0834615c --corpora a        (v2 daemon)
0x0834615c IDENTICAL [a:35]
```

— exactly the RESULTS-LZ section 3.1 figure. The iv4-wt
daemon binary was never pinned (SIGILL on this host).

## 3. Harvest results

```
phase1: stop=budget cycles=65043092 insns=30744584
        0x81e672c:hits=84,span=457602
        0x81e7e66:hits=454,span=29058
phase2: 0x81e672c captured cycle=34280006 windows=64
        0x81e672c captured cycle=34293037 windows=64
        0x81e672c captured cycle=34304068 windows=64
        0x81e7e66 captured cycle=26518880 windows=59
        0x81e7e66 captured cycle=26520889 windows=57
        0x81e7e66 captured cycle=26523041 windows=57
done: 0x81e672c:3 0x81e7e66:3
```

Phase-1 hits and span instructions reproduce the boot-trace
ranking **exactly** for both records (84 / 457,602 and
454 / 29,058). 3 verified snapshots per record, 0 dropped
unverified. Corpus artefact: `decomp/cwork/nb1/harvest-soc3.json`
(1.4 MB). Both functions execute from flash; snapshot 0 of
0x081e672c has r0=0, r1=0x830ea10, sp=0x402fe28,
lr=0x81e6a0b; the walk's real parameters resolve inside the
captured windows (table 0x1420b678, fp 0x14206eb4, count 600,
array 0x1420b780).

Real-trajectory return measurement (`emulator/nb_real_return.ts`,
continuing the genuine emulator from the harvested entry):
0x081e672c returns after **7,590 instructions** (r0 = -1, walk
exhausted); 0x081e7e66 reaches its caller's return after
**109 instructions** — see section 5 for where those 109 go.

## 4. 0x081e672c — PROMOTE C-semantic

Formed leg re-derived on the v2 daemon: comparable 0, coverage
0/23 — the GJ row reproduces exactly; the formed ceiling
stands (the seeder cannot form a 600-entry typed table).

Final combined run (`nb1/nb1-final.log`):

```
0x081e672c formed: comparable=0 blocks=0/23 | trace: comparable=9
    fail=0 nonret=0 skip=0 blocks=23/23
    c-trace-0-cycle34280006 pass
    c-trace-1-cycle34293037 pass
    c-trace-2-cycle34304068 pass
    c-trace-0-alloc-fail pass
    c-trace-1-alloc-fail pass
    c-trace-2-alloc-fail pass
    c-trace-0-strcmp-eq pass
    c-trace-1-strcmp-eq pass
    c-trace-2-strcmp-eq pass
```

Gate check against the standing promotion bar: comparable
9 ≥ baseline 0; reachable-block coverage 23/23 (full — the
alloc-fail model covers block 0x081e6782, the strcmp-eq model
on snapshot 1 covers 0x081e681a, the block whose first
string-compare must return "equal"); failures 0; tier asm →
C-semantic. Candidate staged at
`decomp/src/app/081e/app_fn_081e672c.c` (body identical to the
source of record `cwork/fp-band1/sim/fn_081e672c__081e672c.c`
from `#include` on, with the staged proof header, per the
tree's promotion convention).

## 5. 0x081e7e66 — STAY asm (improved, ceiling proven)

Formed leg re-derived: comparable 0, coverage 0/21 (GT row
reproduces). Trace leg:

```
0x081e7e66 formed: comparable=0 blocks=0/21 | trace: comparable=0
    fail=0 nonret=0 skip=3 blocks=0/21
    c-trace-0-cycle26518880 skip (cap40000 and cap300000:
        did not return)
    c-trace-1-cycle26520889 skip (same)
    c-trace-2-cycle26523041 skip (same)
```

The ceiling, measured rather than inferred. Continuing the
real emulator from snapshot 0's entry
(`emulator/nb_real_trace.ts`, PC transitions), the execution
runs the entry block, calls 0x81e85e0 at 0x81e7ea2 — and never
comes back to the span: the path continues
0x81e85e0 → 0x81e9310 → 0x81e6378 → 0x81e931a → 0x81e5fbc →
0x81cf478 → 0x830a2e0 → the caller's RAM code at 0x14200c3c →
return to the caller at 0x14200c68, 109 instructions total.
0x81e85e0's chain is the containing function's own
continuation (GT triage already flagged this record: ghidra
"inside", fragment_suspect: true), not an environment callee
with a return contract. The span's other internal target,
0x81e6658 (called at 0x81e7f7c), is likewise a fragment of
the same containing function — its body branches into
0x81e6528 / 0x81e67ac / 0x81e673e and calls through a
frame-held function pointer; it has no return-value contract
a call model could honestly state.

Consequence for the pair model: its callee abstraction
(resume at LR with a seeded return) sends the original into
blocks the real flow never reaches from this entry, where it
spins in the fragment's retry loop (0x081e7ec2 ↔ 0x081e7f82)
waiting for the abstracted 0x81e6658 to return the stored
checksum halfword at [sp+0x2e] — all 3 harvested cases hit
the 300,000-instruction cap. No comparable case can be
formed at this record's span boundary; adjudicating it
requires the containing function as the unit, which is
outside the NB1 record scope. The deliverable is the
improved STAY payload row plus the preserved harvested
corpus (`nb1/harvest-soc3.json`) for that future unit-level
attempt. This supersedes the GT ceiling ("input structure
outside the seeder's derived shapes") for this record: the
formed ceiling still holds, but the binding constraint is
now proven to be the fragment boundary, not the corpus.

## 6. Artefacts

- `decomp/cwork/adjudication-nb1.json` — payload (2 rows).
- `decomp/cwork/nb1/harvest-soc3.json` — harvested corpus
  (3 + 3 verified snapshots, full memory windows).
- `decomp/cwork/nb1/nb1-final.json` / `nb1-final.log` — final
  combined gate run (formed + trace, both records).
- `decomp/cwork/nb1/xval-v2.log` — daemon cross-validation.
- `decomp/cwork/nb1/harvest-soc*.log`, `harvest-boot.json` —
  harvest trail (plain-boot 0-hit evidence included).
- `emulator/nb_soc_harvest.ts`, `emulator/nb_harvest.ts`,
  `emulator/nb_real_return.ts`, `emulator/nb_real_trace.ts`,
  `decomp/cwork/tools/nb1_run.py` — the NB1 drivers.
- `decomp/src/app/081e/app_fn_081e672c.c` — staged promotion.

Per-record config (both records): formed config
{frame_relativize: true, entry_apsr: 0, joint_steering: true,
fw_build_fixes: true, gi_ext: true, joint_max_depth: 12,
joint_budget: 48} via `gi_formed.adjudicate_sized`; trace
config as in section 1 (daemon target-v2 md5
51ad2e046334ba7131a94dbae42a9a86, candidate gcc13@-Os, caps
40000/300000, stack re-base, 2-round deref closure); call
models for 0x081e672c as declared in section 1.4 and in the
payload.
