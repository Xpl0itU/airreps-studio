# RESULTS-OY-D — DSP assurance assessment (assessment only, no engine work)

Task OY-D, 2026-12-31. Worker shard under parent OY. No code
changed, no engine run. Sources read this run:

- `harvest-20261229/analysis/RESULTS-NH.md` (real-pair parity
  harvest, stock V310.1.865.8 pair, 2026-12-29)
- `oy-wt/dsp-emu/docs/nc-dsp-annex.md` (NC-DSP annex, 2026-12-29,
  base `b356a617`)
- `oy-wt/dsp-emu/docs/xtensa-execution.md` (Route E record —
  NEWER than the annex: tranches BF/BX/BZ/CB/CC postdate it and
  supersede several annex distances; both states are cited
  below, labelled)
- `oy-wt/emulator/dspCore.ts`, `oy-wt/emulator/soc.ts` (current
  Studio SoC state)
- `ov-wt/decomp/cwork/ov/RESULTS-OV-P0.md` §2.1 (SoC/full-image
  state)
- `oy-wt/decomp/cwork/RESULTS-NC0.md`, `RESULTS-NC3.md`
  (CM4-side audio census only — see §1.6)

Structural material only; no unit-identifying values anywhere
below (NH's own rule, kept).

---

## 1. PROVEN — with evidence per claim

### 1.1 Module inventory: exactly 11 DSP modules, no 12th

- Corpus DSP0 segment holds exactly 11 ELF DSOs (`dsp0_elf_00..10`)
  at DSP offsets 0x5A80C..0x94978 (annex §3 table; NH §3).
- Real stock pair (NH §3): exactly 11 ELF hits in each bud's full
  8 MB flash, at the same flash offsets (0x6E80C..0xA8978), each
  byte-identical over its full packaged length to the packaged
  DSO. Target word 0x046B6968: 0 occurrences in either flash.
- Second, independent image (annex §4): the 2026-12-14 ULTRA
  v1.5.0 full-flash capture — exactly 11 ELF magics, all
  e_type=ET_DYN / e_machine=EM_XTENSA, all byte-identical to the
  packaged DSOs; full non-blank region inventory leaves no
  unidentified code-shaped region; FOTA staging partition blank.
- Loader side (annex §3, IO): each of the 11 DSOs is referenced
  by exactly one `l32r` site in the `library_load` wrapper
  cluster; registry at 0x045479EC holds an 11-entry module table.
  The measured loader path consumes ELFs only.
- Verdict: the "12th module stored outside the FOTA image"
  hypothesis is settled NEGATIVELY on two independent real-device
  images (one stock pair, both buds; one ULTRA unit). What a
  multi-stream open would place at vivid base + 0x149C8 is one of
  the known 11, not a missing module (annex §4 caveats).

### 1.2 DSP0 byte identity, on-device vs corpus

- NH §2: on-device DSP0 [0x14000,0xBC000) vs corpus .10 DSP0 —
  **6 differing bytes**, in 4 clusters at DSP offsets
  0xA73A5–0xA73B3, exactly the build-timestamp string (package
  2026/10/12 vs on-device 2026/09/14). DSP code is otherwise
  byte-identical between the pair's .8 firmware and the .10
  corpus. Both buds identical to each other in DSP (NH §4:
  0 differing bytes in DSP, bootloader, CM4, gaps, ROFS;
  per-bud differences are NVDM-only).
- Annex §4 (ULTRA image): DSP segment byte-identical over its
  full 0xA8000 to the packaged segment, 0 differing bytes.
- Consequence: every DSP-side static/census result derived from
  the .10 corpus carries over to the real pair's DSP. (CM4 does
  NOT enjoy this: 133,459 differing bytes, 99.8% concentrated in
  one ~192 KB sub-region — NH §2. DSP assurance is therefore
  stronger than CM4 assurance on the version axis.)

### 1.3 Load set — what is proven about loading

- Single-stream open (genuine drive, annex §3 / IO Item 1):
  loads exactly DSO #00 (the "vivid" PISPLIT module) — one
  get_handle + one pisplit_load, three copy descriptors = its
  two PT_LOADs + param block; load complete and single-shot.
  After the genuine open, only ELF #00's registry entry carries
  load state.
