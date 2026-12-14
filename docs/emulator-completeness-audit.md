# Emulator completeness audit — the measurable "100% done and verified" gate

Task CF, 2026-12-14. Audit only: nothing in this document fixes
anything; every gap it names becomes its own task. No personal
names are used; "the maintainer" is the project owner.

The project's sequence gates everything after it — the full C
port, the cleanup pass, the bug hunt, the audio loop, the Rust
port — on "the emulator 100% done and verified". That phrase had
no measurable definition. This audit supplies one: a checklist
(§2) across five dimensions, each item's current status with
evidence pointers (§3–§7), and the ordered gap list (§8). The
method throughout is the project's own: statuses rest on the
censuses, the pinned tests, the fault/timing model documents,
and fresh read-only runs taken for this audit (named where
used). Where a status claim in an older document no longer
matches the tree, this audit says so — one such case is a
defect, reported as the headline in §1.

## 1. Headline defect (new, not a gap): the audio path's status surfaces name a blocker that no longer exists

`emulator/audioBridge.ts`'s `FirmwareAncProcessor` — the
fail-honest surface anyone picking up the audio loop meets
first — states in its class documentation and in the error it
throws that "stream_init dies in the hw_vivid portable layer's
library-not-loaded fatal (the DSP middleware's parameter
registration for hw_vivid_pt_default_function_parameter,
performed by the stream framework's library-load sequence at
stream-open, is missing)". That stopped being true at Task BZ:
the library-load path was identified and driven, the module's
own exports replaced the stub, and the parameter block is
consumed; Task CB then modelled the audio register window, and
stream_init now runs 78,586 instructions and stops at the FP
Newton-step word `maddn.s` at XIP `0x0805D946`
(`dsp-emu/docs/xtensa-execution.md`, Task CB/CC entries). The
processor's one-line `name` likewise names only the MAC word.
The throw itself is correct behaviour — no modelled substitute
is swapped in — but the named blocker is wrong: it sends the
next engineer to chase a solved problem and omits the actual
one. The same staleness, in prose form, sits in two documents:

- `emulator/docs/audio-bridge.md` ("Phase status") claims the
  DSP reset boot "reaches the RTOS steady state" (not true
  since Task BF — the boot faults at instruction 399,892) and
  names as current blockers the undecoded word at RAM
  `0x0427AE38` (identified as `movra` and implemented, Task AV)
  and a density encoding at RAM `0x0468CE78` (the r=4 site,
  identified as `l16ui.n`, Tasks AA/AC).
- `emulator/docs/timing-model.md` §5 repeats the "scheduler
  steady state … zero faults, at a 12M-instruction budget"
  claim for the DSP boot and lists the `0x0427AE38` word among
  what "remains stubbed"; §4 states the third GPT base
  `0xA2130C00` "is not characterised by any … trajectory read"
  — this audit's mapped-boot MMIO log shows the boot reading
  `0xA2130C04/+0x14/+0x20/+0x24` (§4.2 below).

A fourth, smaller instance of the same class: the custom
firmware manifest's generated changes text still says the
S705 "has no census yet" (the S705 census landed in Task BW,
after the last full build regenerated the manifest).

**No new execution defect was found.** Every unknown the audit
probed still faults fail-loud rather than mis-executing, and
the reached-MMIO analysis (§4) found no trajectory depending
on an unmodelled completion contract beyond the ones already
characterised in `emulator/docs/fault-model.md`. The defect
class that *is* live is status drift: four surfaces state
yesterday's blockers as today's. The gate checklist therefore
includes an item (V-3) that makes status truthfulness part of
"verified".

## 2. The gate, defined

The emulator is **100% done and verified** when every item
below is either PASS or an accepted limitation whose argument
the maintainer has seen in this document — and, as the
end-to-end proof, all four of these demonstrations run pinned
in the test suite:

- **D1.** The CM4 genuine boot (S865, mapped configuration,
  genuine state only — no synthetic fill) completes host-init
  and reaches the characterised RTOS steady state.
  **CLAIMED BY MAINTAINER ACCEPTANCE (2026-12-14):**
  host-init never completes on an honest trajectory — its
  only trigger is a fault-class event whose source is proven
  to lie outside both firmware images and the modelled
  environment (B-1) — and the modelled idle (Task DB run B)
  is accepted as the steady state under that named, bounded
  unknown.
- **D2.** The DSP boot runs from reset into its RTOS steady
  state with zero faults.
- **D3.** A virtual-host connection lifecycle runs end-to-end
  on the integrated SoC — connect, the Phase-3 suspects
  (`rhos_retry_check`, `aws_mce_role_scan`,
  `aws_mce_partner_state_update`) observed moving, disconnect
  — which is the precondition for reproducing the
  double-connection bug.
- **D4.** A real audio frame runs through the firmware's own
  per-frame process entry on the DSP and the audio bridge
  reports its measurements.

Checklist (17 items; statuses in §3–§7):

