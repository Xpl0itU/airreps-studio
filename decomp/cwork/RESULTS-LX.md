# RESULTS-LX — Task LX: root-cause and repair of LO's two "port-defect" records

Date: 2026-12-28/29. Scope: 0x083439e0 and 0x0834615c, the two
records Task LO's bisection convicted as port defects (§4.6/§4.7).
Outcome, one line each:

- **0x083439e0 — conviction RECLASSIFIED.** The port is
  function-correct. The boot divergence is placement mechanics
  (succeeding-entry overlap), the same guard gap as LO §4.1–§4.5
  in its tail form. The port was restated smaller (148 → 144 B,
  behaviour-identical) so its span no longer reaches the
  neighbour; gate and singleton boot both pass.
- **0x0834615c — conviction CONFIRMED as a function-level defect
  and FIXED** (C first, port re-derived; both re-gated exact;
  singleton boot passes). A separate placement overlap persists
  (fixed section 84 B vs a 60 B gap), so the record stays refused
  by name at placement level — that decision is JV2's, recorded
  here as a placement fact, not a port fact.

Neither record's exact-hold standing changes: both remain
C-semantic at their recorded figures, re-proven below.

## 1. Method and a tooling caveat that matters

Evidence routes, all on the emulator's **batched** trajectory
(`runCycles`, timers advanced — the trajectory the CLI boot
verdicts, LO's included, rest on):

- watchpoints (`lx_watch.ts`, JV worktree) over flash spans and
  RAM-copy ranges;
- breakpoints (`lx_break.ts`) serviced inside `runCycles`, at
  flash entries and at the functions' RAM-copy addresses;
- the singleton packages from LO's harness (`lo_step.py`) for
  the re-tests, rebuilt with the fixed sources;
- a data-reference scan using LW's `reference_site_index`
  machinery (lw-wt `build_segment.py`: aligned pointer words +
  hand-rolled Thumb branch decode over the stock segment;
  422,912 word sites, 119,873 branch sites indexed).

Caveat, measured: LO's `lo_entries.ts` and LZ's
`fn_diff_harvest.ts` both single-step with `core.step()` and
watch flash entry PCs. On the hybrid test package LX built
(§3.3), the single-stepped trajectory and the batched trajectory
differ (same fault event, different instruction counts and
different span entries), and neither tool watches RAM-copy
addresses. Every "never entered" claim below was therefore
re-measured with breakpoints on the batched trajectory.

**The RAM-copy channel.** Early in boot (cycle ~543,646 for the
0x083439e0 block, ~568,916 for the 0x0834615c block) a copy
engine (memcpy loop at 0x081ca184, caller LR 0x081ca065) copies
flash regions into SYSRAM, each preceded by a header word
(0x142094a1 at RAM 0x40011b4; 0x14240554 at RAM 0x4003930).
Functions in those regions execute **from the RAM copies**:

| function | flash | RAM copy | neighbour | neighbour RAM copy |
|---|---|---|---|---|
| fn_083439e0 | 0x083439e0 | 0x40011b8 | 0x08343a70 | 0x4001248 |
| stage_frame_copy | 0x0834615c | 0x4003934 | 0x08346198 | 0x4003970 |

Flash entries are 0 for both functions in every boot measured;
all execution is via the RAM copies. Any entry attribution that
watches only flash addresses sees neither function execute.

## 2. The data-consumption question (LZ's hypothesis)

LZ §4 proposed that the two spans' bytes are consumed as data
(or as a neighbour's literal pool) by other code. LX tested
that directly; it is **not borne out** for either span:

- Reference-site scan (LW index, above): the only references
  into either span are (a) the functions' own entry call sites
  (0x0834615c: branch sites 0x083461d2, 0x08346224, 0x08346278,
  0x083462cc), (b) intra-function branches, and (c) for
  0x083439e0 at span 148 only, the contained entry 0x08343a70's
  own outside branch sites (0x08343bf6, 0x08343c82, 0x08343e4a).
  No pointer word anywhere in the segment holds an address
  inside either span's tail, and no site targets 0x08346198 at
  all.
- Runtime watch: during boot, the only reads of either flash
  span are the copy engine's; the RAM copies are never read as
  data in the watched windows (439e0: 39 copy writes, 0 later
  accesses to cycle 6.3M; 4615c: 25 copy writes + the block-base
  word read at cycle 6,874,668, a build-independent header).

The consumption channel for both records is **execution from
the RAM copies** — of the neighbour's corrupted head in one
case, of the defective port itself in the other.

## 3. 0x083439e0 — placement mechanics, not a port defect

### 3.1 The port is faithful

LX compared the placed section instruction by instruction
against the stock disassembly (register sequencing, BFI
fields, the [base+548] value, the mode→argument selection
including the (mode−4) unsigned ≤ 2 form): all match. Task LZ's
differential tester independently reports the port IDENTICAL
to its C counterpart (corpus (a) 18 comparable, corpus (b) 27
comparable, 0 divergent). The exact-hold standing (C-semantic,
18 comparable, 0 failures, blocks 6/6, Task IR4) is a true gate
fact about a correct port.

### 3.2 The mechanism

- Stock census size 140 B; the port's section is 148 B. The
  next census function, 0x08343a70 (274 B, C-semantic,
  `src/app/0834/app_fn_08343a70.c`), starts at +144. The placed
  section's last 4 bytes land on its head: stock
  `push.w {r4,r5,r6,r7,r8,sb,lr}` becomes `000b f0bd`
  (`lsls r0, r0, #12; pop {r4,r5,r6,r7,pc}`).
- Breakpoint attribution, stock-bytes boot (full 50M cycles):
  the port's RAM copy is entered **14×**, the neighbour's RAM
  copy **4×**, no non-stock fault.
- Singleton (convicted port placed), pre-fault window: port
  entered 14× from cycle 1,830,383 (LRs 0x81ce319, 0x81de561,
  0x142002d3) and returns cleanly every time. The neighbour's
  RAM copy is entered **once, at cycle 6,149,944**
  (LR 0x4001f0b, r1 0x3f770040, r2 0xa2030b80 — the register
  state of LO's faulting trace). Its corrupted head pops
  PC = 0x137b8: undefined-instruction fetch at 0x137b8, cycle
  6,149,953 — LO's §4.6 signature, reproduced and attributed.
- LO §4.6's "no contained census entry" missed that the
  audited span straddles the **succeeding** entry. Guard A/B
  protect placed and promoted entries; a converted residue
  entry overlapped by a section tail was unguarded (LW's
  contained-entry guard now refuses this record on exactly
  this evidence).

### 3.3 The hybrid check (and a trajectory warning)

LX also built a hybrid (singleton segment with the neighbour's
head restored from the baseline). It faulted differently and
earlier (cycle 1,808,415, undefined instruction at RAM
0x400396e in the 4615c analogue) — recorded here only as the
experiment that exposed the single-step/batched trajectory
divergence of §1; no conclusion in this report rests on it.

### 3.4 Fix and re-gates

The port needed no behavioural fix. To remove the overlap at
the source, the port was restated: the setup callee 0x08342dd8
stores to the local cell before any read (its body writes the
cell, then reloads it — fp/he-gen disassembly), so the cell's
explicit zeroing was dead; the port now leaves the cell
uninitialised (`MaybeUninit`, the chain-honest pattern). The
section is **144 B** — exactly the gap to 0x08343a70. The only
bytes overwritten past stock's 140 B are the stock function's
own literal word at +140 (0xA2020000), whose sole reader is the
displaced stock function itself.

- Per-record gate (`fw_opt_driver_rs.py`, gcc13@-Os):
  **C-semantic, 18 comparable, 0 failures, blocks 6/6,
  cand_text 144 B** — the standing held exactly.
- Singleton boot (fixed port alone placed, LO harness):
  confinement PASS; **budget** at 50,000,001 cycles,
  24,002,694 instructions (stock 24,002,595; the delta is the
  placed port's own executed calls plus cycle-budget mix),
  end PC 0x4000920 = stock; sole fault event = stock's own
  handled BusFault (read of 0x1c20b608 at 0x081e50d2, cycle
  6,937,996; stock's at 6,938,006). Entry attribution
  identical to the stock-bytes boot (port ×14, neighbour ×4).
- Reference scan at span 144: no contained census entry, no
  outside reference site into the span.

## 4. 0x0834615c — a real port defect, fixed; overlap remains

### 4.1 The defect

Classification: **misunderstood stock behaviour** (the chain's
frame model mistranscribed as a real stack layout), present in
the gen_band render, the IJ2 C rewrite and the IR4/IV3 port
alike.

Stock (fv disassembly) is a 58 B function with a real AAPCS
shape the model does not have:

- `push {r4,r5,r6,r7,lr}; cmp r3,#0x14; sub sp,#0x7c; bhi out;`
  **`ldr r4, [sp, #0x90]`** — the copy source is the
  **stack-passed fifth argument** at [entry_sp];
- the words are staged at sp+0x28 and a descriptor is built in
  the **outgoing stack area**: [sp] = sp+8, [sp+0x18] = staged
  data, [sp+0x1c] = count<<2, [sp+0x20] = 0;
- the consumer 0x083460a8 loads the descriptor base from
  [sp_at_call] (`ldr r5, [sp, #0x28]` after its own prologue)
  and reads the data pointer at +0x10, the byte count at
  +0x14, the zero field at +0x18, writing +8/+0xc itself.

The port instead materialised the modelled 2048-byte frame as
a real local array: it read the "source" from its own frame at
+1024 (entry_sp − 1048, uninitialised) and built the descriptor
at frame +880, so at the call the consumer read descriptor
word 0 from the port's zeroed frame base.

Boot evidence (singleton, batched trajectory): the function's
RAM copy is entered periodically from cycle 1,801,222 (caller
0x083461ec's RAM copy, LR 0x4003a01), count = 2, entry
sp = 0x402ff38. The caller's real fifth argument is
**0x02470246**; the word at the port's effective source slot
([entry_sp − 1048]) is **0x0**. Every boot call therefore
staged two words from address 0 and handed the consumer a
null descriptor base — downstream, LO's §4.7 fault (read of
0xffffffff at 0x081cf754, cycle 7,069,236).

### 4.2 Why LZ's IDENTICAL verdict does not contradict this

LZ reports the port IDENTICAL on every case its pair model can
express, and §4 of RESULTS-LZ states the boundary itself: the
pair model places both candidates at the same entry SP and
relativises the frame, so "the stack-gradient cases cannot
distinguish frame geometries" and a callee-visible frame
difference "is not observable". The geometry defect lives
exactly on that normalised-away axis. LZ's corpus (c)
"untestable: trace never enters" is additionally a harvest
artefact (§1): the function is entered only via its RAM copy —
**104 entries over the stock-bytes boot** (flash entry 0),
which LX's breakpoints record and the fixed build reproduces
at the same count. The per-record gate missed the defect for
the same reason: its harness presents the modelled frame, in
which +1024 *is* the argument slot by construction.

### 4.3 Fix (C first, port re-derived)

- **C**: `decomp/cwork/lx/fn_0834615c.c` restates the function
  in the real AAPCS shape — source as a fifth parameter; the
  descriptor as a local 7-word struct whose base leaves as the
  consumer's fifth (stack-passed) parameter, fields at
  +0x10/+0x14/+0x18 as the consumer reads them; descriptor
  words 0..3 zeroed (stock leaves them uninitialised; the
  consumer only writes them). Gate (`fw_opt_driver.py`,
  gcc13@-Os): **C-semantic, 35 comparable, 0 failures, blocks
  6/6, 66 B**.
- **Rust**: `src/rust/stage_frame_copy__0834615c.rs` re-derived
  from the fixed C (v2-native; the staged buffer's unwritten
  tail is unobservable by construction of the descriptor byte
  count, stated in the source). Gate (`fw_opt_driver_rs.py`):
  **C-semantic, 35 comparable, 0 failures, blocks 6/6,
  cand_text 84 B** — the standing held exactly. (The harness
  presents the fifth argument at the real [entry_sp]; the
  fixed candidates read it through the calling convention, so
  the gate now exercises the true geometry as well.)
- **Singleton boot** (fixed port alone placed): confinement
  PASS; **budget**, 24,003,813 instructions, end PC 0x4000922,
  sole fault event = stock's own (cycle 6,938,039); full-boot
  entry attribution: RAM copy ×104, the stock-bytes count.

### 4.4 The placement overlap that remains

Independent of the defect: the gap to the next census entry
0x08346198 (72 B, C-semantic, `src/app/0834/app_fn_08346198.c`)
is **60 B**. The fixed section is 84 B (fixed C: 66 B; stock's
hand-written body: 58 B), so the audited span still contains
0x08346198. That entry has **no reference sites** in the stock
image (LX scan: no word or branch site targets it) and is
**never entered** in the boot (0 entries, stock-bytes boot,
50M cycles) — the overlap is inert on all boot evidence LX
could gather. Under the fail-closed contained-entry rule
(admissible only on positive evidence; no findable sites
refuses — LW's guard refuses this record on exactly this
evidence), the record stays **refused by name at placement
level**. Cause class: succeeding-entry overlap (a contained
census entry inside the audited span), a placement class
distinct from contained-entry *execution* (§3) and from a
function defect (§4.1). At the standing recipes neither fixed
candidate reaches 60 B; restoring placement needs a ≤60 B
section or a set-level decision. That is JV2's call; LX
records the port-level facts only.

## 5. LO's general question: a cheap boot-path coverage addition

Two different gaps were conflated in the two convictions; they
have different cheapest closures.

1. **The overlap class is not a corpus problem — it is a
   static placement check, and it already exists.** LW's
   contained-entry guard (reference-site index over the stock
   segment, fail-closed: a contained converted entry is
   admissible only if some reference site exists and all sites
   lie inside the span) refuses both convicted records at
   build time. LX's scan shows the same index answers the
   succeeding-entry form (the victim is simply the first
   census entry the section reaches). Cost: one index build
   per segment build (seconds), a lookup per candidate. No
   corpus change can substitute for it: a per-function corpus
   has no axis on which a neighbour's head exists.
2. **The geometry class is a corpus problem, and the cheap
   form is real-stack seeding.** LZ's tester closes the
   function-level space (boundaries, nulled pointers, sweeps,
   harvested entry states). The addition that would have
   caught §4.1: replay harvested entry states **without frame
   relativisation** — at the harvested absolute SP, with the
   harvested leftover stack words in place, and with the
   compare extended to the outgoing stack area and the
   callee-input memory a real callee would read (the
   descriptor region), not just registers and returns. The
   harvest must run on the batched trajectory and watch
   **RAM-copy entries as well as flash entries** (the copy map
   is derivable from the copy engine's writes in one watch
   run; LX's `lx_break.ts` captures entry SP + stack words in
   exactly the needed shape). Cost: one harvest boot per
   package (~2–6 min emulator time), a non-relativising runner
   mode in the formed chain (a flag, plus the widened compare
   window), and per-record cases only for records the boot
   actually enters. Records the boot never enters get no such
   cases — for them the singleton boot leg remains the only
   placement evidence, which is the correct division: it can
   convict a neighbour overlap, and the static guard (1) is
   what clears placement, not a corpus.

Not recommended: enlarging the modelled-frame corpora (LZ (b)
gradients) for either class — LZ §4's own measurements and
these two cases both show the model normalises away exactly
the axes involved.

## 6. Deliverables and hand-off

- `src/rust/stage_frame_copy__0834615c.rs` — fixed port (§4.3).
- `src/rust/fn_083439e0.rs` — restated port, 144 B (§3.4).
- `decomp/cwork/lx/fn_0834615c.c` — fixed C restatement (§4.3).
- `decomp/cwork/adjudication-lx.json` — restatement rows for
  both records (port-level facts; the ledger was not touched).
- LX scratch/evidence (traces, watches, break attributions,
  gate JSONs, the reference scan) under
  `~/workspace/airreps/lx-scratch/`; the singleton step
  artefacts under `~/workspace/airreps/lo-scratch/steps/
  lx-439e0-fixed/` and `lx-4615c-fixed/`.
- Open for JV2/set level: 0x0834615c placement (60 B gap,
  §4.4); 0x083439e0 is placement-clean at 144 B on LX's scan.
  A naming note: the 4615c port's symbol
  (`stage_frame_copy__0834615c`) was coined under the frame
  model; LX kept it for ledger continuity and recorded the
  corrected understanding in the source header — renaming is
  the naming line's call.

## §gates

- Per-record exact-hold gates: 0x083439e0 variant — C-semantic,
  18 comparable, 0 failures, blocks 6/6 (was 148 B, now
  144 B). 0x0834615c C — C-semantic, 35 comparable, 0 failures,
  blocks 6/6, 66 B. 0x0834615c Rust — C-semantic, 35
  comparable, 0 failures, blocks 6/6, 84 B. All through the
  chain drivers on the ae2run daemon; no Python adjudication.
- Singleton boots (LO harness, fixed sources): both budget,
  confinement PASS, sole fault event = stock's own in both;
  entry attributions as recorded in §3.4/§4.3.
- Rust skills applied: avoiding-unsafe-rust read before
  writing the ports; unsafe-rust-review read before reviewing
  their unsafe (the ports' unsafe is confined to the scoped
  volatile helpers; the staged buffer's initialisation
  obligation is discharged by the descriptor byte count and
  stated in the source).
- Name scrub over all LX deliverables (pattern from the
  scrub file, never printed): **0** occurrences.
- The ledger was not touched; no package was built for
  publication; nothing was flashed.
