# RESULTS-PU-P0A — local audit: emulator + tooling as they stand

Task PU-P0A, 2027-01-01. Worker report, no code changes.
Audit only: nothing gated, no daemon/resolver/ledger touched,
nothing flashed. Blanket authorization on record (the
maintainer, 2026-12-29): "I authorize everything, there are
no execution risks at all" — no gate halted this run.

Bases read this run, in full or in the cited sections:
- `pu-wt` = branch `pu-tooling` off `origin/main`
  a51ba24706072e48e83b5d7536af6e00f15e3e5f (all `emulator/`,
  `decomp/tools/`, `decomp/cwork/tools/` citations are this
  tree unless a worktree is named).
- OY: `oy-wt/decomp/cwork/oy/` (RESULTS-OY.md + shard D) —
  the same four tool files are also on main at
  `pu-wt/decomp/cwork/oy/` (landed by PC, commit b3a951602).
- OV: `ov-wt/decomp/cwork/ov/RESULTS-OV.md` §5 + §2/§3.
- PH: `ph-wt/decomp/cwork/ph/RESULTS-PH.md` Item 3.
- PQ: **no RESULTS-PQ.md has landed** (checked `pq-wt` and
  `pu-wt` this run). §7 below is assessed from the ae2run
  sources plus PQ's shard proofs W1/W3 in
  `pq-wt/decomp/cwork/pq/`, and says so where it relies on
  them.

Verdict key: present / partial / absent, per item.

---

## 1. BOOT WALL — partial: the wall in the acceptance leg is a missing map call, not a missing model

### 1.1 The acceptance-leg trajectory (the ~24.0M figure)

- Harness: `scripts/build_custom_firmware.py:445` `boot_trace()`
  → `emulator/cli.ts` boot mode. `cli.ts:69` default budget
  50,000,000 cycles; `cli.ts:105-112` does `loadImage()` +
  `boot()` only — **it never calls `setBootRegion()`**.
- Stock .10 (OV §2.1, JV2 §boot): 24,002,595 instructions /
  50,000,001 cycles, stop reason `budget`, end PC 0x4000920
  (BusFault-handler spin, IPSR 5). Exactly one fault event:
  cycle 6,938,006, exception 5, unmapped read at
  **0x1c20b608**, fault PC **0x081e50d2**.
- So the fault fires at ~6.94M cycles; the remaining ~17M
  instructions are the handler cycling to the budget. "Dies
  after ~24.0M instructions" is the budget total, not the
  fault point.

### 1.2 What 0x1c20b608 is — a wild computed pointer, in no range

- Modelled map (`emulator/machine.ts:18-28`): flash XIP
  0x08000000 + 8 MiB, SYSRAM 0x04000000 + 192 KiB, RAM2
  0x04200000 + 768 KiB, DSP SYSRAM 0x04500000 + 2 MiB, PPB,
  MMIO blocks at 0xA2xxxxxx (`emulator/peripherals.ts`
  models 1-15+). 0x1c20b608 is in **none** of these and in
  no peripheral aperture: region() classifies it
  R_UNMAPPED (`machine.ts:117-120`).
- It is not a peripheral status word and not a table base.
  It is an index-derived garbage address. Dissection
  (`emulator/docs/fault-model.md:426-465`,
  `emulator/cm4.test.ts:1129-1220`): a bring-up routine
  builds a sorted index over a resource registry in flash
  phys [0, 0xFF0) — 0x30-byte records terminated by a
  "DUMMYEND" record — scanned by build_index at
  0x081E5AC8 (0x081E5AD0 = its third instruction),
  descriptor in SYSRAM at 0x04024694, index array in RAM2
  at 0x1420B610. The binary search at **0x081E5A68** (key 3,
  from LR 0x081E5C03, the get_base wrapper) runs over that
  index. With the region unmapped it reads back erased
  (all keys 0xFFFFFFFF): build_index returns -5 with
  count=85 and the built flag clear, the consumer does not
  gate on the built flag, the search's high bound collapses
  to -1, the midpoint diverges, and the probe load at
  **0x081E5A82** reads 0x1C20B608.