| # | Item | Status today |
|---|---|---|
| I-1 | DSP instruction coverage vs census streams | GAP — evidence |
| I-2 | CM4 instruction coverage vs census streams | **PASS (Task CL)** — decoder differential over all streams; unimplemented set enumerated, zero credible sites (§3.2) |
| I-3 | Boot-region code executes on the core | GAP — work |
| P-1 | CM4 MMIO: referenced families modelled or argued | **PASS (Task CM)** — every reached/referenced family classified CONTRACT / STORE-ONLY / READ-ONLY HW STATE (§4.2); contracts modelled (models 9–14, DWT), read-only inputs argued with settling observations |
| P-2 | DSP MMIO: referenced families modelled or argued | **PASS (Task CM)** — C000 classified and bounded, sibling windows mapped, A-aperture shared with the machine, CCNI symmetry modelled (§4.3); named gaps: C000 +0x11F8 poll, counter rates |
| P-3 | Flash device: every firmware-issued command modelled | **PASS** |
| B-1 | CM4 host-init completes on genuine state | **PASS BY MAINTAINER ACCEPTANCE (2026-12-14)** — **no evidence items remain; the blocker was one event, not evidence, and the modelled idle is accepted as the steady state under the named unknown below**. The 0x1A3 byte is closed (Task DB, 2026-12-14): proven inert in this configuration — its high-nibble field (0x1420994E) has no reader in any image, its low-nibble field's only gated consumer (reader 16's param-0x102 apply) is never exercised because the 0x11D record it gates on is blank, and an 8-value sweep shows the full machine state differing in exactly the two field cells, with 0xF2 reproducing the 0x00 trajectory to the fatal bit-for-bit; any non-0xFF value gives the same boot. Host-init still completes only inside a fatal handler: on the integrated SoC's honest configuration (Task DB run B) it never runs at all, because nothing raises the first fault-class exception. That event is now bounded: not the DUMMYEND search fault (unreachable on an intact boot-region table — Task DB WS1(b)), not a CCNI event (the only modelled one is fatal-by-design — WS1(a)); a fault-class source outside both firmware images during early bring-up. Task DC (2026-12-14) cleared that class's lead mechanism: a complete census of the genuine trajectory (215,739,236 insns, 364 MMIO words) against the firmware's own CKSYS gate timeline (two enable events, insns 3,036,597 and 3,037,660) finds no access-before-enable — every framework-gated block's first use is gate-preceded, every pre-gate block (pin inputs, GPT, the A21E engine, A204) is used with no gate call under the firmware's uniform sequencing discipline — and no access to any address outside the §4.2 families. The bound tightens to the value class: always-readable inputs whose hardware values the model fixes at 0 (the platform-init pin-input bank; store-only status words with unproven reset values, A204 +0x200 the named instance). Task DE (2026-12-14) worked that class bit by bit and closed it: nine of the ten named pin-bank words are firmware-owned config registers (only A203 +0xB30/+0xB60 and A222 +0x300 are consumed inputs); the consumed bits steer configuration only (pin 54's pinmux-apply gate; the pin scan's feature fallbacks — the all-HIGH sweep's delta over baseline is exactly two CKSYS field-setter calls, IDs 26/42), and the maximal divergence (every DIN word all-ones, 700M cycles) produces no fault, no fatal and no host-init entry. A204 +0x200 is firmware-owned (its bit 0 is the calibration's own re-entry guard, set by the calibration itself; the trim fields are consumed branch-free). The bound now sits past the value class: DSP-side inputs a CM4 census cannot see, and the §4.2 store-only status words whose consumed bits were never bit-traced (A208 +0x94/+0x98, A20A +0x414). Task DG (2026-12-14) closed both, and with them the hunt: the three words are bit-traced and dynamically censused (A208 +0x94/+0x98 are firmware-programmed flash-controller driver state — +0x94's consumed bits 0/15/[15:8] steer driver configuration only, and its all-ones sweep retimes the trajectory, fault cycle 1,067,481,984 vs 1,075,968,801, while the only fault remains the firmware's deliberate one; A20A +0x414 is a 3-bit strap read exactly once into a config register, its all-ones sweep bit-identical to baseline), and the DSP-side census (integrated SoC, CM4 frozen after boot, 1,020,918 DSP instructions) finds no DSP-code write into CM4-visible state — the only cross-core write is the SoC-modelled CCNI link-state advance — and exactly four DSP MMIO touches, all DSP-private config space (W 0xA2030C50, W 0xA2130200, W 0xA2130208, R 0xA2130218). Every source class inside both firmware images and their modelled environment is now closed: in-image exception candidates (DB), CCNI events (DB/DD), clock/power gating and absent apertures (DC), the value class (DE), the un-bit-traced status words and DSP-side inputs (DG), and the 0x1A3 byte (DB). The first exception's source lies in analogue/ASIC behaviour outside the digital model entirely. **The maintainer accepted the modelled idle (Task DB run B: the integrated SoC's periodic service-pass loop, 620M instructions fault-free) as the steady state under that named, bounded unknown on 2026-12-14; B-1 and D1 are closed by that acceptance, with the unknown recorded here verbatim rather than modelled away.** Everything else stands (Tasks CR+CS): genuine NVDM areas 0+1 + the CK reconstruction; all nine state restores load |
| B-2 | CM4 steady state characterised | **PASS BY MAINTAINER ACCEPTANCE (2026-12-14)** — **characterised on the integrated SoC; the one missing event is the named unknown of B-1, and the modelled idle is accepted as the steady state**. The CM4-only end state (Tasks CS + CW: waits complete on model 5b, sends plateau at 105,532, then the firmware's deliberate fatal at cycle 1,075,968,801) is superseded: that fatal was an artefact of the uncompleted CCNI link. With the DSP co-running (ROM release, no channel-8 post — the post is fatal-by-design, WS1(a)), the funnel's sends complete (105,543), link-state word 1 advances to 2, the second wait and the health-check fatal never happen, and the boot idles in its periodic service-pass loop for 620M instructions: no fault, no interrupt, no prologue entry, host-init never run, module-state word 0 = 1. That quiescent loop is the characterised end state of every honest trajectory; it is not the real bud's steady state, whose host stack is up — the difference is localised to the single missing first fault-class exception (see B-1). The 0x1A3 stand-in no longer qualifies the characterisation (proven inert, Task DB WS2). A true RTOS idle is still not demonstrated, and §5.1's watchdog caveat stands |
| B-3 | DSP boot reaches steady state | GAP — evidence (I-1) |
| B-4 | S705/S605 boot depth at parity with S865 | GAP — **the work half is DONE (Task CI)**: S705 CM4 erased + mapped pinned, S605 DSP boot pinned; the remaining half is evidence (S705/S605 boot-region captures) |
| B-5 | Virtual host / connection lifecycle (Phase 2–3) | GAP — **attempted (Tasks CU + CW, 2026-12-14); blocker moved one level further out (Task DB, 2026-12-14)**: the completion wait is settled (model 5b) and, on the integrated SoC, the deliberate fatal in the service loop no longer occurs (the CCNI link completes; §5.4). The lifecycle is now blocked at the uninitialised host stack itself: host-init is exclusively fault-prologue-driven (Task CZ census) and no honest trajectory raises the first fault-class exception (Task DB: the DUMMYEND candidate is eliminated as a corpus artefact, the CCNI channel-8 route is fatal-by-design). The remaining blocker is that one bounded event — a fault-class exception from a source outside both firmware images during early bring-up on real hardware (Task DC, 2026-12-14: not clock/power gating and not an absent aperture — the complete bring-up census clears both. Task DE, 2026-12-14: not the value class either — the pin bank's consumed bits and A204 +0x200 are censused and swept, configuration-only; the bound now sits on DSP-side inputs and the un-bit-traced §4.2 status words). Task DG (2026-12-14) closed both classes (see B-1): no source inside either image or the modelled environment remains; the lifecycle's blocker was the same single event, now bounded to analogue/ASIC behaviour outside the digital model; the maintainer accepted the modelled idle on 2026-12-14 (B-1). **Attempted from that accepted steady state (Task DL, 2026-12-14)**: the host stack's lower boundary is mapped and every firmware-defined arrival surface was driven (§5.4). The idle is a sysram framework service loop, not an RTOS idle (SysTick never configured; PendSV/SVCall never entered), running permanently masked at BASEPRI 0x10 (100/100 samples, thread mode), so no interrupt can be taken in this state; its cadence is polled (GPT counter waits; a timed poll of A009 +0x24 bit 0 via helper 0x081D0BFC over the block table at flash 0x0830C904, the bit a stored config word reading 1 throughout). The arrival chain is armed but sourceless: IRQs {1,4,6,14,17,18,19} enabled, the trampoline's handler table (RAM2 0x1420905C) populated (IRQ 1 → the A001 aggregator dispatcher itself), the aggregator status words 0 (model 14: no interrupt source exists). DL's NVIC pends of every enabled non-CCNI IRQ accumulated in ISPR (exactly 0x64052) and were never taken (~20M cycles each); a CCNI channel-0 post never reached its dispatcher — the mask refuses them all. B-5's remaining gap is therefore (1) B-1's single accepted unknown — the host-init completion whose trajectory unmasks and starts the scheduler — inherited, not re-opened, and (2) one model-work item, necessary but not sufficient: an aggregator interrupt source (model 14's named gap), which from this idle would still pend untaken behind the mask. No new evidence item surfaced. Suspects never moved; D3 not claimed |
| F-1 | Integrated dual-core run with real CCNI delivery | **PASS (Task CG)** — register model + ROM release + one genuine end-to-end delivery pinned; DSP framework receive plumbing modelled at dispatch level (§6.1 addendum) |
| F-2 | Timing approximations enumerated and argued | ACCEPTED in part; one work item — **the GPT-rate work item is DONE (Task CH)**; the argued subset stands |
| F-3 | A real audio frame runs (D4) | GAP — evidence (I-1) |
| V-1 | Pins cover every claimed behaviour at claimed depth | GAP — work |
| V-2 | Decoder differentials on both cores | **PASS (Task CL)** — DSP §3.1, CM4 §3.2 |
| V-3 | Status surfaces state current blockers truthfully | **FAIL** — §1 defect |

Headline count: **8 of 17 items pass** (P-3, F-1
since Task CG, I-2/V-2 since Task CL, P-1/P-2 since Task
CM, B-1/B-2 since 2026-12-14 by maintainer acceptance
under the named unknown), one is half-pass (F-2's argued
subset), one fails (V-3), and the remaining 7 are gaps.
§8 orders them by what they block.

## 3. Dimension 1 — instruction coverage

### 3.1 Xtensa DSP (I-1) — GAP, evidence class

The verification side is strong: the core's decoder agrees
with Ghidra's census decode on 85,107/85,183 main-image
instructions (100% on size; the residual is a pre-existing
`or`-vs-`mov` labelling class) and 99.0–99.7% per audio DSO;
all 2,587 main-image death sites decode without throwing;
differential execution vs Ghidra P-code agrees 3/3 on the
coefficient setters (`dsp-emu/docs/xtensa-execution.md`,
Verification). The unimplemented/fail-loud set is enumerated
exactly — every member decodes at its architectural length
and faults on execution:

| Member | Where it sits | Trajectory reach | Settles by |
|---|---|---|---|
| Density r=8 (`0x824D` at XIP `0x0804A7D2`) | 109 in-flow sites S865 / 138 S605 (Task BG census) | **Stops the DSP boot** at instruction 399,892 | Hardware differential on a bit-15-set input with consumed result; vendor TIE reference; symbolised build |
| Density r=9 | 72 in-flow sites S865 / 100 S605 | Not yet reached dynamically | Same as r=8 |
| Density r=5 | 10 in-flow sites S865 / 20 S605 | Unreached; strong hypothesis (`l16ui.n`+2) unconfirmed | A dynamic run of the containing function with a sentinel struct, or a symbolised site |
| `maddn.s` (`0x6A7540` at XIP `0x0805D946`) | 2 credible sites S865, 3 S605 — every one with a dead result (Task CC census) | **Stops stream_init** at 78,586 instructions (from the completed load) | Hardware differential / licensed ISS with a consumed result; the configuration's FP databook page; a corpus site inside a complete div0-seeded sequence (none exists) |
| `divn.s` | No credible site (68 Capstone candidates are repeated data-table words) | Unreached | Same family as `maddn.s`; no corpus pressure |
| MAC word `0x601514` at `0x0806764A` + `0xFE860F` | ~47 in-flow (op2=6, op1=0) sites; the ANC process kernel (file `0x53608`) and the dot-product kernel (file `0x1CCA0`); identical pattern in S605 DSP0 | **Stops the process entry** at 228 instructions (constructed ctx) | Differential execution of the dot-product kernel on a reference implementation (hardware or Cadence ISS) with known buffers; the XtensaTools-14.08 TIE definition |
| Trace-hook TIE word `0x0B74A0` at RAM `0x046829E8` | RTOS task-switch trace hook; FP-compare row's last unallocated slot | Reached on context switches in callLive drives, and is the DSP boot's second stop (instruction ~466,853 in the Task BG scratch run); results dead at every reached site | Hardware differential / TIE reference / symbolised build, at a site where the result is consumed |
| Tranche-11 residue: SYSCALL (×2 census), FLIX (×17), CUST0 (×10), CUST1 (×5) | Census histogram counts (some may be data misdecodes) | One CUST0 is dynamically confirmed: `anc_get_device_by_mic_enum`'s error tail faults there | Per-site identification if a trajectory ever needs one |

Narrowing already on record (so the evidence ask is small):
r=8/r=9 are proven unary halfword register ops with the
extension pair {sign, zero} as the leading candidate
assignment (r=8→sign, r=9→zero as tilts) and a saturation pair
not excluded (Task BG); `maddn.s` has three surviving formula
candidates from its stock Newton-step role (Task CC); the MAC
word is narrowed to an LDINC-role M-register load with the
M-selector field and increment unpinned (Task AV).

### 3.2 CM4 (I-2) — GAP, work class (verification, not semantics)

No member of the CM4 unimplemented set is known to sit on any
trajectory, and the core's correctness has been established
the other way: successive decoder defect groups were found
*by* trajectories and fixed with synthetic pins — two in
Task AH, seven in AH3, the VFP destination class in AH4,
CMN in BI, four groups in BP, the hint/IT decode in BR, the
VLDR/VSTR direction bit in BU (`emulator/docs/
fault-model.md`). What has never been run is the Xtensa side's
standard of proof: **a decoder differential of this core
against a reference decode over the census-visited streams.**
No `decode_check` tool exists for the CM4 (the only one in
the tree is `dsp-emu/tools/xtensa_decode_check.ts`).

The unimplemented set, from the dispatch code
(`emulator/cm4.ts`): the `0xFB00` multiply/DSP group's
sub-opcodes 5 (`SMLALD/SMLSLD`), 6 (`SMMLA/SMMLS`), 7
(`USAD8/USADA8`), D and F fall through to
`UndefinedInstruction`, as do the unenumerated rows of the
other fitted dispatch tables. This audit ran a Capstone
sweep over the S865 census function extents (477,313
census-visited instructions; 11,650 functions) hunting those
families: **zero credible in-flow sites.** The only hits
were one unique `smlald` decode at `0x08315840`, counted in
five overlapping heuristic extents, whose operand pattern
(`smlald fp, r5, pc, r0` amid incoherent neighbours) marks it
as a data table inside the extents, not code. `USAD8`
(the word `0xFB77` named in the fault-model road list)
appears nowhere in the flash-app census streams; if it
exists as code it lives in a RAM-resident image the flash
census does not cover, and the road list already records
that no observed trajectory on either configuration
executes it. The same sweep's coprocessor mnemonics
(`mrc/cdp/stc`, ~15–85 linear hits each) are likewise pool
data misdecodes; the VFP file is handled by `execVfp` and
the exclusive-access monitor is implemented.

So I-2's gap is precisely: *the absence of USAD8-class
surprises is currently an empirical fact about trajectories
run so far, not a proven property of the decoder over the
census streams* — and the RAM-resident images (sysram, RAM2)
have no census stream coverage at all for this question.
The work: a CM4 decode-check in the Xtensa tool's mould
(core decode vs Capstone over the three app censuses'
visited streams + the boot-region census), and a visited-
stream extraction for the two RAM images from a boot trace.

**Resolution (Task CL, 2026-12-14): CLOSED.** The tool is
`emulator/tools/cm4_decode_check.py` (+ the core-side
classifier `emulator/tools/cm4_classify.ts`): the core
records the mnemonic its dispatch leaf executed
(`Cm4Core.lastDecode`), and the tool compares name, length
and accept/undefined classification against Capstone
(Thumb + M-class) over six streams — the three app
censuses' visited streams re-derived with the census
tools' own `run_census()` and checked to reproduce the
shipped census JSON exactly (function and visited counts),
the boot-region stream (CFG traversal seeded from the 149
census entries), the RAM-resident visited stream extracted
from the S865 mapped boot trace (3,316 unique executed
sites: 1,991 sysram + 1,325 RAM2, over 11,723,829 RAM
steps to 2M instructions past the assert entry), and the
exhaustive 16-bit encoding space (59,392 non-prefix
halfwords). Results: size agreement 100% on every stream;
mnemonic agreement 459,553/477,313 (S865), 450,837/468,100
(S705), 455,905/473,178 (S605), 8,815/9,108 (boot),
3,245/3,316 (RAM), 58,062/59,392 (enc16) — the residual
on each stream is accounted classes only: labelling
differences (alias names for the same encoding, e.g.
ORR-with-Rn=1111 vs MOV, STMDB sp! vs PUSH.W; 17,651 on
S865), both-undefined encodings (UDF), and
expected-undefined families (below). Any unaccounted class
fails the tool.

The differential found real defects the empirical record
had missed, all fixed with synthetic pins in
`emulator/cm4.test.ts` (Task CL describe block) and no
trajectory re-pin (the pinned boots are unchanged):
ADDW executed as AND and SUBW threw (334 + 84 credible
S865 sites); ORN dropped its Rn operand (89 sites);
UXTAH/UXTAB threw and SXTAH executed as LSL.W;
shift-by-register S forms threw; register-offset
LDRSB/LDRSH executed as LDRB/LDRH (an executed RAM site);
VLDM/VSTM executed as VMOV two-register (an executed RAM
site); VMOV register/immediate, VABS/VNEG/VSQRT,
VCMP/VCMPE-with-#0, VFMA/VFMS/VFNMA/VFNMS, VMLA family,
VNMUL (executed as VMUL), VCVT fixed-point and
float<->float were unimplemented or misdecoded in
coherent float code; VMRS swallowed odd-destination VNEG;
USAT was eaten by the MSR decode; and three encoding
spaces were over-claimed (generic coprocessor, NEON
FC–FF, and the FB long-multiply rows' dual occupants),
so pool-data words dispatched as VFP/load-store/long-
multiply instead of failing loud. The audit's premise
that the unimplemented set had no credible sites was
therefore wrong in scope: its sweep hunted only the
0xFB00 families. With the fixes, the remaining
unimplemented set is enumerated exactly and has **zero
credible sites on every stream**: the FB occupants
SMMLA/SMMLS (sub-opcodes 5/6), USAD8/USADA8 (7),
SMLSLD (D), SMLALD (C with hw1[7:4]=1100 — one data-table
site per census, the §3.2 site above), UMAAL (E with
hw1[7:4]=0110), and sub-opcode F; generic coprocessor
(CDP/MCR/MRC/STC/LDC families — every site a pool-data
misdecode, typically hw1=0x0830); and NEON (singleton
incoherent-operand misdecodes). USAD8 in particular
appears nowhere in any stream, RAM included. The
exhaustive 16-bit stream additionally proves the
accept/undefined boundary for that space (1,090
both-reject encodings; the one kept over-acceptance is
BLX with SBZ low bits, recorded in the tool).

### 3.3 Boot region (I-3) — GAP, work class

The machine resets at the CM4 application entry
(`CM4_ENTRY = 0x081CA000`, `emulator/machine.ts`); the
first-stage bootloader in the boot region (phys
`0x3000–0xC4F0`, 149 census functions,
`decomp/census-bootregion.json`) is **never executed** — the
region reaches the app only as data (the registry page) and
its bytes are verified by the source build's byte-exactness
gate, not by running them. "100%" either includes executing
the bootloader from its own entry under the pre-app machine
state (work: characterise that state — the movers' contract
is already documented in `docs/boot-region-dossier.md`) or
explicitly accepts that the emulator's remit starts at the
app entry. This audit records it as a work gap with that
acceptance as the maintainer's alternative.

## 4. Dimension 2 — peripheral / MMIO coverage

Method for this dimension: two fresh censuses run for this
audit. (a) *Referenced set* — for the CM4, LDR-literal and
MOVW/MOVT materialisations of MMIO-band addresses over the
S865 census function extents (Capstone; the RAM-resident
images' pools are not in the flash census — Task AZ's manual
census counted 46 literal pools referencing the op-block
base across the four images, 18 of them in the flash app;
the RAM images' pools are simply outside the flash census's
scope); for the DSP, L32R literals walked with the
core's own decoder over the census's class-1 extents
(13,976 L32R in the main image). (b) *Reached set* — the
machine's first-touch MMIO log over the pinned mapped and
erased boots and the synthetic-state exploration run, and
the Xtensa core's MMIO access log over the DSP boot +
`anc_init` drive.

### 4.1 Modelled set (both cores) — updated Task CM

CM4 models 1–15 (`emulator/peripherals.ts`, contracts in
`emulator/docs/timing-model.md` §4): GPT channel counters
`0xA2130x18` (x = 0..4) + common status page; engine
`0xA21E0000`; CKSYS `0xA2020000` switch bits; subsystem family
`0xA0040000/0xA0050000/0xA0060000` ready status; upload block
`0xA2110000` settle status; operation block `0xA0070000`
(request/acknowledge, SPI window, modelled flash — P-3);
CCNI `0xA2200000/0xA2210000` including the DSP-side doorbell
(model 15); A208 commit busy bit (model 9); A21F
status/set/clear banks (model 10); A224 power handshake
(model 11); A00C settle status (model 12); A002 busy bit
(model 13); A001/A00A interrupt-status bases and A205
identity/status registers (model 14). The DWT block
`0xE0001000` is mapped in the machine (CTRL NUMCOMP,
CYCCNT, comparator store-and-return). DSP: GPT channel
counters; store-and-return windows `0xC9010000` (AFE),
`0xC0000000` (+0x0..+0x1FFF), and the sibling instances
`0xC9000000/0xC9020000–0xC9050000` (+0x0..+0x1FFF each),
with the rest of C-space fail-loud on read and write;
RER/WER stored-and-read-back. In the integrated SoC the DSP
core's whole `0xA0000000` aperture routes to the machine's
bus, so both cores address the same modelled registers and
generic store (before Task CM the DSP side had a private
shadow store and DSP-initiated CCNI sends silently vanished).
Generic MMIO/PPB/cache accesses are lane-accurate (Task CM
fixed sub-word clobber/full-word reads), and both cores keep
a non-saturating first-touch MMIO summary.

**P-3 — PASS.** (Unchanged from the original audit.) The
modelled flash answers every command the firmware issues
(RDID, RDSR, RDSR2, WREN/WRDI, Page Program with NOR
semantics and page wrap, Sector/Block/Chip Erase, Read
Security Register) at the firmware-proven execution point
(the finalise commit posting, Task BM). The Program/Erase
Security Register commands exist in the chip-info table but
provably have no issuer anywhere in the image — correctly
unmodelled.

### 4.2 CM4 MMIO triage (P-1) — PASS (Task CM)

Method re-derived: first-touch/access census over the pinned
mapped boots (S865/S705/S605: the same 23 families, 244
unmodelled aligned registers before this task; counts below
are S865 mapped, pre-assert genuine trajectory, synthetic
run byte-identical for these families) plus literal-pool /
MOVW-MOVT censuses over the S865 census extents (11,650
functions reproduced) and the sysram/RAM2/boot-region images,
with owner-function disassembly per family. Classes:
**CONTRACT** (poll/handshake — modelled), **STORE-ONLY**
(write/read-back of own values — generic store proven
sufficient), **READ-ONLY HW STATE** (hardware-produced value
read as 0 or a code-proven constant today; risk + settling
observation named). Mixed families are split by subrange so
every row carries exactly one class.

Headline defects found and fixed: (1) generic MMIO/PPB/cache
sub-word accesses clobbered sibling bytes on write and
returned the whole word on read — reached sites
(`0xA2030C50`, `0xA212056A`, GPT page byte RMW) survived only
because sibling bytes were 0; now lane-accurate everywhere,
including modelled registers. (2) DWT `0xE0001000` was
unmapped and BusFaulted (this audit's "generic PPB store"
was wrong); the watchpoint setter `0x081CECDC` and
crash-dump path `0x082681EC` now run against a mapped DWT.
(3) The DSP shadow aperture (see §4.1/§4.3). No pinned
trajectory depended on an unmodelled contract beyond the
idle-zero readings below; the A208/GPT-status polls were
satisfied by stored 0 and are now modelled contracts. The
A208 model's busy-bit posting re-pinned the boot totals
(assert entry +53,976 instructions from commit-poll spins;
qualitative pins unchanged — see fault-model.md Task CM
addendum).

| Family / subrange | Class | Evidence (owners, traffic, trajectory point) | Disposition |
|---|---|---|---|
| `0xA2080000` +0x74 bit 8 | CONTRACT | 389 accesses (238r/151w), insn 3.51M–10.56M; commit helper `0x081DE118` RMW-sets bit 0, wait `0x081DE0A4` polls bit 8 clear; 62 commit triples (the audit's "read 197×" is 62× read/write/poll, not a spin) | Model 9: bit 8 posted 10 µs per commit, masked from store |
| `0xA2080000` config | STORE-ONLY | Cluster `0x081DE0A4–0x081DF0DC`; channel words +0x40..+0x4C, mode +0x00, bulk init `0x081DEB70`; reads are read-back/dump | Generic store proven sufficient |
| `0xA2080000` +0x04/+0x94/+0x98 | READ-ONLY HW STATE (+0x04); FIRMWARE-PROGRAMMED (+0x94/+0x98) | Getter `0x081DE294`, status-ish +0x94, halfword table +0x98 (`0x081DEAC0`); read-before-write as 0. Task DG (2026-12-14) corrects the +0x94/+0x98 reading: both are flash-controller driver state, not hardware status — the block init `0x081DEBAC` zeroes both, thunk `0x081DE8FC` programs +0x94 (consumed bits: 0, 15, [15:8], all inside the driver cluster), and the engine `0x081DEAC0` read-modify-writes the +0x98 table from its arguments, steering no branch. Dynamic census: +0x94 6 accesses (first read insn 3,511,111, value 0 — the reset value is sampled before programming); +0x98 16 accesses (first write insn 7,035,050). The all-ones +0x94 sweep produces no new fault class | Reads 0; +0x94/+0x98 settling: closed (Task DG) — driver-internal state; +0x04 unchanged |
| `0xA2030000` pin inputs +0xB30/+0xB60 | READ-ONLY HW STATE | 141 accesses (93r/48w); sysram pin helper `0x04000C48` op 0 reads input bit; +0xB30 23×, +0xB60 25×, never written | All pins read 0. Task DE (2026-12-14): these two plus A222 +0x300 are the ONLY consumed DIN words (the other three DIN words are never read; nine of DC's ten named bank words are helper config registers, not inputs). Consumed bits steer configuration only — pin 54's pinmux-apply gate and the pin scan's feature fallbacks; the all-HIGH sweep (every DIN word all-ones) is fault-free with no host-init over 700M cycles. A pin-state surface would change configuration outcomes, not the D1 bound |
| `0xA2030000` pin config +0xBxx, +0xC50 | STORE-ONLY | Helper ops 1/2 RMW-set config bits; +0xC50 byte toggle in `0x081E1900/0x081E1160` | Generic store; byte site now lane-accurate. Task DE: bring-up writes no per-pin mux/pull state at all (60 writes, all helper RMW + the two named) — pin electrical config is first-stage state |
| `0xA2220000` pin input +0x300 | READ-ONLY HW STATE | 45 accesses (31r/14w); same pin helper, pins 0x80–0xD0 banks; +0x300 read 8× never written | Pins read 0; Task DE: consumed by the same pin scan — see the A203 pin-input row |
| `0xA2220000` +0x200/+0x204, pin config | STORE-ONLY | Sysram field setters `0x0400111C–62`, RAM2 getters `0x14200252–74` read back stored fields | Generic store proven sufficient |
| `0xA2130x00` channel pages | STORE-ONLY (config) + CONTRACT (counters) | Setup `0x04000AC4` base `0xA2130000+(ch<<8)`; ch3 page 14 accesses in one burst; counters +0x18 each channel | Model 1 generalised to ch 0..4 counters; config generic |
| `0xA2130C00` +0x20/+0x24 | CONTRACT | Setup polls channel bit clear in both (unbounded), never writes them; +0x04/+0x14 RMW-clear ack/mask | Status hardware-owned 0 (no expiry source yet); ack/mask store-and-return. Settling: GPT expiry/IRQ modelling must post these bits |
| `0xA2040000` | STORE-ONLY | 86 accesses (46r/40w); RAM2 calibration `0x142007D6` field-programs +0x200/+0x204, toggles +0x08 bit 24 around measurement call | Store sufficient. Task DE (2026-12-14) corrects the earlier reading: +0x200 bit 0 is NOT a hardware flag — the calibration's entry guard tests it (lsls #31) and the calibration SETS it itself before trimming; the model reproduces the lifecycle (read sequence 0 → 1 → SAR progression → 0x3F1F0101; re-entry skips). The trim fields [29:24]/[20:16] are consumed branch-free (logged + published); the SAR measurement (`0x142002BC`) is timer-based, so the converged values are model-dependent — a value divergence that steers nothing. +0x100 bit 0 gates the scan's A204 power step (`0x142003E0`): a bounded bit-clear sequence, inert at 0 |
| `0xA2050000` +0x04, +0x28/+0x38 | READ-ONLY HW STATE | 2 reads of +0x04 (insn 3.04M/3.06M); RAM2 `0x1420015C` ack sequence only if bit 0 set; `0x14200124` compares IDs to `0x0DE517AB`/`0x0F1FAA4E` | Model 14: IDs modelled as the code-proven constants; +0x04 reads 0 until a source exists. Task DE: `0x1420015C` is the pin scan's A205 fallback, called in every configuration; its bit-0 gate guards a bounded bit-clear sequence in its own block — value-class, steering nothing toward a fault |
| `0xA2090000` | STORE-ONLY | Reset writes +0x00/+0x04/+0x84/+0x0C (unlock)/+0x30; +0x04>>16 read back as clock divisor `0x081CFB86`; +0xD4 mailbox poll `!=0x12345678` satisfied by 0 | Generic store proven sufficient |
| `0xA20A0000` +0x414 etc. | READ-ONLY HW STATE | 1 read +0x414 & 7 merged into A208 config (`0x081DEC90`); refs +0x200/+0x444/+0x720/+0x730. Task DG (2026-12-14): +0x414's only reader in the image is `0x081DEC90`; only bits [2:0] are consumed, merged into bits [7:5] of A208 +0x50 (one dynamic read, insn 8,275,816, value 0; +0x50 written 0xD3F10000 at insn 8,275,841); no branch reads the field back, and the all-ones sweep is bit-identical to the baseline trajectory | Strap bits read 0; settling: closed (Task DG) — the value steers nothing |
| `0xA20B0000`/`0xA20C0000` | STORE-ONLY | 7w/9w one burst insn 3.06M; leaf setters `0x081E1CE4–0x081E1D84`; static owners `0x0829815C`, `0x081CE970` cluster | No reads; generic store sufficient |
| `0xA2010000` | STORE-ONLY | 1 write +0xA00 (`0x081D6E80`); static +0x08=3 | Generic store sufficient |
| `0xA2120000` | STORE-ONLY | 9w/8 addrs; strobe writers `0x081CC568/0x081CC5F4`, sysram twins; no reads anywhere | Generic store; byte strobe now lane-accurate |
| `0xA2110000` beyond model 6 | STORE-ONLY | Upload ports +0x330/+0x334 ≈1,469w each; other reads are own-write echo or log-only (+0x808); static span wider (power fn `0x081E1200` cluster) | Generic store proven for boot; power cluster is next-trajectory risk, A224 half now modelled |
| `0xA0040000` remainder (+0x20 etc.) | STORE-ONLY, except +0x20's completion bits: CONTRACT (model 5b) | 21 regs; commit helper writes +0x04 3,932×; handler poll loop reads +0x20/+0x28 pair (model 5 status) | Config generic; status modelled (model 5); +0x20 completion modelled (model 5b, Task CW): bits 16/0 are hardware-owned — kind 1 armed by bit 8 of the +0x48 word, kind 2 by byte +0x20 = 1, disarmed by byte +0x20 = 0 / the reset zeroing; an armed kind's bit posts after the span settles. A005/A006 same family via table (A006 reached by Task CW's boot) |
| `0xA0070000` +0x04 bit 0 | READ-ONLY HW STATE | 410 reads, always 0; start helper conditions one committed bit on it; bootloader manages the flag | Reads 0, conditional not taken; settling: bootloader-state capture |
| `0xA2020000` remainder | STORE-ONLY | 15 regs, 214r/144w; CKSYS config RMW (+0x230/+0x270/+0x404…), +0x260 poll satisfied by stored 0 | Model 4 covers switch bits; remainder generic |
| `0xA21E0000` remainder | STORE-ONLY | 12 regs; engine config + byte writes +0x14; dump reads | Models 2/3 cover contract; remainder generic, lane-accurate |
| `0xE0180000`/`0xE0190000` cache/MPU control | STORE-ONLY | 39 regs; region programming read back as stored addresses (e.g. `0x08408000`); writes `0x081D02F6`, reads `0x081D027A` | Generic store lane-accurate + first-touch logged; no poll on hardware state found |
| PPB `0xE000E000` SCB/NVIC/SysTick | CONTRACT (modelled) | 21 regs reached; exact-register dispatch in machine | Modelled; sub-word lane-accurate; logged |
| DWT `0xE0001000` | CONTRACT (modelled) | Setter `0x081CECDC` gates on CTRL>>28 NUMCOMP; crash dump reads COMP/FUNCTION | Mapped: NUMCOMP=4 modelled, CYCCNT counts, comparators store |
| Vendor PPB `0xE0101000`/`0xE0101004` | READ-ONLY HW STATE | Exactly one referencing instruction in the S865 app image (`0x081E56DE`, diagnostic fn `0x081E5678`), log-only consumer; no writer in the app or boot-region images (Task CW census) | Routed to the PPB read path, reads 0 — same disposition as the GPT status-page words |
| `0xA21F0000` | CONTRACT | Unreached; sysram set/clear helpers verify by status read-back (store-and-return fails every set) | Model 10 exact W1S/W1C + DSP pending banks |
| `0xA2240000` +0x44/+0x4C | CONTRACT | Unreached; power fn `0x081E1200` write-1/poll-0x101, write-saved/poll-0, unbounded | Model 11 handshake |
| `0xA00C0000` +0x80/+0x84 | CONTRACT | Unreached; `0x081D7010` polls +0x80 nonzero unbounded, result +0x84>>3 | Model 12 settle status; result reads 0 (no provable source) |
| `0xA0020000` +0x04 bit 4 | CONTRACT | Unreached in app (bootloader refs ×17); `0x081DA838` polls bit 4 clear unbounded, firmware sets it | Model 13 busy bit |
| `0xA0020000` data +0x1040/+0x10C0.. | READ-ONLY HW STATE | Read into structs by config cluster `0x082667F0–0x08266914` | Reads 0; settling: drive the driver / hardware dump |
| `0xA0010000`/`0xA00A0000` status base | READ-ONLY HW STATE | Dispatchers `0x081CC8E0/0x081CC874` dispatch per set bit; ack via channel regs/+0x78 | Model 14 hardware-owned 0 until an interrupt source exists |
| `0xA001/A00A` config +0x74 etc. | STORE-ONLY | Init/channel-enable writes, RMW field setters | Generic store sufficient |
| `0xA00D0000` | STORE-ONLY | RMW field setters `0x081FD31C/32C`, config/log cluster; no polls | Generic store sufficient |
| `0xA2230000` | STORE-ONLY | Write-only config (CCNI registration, context save/restore); no poll/read-before-write | Generic store sufficient |
| `0xA2060000` | STORE-ONLY | 11 refs, cluster `0x081CE440–0x081CE67C`: +0x18 field [24:16] RMW compare/increment vs RAM threshold, +0x14 field set; boundary doc names `0xA2060014` dcxo_pwr_ctrl | Read-back of own fields; generic store sufficient. Initial field value on hardware unknown — no poll depends on it |
| `0xA20F0000`/`0xA20F1000` | STORE-ONLY | 2 refs, owner `0x081F3CF4`: table bases indexed load/store by argument | Data-window shape; generic store sufficient |
| `0xA2070000` (CM4 refs) | STORE-ONLY | DSP-owned block (see §4.3); CM4 literal refs only | Shared aperture: same cells both cores |
| Erased-boot wild read `0x54200000` | — (not a family) | 1 read at insn 3.39M in erased-registry search | Generic MMIO aperture returns 0; recorded as aperture risk: the 0x40000000–0x60000000 / 0xA0000000–0xB0000000 decode is wider than the referenced set, so wild accesses read 0 instead of faulting. Narrowing needs a referenced-set bound proof — future work, not a trajectory dependence today |

### 4.3 DSP MMIO triage (P-2) — PASS (Task CM)

Method re-derived: L32R walk over class-1 census extents
(3,945 extents, 85,183 insns) reproducing the audit counts
exactly (13,976 L32R; A207 72/48, A001 21/12, A202 5/5,
A203 8/4, A211 13/10, A21F 4/4, A220 2/1, A221 3/2, A222
1/1, A223 4/2, C900 9/8, C902–C905 1 each, C000 491/210;
C901 367/177 at this scope vs 239/111 at Ghidra scope),
register-provenance trace + owner disassembly, reached set
from the pinned DSP boot / anc_init / stream drives.
Class-1 counts are a floor (class-1+3 is larger); computed-
address accesses are census-invisible; DSO literals exist
for A001/A202/A211/A21F/A220/A221/A222 (module-side use not
separately triaged — same registers, same classes).

Headline defects found and fixed: (1) `0xC000xxxx` is a
genuine register block (491 refs; region-6 identity mapping
proves physical addresses), previously unmapped — now a
bounded store-and-return window with named contract gaps.
(2) The DSP `0xA0000000` aperture was a private shadow
store: CCNI doorbell/busy and every shared A-family
diverged from the CM4 machine — now routed to the machine
in the SoC, with the DSP doorbell modelled (model 15).
(3) `0xA2130418` read a frozen 0 on the DSP — all GPT
channel counters now run. (4) The 4096-entry chronological
`mmioLog` saturated on GPT polls and dropped later first
touches — a non-saturating first-touch summary now sits
beside it. (5) Write-first accesses to unmapped C-space
silently allocated sparse pages — guard ranges now fault
both ways.

| Family / subrange | Class | Evidence | Disposition |
|---|---|---|---|
| `0xA2070000` +0x100 bank | STORE-ONLY | 72 refs/48 regs; fn file `0x29280` blind config writes (ANC OMIX switch path), sole +0x110 read is log-only; no polls | Generic store correct; config has no audible effect (control-flow only, as C901) |
| `0xA2070000` +0x200 bank | STORE-ONLY | All accesses via RAM helper `0x04280868` masked-field setter shape; no reads/polls | Store correct given RMW read-back. Settling: decode `0x04280868` on booted core to close the setter inference |
| `0xA0010000` (+A00A sibling) +0x00 | READ-ONLY HW STATE | Init file `0x17678`, ISR-like `0x17718` dispatches on bits 2/3; config writes elsewhere | Model 14 zero status (shared cells); pending events unrepresentable until a source exists |
| `0xA2020000` DSP side | STORE-ONLY | Fn file `0x270DC` clock-switch writes + delay, no poll; dump reads | Shared with CM4 model 4 cells now |
| `0xA2030000` DSP side | STORE-ONLY | IRQ-enable RMW-OR +0xB20/+0xB80 (file `0x17AD4`), +0xC51 byte reached in boot | Shared cells; enable masks store |
| `0xA2110000` +0x104–0x110/+0x7F0/+0x7F4 | READ-ONLY HW STATE | Idle/power fn file `0x13F0`, log reads reached in boot; +0x7F0=0 takes convergent path | Reads 0; settling: hardware dump / power-state drive |
| `0xA2110000` +0x810/+0xCBC/+0x1030 | STORE-ONLY | Power-state command codes 147/150/151/153 around WAITI; no poll | Generic store; WAITI idle honest |
| `0xA21F0000` DSP pending | CONTRACT | Fn file `0xF9C` pending/clear/re-read loop | Model 10 pending banks; reads 0 until interrupt delivery posts bits |
| `0xA2200000`/`0xA2210000` CCNI | CONTRACT | Send file `0x17840`, RX scan `0x1F35C`, getter `0x177D0` | Models 8/15, shared cells; DSP sends deliver, busy/pending real |
| `0xA2220000` +0x320 | STORE-ONLY | Third IRQ-mask bank, RMW-OR ch 128–147 | Shared cells; generic store |
| `0xA2230000` DSP side | STORE-ONLY | Idle/power writes +0x1C/+0x10 around WAITI | Generic store sufficient |
| `0xA2120B04` | READ-ONLY HW STATE | 1 ref, bit-test branch file `0x2DE88` | Reads 0; settling: drive owner |
| `0xA213xxxx` DSP side | CONTRACT (counters) / STORE-ONLY (config) | 31 refs; +0x218/+0x418 counters, config banks | All channel counters run at proven rate |
| `0xC9010000` AFE | STORE-ONLY | 367 refs/177 regs class-1; setter RMW dominant; loop-contained reads in larger set are bounded uploads/getters, no unbounded poll found at either scope | Store-and-return span adequate (max offset 0x1638); census basis corrected in dsp-emu/docs/peripheral-model.md |
| `0xC9000000` | STORE-ONLY + READ-ONLY counters | 9 refs/8 regs; +0x74 enable shape as A001, counter pair +0xA2C/+0xA30 subtracted | Window mapped store-and-return; counters read 0 — settling: hardware dump |
| `0xC902/C903/C9040000` | STORE-ONLY (presumed instance bases) | Selector file `0x271A4` returns base by arg; callers deref computed offsets | Windows mapped +0x0..+0x1FFF mirroring C901; settling: caller census for dereferenced offsets — accesses past span fault loud |
| `0xC9050600` | READ-ONLY HW STATE | 1 read passed to log call | Window mapped; reads 0 |
| `0xC0000000` +0x0–0xFFF | STORE-ONLY + READ-ONLY status | 246 refs; setter-programmed control, status reads +0x10/+0x40–48/+0x80 | Window mapped store-and-return; status reads 0 |
| `0xC0000000` +0x1000–0x15FF counters | READ-ONLY HW STATE | 227 refs; counter clusters +0x1130–0x1170/+0x1230–0x1270 read in pairs, subtracted/divided (rate math); dump fn reads wholesale | Counters read 0 (no elapsed time); settling: hardware/UART dump for rates |
| `0xC00011F8` status poll | CONTRACT (gap named) | Fn file `0x24F34` polls low field == 241, ≤1000 tries + delay, then dump + assert | Not modelled (no provable trigger/value source): stored 0 spins the bound and takes the assert path visibly. Settling: stream/ANC drive reaching it, or hardware dump of the 241 state |
| `0xC0000000` ≥+0x2000 | Unclassified — fail-loud | 18 refs; stride-0x900 values passed in pairs to fn XIP `0x0805DF80`, coefficient-table-shaped or Q-constants | Deliberately unmapped, guard faults both ways. Settling: argument-use census of `0x0805DF80` |

## 5. Dimension 3 — boot completeness

### 5.1 CM4 (B-1, B-2)

The genuine furthest point (mapped configuration, corpus
state only): host-init's factory-config chain asserts at
the line-501 site — assert entered at instruction
7,809,092; the run is then budget-bound at 66,135,342
instructions in the handler-context poll loop
(`emulator/docs/fault-model.md`, Task BR addendum). The
ordered blocker list for D1:

1. **The flash part's security registers (768 bytes).**
   The asserting reader requires one non-`0xFF` factory
   byte at register 2, offset `0xA3` (Task BN). The model
   of the `0x48` read command is done; the *contents* are
   genuine state no corpus artefact holds and no host route
   can read (Task BO proved the firmware exposes none).
   **Settling evidence: an external SPI read of the
   physical part.** Evidence class.
2. **The live NVDM area's AB15 records `20F5` (321 B) and
   `20F6` (161 B).** Behind blocker 1, the synthetic-state
   trajectory completes host-init's three persistence
   saves (Task BU) and dies in the state-restore loader's
   check for `20F5` — absent from the FOTA template
   segment, necessarily present in a provisioned bud's
   live area (the loader is fatal-on-absence at every
   boot, Task BV). **Settling evidence: the Studio NVDM-
   area capture** — the dumper button, device seed and
   `setNvdmArea()` all shipped in Task BT; the capture
   itself is a maintainer action in an ordinary session.
   Evidence class.
3. **Host-init completion itself** — the marker (chain
   return / task exit / state flag) is still unidentified
   because no trajectory has passed the loader (Task BV).
   Work class, unblocked the moment 1+2 land.
4. **Steady state (B-2)** — not reached in any
   configuration: no RTOS idle has been observed; the
   current end states are the handler poll loop (genuine)
   and the loader assert (synthetic). Behind 3. One
   component is already named: the machine's watchdog
   model is off by default and its register base is
   UNKNOWN (`emulator/machine.ts`) — on hardware the
   handler-context poll would presumably end in a watchdog
   reset, and a running stack's steady state includes
   petting it. Identifying the watchdog block from the
   firmware's own call sites is work; until then the
   steady-state item cannot be fully verified even after
   host-init completes.

### 5.2 DSP (B-3)

The DSP boot stops at instruction **399,892** on the r=8
word (§3.1), pinned in `emulator/xtensa.test.ts`. (The
pre-BF "RTOS steady state at 12M instructions" was an
artefact of the PS_WOE defect: the chain leading to the
helper destroyed its own window first.) With r=8/r=9
provisionally implemented as the extension pair in a
scratch run, the boot advanced to 466,853 and stopped at
RAM `0x046829E8` — the word Task CB later characterised
as the trace-hook TIE op (§3.1), whose results are dead
at that site but which the core still cannot execute.
So the boot has (at least) two instruction blockers in
sequence — r=8, then the trace-hook word — both
evidence-class; the scratch trajectory is a result about
their order, not a pin. Behind the boot,
streams are created on demand: neither `anc_init` nor the
stream init runs during boot (pinned), so D2's steady
state does not by itself exercise the audio path.

### 5.3 The other models (B-4)

- **S605 CM4**: erased-configuration boot pinned to the
  same handler poll loop as S865's erased run (67,455,108
  instructions; `emulator/cm4.test.ts`, Task BL/BR), plus
  placement and reach-main pins. No mapped configuration
  exists — it awaits an S605 boot-region capture (the
  registry code and format are census-confirmed in its
  image, Task BH; the capture is the same Studio button,
  on an S605 bud). Evidence + work.
- **S705 CM4**: **RESOLVED in part (Task CI).** Both
  configurations are now pinned in `emulator/cm4.test.ts`.
  Erased: reaches main (0x0825DD34), the ungated search(3)
  faults on 0x1C20B998 (probe at 0x081E5A7A), and the
  MemManage handler ends in the same poll loop as its
  siblings (66,919,332 instructions, budget-bound) — full
  parity. Mapped (the S865-capture boot region; no S705
  capture exists): the index builds (count=11, six keys),
  host-init is entered once, and the run reaches the same
  line-501 calibration assert (deliberate 0xFFFFFFF1 store
  at instruction 17,240,040) — with two recorded model
  differences: bring-up performs 584 registry searches
  (S865: 16, all before the crash), and the handler
  completes into the poll loop in the UsageFault context
  instead of parking on its WFI (budget-bound at
  63,824,061). Remaining for B-4 parity: an S705
  boot-region capture (evidence, the same Studio button).
- **S605 DSP**: **RESOLVED in part (Task CI).** The reset
  boot is pinned in `emulator/xtensa.test.ts`: window
  exceptions 10/8 and 48 TLB writes (the S865 counts
  exactly), stopping at instruction 543,319 on the SAME
  density word 0x824D as S865's boot stop, at XIP
  0x0804C49A — the Task BG evidence gate, confirmed on the
  second image. Two findings ride along: the corpus's
  extracted `dsp0_s605` file was a truncated 0xA8000 prefix
  of the mover-proven 0xBE000 segment (booting it stopped
  at 95,077 on a read past its end — a corpus extraction
  defect; the file has been regenerated from the raw image,
  prefix-verified, and the test slices the segment from the
  raw at the proven length); and anc_init is not driven on
  this segment because its entry address there has not
  been established — S865's address does not transfer by
  assumption.

### 5.4 Virtual host (B-5)

Phase 2 has not begun and cannot truthfully begin until
D1: every run to date — genuine, erased, synthetic —
reports the Phase-3 instrument's suspects at 0/0/0 and
channel sends frozen (9 genuine; 22 on the synthetic
trajectory) because no connection lifecycle exists yet.
The instrument itself is armed and its milestone semantics
are corrected on record (the "host-init entry" breakpoint
fires once, in the fatal handler's re-dispatch — Task BP).
This item is the gate's reason for existing: D3 is the
double-connection reproduction's precondition.

**Attempt (Task CU, 2026-12-14): D3 was attempted from
the run-C steady state and is blocked one step before
the lifecycle, at a named cause.** The state Task CS
called the quiescent thread-mode poll is, dissected, a
non-returning subsystem completion wait: the dispatcher
at 0x081CB774 (6,819 calls over the boot) enters its
waiter at 0x081CBC74 exactly once (instruction
207,570,885) for a subsystem-0 (0xA0040000) transfer —
0x800 bytes on the buffer at 0x0428F2D4 — and the wait
polls hardware-posted completion bits in the block's
+0x20 register (state byte 1 at RAM2 0x1420904F wants
bit 16) that model 5 does not post (it posts only
+0x28 bit 5; +0x20 is STORE-ONLY — §4.2's row for this
block already names this poll loop). The wait has no
timeout and runs at BASEPRI 0x10, which masks the
entire enabled IRQ set {14, 17, 18, 19} (priorities
0x70/0xA0/0xF0/0x50), so the RTOS never reschedules:
sends frozen at 105,532, no writes to the AWS global
or RHOS context after instruction 20M, suspects and
every AWS/RHOS/GAP event entry at 0 over 700M cycles.
A labelled counterfactual (hand-posting the bit in a
scratch run) releases the first wait only to expose a
second wait of the same family and a BusFault on an
unmapped read at 0xE0101000. The block is below
pairing/authentication: the evidence's synthetic
identity material is never reached. Settling work:
the subsystem family's +0x20 completion contract, read
off the dispatcher's callers, or a hardware trace of
+0x20 across a subsystem transfer. Pins:
`emulator/d3Lifecycle.test.ts`; full record in the
Task CU addendum to `emulator/docs/fault-model.md`.

**Attempt (Task CW, 2026-12-14): the completion wait
is settled; the block moved one level further, to the
firmware's own fatal.** The +0x20 contract was derived
from the callers (one correction to CU's record: the
state-2 completion bit is bit **0**, not bit 31): the
waiter's kind is chosen by the last profile setter —
kind 1 (bit 16) is armed by bit 8 of the +0x48
configuration word, set unconditionally by profile
0x081CC1E6; kind 2 (bit 0) by byte +0x20 = 1 (profile
0x081CC1D4); byte +0x20 = 0 or the reset zeroing
disarms. Model 5b implements exactly that (arm on the
firmware's own writes, post after the span settles,
latch until disarm). On the genuine boot both waits
now complete with no hand-posted bits: subsystem init
finishes for indices 0 and 2, the diagnostic function
reads the vendor-PPB words at 0xE0101000/0xE0101004
(censused: one log-only reader, no writer — READ-ONLY
HW STATE, now routed, read 0), and the machine runs
~296M instructions past the old freeze into a sysram
timer-wait from which a periodic service pass emerges
at instruction 502,390,070 and completes a second
full subsystem wait. Two honest limits: no interrupt
is taken anywhere in the run (the shared IRQ
trampoline is never entered), so a true RTOS idle is
not yet demonstrated; and the trajectory ends in the
firmware's deliberate fatal — the state-checked
transfer wrapper at 0x08267E20 finds the engine-state
query behind sysram veneer 0x8309770 (target
0x040019F8, argument 0) not returning 4, records
{2, 0x0600DB16, 0x0600DAD5, 0x40C} at 0x14240558, and
traps through 0xFFFFFFF1 (the run's only fault,
UsageFault at cycle 1,075,968,801). Task CY censused
that query: it reads the CM4 host stack's own
init-stage byte (module-state table at 0x0428FCDC;
4 = host-init complete), whose only writer of 4 is
the sysram host-init 0x04000120, called solely from
the common fault-handler prologue — and in this
trajectory the first fault of any kind is the fatal
itself, whose handler runs the init 2,468
instructions after the check read 1. The DSP/CCNI
hypothesis is refuted for this word (the DSP image
holds no reference to the table); the funnel's own
wait on the sibling word (module 1) remains the
DSP-driver-modelled CCNI item. Nothing is modelled:
the blocker is a scheduling-order question — what
enters the fault prologue, or otherwise starts the
host-init, on real hardware before the funnel's
first state-checked transfer — and its settling
evidence is a hardware boot trace or a RAM2
task-table census. Full record in the Task CY
addendum to `emulator/docs/fault-model.md`.
Suspects and every lifecycle entry remain at 0 on the
full trajectory; the synthetic identity material is
still never reached. Pins:
`emulator/d3Lifecycle.test.ts`; full record in the
Task CW addendum to `emulator/docs/fault-model.md`.

**Attempt (Task CZ, 2026-12-14): the second-start-path
census — negative, and proven.** CY's named settling
observation (a census of the RAM2 scheduler/task
structures for another way to start the host-init)
was run over full memory dumps of the genuine
trajectory at the fatal point. The host-init
0x04000120 has exactly one call site in all three
images (the prologue at 0x040002AE); the prologue has
exactly six callers (the NMI, HardFault, MemManage,
BusFault, UsageFault and DebugMon wrappers); no
stored pointer or one-indirection chain in sysram,
RAM2 or flash references the host-init, the
prologue, the veneer or the setter trampoline,
except the veneer's own literal and its movers'
load image in flash (byte-identical to sysram
[0, 0x3000)). Every exception chain was disassembled:
the IRQ trampoline and the RAM2 RTOS handlers
(SVCall/PendSV/SysTick) never touch the prologue;
NMI reaches it only with no DSP attention cause
posted (a posted cause takes a separate service
path), DebugMon only with no handling callback
registered, HardFault only as escalation. None of
these is a legitimate modelled event on this
trajectory — the DSP cause word is written once,
with 0, by the boot's own clearing pass — so nothing
was fired and no model changed. On this code,
host-init is exclusively exception-prologue-driven,
and D1's remaining blocker is a hardware-trace item:
which exception first enters 0x04000220 during the
first seconds of a real provisioned boot (the ranked
lead candidate is an early configurable fault — the
erased/stock trajectory's DUMMYEND MemManage fault
at insn 1,428,386 is the one proven precedent).
Full record in the Task CZ addendum to
`emulator/docs/fault-model.md`.

**Task DB (2026-12-14): both of D1's remaining items
were closed without new hardware evidence, and the
blocker is now a bounded event, not a hardware-trace
request.** (1) The 0x1A3 byte is **provably inert** in
the genuine configuration (full consumer census +
8-value sweep + a bit-identical 0xF2 long run; the
boundary case — a valid 0x11D record exercising reader
16's gate — is named in the addendum). (2) The
DUMMYEND precedent is **eliminated**: the registry
search diverges only when the boot region reads back
erased, which was this emulator's own corpus gap; on
the genuine table the same search finds key 3 in two
probes, and the unsigned collapse is unreachable for
any key on any intact table. (3) The full 8 MB dump
contains **no persisted fatal artefact** — the fatal
record is RAM-only by construction (both of its
writers), and neither NVDM area holds any log, crash
or boot-history item. (4) On the **integrated SoC**,
the genuine boot with the DSP co-running completes its
CCNI link and idles without the deliberate fatal
(sends 105,543; link-state 2; 620M instructions, no
fault) — but host-init still never runs, and the one
exception the shipped SoC configuration adds (the
modelled channel-8 DSP-up post) is fatal-by-design in
the firmware. D1 is **not claimed**: its definition
requires host-init to complete on an honest
trajectory, and none does. What remains is exactly
one event — a fault-class exception from a source
outside both firmware images, during early bring-up —
stated here as the amended, bounded form of the
blocker. Full record in the Task DB addendum to
`emulator/docs/fault-model.md`; pins in
`emulator/d1Closure.test.ts`.

**Attempt (Task DL, 2026-12-14): D3 attempted from
the accepted steady state; the blocker is measured
at the idle itself.** Starting from the integrated
SoC's modelled idle (D1 as accepted: genuine state,
CCNI link complete, sends 105,543, module words 1
and 2, 620M instructions fault-free), the attempt
first mapped what the idle waits on from below. It
is a sysram framework service loop — vector table,
fault prologue, host-init and main loop all in the
RAM image — and it is not an RTOS idle: SysTick is
never configured (CTRL = 0), the RAM2 PendSV/SVCall
handlers are never entered, and the core sits in
thread mode at BASEPRI 0x10 (100/100 samples across
a 100M-cycle window; the Task CU priority record
puts every enabled IRQ at 0x50–0xF0, all masked by
that BASEPRI). Its cadence is polled: GPT counter
waits (A213 +0x218, 1,863,961 reads in a 310M-cycle
window) and a timed poll of A009 +0x24 bit 0 via
helper 0x081D0BFC (block table at flash 0x0830C904
= {A008, A009, 0, A00A, A00A}; the helper waits for
the bit to clear and reads 1 throughout — a stored
config word, A009 having no model of its own — and
times out per call, aborting that record iteration;
not a hard gate), plus a periodic service tick
(~62M cycles) sweeping the A21F/A001/A00A status
banks and the flash driver. The interrupt arrival
chain is armed but sourceless: ISER0 = 0xE4052
enables IRQs {1, 4, 6, 14, 17, 18, 19}, all
vectoring through the shared trampoline
(0x04000529), whose handler table (RAM2
0x1420905C) is populated — IRQ 1 → the A001
aggregator dispatcher 0x081CC8E0 itself, IRQ 4/6 →
the subsystem-module dispatch 0x081CC2AC, IRQ 14 →
the GPT-page service scan 0x081CD3E4, IRQ 17 →
sysram 0x0400087C, IRQ 18 → RAM2 0x14200B8C, IRQ 19
→ the CCNI dispatcher — while the aggregator
status words read 0 (model 14 holds them
hardware-owned-0 until an interrupt source exists,
and none does). The attempt then drove the
firmware-defined arrival surfaces: each enabled
non-CCNI IRQ pended through the NVIC (the
hardware's own mechanism; the SoC itself pends
IRQs for IPC/CCNI) accumulated in ISPR — exactly
0x64052 after all six — and was never taken across
~20M cycles apiece (trampoline entries 0, handler
entries 0, aggregator dispatchers 0, faults 0); a
CCNI channel-0 post (callback 0x081DA06C
registered in the flash table at 0x0830C850) never
reached its dispatcher, the SoC's pend service
refusing entry under the same mask. The
RACE/virtual-device route is not an input surface
into the running firmware (emulator/
virtualDevice.ts is a Studio-side fake bud; the
firmware's RACE handlers sit behind the same
uninitialised stack and unmodelled transports).
No lifecycle ran: the suspects and every
AWS/RHOS/GAP entry remain at 0, and D3 is not
claimed. The blocker, stated exactly: a host
connection's arrival is interrupt-shaped at every
stage the firmware defines (baseband → aggregator
status + NVIC pend → trampoline → registered
handler → LC event machinery → DM2L → GAP/AWS),
and the accepted idle — faithfully, as the
firmware's own state at this trajectory point —
cannot take an interrupt. Unblocking work: (1)
B-1's single accepted unknown (the host-init
completion whose trajectory unmasks and starts
the scheduler) — inherited, not re-opened; (2) an
aggregator interrupt source model (model 14's
named gap, §4.2) — model work, necessary but not
sufficient, since from this idle its pend would
still sit untaken behind the mask. No new
evidence item surfaced. Pins:
`emulator/dlConnectionAttempt.test.ts`.

## 6. Dimension 4 — behavioural fidelity

### 6.1 The integrated SoC and CCNI (F-1) — GAP, work class; the largest pure-work blocker

What exists: `Ab1571Soc` (`emulator/soc.ts`) — one image
in, a shared bus (the CM4 machine's map, with the DSP
SYSRAM window shared into the Xtensa core's memory), one
clock tree, lockstep quanta on the CM4-cycle master base
(Q = 1024 default), and a DSP endpoint carrying the real
Xtensa core. What that integration has *ever* run: the
stock CM4 boot with the DSP attached — pinned bit-identical
to the solo boot precisely because **the stock boot never
releases the DSP** (`dspReleased` = false is a test
expectation) — plus a synthetic mailbox round-trip test of
the endpoint's own contract.

The CCNI model inside the endpoint is a placeholder: two
mailbox slots and doorbells at invented addresses at the
base of the DSP SYSRAM window, a modelled 200-cycle
service latency, a modelled IRQ number
(`emulator/dspCore.ts` — its own header says the real CCNI
register map is "still UNKNOWN"). That last claim is also
stale: the register map has since been proven from the
firmware on both sides (`dsp-emu/docs/
cm4-dsp-boundary-cm4side.md` §3, `cm4-dsp-boundary.md`
§2): blocks at `0xA2200000` (CM4→DSP: doorbell `+0x04`,
busy `+0x0C`) and `0xA2210000` (DSP→CM4: pending `+0x0C`,
ISR on **IRQ 19**), 2-word messages, channels 0–7 payloads
staged in the RAM window `0x0428FC5C–0x0428FCDC`, the
channel-0 handler's msgid dispatch (`0x8000–0x8Cxx`
DSP→CM4 reports; CM4→DSP sends via the single funnel
builder — PEQ = msgid `0x0052`, ANC gain = `0x0D33` param
`0x063F`, both proven in `dsp-emu/docs/
dsp-control-parameters.md` §9), and on the DSP side a
registration-table dispatch behind the framework callback
at `0x080B7A40`. **None of it is implemented in the
integrated emulator.** In the machine, `0xA2200000` and
`0xA2210000` are generic store-and-return: the only CCNI-
block traffic in the entire genuine boot is the init
chain's two `0xFFFFFFFF` writes, one into each block
(this audit's mapped-boot log: exactly one access per
family), and any send would OR its doorbell bit into a
dead word — no delivery, no busy semantics, no IRQ 19,
no DSP-side dispatch. And the DSP's release itself is, per the CM4-
side boundary doc, a ROM/preloader step no app code
performs — so a faithful integrated boot should start the
DSP as already-released (its first CM4-visible signal is
the channel-8 event), which the current model also does
not do.

**Net: zero genuine CCNI messages have ever been
delivered end-to-end in the integrated emulator.** The
control path is proven only in pieces — static traces on
both cores, function-level DSP drives with stubs, and the
host-side virtual device (a behavioural model, not the
firmware). Closing F-1 is work, fully specified by the two
boundary documents' own "emulator integration notes":
implement the two register blocks + IRQ 19 + payload
window in the machine, deliver channel-0 messages to the
DSP core's registered framework path, model the ROM
release, and pin one genuine round trip (a PEQ or ANC-gain
send from running CM4 code landing in the DSP's handler)
in the suite. Until then, D3 cannot run even after the
boot blockers clear — this item and B-1/B-2 are jointly
the double-connection gate.

**Resolution (Task CG, 2026-12-14): CLOSED.** Everything
the paragraph above specifies now exists, modelled from
the firmware's own usage (full contract + evidence in
`emulator/docs/ccni-model.md`, tests in
`emulator/ccni.test.ts`):

- The two register blocks are peripheral model 8
  (`emulator/peripherals.ts`): doorbell writes ring
  channels and latch payloads from the TX window, the
  CM4 busy word is hardware-owned (set on ring, retired
  on DSP consumption), the DSP pending word is retired
  by the dispatcher's in-service handshake (a code-forced
  inference, now empirically confirmed by the genuine
  delivery below).
- The ROM release is performed by the SoC at boot
  (`DspEndpoint.romRelease`): the DSP is released and
  booted in every firmware-driven run, and the release's
  channel-8 DSP-up event is posted before the app runs.
  In the mapped boot the firmware's own dispatcher
  delivers it — vector trampoline at CM4 instruction
  ≈3.49M, dispatcher `0x081D0074`, channel-8 callback
  sets the flag byte at `0x14209798`, pending retires to
  0. In the erased configuration the CCNI init is never
  reached before the wall and the event stays pending;
  the pinned solo-vs-SoC CM4 trace identity is preserved
  (only its `dspReleased` expectation moved, with the
  reason recorded in the test).
- One genuine message is delivered end-to-end and
  pinned: the CM4 send funnel (`0x081D92F8`), driven on
  the booted core, sends ANC gain (msgid `0x0D33`,
  param `0x063F`) across the modelled CCNI; the DSP
  endpoint's dispatch walks the registration table the
  firmware's own registrar built and invokes the
  registered handler (`0x0805D18C`) on the real Xtensa
  core, which returns, the payload byte-intact. The PEQ
  message reaches the same dispatch, but its handler
  body begins with the unidentified r=9 density word —
  item 6's evidence gate, not this item's.
- The genuine boot's own CCNI traffic under the model:
  the init chain's writes only. No funnel send occurs
  before the genuine-state wall (delivery log empty) —
  the audit's premise stands, now measured against the
  real interface.

Residuals, recorded rather than hidden: the DSP
framework receive plumbing between the hardware and the
dispatch is modelled at the dispatch level (the boundary
analysis's own recommendation; no corpus artefact names
the plumbing); the DSP-side driver that advances the
funnel's channel-1 link-state byte is modelled by its
observable effect (its code is in neither image);
DSP-side handling of channels 1–31 is consumed + logged;
shared-sysram unification is scoped to the payload and
staging windows. None of these blocks D3's precondition:
what D3 needs — a completed boot with a working
inter-core lifecycle — is now gated only by items 1
and 3 of §8.

### 6.2 Timing model (F-2) — ACCEPTED in part, one work item (GPT rate — DONE, Task CH)

Argued acceptances (each rests on the structure of the
consuming code, not on convenience):

- **Modelled 10 µs completion latencies (models 2–7).**
  Every consuming wait has a timeout orders of magnitude
  larger and exits on its success poll; the path taken is
  latency-independent. The register-wait analysis
  (timing-model §4) shows the waits' outcomes do not
  change across the plausible latency range. Accepted for
  functional verification; not a claim about hardware
  timing.
- **Flash cache/prefetch unmodelled** (data reads carry a
  +1 placeholder). Functional behaviour is unaffected —
  the cache is transparent to values. Cycle counts for
  cache-thrashing code will read low on hardware-relative
  terms; optimisation deltas on identical paths remain
  meaningful. Accepted for the gate; recorded as the
  largest known cycle-model unknown.
- **SDIV/UDIV early-termination approximation** and
  **eager (non-lazy) FPU stacking**: bounded, documented
  cycle-count variances; no functional effect. Accepted.
- **DSP per-class cycle costs** (`XTENSA_CYCLE_MODEL`):
  engineering estimates for relative comparisons and
  deadline accounting. Accepted *for deltas*; an absolute
  deadline pass/fail near the margin is not evidence about
  hardware (XT-ISS is the only cycle-faithful route and is
  commercial). The audio loop's protocol (curated listening
  triples + before/after on identical paths) is built on
  exactly this basis.
- **CCNI service latency (200 DSP cycles) and the modelled
  IRQ assignment**: placeholder values inside a placeholder
  contract — not accepted, superseded by F-1's work.

The one timing item that is **not** accepted:

- **GPT counter rate.** The counters' unit domain is
  firmware-proven to be 32.768 kHz (Task AZ); the model
  runs them as microseconds at the core clock — a known
  ≈30.5×-fast approximation, kept because no boot-path
  wait is rate-gated (true, and verified: the boot's waits
  exit on success polls). But the approximation compresses
  every firmware delay the wait services mediate, and the
  phenomenon Phase 3 exists to reproduce is itself a
  *timed* disconnect (~1 s). Accepting a 30.5× error in
  the delay domain into the lifecycle phase would poison
  exactly the measurements that phase makes. **Work item:
  correct the counters to 32.768 kHz and re-pin, before
  any Phase-3 timing conclusion is drawn.** **RESOLVED by
  Task CH (2026-12-14):** both endpoints now compute
  ticks = core cycles × 32768 / clock Hz (`gptCounter` in
  peripherals.ts; the timer word in xtensa.ts), and every
  affected pin was re-pinned with its reason recorded
  (bootregion.test.ts, cm4.test.ts, nvdmDump.test.ts,
  xtensa.test.ts; full table in the Task CH addendum to
  docs/fault-model.md). The no-rate-gated-wait premise was
  re-verified under the corrected rate: on all pinned
  trajectories the event sequences, arguments, service
  entry counts and end states are identical; only
  instruction indices and budget-bound totals moved, each
  delta accounted by delay-spin polls (GPT block-0 reads
  over the mapped run: 65,985 → 2,010,567). The residual
  timing approximation is the cycle base itself (modelled
  per-core cycle counts at stated clocks; the two cores'
  bases are not cycle-synchronised), not a rate factor.
  (DVFS
  operating points for both cores remain UNKNOWN —
  PUBLIC-DOC maxima 208/416 MHz; the emulator reports
  cycles and converts per benchmark at a stated clock,
  which is the honest posture until a trace pins the
  programmed points.)

### 6.3 Audio path (F-3)

State: `anc_init` completes on the booted core (returns 6,
handles as coded — Task BF). The vivid library load
completes (Task BZ: the descriptor-queue engine
characterised and driven; exports installed from the
module's own entry points — no invented state). The AFE
window is modelled (Task CB). `stream_init` then runs
78,586 instructions and stops at `maddn.s` (§3.1). The
process entry, driven with a labelled constructed ctx,
stops at the MAC word at 228 instructions. **No real audio
frame has ever run; no firmware attenuation number
exists; none is claimed anywhere** — `FirmwareAncProcessor`
throws (with the stale text of §1) and the ANC lab's
numbers are labelled-model only. ADC/DAC group delays, the
ANC path's sample rate (48k vs 192k) and its frame size
remain UNKNOWN from firmware evidence (timing-model §7);
the bridge treats them as swept parameters, which is the
correct posture for the loop that follows the gate.

## 7. Dimension 5 — verification state

Suite state at audit time: Task CD's full run stands at
460/462 with the two failures explained as the known
load-flaky protocol fake-timer tests; this audit re-ran
the emulator directory suite: **20 files, 263/263 tests
passed** (the run's exit code was 1 on a vitest worker RPC
timeout — a harness reporting error with zero test
failures).

What the pins cover, at depth: the S865 mapped boot in
full (registry, probe, NVDM directory of 320 entries,
the genuine wall, budget-bound end state); the S865 and
S605 erased boots; the DSP S865 boot to its wall;
`anc_init`/`stream_init`/process-entry drives; the
peripheral contracts (models 1–7 + flash commands +
security-register read); the MagicPairing harness battery
(79 checks) that the custom-firmware gates rely on; the
source-built boot region's byte-exactness.

What they do not (V-1 — GAP, work):

- **S705 boot depth**: pinned by Task CI (§5.3) — erased
  and mapped trajectories both run under pins.
- **DSP S605 execution**: pinned by Task CI (§5.3) — the
  reset boot runs to the same density-word wall as S865's.
- **Integrated runs**: the only SoC pins are the
  CM4-trace-invariance check and the synthetic mailbox
  round trip — no genuine dual-core trajectory is pinned,
  because none can run (F-1).
- **Custom-firmware gates' boot check** is the erased-
  configuration CLI boot for all three models (manifest
  records, Task BR): it proves the custom package boots
  exactly like stock *on a path that does not reach the
  changed code* — the build script itself says so, and
  names the harness battery as the changed code's
  functional proof. Honest, but it means the gates'
  emulator leg is an erased-config, shallow-boot check;
  the mapped/deep configuration is exercised only for
  stock S865.
- **Trajectories pinned only in erased configuration**:
  the S605 boot (its mapped form awaits a capture) and
  the custom gates above. The S865 synthetic-state
  trajectory is exploration by design and pins nothing —
  correctly.

V-2 (decoder differentials): PASS on both cores (§3.1,
§3.2, Task CL). V-3: FAIL (§1).

## 8. The gap list, ordered

By what each gap blocks — the double-connection
reproduction first, then the audio loop, then completeness
only. Tags: **work** (closable by us), **evidence**
(a named external observation), **accepted** (argued
limitation; listed once, at the end).

### Blocks the double-connection reproduction

1. **[evidence] The genuine-state pair for the CM4 boot.**
   (a) The flash part's security registers — 768 bytes via
   an external SPI read of the physical part; no host
   route exists (Tasks BN/BO). (b) The live NVDM area
   carrying AB15 `20F5`/`20F6` — the Studio capture whose
   button, seed and load path shipped in Task BT. Both
   are maintainer/hardware actions; (b) is an ordinary
   session, (a) needs the SPI read. Until both land,
   host-init cannot complete on genuine state (B-1), and
   nothing downstream — steady state, virtual host,
   lifecycle — can start.
2. **[work] CCNI as the firmware's own interface** (F-1):
   the proven register blocks, IRQ 19, payload window,
   DSP-side framework delivery, and the ROM release step,
   per the boundary documents' integration notes; plus
   one pinned genuine round trip. **DONE (Task CG,
   2026-12-14):** model, ROM release, channel-8 delivery
   and the ANC-gain end-to-end proof all pinned — see
   §6.1's resolution note and `emulator/docs/
   ccni-model.md`. D3's remaining preconditions are
   items 1 and 3.
3. **[work] Host-init completion + steady-state
   characterisation** (B-2), unblocked by 1: identify the
   completion marker, characterise the RTOS idle and
   timer cadence, and identify the watchdog block from
   the firmware's call sites so the running stack's
   reset behaviour is modelled.
4. **[work] GPT counters at their proven 32.768 kHz
   rate** (F-2) + re-pin. Small, deliberate, and a
   precondition for trusting any timed-lifecycle
   measurement — the bug under reproduction is a ~1 s
   timed disconnect. **DONE (Task CH, 2026-12-14):** rate
   implemented on both cores, all affected pins re-pinned
   with reasons, no-rate-gated-wait premise re-verified —
   see §6.2's resolution note.
5. **[work] The virtual host itself** (B-5): Phase 2's
   host model against the completed stack, Phase-3
   instrument armed — the reproduction attempt proper.
   **Attempted (Task CU, 2026-12-14):** the attempt
   found the stack itself parked in the subsystem-0
   completion wait (§5.4), so this item's precondition
   grows by one named step — the subsystem family's
   +0x20 completion contract (work: read it off the
   dispatcher's callers; or evidence: a hardware trace
   of +0x20 across a subsystem transfer).

### Blocks the audio loop

6. **[evidence] The DSP TIE/FP semantics set** (I-1), in
   trajectory order: r=8 (stops the DSP boot — §5.2),
   the trace-hook word (the boot's next stop after it),
   `maddn.s` (stops stream_init), the MAC word +
   `0xFE860F` (stops the process kernel — the loop's
   actual subject). Each is narrowed to a small candidate
   set with the settling observation named (hardware
   differential with a consumed result, the vendor TIE
   reference for this configuration, a symbolised build,
   or the licensed ISS). r=9, r=5 and `divn.s` ride
   along: unreached today, same evidence class, needed
   for completeness rather than for the first frame.
7. **[work] Stream-open as a driven path**: with 6
   settled, drive a genuine stream-open (or the
   framework's task context) so `stream_init` runs in
   its own control flow rather than by callLive
   construction, and wire `FirmwareAncProcessor.process`
   to the real process entry — with its status text
   corrected (item 10).

### Blocks nothing but completeness

8. **[work] CM4 decoder differential** (I-2/V-2) over the
   three app censuses + boot region, and visited-stream
   extraction for the sysram/RAM2 images — converting the
   CM4 core's empirical record into the DSP core's
   standard of proof. **DONE (Task CL, 2026-12-14):**
   tool, six streams, defect fixes with synthetic pins,
   unimplemented set enumerated with zero credible sites
   — see §3.2's resolution note.
9. **[work] MMIO triage** (P-1/P-2): **DONE (Task CM,
   2026-12-14)** — owner + contract classification for every
   reached/referenced family on both cores (§4.2/§4.3),
   models 9–15 + DWT + C-space windows landed, lane-accuracy
   and DSP shadow-aperture defects fixed. Residual named
   gaps are read-only inputs and the C000 +0x11F8 poll, each
   with its settling observation in §4.
10. **[work] Status-surface corrections** (V-3, the §1
    defect): `audioBridge.ts`'s blocker text,
    `audio-bridge.md`'s phase status, timing-model §5/§4
    staleness, the manifest's census line at the next
    build. Small; do it with item 7 so the audio surface
    is truthful when the loop starts.
11. **[work] Boot parity pins** (B-4/V-1): **DONE
    (Task CI)** — S705 CM4 erased + mapped pins and the
    DSP S605 boot pin are in the suites; **[evidence]**
    the S605 (and S705) boot-region captures for their
    mapped configurations remain, same Studio button as
    S865's.
12. **[work] Bootloader execution** (I-3): run the
    source-built first-stage bootloader from its own
    entry — or record the maintainer's acceptance that
    the emulator's remit starts at the app entry.

### Accepted limitations (argued in §6.2 / §4)

- Modelled 10 µs completion latencies (models 2–15) —
  outcome-independent within any plausible range.
- Flash cache/prefetch unmodelled — value-transparent;
  cycle counts for cache-thrashing code read low.
- SDIV/UDIV early-termination approximation; eager FPU
  stacking — bounded cycle variance, no functional
  effect.
- DSP per-class cycle costs — for deltas and deadline
  accounting, never as hardware timing.
- Store-and-return for triaged MMIO families with no
  provable contract (item 9, Task CM) — the first-touch
  access logs keep any future dependence visible (a spin
  shows; nothing silently succeeds), and read-only hardware
  inputs (GPIO pins, straps, counters) read 0 until a named
  input surface or hardware dump supplies them.
- The AB1562 stage-1 region-TLB gap (`emulator/
  xtensa.ts` via Task BA): the same Xtensa core cannot
  yet model stateful region translation, so a full
  AB1562 boot is out of reach. Out of this gate's scope —
  the gate covers the AB1571AM programme; AB1562 is
  reference-only in this project — recorded here so the
  core's one known architectural limit is on the list.

## 9. What "verified" will mean when the list is empty

Items 1–5 closed ⇒ D1 and D3 run pinned. Item 6–7 closed
⇒ D2 and D4 run pinned. Items 8–12 closed ⇒ the
checklist's every row is PASS or an argued acceptance
above. At that point the gate the maintainer set —
emulator 100% done and verified — is met in the only
sense this audit can defend: not "no known gaps", but
*every dimension measured, every gap either closed or
named with its settling observation, and the four
demonstrations running in the suite.*
