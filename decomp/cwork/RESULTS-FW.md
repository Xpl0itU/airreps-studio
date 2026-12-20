# RESULTS-FW — Task FW: the formed-input divergence class, convicted

Date: 2026-12-20. Population: the 84 records Task FT left as
unconvicted formed-input divergences (of FT's 121 formed-input
records; FQ 32 / FR 25 / FS 24 by origin band — 3 further
records were FT no-comparable/thin and are not in this
population). FT's sub-patterns: candidate invalid-instruction
faults ×38, register/memory differs ×41, candidate nonreturn
×5. Method per FT §3's queued minimisation order: smallest
records first, reduced to the minimal diverging formed case,
original vs candidate diffed at instruction level
(`tools/fw_trace.py`), one shape hypothesised at a time and
tested across all three sub-patterns and all three origin
bands before being believed (`tools/fw_classify.py` over all
84 + FT's 12 promotions as control).

## 1. The class statement

FT's read was right: the 84 are not 84 independent defects.
Three candidate-side build shapes — all in how FT's chain
built the candidate, none in the candidates' renders — plus
one span property account for the whole population:

1. **GCC udf trap.** GCC at -Os proves some rendered
   dereferences invalid and compiles them to the load/store
   plus a `udf #0xff` trap
   (`-fisolate-erroneous-paths-dereference`). The original
   completes the same access against the harness's mapped
   windows; the candidate faults UC_ERR_INSN_INVALID. ~40 of
   the 84 base candidates contain a static `udf`; **0 of FT's
   12 promotions do**. Proof record 0x08310e84 (12-byte span):
   the pool word at the true pool address really is 0, the
   render's fold is faithful, the store to address 0
   completes on the original — and GCC still trapped it.
2. **Literal-pool placement misalignment at addresses
   ≡ 2 (mod 4).** GAS computes pc-relative literal-pool
   displacements for a 4-aligned section base; FT placed the
   unrelocated candidate blob at the function's real address,
   so at 2-mod-4 addresses every in-blob pool load read
   2 bytes off. Proof record 0x0831828a: the pool word sits
   at blob offset 36–39, the `ldr r0,[pc,#0xc]` reads offset
   38, exit r0 = 0xfefe0831 (two candidate bytes + two image
   bytes). Control: every 2-mod-4 FT promotion has **zero**
   in-blob pool loads, which is why the shape never bit a
   promotion.
3. **Unlinked section extraction drops relocations.** FT
   built candidates with `cprobe.section_bytes` — objcopy of
   the *unlinked* object — which silently discards every
   relocation. Three flavours, all measured
   (`tools/fw_vma_scan.py`): `ext_<addr>` call targets left
   as placeholders (wild branches / nonreturns); a recursive
   candidate's `func_<own addr>` self-call left unbound, so
   the recursion never executed (all four still-nonreturn
   records after fixes 1–2 carry one); and `R_ARM_ABS32`
   data references resolved to 0 — e.g. the gen_band shift
   helpers' static `_shc` in .bss, so the candidate's carry
   state lived at address 0, polluting window 0 and reading
   seeded bytes as carry. 14 of the 84 candidates differ
   under a linked build; 4 more carry the self-reference.
   Proof record 0x082da798: the section-extracted candidate
   nonreturns on the base profiles; the linked candidate
   passes both. The std chain (FQ/FR/FS proofs) always used
   the linked path (`cprobe.vma_bytes`); only FT's formed
   chain used extraction.
4. **Fragment exit-state shape (a span property, not a
   candidate defect).** The adjudicated span is a
   mid-function slice with no AAPCS frame and no restoring
   return of its own. Under the runner's callee abstraction
   its exit state carries the callee-saved registers (r4–r11)
   the slice wrote; a standalone compiled candidate restores
   those registers to entry at its epilogue, so the writes
   are invisible. No sound harness model can materialise a
   compiled candidate's virtual r4–r11 at a fragment exit.
   Variants measured: a stack component (the slice pushes
   words it never pops — its out-of-span continuation owns
   the frame) and a frame-value memory component (stored
   words whose values are the parent frame's own addresses).
   Proof record 0x08286c2c (4-byte span: `ldr r4,[pc,#0x218];
   b 0x08286b60` — original exit r4 = the pool value
   0x03FFFFF1, candidate exit r4 = entry 0; the fold is
   verified correct against the image). These records are
   extent-merger material, as the programme has always
   treated fragments.

## 2. The fixes (all in `tools/ft_formed.py`, default-off hooks; FT's recorded behaviour unchanged)

- `BUILD_EXTRA_FLAGS`: candidates compile with
  `-fno-isolate-erroneous-paths-dereference
  -fno-delete-null-pointer-checks`. Minimal test
  (`tools/fw_test_fixes.py`): 0x08310e84's candidate loses
  the `udf`; all 6 profile cases pass (base build: all fault).
- `PREFIX_MOD4_2`: for addr % 4 == 2, compile via `-S`,
  insert a 2-byte `nop` (0xbf00) at the head of
  `.text.<symbol>`, assemble, strip the prefix after
  extraction/linking — the section base is then 4-aligned
  when GAS computes displacements, and the blob lands at
  the real (2-mod-4) address with correct pool reads.
  Minimal test: 0x0831828a's r0 exact after the fix.
- `VMA_LINK`: candidates are built by linking the object at
  the function's real VMA with the `cprobe.vma_bytes`
  script, binding `ext_<addr>` undefined symbols to their
  addresses and a `func_<own addr>` undefined symbol to the
  entry; any other undefined symbol is a named tooling
  error. With the prefix hook on, the prefixed object is
  linked at addr−2 and stripped after extraction.

## 3. Re-adjudication of the 84 (`tools/fw_readjudicate.py`, all three fixes on; formed cases from FT's seeder; promotion bar ≥4 comparable cases, zero failures, full block coverage)

| outcome | n | records / note |
|---|---|---|
| PROMOTE | 2 | 0x08310e84 (trap fix; 35 comparable, coverage 1/1), 0x08246d08 (link fix; 34 comparable, coverage 11/11) |
| PASS, coverage-partial stay | 2 | 0x082d71fc (292 comparable, zero failures, 26/98 blocks — its FT-era steering nonreturn was the unbound self-call), 0x082eb2c4 (23 comparable, zero failures, 2/3 blocks) |
| Fragment exit-state, pure | 66 | exit diffs confined to candidate-restored r4–r11, SP and memory equal, span has no restoring return |
| Fragment exit-state + stack component | 5 | 0x083159d4 (ΔSP 24), 0x08315b08 (SP only), 0x0831828a (ΔSP 4), 0x0831d23a (ΔSP 4), 0x083342f8 (ΔSP 28) |
| Fragment exit-state + frame-value / flag-word component | 3 | 0x0830ee80, 0x08319dc6 (stored words are parent-frame addresses), 0x0835bd90 (plus one flag-composition word: original 0xc001 vs candidate 0x0003 at 0x0402447C) |
| Individually diagnosed state divergence | 6 | below |

The 6 individually diagnosed records (full notes in
`fw-notes.json`, folded into their payload verdicts):

- 0x082beafc — tbb state loop: the candidate's render stores
  4 at the arg0 buffer head, a value no original store
  writes (the original stores 2, then 3), and returns 1
  where the original is abstracted out of a nested call with
  r0 = the buffer pointer. The other 25 cases compare.
- 0x082d60e8 — all-one only: the original touches demand
  page 0xb0010000, the candidate never does; 7 bytes differ
  in window 0 and one byte at 0x04024478.
- 0x082d7d80 — recursive: on all-one the candidate writes
  demand pages the original never touches and misses the
  original's writes in the 0x04024470 state block.
- 0x082da798 — extent tail: the count2 divergence is written
  by the exit path at 0x082da926, exactly the census span
  end; the in-span candidate is faithful on the base
  profiles under the link build.
- 0x08357338 — recursive: on all-one the candidate returns 0
  where the original returns the scratch buffer pointer;
  pointer-valued stores differ in the low window and the
  0x04024470 state block. Only 2 comparable cases.
- 0x0835d598 — recursive: on all-one the candidate writes
  demand pages the original never touches; the state block
  at 0x04024478/0x0402447C diverges. Only 2 comparable cases.

No record leaves as bare "divergence": every stay carries
its shape or its per-record note. After the fixes, **zero**
of the 84 still fault and **zero** still nonreturn (FT's
×38 faults and ×5 nonreturns are fully accounted: the fault
class was the udf trap; the nonreturns were the dropped
relocations / unbound self-calls).

## 4. Regression sweep (`tools/fw_sweep.py` → `fw-sweep.json`)

Sample: all 12 FT promotions + every 13th FQ/FR/FS promotion
+ every 2-mod-4 promotion in those payloads (118 records;
117 byte-compared — 0x0828e88e's payload entry records no
probe_semantic_build, so it could not be recompiled in the
sweep and is reported as a sweep gap, not a pass).

- Trap flags: **0** sampled candidates change bytes. The flag
  only affects codegen where a udf trap site exists; no
  promoted candidate has one.
- Prefix surgery: **0** sampled 2-mod-4 candidates change
  bytes beyond identity (all identical).
- VMA link build: **0** sampled candidates differ from their
  section-extracted bytes (the FQ/FR/FS proofs ran on the
  linked build already; the sampled FT promotions are
  relocation-free).
- Verdict refresh: all **12 FT promotions re-adjudicated
  under the full fixed machinery still promote** (comparable
  6–35, full coverage, zero failures). No promoted record's
  verdict is touched by any of the three fixes; nothing was
  silently re-judged — the FT payload stands as recorded.

## 5. Payload and programme position

`adjudication-fw.json`: 84 rows (EQ/ES shape; promotions
carry `source`), staged sources in the FG2 layout
(`decomp/src/app/<band>/`) with FW proof headers naming the
fix(es) per record. FW does not touch the ledgers. On a
parent merge of FT + FW, S865 stands at 1,803 + 12 + 2 =
**1,817 in C of the 11,278 active census** (the 372-row
data region [0x08313424, 0x083394e0) was dissolved
2026-12-20; two FW stays, 0x0831702e and 0x08319dc6, lie
inside it and are noted as such). The 71 pure/stack fragment
stays are extent-merger material for their parent functions;
the 2 coverage-partial passes are steering-reach problems,
not candidate defects.

## §gates

Ship-It gates over the FW deliverables (`tools/fw_gates.py`
→ `fw-gates-out.json`), run 2026-12-20, all PASS:

- (a) **Headers vs raw chain output — all promotions** (the
  mechanism is new): 2 promotions checked, comparable-case
  counts and block coverage in each staged header match
  `adjudication-fw-raw.json` exactly; payload `verify`
  blocks match the raw entries; no promotion carries a
  fail_detail or partial coverage. 0 problems.
- (b) **Counts re-derived**: payload 84 rows = raw 84 rows;
  promotions re-derived from the raw file under the
  promotion bar (≥4 comparable, zero failures, full
  coverage) = the payload's 2, agreement exact.
- (c) **Sources syntax-clean as a set**: both staged
  promotion sources pass `arm-none-eabi-gcc -fsyntax-only`;
  0 failures.
- (d) **Name-scrub**: 32 FW product files (payload, raw
  files, sweep/classify/scan JSON, notes, logs, tools,
  RESULTS-FW, staged sources) — 0 occurrences of the
  maintainer's personal name.
- (e) **Segment confinement**: `build_segment.py --model
  865 --baseline custom` returns rc=0 with
  `confinement_pass: true`, `diff_bytes_total` 8012 (the
  recorded baseline). Pre-integration caveat, as standing:
  the segment build's promoted set is ledger-driven and FW
  does not touch the ledgers, so the 2 FW promotion sources
  are staged but inert for the build until the parent
  integrates the payload; confinement is proven for the
  tree as it stands.