- Held-artefact discrepancy, flagged not resolved: the
  acceptance leg reports the faulting PC as 0x081e50d2 —
  the return instruction of record 0x081e50ac
  (`decomp/src/app/081e/app_fn_081e50ac.c`; LO §4.3: that
  function "is on the stack when the handled host-init
  probe read faults") — while the fault-model dissection
  names the probe load at 0x081E5A82 in the search. Both
  report the same address, exception and handler endpoint;
  no held artefact reconciles the two PCs. A Phase-0
  backlog item (§8.1).

### 1.3 What IS modelled today around it

- The missing bytes are no longer missing.
  `machine.ts:172-179`: `setBootRegion()` maps flash phys
  [0, 0x14000); null = erased (the acceptance leg's state).
  The region was rebuilt from source from a real-device
  dump taken 2026-12-14 (`decomp/src/boot/`,
  `decomp/src/data/bootregion-registry.json`,
  `decomp/tools/bootregion_build.py`): 11 registry records,
  DUMMYEND terminator at phys 0x210.
- With it mapped (`emulator/bootregion.test.ts:213-269`):
  descriptor reads built=1, count=11, index 0x1420b610;
  search(3) runs 16 times, no fault; the storage probe
  completes; host-init is reached; the run's only assert is
  the next wall downstream (NVDM segment scan,
  0x08267e20 ×1). The registry fault is **gone in this
  configuration**.
- Peripheral modelling on the boot path is extensive
  (GPT counters 0xA2130218/0xA2130418, CKSYS 0xA2020250,
  engine 0xA21E0000, CCNI model 8/15, A208 commit, A205
  identity, aggregator model 14 — `peripherals.ts:12-563+`)
  and the MMIO first-touch set is identical across
  stock/v5/v7 (OV §2.1). None of it is on the 0x1c20b608
  path; that path needs flash data, not MMIO.

### 1.4 What a faithful model still needs

1. Wire `setBootRegion()` into `emulator/cli.ts` and the
   `build_custom_firmware.py` boot leg (one call site
   each; the build output `decomp/build/bootregion/
   bootregion.bin` must be produced/checked first —
   `bootregion.test.ts:161-176` is skip-if-absent).
2. Past the registry: the NVDM-scan assert wall
   (bootregion.test.ts pinned furthest point), then the
   B-1 accepted unknown
   (`docs/emulator-completeness-audit.md` B-1/B-2): on the
   honest integrated-SoC configuration host-init completes
   only inside a fault prologue, and no in-image source
   for the first fault-class exception remains — bounded
   to analogue/ASIC behaviour outside the digital model,
   accepted by the maintainer 2026-12-14 as modelled idle.
   That is an evidence gap, not a modelling TODO.
3. Genuine security registers: `machine.ts:204-235` —
   the store starts blank (0xFF); no corpus artefact holds
   a capture; `--synthetic-factory-state` exists
   (`cli.ts:117-124`) and is explicitly not evidence.

Evidence held: real phys-[0,0x14000) dump, source
reconstruction + registry JSON, both buds' 8 MB harvests,
NI delta map (OY §0). Evidence missing: security-register
capture (proven host-unreachable, Task BO), the
first-exception source, any post-wall trajectory.

---

## 2. TRANSPORT — absent in the CM4 emulator; seams named

- No BT controller, HCI or UART model exists in
  `emulator/peripherals.ts`, `machine.ts` or `soc.ts`:
  grep for HCI/UART in `emulator/*.ts` hits only the
  AB1562 MagicPairing function-level test (call-stubbed
  `hciCmd`, `emulator/ab1562mp.test.ts:184-185` — a
  different chip's harness, not an S865 image transport)
  and prose. OV §3 states the same three missing items.
- No host-event injection path into a running image:
  `cli.ts` exposes only `--cycles/--break/--soc/
  --synthetic-factory-state`. The only injection-shaped
  APIs are internal: `Ab1571Soc` pends the CCNI IRQ
  (`emulator/soc.ts:70,85,228`) and
  `DspEndpoint.deliverCcniMessage` (`emulator/
  dspCore.ts`, dispatch-level, framework receive plumbing
  explicitly unmodelled — OY-D §1.4).
- Adjacent, not transport: `emulator/virtualDevice.ts`
  (VirtualTbDevice) + `src/lib/race.ts` RaceClient are a
  RACE-protocol model / real-device client. VirtualTbDevice
  executes no firmware bytes (OV §3: deliberately not run
  as evidence). CCNI (peripherals models 8/15) is
  inter-core, not host-facing.
- Exact seams where a model plugs in:
  1. `emulator/peripherals.ts` — a new numbered model in
     `Cm4Peripherals` (the pattern of models 1-15), wired
     through `machine.ts` region dispatch (R_MMIO).
  2. `emulator/soc.ts:240-249` `Ab1571Soc.run()` quantum
     loop — the only place external events can be timed
     against both cores; `machine.pendIrq()` is the
     delivery primitive.
  3. The armed-but-sourceless arrival chain (Task DL,
     `emulator/dlConnectionAttempt.test.ts:1-40`): handler
     table RAM2 0x1420905C, IRQ 1 → A001 aggregator
     dispatcher 0x081CC8E0, IRQ 4/6 → 0x081CC2AC,
     IRQ 19 → CCNI dispatcher 0x081D0074; aggregator
     status words are model 14's named gap. From the
     accepted idle every IRQ is masked at BASEPRI 0x10 —
     an injection model alone does not make IRQs taken;
     it also needs the §1.4(2) host-init completion.
  4. `emulator/phase3-instrument.ts` — breakpoints on the
     RHOS/AWS suspects (0x081FA390 / 0x082966B8 /
     0x082954DC) already armed for the day a lifecycle runs.

---

## 3. AUDIO PATH — partial: scaffold present, payload execution 1 of 11, no frame ever

- Source/sink scaffold **present**: `emulator/
  audioBridge.ts:32-93` (WAV reader, WAV→ff/fb mic frame
  mapping), `measureAnc` / `transientLeakageDb`
  (audioBridge.ts:170-262) with deadline/drop accounting.
- Firmware sink **absent by design**: `FirmwareAnc
  Processor.process()` throws (`audioBridge.ts:130-139`).
  The per-frame process entry (stream id 0x89, file offset
  0x53608) is not reachable: stream_init stops at the
  unimplemented FP instruction maddn.s (word 0x6A7540,
  XIP 0x0805D946) and the process entry stops at the
  unidentified MAC word 0x601514 (XIP 0x0806764A). No
  modelled substitute is swapped in — fail-honest.
- DSP DSO payload execution, per held evidence (OY-D
  §1.3/§2.1, the only DSP-execution record): exactly
  **11 DSOs exist** (proven on two real-device images, no
  12th). Of those:
  - #00 "vivid": the only DSO ever loaded and entered —
    genuine single-stream load, copies byte-exact, and
    its init export `stream_init` ran 78,586 instructions
    / 18 calls into the module, stopping at maddn.s (not
    a return). Its per-frame export[2] has never
    completed a frame.
  - #10 PEQ: constructed-descriptor drive only, 577
    instructions, assumption track, field-consuming path
    not exercised.
  - #01-#09: never executed at all.
  - ANC control code is not a DSO (it is in the main DSP
    image): `anc_init` completes on the live core (7,404
    instructions, returns 6), coefficient setters and the
    control path execute end-to-end on the verified track.
- DSP boot itself stops at instruction 399,892 on the
  vendor word 0x824D (XIP 0x0804A7D2). `dspCore.ts`'s
  header claim of "scheduler steady state" is stale and
  contradicted by the pinned record (OY-D §1.4) — flagged
  there, still unfixed on main.
- **No audio frame has ever run**, on either track, in
  any held artefact. The NC 135-record audio census is
  CM4-side fn_diff only (OY-D §1.6) and is not DSP
  evidence. Full-image audio is additionally blocked by
  §1 (boot never reaches an audio path).

---

## 4. FORMED STATE — files landed on main; chain integration absent

- Landed: PC P1 (commit b3a951602) brought `oy_fndiff.py`,
  `handler_probe.py`, `ram_model.py`, `ram_gate.py` onto
  main byte-identical; they sit in `decomp/cwork/oy/` in
  this tree. PC P23 then re-validated the 12 OY records +
  0x081df6e0 through them on the production daemon.
- Not integrated: grep over `decomp/` + `scripts/`
  (excluding `cwork/oy/` itself and report prose) finds
  **zero call sites**. The standing chain —
  `decomp/cwork/tools/fn_diff_test.py`, `ft_formed.py`,
  `gi_formed.py`, `decomp/tools/gl/ae2run_formed.py` —
  never imports or invokes them. Both wrappers work by
  runtime monkey-patching: `ram_gate.py:41-61` replaces
  `ft_formed.run_case` / `gi_formed.run_case` to merge
  `ram_model.build_overlay()` into every case's pokes;
  `oy_fndiff.py:44-68` does the same to merge the
  call_model `{0x081E4F7A: [0]}` (setdefault, per-case
  models win). Each run is a manual invocation with
  `AE2RUN_BIN` pinned by hand (both docstrings).
- What integration would touch: `ft_formed.run_case`
  (the one delegation point both corpora pass through —
  overlay merge + formed call_model as chain options),
  `gi_formed` (inherits via ft_formed), the daemon job
  surface in `decomp/tools/gl/ae2run_formed.py` (pokes and
  call_model are already forwarded fields — no daemon
  change needed), and a chain-level declaration of which
  records the formed model applies to (today: the
  wrapper's argv). Estimated surface: one Python module
  in `cwork/tools/` + one option in fn_diff_test; no
  runner change.
- Formed-state reachability from a real boot: **not
  proven anywhere**. OY §1: the model asserts
  status(0)==4 as an environment precondition (Task FJ
  precedent); the stronger claim needs a boot/RAM dump
  (route (i) evidence, still owed). The boot leg (§1)
  cannot supply it: in the acceptance configuration boot
  faults before any such observation, and in the
  boot-region configuration the furthest pinned point is
  still short of a scheduler-run handler dispatch.

---

## 5. HARNESS SEAMS

### 5a. Callee declaration collects BL/BLX only — confirmed, present defect

- `decomp/cwork/tools/ft_formed.py:1424-1445`
  `_callees_blockmap`: a target is collected only if
  `ins.id in (ARM_INS_BL, ARM_INS_BLX)` with an immediate
  operand (lines 1440-1443). `_callees_for`
  (ft_formed.py:1457-1486) unions that with the resync
  scan under the same block guard. Tail branches
  (B/B.W/BX) and fallthrough exits are never declared.
- Worked case (PH Item 3, reproduced exactly there):
  0x081cc2ac's eight exits are `b.w`; its declaration is
  `[0x081CB3E8, 0x081CC254]` only. Both legs therefore
  execute the real chain 0x081CB510 → 0x081CC344 →
  `bx r3` through the candidate-overlay geometry
  (C blob 280 B / R blob 248 B over a 144 B span), the C
  leg faults inside the chain, and the record carries a
  joint_fail 1 that is a corpus/harness artefact — the
  record is NOT validated at the landing standard and
  stays unlanded. PH names the two routes that could
  form it: a tail-target callee declaration in the
  harness, or the OA relocation route.
- Population the declaration misses, sized from held
  censuses (candidate queue, not proven defects — OV
  §4.1, OY §4): **2,095 of 7,441 C records** carry the
  static tail-call pattern (2,029 beyond the convicted
  set) plus **122 register-indirect UNKNOWN** exits.
  OY's Phase-2 sample dynamically confirmed 33/36
  testable random-stratum records (91.7%, CI 78-97%).
  Note the runner-side repair (§7) executes tail bodies
  at run time, but the declaration still decides the
  abstraction set and the overlay geometry — 0x081cc2ac
  is blocked by the declaration, not by the runner.

### 5b. Entry callee-saved seeding r4-r11 — partial

- Runner level, present: `decomp/tools/ae2run/src/
  runner.rs:965-986` — the entry-regs page is written
  from `regs_in[4:13]` plus the sentinel LR, and all 13
  registers are written to the CPU (`reg_write_batch`,
  runner.rs:985-986). The Python mirror does the same
  (`ae2_probe.py:209-216`).
- Case level, absent for the formed chain:
  `ft_formed.py:1279-1287` `base_regs()` sets r4-r12 to
  **0** in every formed case (only r0-r3 get ARG_BASE /
  SPARE values). Seeded (non-formed) corpora draw
  regs_in, so the two corpora present different entry
  state for callee-saved registers.
- Candidate-source level, declared-only:
  `gen_band.py:712` `ENTRY_REGS = set()` (empty at rest);
  a C twin's r4-r12 locals initialise to 0 unless the
  record is in that set (gen_band.py:2059-2070). The
  formed chain adds the entry page only for the 17
  records in `ENTRY_LR_RECORDS`
  (`ft_formed.py:1367-1372`, applied at
  ft_formed.py:1726-1730). Sites-mode provenance treats
  r4-r12 as live-in caller state only under HA_EXT
  (ft_formed.py:593-597).

### 5c. Coverage-partial / symbolic-pointer population (~608) — count not verified in-tree

- The brief's ~608 could not be grounded: no file on
  main names 608 for this population (searched
  `decomp/cwork/RESULTS-*.md`, `decomp/COVERAGE.md`,
  ledger text this run). **Flagged for the parent: cite
  the source or drop the figure.**
- Nearest documented populations: the coverage solver
  `decomp/cwork/tools/mumw_solve.py` raises ModelFail on
  symbolic pointers at :148, :185, :244, :246 (load /
  store), :334 (ldm/stm symbolic base), :354/:368
  (push/pop symbolic SP). Its recorded attempt classes
  (RESULTS-MU-MW.md §Stage 1/2): symbolic pointer in
  231 of 466 attempts and 187 of 186 attempts —
  attempts, not distinct records, and they sum to 418,
  not 608. Coverage-partial stays after DY: 156 asm
  records (RESULTS-DY.md:248).
- What blocks them, mechanically: a symbolic (entry-
  state-derived) pointer in the modelled path makes the
  solver unable to construct a concrete seed for the
  uncovered block, so the block stays unexercised, the
  record stays coverage-partial, and no verdict beyond
  the covered blocks is sound. Unblocking needs either
  pointer-domain reasoning in mumw_solve or formed
  globals for the walk (cf. 0x08361c0c, OY §1 — same
  shape, different harness).

---

## 6. THROUGHPUT — numbers cited, bottlenecks from code

Cited (no new timings taken; this box is under heavy
shared load and a fresh absolute figure would not be
comparable — per the fail-closed-fast-path skill,
paired same-load medians or nothing):

- Single gate job (one record, fn_diff corpora a+b,
  ~97-237 comparable cases): OY's 0x082dec90 model-mode
  run took **200.5 s**; the same record's seeded-RAM
  baseline **wedged >31 min** of daemon CPU and was
  killed (OY §2) — per-record wall time is bimodal,
  seconds-to-minutes normally, unbounded on seeded-model
  pathology.
- Admission: cold `ensure_binary()` **588.4 s** at load
  average ~5, one-time (RESULTS-OS.md); cached serve
  **0.019 s**. gv_admit = parity on 8 records + a
  36-comparison fail probe. Admissions are cached keyed
  by (md5, hostsig) only — a hostsig rotation lapses
  every cached admission at once (RESULTS-OS.md
  §210-229), and the mirror's version is not in the key
  (OS's own flagged residual risk).
- Build: a Rust daemon v2 build took 5m 30s of cargo
  alone (PQ W1 §1).
- Boot leg: 24.0M instructions / 50M cycles per image,
  run for custom **and** stock on every build
  (`build_custom_firmware.py:655-659`).
- Workload scale: the NZ parity stream is 474,071,360
  guest instructions per pass (RESULTS-OS.md (c)).

Top 3 bottlenecks, from the code:

1. **Per-case Python chain overhead.** Every case is
   formed in Python — gen_band Func construction with a
   7-step growth ladder per record
   (`ft_formed.py:1432-1439`), capstone provenance
   sweeps, steering — then sent as a JSON job over stdio
   to a persistent daemon (`decomp/tools/gl/
   ae2run_client.py:47-94`, respawn-on-death through the
   resolver). Case counts (~235/record × 2 legs) multiply
   the Python side, not the emulation.
2. **Daemon execution under seeded pathology + the
   40,000-instruction cap.** `run_case` default
   `cap=40000` (ft_formed.py:1691); RAM windows are
   demand-filled from seeded pages (runner.rs MEM_INVALID
   hook), and the one measured wedge (above) was a
   seeded-RAM spin, not slow native code. The fast path
   itself is not the constraint on clean records: the
   chain is fail-closed (ft_formed.py:1705-1715 refuses
   Python adjudication outright) and the Blood daemon is
   the only production path.
3. **Cold-start / host-migration recovery.** Resolver
   order native → v2 → on-host rebuild (PGO) under an
   flock (`decomp/tools/gl/ae2run_host.py` header), each
   candidate re-admitted through gv_admit before it may
   decide work. Correct by design (fail-closed skill),
   but a host move costs build + 588 s-class admission
   before the first gate job, serialised across all
   concurrent chain processes.

---

## 7. RUST DAEMON TAIL-EXEC — assessment (proposal input only)

Scope honoured: PQ's live 0x081cb500 diagnosis and the
production pin/resolver were not touched and are not
re-diagnosed here. RESULTS-PQ.md has not landed; this
section is from the main-tree Rust sources, the diff
against the pq-wt copy, and PQ's W1/W3 shard proofs.

### 7.1 Where main's Rust runner abstracts tail arrivals

- `decomp/tools/ae2run/src/runner.rs:428-521`, the code
  hook: in-span instructions execute; **any out-of-span
  arrival falls through to the callee abstraction** —
  call_model lookup, then `PC := LR` (runner.rs:518-519)
  — regardless of how the arrival happened. A tail
  branch, a fallthrough span exit and a genuine BL are
  treated identically: the target body never executes.
- `is_call_arrival` exists (runner.rs:341-375, mini
  Thumb decode of BL/BLX-imm/BLX-reg) but on main it is
  consulted only for in-span addresses that are in the
  declared callees set (runner.rs:436-441). It never
  gates the out-of-span abstraction.
- The Python ground-truth mirror already carries the
  repaired semantics (`ae2_probe.py:100-105` header:
  non-call out-of-span arrival executes from the image,
  Task OS), and the production Blood daemon already
  executes tails (OJ pin, md5 3244bc5e…). The main Rust
  daemon is the only one of the three still tail-blind —
  which is exactly the W1 result: main's v2 build
  **failed gv_admit** on the 0x081cb500 parity line
  (PQ W1: tail-blind PASS vs mirror FAIL), so under the
  fail-closed rule it cannot decide work as-is.

### 7.2 What the repaired semantics require (the existing implementation)

The fix already exists as branch text (oc-fix, copied
into pq-wt as commit 40fef8651; **runner.rs only,
+102/-6**, all other ae2run sources byte-identical):

1. A pure decode `call_arrival_decode(hw1, hw2, base,
   address)` split out of `is_call_arrival`, so arrival
   classification is unit-testable without Unicorn
   (4 tests on real stock bytes: BL is a call at its
   target only; B.W is not a call; BLX-reg is, BX-reg
   is not; a plain instruction is neither).
2. A `tail_exec: bool` in the run context. In the code
   hook, an out-of-span arrival is classified by the
   last executed instruction: a **call arrival still
   abstracts** (call model, PC := LR — including calls
   made from inside a tail-executed body, whose LR
   return lands back in that body); a **non-call
   arrival sets tail_exec and executes the target body
   from the image**, keeping `prev` updated per
   instruction so nested arrivals classify the same
   way. Cleared when execution re-enters the span or
   reaches the sentinel page; reset per run.
3. The instruction metric stays in-span only
   (tail-executed bodies do not count) — the comment at
   the metric site is updated to say so.

PQ W3 reports this build ADMITTED (control IDENTICAL
[a:35]; shadow 94/94 ALL EQUAL; binary md5
32ef6f1f67b95a773cbee8759916a6a1) — cited as PQ's shard
proof, not as a landed RESULTS-PQ.

### 7.3 Size and risks

- Size: small and confined — one file, ~108 diff lines,
  no new dependencies, no new `unsafe` (the decode is a
  pure safe function; the hook closures and their
  existing Unicorn FFI surface are unchanged in shape —
  under the unsafe-rust-review standard there is no new
  proof obligation, and the arrival tests discharge the
  claim-vs-code check for the decode).
- Risks, in order:
  1. **Admission churn, not code.** Any new binary must
     re-pass gv_admit (parity incl. 0x081cb500 + fail
     probe) per (md5, hostsig); a hostsig rotation
     re-opens it (§6). Landing the source without the
     admission route changes nothing in production,
     because production serves Blood by default
     (`ae2run_host.py` header; `AE2RUN_DAEMON=rust` is
     the deliberate switch).
  2. **Nested/indirect tails.** BX-register arrivals
     decode as non-call and execute — correct for tail
     `bx r3` chains, but a register-indirect arrival
     into a demand-mapped stub/data page now executes
     seeded bytes where the old rule abstracted. The
     122-record UNKNOWN class (§5a) is where this can
     change verdicts in either direction; a verdict
     sweep over previously gated records is owed after
     any adoption (fail-closed skill: a corrected
     declaration/execution change invalidates earlier
     verdicts it could have touched).
  3. **Overlay geometry is a separate defect.**
     Tail-exec does not fix §5a: 0x081cc2ac's joint-fail
     is produced by the candidate blob overrunning its
     span into the tail chain's resident bytes. Do not
     let a tail-exec landing be read as closing it.
  4. **Metric comparability.** Instruction counts from
     the tail-blind runner and the tail-exec runner are
     the same metric only because the count stays
     in-span; any implementation that counts tail bodies
     silently breaks every comparable-based standing.

---

## 8. Phase-0 backlog distilled (for the parent to order)

1. Reconcile the boot-fault PC discrepancy
   (0x081e50d2 vs 0x081E5A82) on one configuration, then
   wire `setBootRegion()` into `cli.ts` +
   `build_custom_firmware.py` and re-pin the acceptance
   boot leg. (§1)
2. Tail-target callee declaration in ft_formed
   (`_callees_for`): declare B/B.W/BX exit targets, or
   route declaration-blocked records (0x081cc2ac class)
   to the OA relocation gate. (§5a)
3. Integrate the OY models into the standing chain at
   `ft_formed.run_case` (overlay + formed call_model as
   declared chain options), so re-gates stop depending
   on hand-pinned wrapper invocations. (§4)
4. Land the Rust tail-exec source (already written and,
   per PQ W3, admitted as a pq-wt build) through the
   normal admission + verdict-sweep route — as the
   verifier/rollback daemon's repair, not as a
   production-pin change (PQ owns the pin). (§7)
5. Ground or retire the ~608 symbolic-pointer figure;
   if real, census it from mumw_solve attempt logs as
   distinct records. (§5c)
6. Formed-case r4-r12 seeding: give `base_regs()` a
   declared entry-state family instead of zeros, or
   record the zero-seeding as a named model limit on
   every formed verdict. (§5b)
7. Transport model only after item 1 + the B-1 unknown
   are re-scoped: the seams are named (§2) but an HCI
   model behind a BASEPRI-masked idle proves nothing.
8. DSP: fix the stale `dspCore.ts` steady-state header;
   any payload work starts from OY-D §3's table
   (task-switching load harness before multi-stream
   drives; vendor encodings are not corpus-solvable).
   (§3)

Skipped by design: no re-gating, no timings taken under
shared load, no PQ diagnosis, no pin/resolver contact.

Token-savers: rtk 48 calls, ctx 3 calls
