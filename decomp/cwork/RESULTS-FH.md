# Task FH — refreshing the S865 tail: the 121 stale/partial records

Date: 2026-12-19. Tools: `verify_ej.py` / `verify_dz.py` /
`gen_band.py` in place (registries and generator shapes
added, §3–§4); no new runner. The ledger was not touched;
verdicts are in `adjudication-fh.json` (121 entries, EQ/ES
shape: the fresh run fields plus a composed `verdict`,
`source` on promotions). Population = RESULTS-FE §2.4
(class iii, 64 coverage-partial) + §2.5 (class iv, 57:
19 generator-support + 22 band-era FAIL + 12
micro/inconclusive + 4 model-limited). Work order per the
brief: the 22 FAILs, then the 35 never-adjudicated, then
the 64 coverage-partial by uncovered count ascending.

## 1. Headline

- **3 promotions** (full coverage + zero failures on the
  full chain): 0x082ddc10 (iv-b, 4/4), 0x08302f88 (iv-c,
  50/50), 0x082f2d80 (iv-a, 2/2).
- **S865 totals movement: 822 → 825 in C / 177 → 174 asm**
  (999 population; pending column was and remains empty).
- **6 artefact convictions**, all the Task DY
  frame-relativization class (§3).
- **19 CQ-era generator-support stays retired**: the
  generator learned the missing shapes (§4); 11 of the 19
  now generate and run the full chain (1 promotion, 10
  clean partial stays), 6 stop at the FP-arithmetic tier
  (named ceiling, §4.3), 2 stop at precisely named
  provenance/frame-switch limits.
- **0x08248a44 formed-table campaign ran**: coverage
  34/69 → 51/69, bespoke 7/7 zero failures (§5).
- No candidate defect was proven anywhere in the 121.
  The unconvicted signatures are named per record (§6)
  and carried in the adjudication verdicts.

## 2. Per-class outcomes

### (iv-b) The 22 band-era FAILs

- 1 promotion: 0x082ddc10 (4/4, std PASS 128, generic
  148+96 zero failures). The FAIL was simply stale.
- 3 convictions: 0x0821ac20, 0x082411a4, 0x08266c34 —
  frame relativization (§3). All three now run zero-
  failure at partial coverage (45/87, 6/67, 22/47).
- 3 in the win_00000000 class (§6): 0x0823be6c (20/20),
  0x0829aa14 (34/34), 0x082e2d50 (15/18) — full or near-
  full block coverage, one unconvicted memory signature.
- 2 candidate-non-return signatures: 0x082ecf3c (gen
  case 2), 0x082eddb8 (gen case 0) — no known artefact
  class matches; stays with the signature named.
- 1 two-signature stay: 0x082dbc14 (std case 12 r4;
  gen2 case 49 r9, orig 0x31BB36C2 vs cand 0x30000124).
- 2 std-INCONCLUSIVE stays (original completes on no
  seeded std input; generic corpora zero-failure):
  0x082e1c4c (20/21), 0x082f2278 (112/118).
- The remaining 10 flipped clean: fresh figures, zero
  failures, partial coverage — the FAILs were stale
  (0x081dd0dc, 0x081ddda8, 0x081fff24, 0x0826e2f8,
  0x082e752c, 0x082ee690, 0x082f0978, 0x082f3308,
  0x082f359c, 0x08301ef8 — exact figures per record in
  the adjudication file).

### (iv-a) The 19 generator-support stays — see §4

1 promotion (0x082f2d80), 10 clean partial stays with
fresh figures, 6 FP-tier stays, 2 named-limit stays
(0x082ff52c, 0x082022bc — the latter with a declared
size correction 914 → 928, §4.4).

### (iv-c) The 12 micro/inconclusive leftovers

- 1 promotion: 0x08302f88 (50/50) — the record whose
  band-era FAIL rested on a recorded "worker error"
  flips completely on the current chain.
- 2 unconvicted micro thunks: 0x08318dcc, 0x08334fea
  (§6) — 6-byte push/pop-mismatched tail thunks, 1/1
  blocks, std FAIL on the completing case.
- 9 INCONCLUSIVE-std stays: the original completes on
  no seeded input (0 comparable std cases); the verdict
  of record is unchanged in substance, now with fresh
  generic figures where the corpora run (0x08342928 at
  2/2 blocks is the extreme: full block coverage, no
  comparable std case exists).

### (iv-d) The 4 model-limited

- 0x0827a318: INCONCLUSIVE-by-hang — two independent
  900 s kills on the current chain (subprocess timeouts
  do not kill a hung verify_ej child; GNU
  `timeout -s KILL` was required). Ceiling unchanged:
  the realistic buffer/length state model.
- 0x0826e178 (9/12), 0x08279c4c (4/4 blocks, std
  INCONCLUSIVE, generic 74 compared zero failures),
  0x0827cd28 (14/14 blocks, std INCONCLUSIVE, generic
  146+71 zero failures): stays with fresh figures; the
  last two are full-block-coverage records whose only
  blocker is the std corpus's inapplicability.

### (iii) The 64 coverage-partial