- Load mechanism (xtensa-execution, Task BZ — newer than annex):
  the pisplit workers copy nothing; they enqueue 3 copy
  descriptors into a HAL work queue; an asynchronous engine
  (no CPU copy routine exists in the image) executes them; the
  firmware dispatcher then fires completions. Driven in the
  emulator with the harness executing the descriptors exactly
  as queued: copies byte-exact vs the ELF (0 mismatches),
  handle status 5→7, export[0..6] installed at the recorded
  IRAM addresses, replacing the not-loaded stub.
- Module identities, from embedded strings only (annex §3):
  #00 vivid (stream role), #05 INS/compander, #06 voice EC,
  #07 "IGO" EQ-table voice module, #10 PEQ. #01/#02/#03/#04/
  #08/#09 unidentified (no naming strings). **No DSO is the
  ANC module**: ANC control code is in the main DSP image
  (`anc_control.c`), proven by the executed control path (§1.4).

### 1.4 What the Xtensa core executes today (verified track)

Core: `emulator/xtensa.ts`, base Xtensa ISA, 228 mnemonics,
zero HiFi AE instructions in DSP0 (census). Fail-faithful:
decoded-but-unimplemented faults, nothing silently NOPs.
Tranches T1–T6, T9, T10 implemented; T7 FP except DIVN.S/
MADDN.S (decode-and-fault); T8 SR subset; T11 FLIX/CUST =
faulting stubs (annex §1). MAC16 incl. the muls group closed
(Task DK, word 0x4FFC24).

Executed to completion / pinned endpoints (annex §1 +
xtensa-execution, current):

- ANC control path end-to-end on the verified track with
  runtime callees stubbed at exact literal-pool targets:
  `anc_init` (0x51130), coefficient setters w1–w4, OMIX switch,
  CCNI pool init, `anc_get_device_by_mic_enum` to its CUST0
  fault tail.
- Post-BF (PS_WOE corrected to ISA bit 18): `anc_init` via
  callLive on the booted core COMPLETES — 7,404 instructions,
  returns 6 (six registered devices), heap handles and type
  bytes land exactly as coded; pinned by test and matched by
  the independent stubbed runFunction test.
- DSP boot (standalone core, current record): reset path runs
  TLB programming, scatter copy, window exceptions firing
  correctly, and stops fail-loud at instruction **399,892** on
  the word 0x824D at XIP 0x0804A7D2 — the unidentified Airoha
  TIE density r=8 encoding (assumption A1's word). The annex's
  older figures (verified stop 463,036; assumption-track
  541,424 into a window-spill stop) are superseded by the BF
  correction; the annex's A1 candidate set {sext16, zext16,
  clamps16, clampu16} still stands unsettled.
  NOTE — in-tree contradiction: `dspCore.ts`'s header claims
  the reset path runs "into the scheduler steady state" and
  `bootXtensa` "ending in the scheduler steady state". The
  pinned xtensa-execution record says the boot stops at
  399,892 on 0x824D and reaches no steady state. The header
  is stale/optimistic; the pinned test record wins. Flagged
  here, not fixed (assessment only).
- `stream_init` from the completed genuine load (BZ+CB):
  78,586 instructions, 18 calls into the loaded module,
  parameter block consumed, work-buffer guard installed; the
  0xC9010000 AFE register window is now modelled
  (store-and-return, no invented semantics); the run stops at
  maddn.s (word 0x6A7540, XIP 0x0805D946) — result dead at
  this site (Task CC census: every credible maddn.s site in
  the corpus has a dead result; no div0-seeded sequence
  exists in any held build).
- CCNI: the SoC models the firmware's own inter-core
  interface — register blocks in peripherals.ts model 8,
  DSP-side registration-table dispatch in
  `dspCore.deliverCcniMessage` (channel 0 walks the table the
  DSP firmware's registrar built; handler invoked via
  callLive). The framework receive plumbing between CCNI
  hardware and dispatch is NOT modelled (no corpus artefact
  names it); delivery enters at the dispatch. The CCNI
  link-state 1→2 advance is likewise a modelled effect of
  unmodelled DSP framework code (soc.ts, Task CG/DD).
