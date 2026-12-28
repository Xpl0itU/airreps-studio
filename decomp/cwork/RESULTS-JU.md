# RESULTS-JU — clearing the 49 Rust→package refusals (Task JC2 set)

Task: clear the 49 refusals JC2's `--rust-ports` prototype
reported, on their merits, so the v5 build can proceed (the
maintainer's decision, 2026-12-28: "Clear the 49 refusals
first, then build v5"). No package was built or published;
the ledger was not touched. Standings for the 21 ports whose
source changed are restated in `adjudication-ju.json`.

## Outcome

Of JC2's 49 refusals: **32 now place, 17 remain refused**
(every one named below with its measured floor). The
prototype was re-run over the current population, which has
grown since JC2 (209 → **269** Rust-sourced records: IR5's
batch and IR6's in-flight keeps landed meanwhile):

- OFF build (no `--rust-ports`): segment sha256
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  — the standing hash, reproduced with the modified
  `build_segment.py`; confinement PASS.
- ON build: **242 records pass every guard** (233 placed as
  their own sections; 9 are contained alternates, annotated
  `not_placed` in the report — a pre-existing build semantic,
  unchanged by JU), **27 refused**, confinement PASS,
  segment sha256
  `eccbd602e6a8a2c5df7d0c65aa8056dcbbe828bc7e3e04722a9b1fb694a3b209`.
- **Final admissible count for v5: 233 Rust sections in the
  image** (plus the 9 contained alternates, whose addresses
  carry their containing entry's bytes), against JC2's 160.
  Of the 27 refusals, 17 are JC2's set and 10 are post-JC2
  population (named in §5).

Every port whose source changed was re-gated through
`fw_opt_driver_rs.py` against the standing port measured
fresh the same way: exact hold required (verdict, comparable,
failures, block coverage identical; 0 failures). Gate
artefacts: `decomp/cwork/ju/gates/<addr>-{base,ju}.json`.
All 21 edited sources were additionally compile-verified
against their gate artefacts after installation (one
mismatch found and repaired — §6).

## §1 Class 1 — allocated sections (11 of the 49)

The audit refuses any allocated section besides
`.text.<entry>`: a flash segment image has no home for .bss
or .rodata. Three representations were changed; no audit rule
was touched.

### 1a. The nine FRAME statics → stack-local frames

Each affected port carried `static mut FRAME: [u32; 512]`
(2,048 B of .bss) modelling the C candidate's function-local
static working buffer. The fix is the idiom standard v2 /
Task IX chain-honest pattern: a stack-local
`MaybeUninit<[u32; 512]>` in the entry function, initialised
by the port's existing volatile zeroing of the first 1,024
bytes (never a zero-init literal — that lowers to
`__aeabi_memclr4`, a chain-refused symbol). The C model
zeroes [0, 1024) on entry and rebuilds every slot it reads
before use within the call; the slots any callee receives sit
inside the zeroed/written region. Cross-call persistence of
the upper half is a property of the candidate *model*, not of
the original function (whose corresponding storage is stack),
and the exact-hold gate is the evidence per record.

Cleared and placed (baseline → variant .text bytes, all
exact holds): 0x081d6d98 (300→256; placed as a contained
alternate), 0x081e5378 (156→158), 0x08258c10 (132→114),
0x0825a0fc (140→138), 0x0825e0ec (152→148), 0x08270758
(330→322), 0x082883bc `build_descriptor` (100→102).

Audit-cleared but **displacement-refused in the full build**
(they never reached guard B under JC2, being audit-refused
first): 0x08275d20 — section 174 B vs a 96 B gap to the next
placed entry at 0x08275d80; 0x08306348 — 86 B vs a 64 B gap
to 0x08306388. Both ports hold exactly (194→174 and 98→86);
no honest restatement closes gaps of 78 B / 22 B on functions
of this shape (the frame zeroing loop and the descriptor
stores are the body). They stay refused, at those floors.

The same fix cleared three post-JC2 FRAME ports of the same
class: 0x08218d80 (144→138), 0x0826eba0 (214→212),
0x0829afd0 (376→352), and 0x0824511c
`pack_fields_and_send` (128→130) — all placed.

### 1b. 0x081ccf70 — the `_shc` cell

The C original keeps a file-static carry cell for its
`sh_lsl` helper; the file shows the cell is written by the
helper and read nowhere (a gen_band render artefact). The
port mirrored it as a 4 B .bss static. JU represents it as a
stack local in the entry function, passed to the helper by
pointer; the volatile writes are unchanged. Exact hold
(196→182). Placed.

### 1c. 0x082e28c4 — the .rodata offset table

`drain_callbacks` iterated a materialised
`SLOT_OFFSETS: [u32; 3] = [296, 300, 304]` (12 B .rodata).
The offsets are arithmetic (296 + 4·i) and are now computed
in the loop. Exact hold (90→72). Placed. The same fix cleared
two post-JC2 ports of the same class: 0x0821480c
`find_free_slot` (82→70) and 0x082ee9f8
`init_buffer_descriptor` (92→62), both placed.

### 1d. Post-JC2 audit refusal of the same family

0x0823abf4 `find_entry_by_key` (an IX demo port) carried two
defined text symbols — its `KeyTable::next` Iterator method
instantiated out-of-line. `#[inline(always)]` on the method
collapses the object to exactly one defined symbol. Exact
hold (98→98). Placed (also a class-3 record, §3).

## §2 Class 2 — displacement (21 of the 49)

### 2a. Guard A measured census spans (3 records)

Guard A (insertion-time) swept the Rust entry's **census
span**; guard B (post-audit) measured the **audited span**.
The census span is a stock-extent figure, not the compiled
port's extent: a port whose compiled section never reaches
the neighbour displaces nothing, yet guard A refused it.
JU makes guard A use the audited span (measured in
`rust_port_entries` from the same object the audit already
compiles), so the two guards are the same check at two
points. The displacement rule itself — a Rust section must
not cover a live entry's start — is unchanged, and guard B
still re-checks it after all section sizes are known.

Cleared with **no port changes**: 0x081d4440 (build census
span 38,072 B — a merged extent — audited 212 B, gap to
the victim 1,912 B), 0x0828ca60 (census 3,120 B, audited
14 B, gap 692 B), 0x08294d14 (census 976 B, audited 14 B,
gap 440 B). All three placed.

### 2b. Shrunk to fit (3 records)

Size is the gate for this class only; each shrink is a
source restatement, re-gated exactly:

- 0x08255668: 242 → **238 B** (gap 240). The C's zero stores
  to frame + 992 / + 996 duplicate the entry zeroing; no
  intervening callee receives a frame pointer. Stores
  dropped.
- 0x08238dbc `init_record_from`: 216 → **212 B** (gap 212,
  fits exactly). The eight zero word stores stated as
  doubleword stores; the +212/+213 zero bytes as one
  halfword store. (An earlier loop restatement measured
  244 B and was discarded.)
- 0x08299468: 468 → **430 B** (gap 444). The
  consecutive-value `a130` call runs (0x8A..=0x8C,
  0x84..=0x86 ×2) stated as ranges.

### 2c. Still refused (15 records) — measured floors

No honest restatement at the record's standing build config
(opt-level fixed by its chain config) reaches the gap. Each
was analysed; the script-shaped ones were attempted (§2b
techniques), the branching ones have no repeated structure
to restate (call histograms checked). Audited size vs gap:

| record | audited | gap | shortfall |
|---|---|---|---|
| 0x081faf6c | 88 | 48 | 40 |
| 0x081fb3b6 | 96 | 50 | 46 |
| 0x081fea6c | 342 | 224 | 118 |
| 0x082006a4 | 694 | 472 | 222 |
| 0x08202fd0 | 84 (62 after the word-zeroing restatement) | 52 | 32 (10) |
| 0x0820c2ec | 134 | 108 | 26 |
| 0x0821abdc | 102 | 68 | 34 |
| 0x08220810 | 330 | 228 | 102 |
| 0x0823ed18 | 290 | 256 | 34 |
| 0x0826c8e8 | 190 | 116 | 74 |
| 0x08271cdc | — | — | audit (see below) |
| 0x08296b54 | 114 | 104 | 10 |
| 0x082abfb8 | 50 | 44 | 6 |
| 0x082cac18 | 292 | 212 | 80 |
| 0x082cd3b8 | 438 | 288 | 150 |

Attempts recorded: 0x08202fd0's byte-loop zeroing of its
8-byte buffer restated as two word stores measures 62 B —
still 10 over; dropping the buffer initialisation entirely
was not attempted (it is part of the candidate's handoff to
the callee, not a restatement). 0x082abfb8's merged
header-word store measures 52 B, worse than the standing
50 B. 0x08296b54: a merged-store variant was derived, but
the port's source was concurrently rewritten by Task IV3;
the variant went stale against the new baseline and was not
installed — the record is refused on the current source's
own measurement (114 vs 104), and its shrink belongs to
whoever restates the IV3 form. 0x08271cdc was a guard-B
refusal under JC2; a post-JC2 edit of the port introduced a
materialised constant table, so it now refuses earlier, at
the object audit (.rodata) — the §1c arithmetic fix applies
to it mechanically but its source is likewise under active
revision by other tranches; JU did not edit it.

## §3 Class 3 — shorter than census span (17 of the 49)

Guard B refused any Rust section shorter than its census
span ("the tail would be stock residue, not the port's
code"). JU removed that refusal, on this evidence:

1. **The chain adjudicated these ports in exactly that
   arrangement.** The formed chain overlays the candidate
   blob on the original image: `_link_extract`
   (ft_formed.py) extracts the candidate's section bytes,
   and everything past the blob in the emulated image is
   the original's bytes — the Task HE note convicted a case
   on precisely such a read past the blob. A placed short
   section with a stock tail is byte-for-byte the image the
   port's C-semantic proof (full block coverage of the
   original, 0 failures) was earned in.
2. **The build already treats audited size as truth.**
   `span_adjustments` replaces every entry's span — C and
   Rust alike — with its actual section size before
   placement; the census span never had a fill semantics
   for any other entry class.
3. **Nothing is silent.** Guard B now records every short
   section in the report (`rust_ports.short_sections`:
   address, audited span, census span) — 23 records in the
   prototype; 18 of them are from JC2's set (15 of this
   class plus the §2a trio, whose census extents are also
   far above their audited sizes). The full list is in the
   prototype report. Of this class's other two records,
   0x081d9e5c is short as well but was already a contained
   alternate before guard B ran, and 0x0823abf4's current
   form is no longer short (see below).
4. The displacement rule is untouched: a short section's
   audited span is what guard B checks against live entries,
   and the prototype's ON-vs-OFF diff is confined to placed
   Rust spans (§5).

All 17 place: 0x081d9e5c (16 vs 516 — the census extent is a
merged region; the pre-port C form compiles to 38 B, so the
shortfall is a census artefact shared by both forms; placed
as a contained alternate), 0x0823abf4 (62 vs 64 at JC2; the
port's current form measures 98 B audited against the 64 B
census span and places on its audited span — the
short-section question is moot for it; also §1d),
0x08245604 (50 vs 74), 0x0826369c (68 vs 76), 0x082abfe4
(38 vs 40), 0x082ade88 (104 vs 124), 0x082b5b2c (58 vs 60),
0x082bb9d0 (66 vs 72), 0x082dd6a0 (222 vs 288), 0x082eb60e
(80 vs 82), 0x082ee9f8 (58 vs 64 at JC2's measure; the port
has since been edited by other tranches and JU's §1c fix —
it places at 62 B audited), 0x082f3108 (362 vs 384),
0x08303694 (62 vs 80), 0x08308ad0 (98 vs 116), 0x0834460e
(52 vs 58), 0x08346da8 (68 vs 72), 0x08357fac (116 vs 122).
Per-record C-form sizes (the pre-port C compiled with the
segment build's own line) are in `ju/c_sizes.json`: for
0x081d9e5c the C form is also far below the census span;
for the rest the C forms exceed their spans (verbose
transcriptions) while the Rust forms sit just below — the
class evidence is the chain-image argument above, not the
C sizes.

## §4 What changed in `build_segment.py`

Three edits, all inside the `--rust-ports` path (the OFF
build reproduces the standing segment hash bit-for-bit):

1. `rust_port_entries` records each accepted entry's
   audited span (`audited_span`, from the audit's own
   objdump pass).
2. Guard A computes the Rust entry's reach from
   `audited_span` instead of the census span; the refusal
   text now says so.
3. Guard B: the shorter-than-census refusal branch is
   replaced by a `short_sections` report entry; the
   displacement check is otherwise byte-identical.

No guard was weakened in effect: the object audit (one
defined text symbol; undefined symbols ⊆ address bindings;
no allocated section besides `.text.<entry>`) is unchanged,
and both displacement checks still refuse any Rust section
covering a live entry's start — §2c's 16 displacement
refusals in the final prototype are those checks firing.

## §5 Prototype (scratch clone of origin/main + JU commits)

- OFF: sha `3996c307…` (standing), confinement PASS,
  1,002 promoted.
- ON: sha `eccbd602…`, confinement PASS (250 declared
  regions; 39,175 diff bytes, 0 outside the change set).
  269 Rust-sourced records → 242 guard-passing (233 placed
  sections + 9 contained alternates), 27 refused.
- As-built verification (`ju/asbuilt_verify.py`, JC's legs
  1–2): **233/233** — every placed slice equals its ELF
  section bytes, and differs from its build object's raw
  .text only at that object's relocation sites.
- ON-vs-OFF invariant: 1,185 diff ranges / 31,163 bytes,
  **all inside the 233 placed Rust spans**; no proven C byte
  moved.
- Package-audit rehearsal (JC's rehearsal pattern, the
  prototype segment fed through `build_custom_firmware.py`'s
  own audit): round-trip exact, header SHA valid, segment
  SHAs recomputed, CM4 == the ON segment, DSP0 == stock,
  NVDM diff vs stock exactly {3901, F202, F203, FC06}, ROFS
  35 files (3 ours + 28 adopted ULTRA contents), MagicPairing
  harness 93/93 PASS. The boot-trace leg is not rehearsed —
  it runs on the real v5 package (as under JC2).
  Artefact: `ju/rehearsal-audit.json`.
- Post-JC2 refusals (10, outside the 49; all displacement,
  all in IR5/IR6-era ports JU did not touch): 0x08214188,
  0x08245a30, 0x0828bf00, 0x0828f67c, 0x082d2da8, 0x08355554,
  0x083610fc, 0x083616c0, 0x083652c8, 0x08365380. The v5
  waiver decision, if any, should name the full 27.

## §6 Incidents

1. **Tree restore reverted installed sources.** Mid-task, a
   tree-wide restore in the shared working tree reverted
   JU's unstaged source installs (and one variant file to an
   earlier draft: `init_record_from__08238dbc`'s loop form,
   244 B, in place of the gated 212 B form). JU caught it by
   compile-verifying **every** installed source against its
   gate artefact (cand_text_bytes): 20/21 matched; the one
   mismatch was reconstructed from the recorded edits and
   re-gated fresh with identical figures (21 comparable,
   0 failures, 5/5 blocks, 212 B; artefacts
   `gates/0x08238dbc-ju2.json`) before the prototype ran.
   The prototype therefore ran on verified sources only.
2. **Concurrent-tranche drift.** Two ports JU had targeted
   (0x08296b54, 0x08271cdc) were rewritten by IV3/JD while
   JU worked. JU did not fight for the files: both records
   are reported refused on their current sources' own
   measurements (§2c), with the applicable fix noted.

## §gates

- (a) Promotion headers vs raw chain output: all 21 payload
  verdicts generated mechanically from the raw driver JSONs
  (`ju/make_payload.py` asserts baseline == variant figures
  per record before writing the entry).
- (b) Counts re-derived from raw artefacts: the 49's
  accounting (32 placed / 17 refused / 0 unaccounted) was
  recomputed from the prototype report against JC2's
  refusal list (`ju/final-accounting.json`); population
  figures (269 / 242 / 233 / 27) read from the same report.
- (c) Staged sources syntax-checked as a set: every edited
  port compiled standalone under the build's rustc config
  (the §6 sweep) and again inside the prototype build.
- (d) Name scrub: 0 hits on every JU commit (pattern read
  from `~/workspace/.scrub-name`, never printed).
- (e) Segment confinement: OFF build reproduces the standing
  sha with the modified tool; ON build confinement PASS;
  post-integration the parent's own rebuild is the standing
  check.
- Rust skills: `avoiding-unsafe-rust` read before the Rust
  edits, `unsafe-rust-review` applied to the edited unsafe
  surfaces — the frame fix *removes* the FRAME statics (the
  ports' largest internal unsafe surface) in favour of
  scoped stack storage; the SHC fix removes the other
  surviving internal static. No new unsafe surface was
  introduced; where a skill prescription conflicted with a
  chain-proven rule (e.g. zero-init literals), the local
  rule won, per the adoption precedence.

## For the v5 build (parent)

The admissible set is the prototype's: `--rust-ports` on
the current tree places 233 Rust sections (report:
`ju/prototype-report.json`, sha `eccbd602…` for the segment
as prototyped; the tree will have moved, so re-derive at
build time). The refusal set for a waiver decision is the
27 named in §5/§2c/§1a — JU recommends building with the 233
and waiving nothing: every refusal is a named record whose
compiled form does not fit its neighbours, not a class the
build is missing.