- 2 convictions: 0x081f1460 (7/61) and 0x083011c0
  (60/348, std FAIL → PASS) — frame relativization (§3).
- 0x08248a44: the formed-table campaign (§5), 34/69 →
  51/69, plus the campaign's own relativization
  conviction.
- 1 hang: 0x08289b0c (two 900 s kills; same treatment
  as 0x0827a318).
- 1 std-FAIL singleton: 0x08213c24 (38/74, std case 5
  r5; generic corpora zero-failure) — no conviction
  claimed.
- 1 two-signature stay: 0x0829faa4 (47/55; std case 60
  candidate-non-return + generic case 97 scratch-window
  write divergence; chain stops at the gen failure).
- 5 std-INCONCLUSIVE stays with generic zero failures
  (0x08224b48 83/320 at 0 comparable std cases,
  0x082686a4 103/111, 0x082e1c4c-class figures in iv-b,
  0x0834fb00 10/103, and peers — per-record figures in
  the adjudication file).
- The remaining 53: clean partial stays with fresh
  figures and zero failures; every stale figure in the
  class is replaced. The class's collective uncovered
  sum fell accordingly (per-record deltas in the
  adjudication file; e.g. 0x0820cdbc holds 123/232,
  0x082ef4a4 133/326, 0x082e7a30 39/294).

## 3. Convictions — frame relativization ×6

Four records showed the Task DY signature on the fresh
sweep (returned r0 sp-derived; orig/cand differ by a
constant 0x428/0x418 frame delta; all other registers
and memory agree): 0x0821ac20, 0x082411a4, 0x08266c34,
0x081f1460. Declared in `vdz.RELATIVIZE` in a Task FH
section of `verify_ej.py`, with the evidence comment;
re-runs are mechanism-checked (the std compare records
the frame-delta classes) and all four run std PASS +
generic zero failures. Two more fell out of the work
itself: 0x083011c0 (std case 30: orig 0x20007F78 vs cand
0x20007B50 — delta exactly 0x428; std FAIL → PASS under
the declaration) and 0x08248a44 (§5). Every chased
"candidate divergence" in this tranche that resolved,
resolved into this class — the standing pattern holds:
no candidate currently stands accused.

## 4. Generator work (gen_band.py, in place)

### 4.1 VFP bit-pattern tier

The s-reg model is bit-pattern locals (uint32_t), so the
load/store/move/compare forms render exactly:
`vldr`/`vstr` (incl. literal-pool loads and d-reg pairs
as two s halves), `vldmia`/`vstmia`, `vmov` forms
(core↔s, s↔s, d-pair moves, FP immediates via IEEE bit
patterns), `vcmp.f32`/`vcmpe.f32` (FPSCR NZCV computed
on the integer ordering — sign-magnitude key with an
explicit NaN case; vcmpe's signalling-NaN trap is
unobservable in this model), `vmrs apsr_nzcv, fpscr` as
a no-op (the renderer's flags ARE the APSR image; no
APSR-writing insn intervenes between a vcmp and its
vmrs at any census site), `vneg.f32` as a sign-bit
flip. The s-reg declaration set was widened to every
s/d operand of any VFP insn (it was computed only from
vpush/vpop/vmov, so generated candidates would not have
compiled). A latent bug in the old declaration term
(`sb` misread as an s-reg) was fixed on the way.

### 4.2 Integer shapes

`ldmdb`/`stmdb` (decrement-before addressing, writeback
after the accesses), `udf` (a non-returning loop — the
original faults, so the case is uncomparable on both
sides, never a false pass), `smlawb`/`smlawt`,
`qadd`/`qsub`/`qdadd`/`qdsub` (saturating arithmetic,
clamped via int64), `uxtab` (rotation applied to the
raw register — `val()` would double-apply it), and
`[sp, rm, lsl #n]` stack addressing (static frame base,
dynamic index).

### 4.3 The FP-arithmetic tier (named ceiling)

Six records (0x082429cc vfma, 0x08243740 vmul,
0x08246a90 vcvt, 0x08260fd8 vadd, 0x082e6b84 vnmul,
0x08344e98 vcvt) generate up to their first FP
arithmetic insn and stop. The candidate build is
`-mfloat-abi=soft` (cprobe.py CPU_FLAGS): C float
arithmetic would compile to `__aeabi_*` libcalls, which
the runner abstracts — comparing the libcall model, not
the code. Correctly-rounded integer soft-FP (incl. FMA
single-rounding) was judged beyond a proportionate
in-tranche extension. The scoped follow-on is a
hard-float candidate build with float s-locals; it is
the only remaining generator ceiling in the 999.

### 4.4 Provenance tracking + the two named limits