- Host-visible DSP state from the real pair (NH §5): partner
  DSP state read — four custom PEQ slots all empty, chime
  volume 13, A2DP latency 140 ms normal / 100 ms game. These
  are NVKEY shadows, not DSP execution evidence.

### 1.5 SoC-level state (OV P0 §2.1)

- `Ab1571Soc` steps CM4 + Xtensa in lockstep quanta over CCNI.
- The CM4 side of a full-image boot dies at its own fault wall
  (cycle 6,938,003, PC 0x4000920 BusFault spin) — so no
  full-image run reaches any DSP stream activity regardless of
  the DSP core's state. No Bluetooth/HCI/UART/audio-stream
  model exists in the Studio emulator.
- With no image attached, DspEndpoint is the original
  contract-only model (mailbox + modelled service latency +
  ANC deadline accounting) — a labelled model, never claimed
  as the firmware's interface (dspCore.ts header).

### 1.6 NC0/NC3 scope limit

NC0/NC3 classify and benchmark **CM4** census functions
(135 AUDIO records; DSP-IPC class = 17 CM4-side IPC functions).
Their "sim renders" execute CM4 code via ae2run. They prove
nothing about Xtensa-side execution; the annex is the only
DSP-execution record. Do not cite NC numbers as DSP evidence.

---

## 2. NOT PROVEN — each with why current data cannot settle it

### 2.1 Execution behaviour of the 11 modules (as a set)

Only DSO #00 has ever been loaded and entered in any drive,
and only its init export (`stream_init`) has run — to the
maddn.s wall at 78,586 instructions, not to return on the
verified track (its assumption-track return at 278,932 rests
on A3, dead at its site — annex §2). DSOs #01–#09 have never
executed at all; #10 (PEQ) has only a constructed-descriptor
drive (577 insns, assumption track, field-consuming path not
exercised — its staged-block pointers read 0/0 in the
constructed state). export[2], #00's per-frame processing
export, is characterised only up to its Item-1 call: IQ Part 2
measured every word it writes as input-identical across
white/tone/silence; IY (A10 stub) measured the post-call
remainder's entire observable effect as 5 input-invariant
stores. Why unsettleable now: the sample-transforming work,
if any in this configuration, sits at or behind a call whose
target (vivid base + 0x149C8) no legitimate single-stream
load places, and the vendor words on the path (0xFB842F,
0x42FC24) have no adopted semantics — every A7/A8/A9 candidate
family was convicted or left unadopted (annex §2).

### 2.2 The ANC process kernel / any audio frame

The process entry (XIP 0x08067608) stops on the verified
track at 228 instructions at the vendor MAC word 0x601514;
on the assumption track (A4+A5) at 232, at the loop body's
store through a6 = 1 (the A5 store-addressing puzzle, open
since Task AV). **No audio frame has ever run** in the
emulator, on either track (annex §2 closing). The per-frame
filtering callback behind the runtime vtable is not
statically enumerable and has not executed. Why: two
independent unresolved vendor-encoding problems (FE family
semantics; the a6=1 store base) sit inside the first frame's
first 232 instructions, and the registration state a live
boot would build is unreachable while boot stops at 0x824D.

### 2.3 Stream-open load order (multi-stream)

Which of the 11 DSOs a multi-stream open places at a given
IRAM offset, and in what order streams open, is recorded in
no held artefact. Why unsettleable now: DSP RAM and the
module table are not host-readable through any surface
in-tree (parity-harvest needs-audit table, annex §4/§5);
the firmware's DSP fault-dump facility is a speculative
window only. A static flash dump contains bytes, not order.
This is the surviving half of the IK–IQ reopening condition
(1); the inventory half is settled (§1.1), condition (2)
— no processed output in the completable prefix — stands
regardless (annex §4).

### 2.4 Per-mode gains (ANC / transparency / Adaptive / CA / ENC)

No per-mode metrics exist (annex §2, §4). Two independent
reasons: (a) emulator side — no frame runs (§2.2), and the
ANC-gain handler drive (IK §4) forwards gains unchanged to a
framework apply step beyond the drive's observable boundary;
(b) hardware side — NH Phase C (§2.5) produced no transition
to measure. There is no per-mode ANC coefficient table in
the image either: coefficients are set programmatically and
read back from coefficient RAM; NVDM payloads are not
decoded for ANC calibration (annex §3). Anyone quoting
per-mode gains from current data is guessing.

### 2.5 The ANC no-transition observation (NH Phase C)

Fact (NH §5): on the real stock .8 pair, correctly framed
RACE 0x2100 type 0x0F setting 0x09 sets (values 2/3/4 =
anc/transparency/adaptive) were sent and replied to, yet
every readback reported ancMode "off", ancStatusHex was
constant at all five stream-state points, and ancRuntimeGain
was 0/0 dB at all five points. The exercise's "ok" status
therefore did not mean "the mode moved", and its ANC revert
verification is baseline-off vs after-off — a no-op verify.
The other five exercise items observably changed and
reverted. Why unsettleable from the bundle: the three
candidate causes are indistinguishable in the retained log —
(i) wear/case state gating ANC changes on the real pair,
(ii) .8 set-acceptance semantics differing from .10,
(iii) the readback field the Studio parses not being the
field the set writes. The bundle holds no worn-state leg,
no second client, and no .10 pair.

### 2.6 Vendor encoding semantics (the A-register)

A1 (density r=8, word 0x824D — the current boot wall),
A2 (r=9), A3 (maddn.s — the current stream_init wall),
A4 (MAC word 0x601514), A5 (FE family 0xFE8s0F), A6 (trace
hook 0x0B74A0), plus DIVN.S: all unsettled. Why: at every
dynamically reached site the result is dead, input-invariant,
or candidate-indistinguishable (annex §2 per-ID verdicts;
Task CC census for maddn.s). The corpus contains no site
where any of these words' results are observably consumed,
so no amount of additional corpus execution settles them.

### 2.7 DSP boot to steady state / RTOS scheduling on the DSP

Even the assumption track's boot (541,424 insns) does not
reach a steady state (annex §2); the current verified boot
stops earlier, at 399,892 (§1.4). The preloader's async
completion had to be hand-driven descriptor-by-descriptor
in the BZ drive; no task-switching DSP drive exists.
Streams are not created at boot (anc_init/stream_init are
never called during boot — xtensa-execution), so no boot
leg can substitute for a stream-open leg.

### 2.8 Smaller open items

- DSP0 header table semantics at 0x48: unproven; loader
  exposes raw words only (annex §3).
- DSP operating clock point: 416 MHz is a public-doc
  maximum; the operating point is UNKNOWN (dspCore.ts), so
  all DSP cycle→time conversions are modelled, not measured.
- CM4→DSP framework receive plumbing and the DSP-side CCNI
  link-up writer: modelled effects, not firmware code (§1.4).
- Boot-region anomaly (NH new question 3): the pair's boot
  region matches the .10-train file while DSP/CM4 are the
  .8 build — byte fact stands, interpretation open. Not a
  DSP-code question, but it bounds what "the pair runs .8"
  means partition-by-partition.

---

## 3. Next step per unproven item — exact step + kind