`_sp_effect` now tracks sp-provenance (prov[r] = k
means r provably holds entry-sp + k): set by
`mov rd, sp` / `add|sub rd, sp, #imm`, propagated
through mov/add/sub on proven registers, adjusted by
ldm writeback, cleared by any other write, calls, pop
and ldm lists; merged at block joins by intersection
with reprocessing. `mov sp, rX` with prov[X] known
resolves statically; with prov unknown it raises
exactly as before, so no previously-generating record
changes (spot-verified: 0x08248a44, 0x0820cdbc,
0x082327bc regenerate identically). This resolves two
of 0x082ff52c's three mov-sp sites; the third restores
sp through s16 (FP-mediated) — ceiling: s-reg
provenance. For 0x082022bc, a declared size correction
(914 → 928: a tbb target sits at the old span end
0x0820264e and the next census record starts at
0x0820265c; `vdz.SPAN` override, the ES/EQ extent
class) plus provenance tracking carry generation to the
frame-switch block at 0x08202458, whose predecessors
disagree on the incoming delta and which overwrites sp
per-path — ceiling: per-path entry-delta reset.

## 5. The 0x08248a44 formed-table campaign

Per FE §1's caller evidence (four callers, all a0=0;
count ≤ 4 by construction; the getter returns the
constant 0x142347f1), formed HAND cases were added in
`verify_ej.py` (Task FH section): caller-true entry,
getter modelled to the true table address, counts
2/3/4 with flag-formed 8-byte records, the validator
modelled both ways, varied `ext_0824e060` returns and
flag bytes, and the callback table at 0x1423add8 formed
with slot 0 = the INDIRECT_CALL stub target | 1 and
slots 1–6 zero. (An early run faulted the ORIGINAL on
seeded garbage in the unformed callback slots — the
formed table is the fix.) Bespoke corpus: 7/7 compared,
zero failures. Coverage 34/69 → 51/69. The campaign
convicted the record's own relativization case (§3).
Remaining 18 blocks, named in the adjudication verdict:
the build loop's record-field arms, the
callback-returned-0 arm (the indirect stub's seeded
return never drew 0 in 7 cases), the r3 == −1 exit pair
(pointer-valued counter on every formed path — likely
unreachable, not proven), and the tail-section arms.

## 6. Unconvicted, named (not argued away)

- **win_00000000 class** (0x0823be6c, 0x0829aa14,
  0x082e2d50): memory writes differ in the low RAM
  window at base 0 while registers/SP agree. Probe
  evidence: the original writes formed halfwords where
  the candidate writes 0 (0x0829aa14 case 4), or both
  write differing values (0x0823be6c case 0). Candidate
  vs callee-window model — unconvicted, time-boxed.
- **Micro thunks** (0x08318dcc, 0x08334fea): pop loads
  pc from a non-lr slot; the std completing case
  diverges at a saved-register slot. Candidate slot
  arithmetic verified by listing; the completion
  semantics layer is unconvicted.
- **Single-case signatures**: 0x08213c24 (std case 5
  r5), 0x082dbc14 (std case 12 r4; gen2 case 49 r9),
  0x0829faa4 (std case 60 non-return; gen case 97
  scratch), 0x082ecf3c / 0x082eddb8 (candidate
  non-return). Each is one per-case trace conviction
  away from a verdict; none matches a known artefact
  class on inspection.
- **Hangs**: 0x0827a318, 0x08289b0c — no verdict value
  exists; the ceiling is the realistic-state model.

## 7. What remains convertible after FH

Of the 174 asm records in the 999: 4 justified stays by
design + 52 no-extent fragment rows (FE §2.2/§2.3,
untouched by this tranche) + **118 convertible records
carrying fresh figures and named ceilings** (was 121;
3 promoted). Inside the 118: the FP-arithmetic tier
(6 records, one scoped generator follow-on), the two
provenance/frame-switch limits (2), the std-corpus-
inapplicable set whose generic chains are already
zero-failure at full or near-full block coverage
(0x0827cd28 14/14, 0x08279c4c 4/4, 0x08342928 2/2 —
these close with a std-applicability model, not more
steering), the unconvicted single-case signatures (§6),
the win_00000000 class (3), the two hangs (realistic-
state model), 0x08248a44's last 18 blocks, and the
formed-steering remainder — per-record bespoke corpora
in the established HAND pattern, now with the generator
no longer standing accused anywhere except §4.3.

## 8. Deliverables

- `decomp/cwork/adjudication-fh.json` — 121 entries.
- Staged sources (EJ-style proof headers, syntax-
  checked with the 13.2 arm-none-eabi gcc):
  `decomp/src/app/082d/app_fn_082ddc10.c`,
  `decomp/src/app/0830/app_fn_08302f88.c`,
  `decomp/src/app/082f/app_fn_082f2d80.c`. (The brief
  named `decomp/src/unassigned/`; that directory was
  dissolved by the FG2 cleanup, so the promotions are
  staged in the live subsystem layout, in the FG2
  header form.)
- Tool changes in place: `gen_band.py` (§4),
  `verify_ej.py` (RELATIVIZE ×6, the 0x082022bc SPAN
  override with the declared size correction, the
  0x08248a44 HAND builder + INDIRECT_CALL + BUILDERS
  registration — all in Task FH sections).
- Working files: `fh-raw.json` (111 fresh chain
  entries; the 10 gen-fail/hang records carry their
  evidence in their verdicts), `fh_drive.py`,
  `fh-iii.json`, `fh-progress.log`.
- Both deliverables mirrored to the work tree
  (`~/workspace/airreps/work/decomp/cwork/`).