| # | Item | Exact next step | Kind |
|---|---|---|---|
| 2.1 | Module execution behaviour | Drive a genuine multi-stream open in the emulator: complete the DSP boot past 0x824D is NOT required first if the BZ pattern is reused — hand-drive the descriptor queue for a second stream's module (as BZ did for #00) and record which DSO lands at vivid base + 0x149C8 and whether export[2]'s Item-1 call then resolves. If no stream-open state can be constructed that places a module there, the item stays closed-by-absence (IQ verdict stands). | Emulator work |
| 2.1b | DSOs #01–#09, #10 field paths | Per-module constructed drives in the IK pattern (measured arguments, pre-stated falsification gates), starting with #10 PEQ driven with real session/stream-open state instead of the zeroed constructed descriptor. | Emulator work |
| 2.2 | ANC kernel / first frame | Blocked behind 2.6 (A4/A5). No emulator step settles it alone; see 2.6 row. Interim emulator step: refresh the flow-disciplined in-flow census of (op2=6, op1=0) sites (~47 known) against the current oy-wt core to confirm no new site with a consumed result has appeared via BF/BZ reach. | Emulator work (census refresh only); settlement needs 2.6 |
| 2.3 | Stream-open load order | A DSP trace source: either the firmware's DSP fault-dump facility if a host route is ever proven, or a worn-buds live session in which multiple streams open in a known order while the host records every observable shadow (CCNI/NVKEY stream-state) — order is inferable only if each open has a distinct host-visible shadow; if it does not, this item is vendor-material-only. State this limit before spending a hardware session on it. | Hardware data (conditional); otherwise vendor material |
| 2.4 | Per-mode gains | Two legs, both required: (a) the 2.5 retest — if modes demonstrably move on hardware, NH's existing stream-state probe design (ancStatus + raw runtime gain bracketed per mode) yields the host-visible per-mode gain set directly; (b) emulator leg stays blocked behind 2.2 for DSP-internal gains. Report (a)'s numbers as host-shadow gains, never as coefficient-RAM values. | Hardware data (a); emulator work blocked (b) |
| 2.5 | ANC no-transition | Controlled retest on the real pair, as NH itself prescribes: buds WORN (in-ear, case open/closed states controlled and recorded), ANC cycle driven by FlyEQ as an independent second client cross-checking the Studio's RACE 0x2100/0x0F/0x09 sets (NG found FlyEQ drives the same surface on this family), readbacks taken from both clients. Worn + FlyEQ moves it → cause was (i) or (iii), separated by which client's readback moves; worn + neither moves it → cause is (ii), .8 set-acceptance, and the next step is the same retest on a .10 pair or after a (maintainer-gated) firmware update. | Hardware data |
| 2.6 | Vendor encodings A1–A6, DIVN.S | Any ONE of: a hardware differential executing the target word with known inputs and an observably consumed result (for A1, the /100 helper at file 0x367BC on negative inputs is the named site — annex §2); a vendor TIE definition / symbolised build; a licensed ISS for this core configuration. No corpus-side step substitutes (Task CC standard). | Vendor material, or hardware data (differential) |
| 2.7 | DSP boot steady state | Emulator: identify the word at RAM 0x046829E8's sibling blockers is DONE (trace hook, dead result — not the blocker); the actual boot wall is A1's 0x824D, so this item inherits 2.6. A task-switching DSP harness (driving the preloader task to completion instead of hand-executing descriptors) is buildable emulator work and would convert the BZ one-off into a repeatable load path — worth doing before any 2.1 multi-stream drive. | Emulator work (harness); wall itself = 2.6 |
| 2.8 | Header 0x48 / clock point / plumbing | Header + clock: vendor material (Airoha configuration databook) only. Plumbing: no step — the dispatch-level model is the boundary analysis's recommended level; revisit only if a corpus artefact names the receive callback. | Vendor material / none |

---

## 4. Bottom line

The DSP side has the strongest *static* assurance in the
programme and the weakest *dynamic* assurance: the module
inventory is closed (exactly 11 DSOs, no 12th, on two
independent real-device images), the on-device DSP code is
proven byte-identical to the corpus except a 6-byte build
stamp — so every static DSP result transfers to the real
pair — and a verified fail-faithful Xtensa core executes the
ANC control path and a genuine single-module load for real;
but no audio frame has ever run, 10 of 11 modules have never
executed their payload paths, per-mode gains do not exist
in any data held, stream-open order is unservable from every
surface in-tree, the one real-hardware ANC exercise produced
no observable transition for reasons the bundle cannot
separate, and every remaining wall (boot at 0x824D,
stream_init at maddn.s, the ANC kernel at 0x601514/a6=1) is
a vendor-encoding question whose result is dead at every
reached site — so the ceiling today is "the DSP's bytes and
control path are exactly what we think they are; what the
DSP *does to audio* is, as yet, entirely unobserved", and
raising it needs the worn-buds FlyEQ retest and a vendor or
hardware differential, not more corpus execution.

Token-savers: rtk 3 calls, ctx 0 calls
