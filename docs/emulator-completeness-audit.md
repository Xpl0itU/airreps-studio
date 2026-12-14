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
| P-1 | CM4 MMIO: referenced families modelled or argued | GAP — work |
| P-2 | DSP MMIO: referenced families modelled or argued | GAP — work |
| P-3 | Flash device: every firmware-issued command modelled | **PASS** |
| B-1 | CM4 host-init completes on genuine state | GAP — evidence ×2 |
| B-2 | CM4 steady state characterised | GAP — behind B-1 |
| B-3 | DSP boot reaches steady state | GAP — evidence (I-1) |
| B-4 | S705/S605 boot depth at parity with S865 | GAP — **the work half is DONE (Task CI)**: S705 CM4 erased + mapped pinned, S605 DSP boot pinned; the remaining half is evidence (S705/S605 boot-region captures) |
| B-5 | Virtual host / connection lifecycle (Phase 2–3) | GAP — behind B-1/B-2 |
| F-1 | Integrated dual-core run with real CCNI delivery | **PASS (Task CG)** — register model + ROM release + one genuine end-to-end delivery pinned; DSP framework receive plumbing modelled at dispatch level (§6.1 addendum) |
| F-2 | Timing approximations enumerated and argued | ACCEPTED in part; one work item — **the GPT-rate work item is DONE (Task CH)**; the argued subset stands |
| F-3 | A real audio frame runs (D4) | GAP — evidence (I-1) |
| V-1 | Pins cover every claimed behaviour at claimed depth | GAP — work |
| V-2 | Decoder differentials on both cores | **PASS (Task CL)** — DSP §3.1, CM4 §3.2 |
| V-3 | Status surfaces state current blockers truthfully | **FAIL** — §1 defect |

Headline count: **4 of 17 items pass outright** (P-3, F-1
since Task CG, and I-2/V-2 since Task CL), one is half-pass
(F-2's argued subset), one fails (V-3), and the remaining 11
are gaps — four primarily closable by work, four primarily
by evidence (named external observations), one mixed (B-4),
and two blocked behind other gaps (B-2, B-5). §8 orders
them by what they block.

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

### 4.1 Modelled set (both cores)

CM4 models 1–7 (`emulator/peripherals.ts`, contracts in
`emulator/docs/timing-model.md` §4): GPT blocks
`0xA2130200/0xA2130400`; engine `0xA21E0000` (busy bit +
completion status); CKSYS `0xA2020000` switch bits;
subsystem family `0xA0040000/0xA0050000/0xA0060000` ready
status (referenced via the flash table at `0x0830C24C`, not
literal pools); upload block `0xA2110000` settle status;
operation block `0xA0070000` (request/acknowledge contract,
byte-accurate SPI window, and the modelled flash device —
P-3). DSP: the `0xA2130218` GPT counter word; the AFE window
`0xC9010000–0xC9012000` (store-and-return, census-proven to
have no completion contract — Task CB); RER/WER as a
stored-and-read-back external register file. Everything
else in the MMIO bands is store-and-return with a
first-touch/access log — visible, never silently timed.

**P-3 — PASS.** The modelled flash answers every command
the firmware issues (RDID, RDSR, RDSR2, WREN/WRDI, Page
Program with NOR semantics and page wrap, Sector/Block/Chip
Erase, Read Security Register) at the firmware-proven
execution point (the finalise commit posting, Task BM).
The Program/Erase Security Register commands exist in the
chip-info table but provably have no issuer anywhere in the
image (Task BO's dispatch census: exactly one caller, flag
hardcoded to the read path) — correctly unmodelled.

### 4.2 CM4 reached-but-unmodelled (P-1) — GAP, work class

Families the pinned boots *touch* that have no functional
model (access counts from this audit's mapped-boot log;
all currently store-and-return):

| Family | Boot traffic | Shape |
|---|---|---|
| `0xA2080000` | ~400 accesses; `+0x74` read 197× | A 0x40-stride configuration table written at bring-up + a repeatedly read status-ish word at `+0x74` |
| `0xA2030000` | ~140 accesses, nearly all reads | `+0xBxx` 0x10-stride table reads (descriptor-like) |
| `0xA2130C00` page | reads at `+0x04/+0x14/+0x20/+0x24` | The third GPT-family base: referenced ×8 in pools and **read by the boot**, contradicting timing-model §4's "no trajectory read" (see §1) |
| `0xA2130300` page | ~14 accesses | The GPT family's configuration page — only the two counter words (`+0x218/+0x418`) carry a model; this page is store-and-return |
| `0xA2220000` | ~45 reads | `+0x300`-stride table reads |
| `0xA2040000`, `0xA2050000` | 86 reads / 2 reads | Uncharacterised |
| `0xA2090000`, `0xA20A0000`, `0xA20B0000`, `0xA20C0000`, `0xA2010000`, `0xA2120000`, `0xA2200000`, `0xA2210000` | 1–17 accesses each | `0xA220/0xA221` are the CCNI blocks — see F-1; the rest are bring-up configuration writes/reads |
| `0xA2110000` beyond model 6 | ~35 registers touched (the upload stream ports `+0x330/+0x334` carry ≈1,470 accesses each) | Only the `+0x9E4` settle bit is modelled; the upload data path itself is store-and-return — sufficient today because the boot's consumer is the modelled op block, not this block's output |

None of these gates the boot today: every poll the boot
runs against them is satisfied by stored values within a
bounded count (the 197 reads of `0xA2080074` terminate).
They are a *risk register*, not a wall list: a later
trajectory (connection lifecycle, audio bring-up) may poll
a bit in one of them expecting hardware to set it, and will
then spin visibly in the access log — the model's design
intent — at which point the block gets its census-proven
contract the way models 1–7 did. The gap, for gate
purposes: **the reached set has never been enumerated
against the referenced set before this audit**, and the
referenced-but-unreached families (from the census:
`0xA0010000` ×12 refs, `0xA0020000` ×36, `0xA00A0000`,
`0xA00C0000` ×9, `0xA00D0000` ×12, `0xA203`'s and
`0xA208`'s full register spans, `0xA21F0000`, `0xA2230000`,
`0xA2240000`, the PPB/DWT span at `0xE0001000` ×194 —
handled as generic PPB store) have no triage record. The
work is the triage: for each family, name its owner
function(s) and whether any contract beyond store-and-
return is provable — most will close as argued
store-and-return; the exercise is what converts "no known
problem" into "checked".

### 4.3 DSP referenced-but-unmodelled (P-2) — GAP, work class

The DSP boot's reached set is small and fully explained:
`0xA2130200/+0x208/+0x218` (GPT), `0xA2110104–0x110`
(clock/power reads), one byte write at `0xA2030C51`; the
stream drives add the AFE window. The referenced set is
much larger (L32R census, this audit): `0xA2070000` —
**72 references to 48 distinct registers**, the largest
unmodelled DSP block; `0xA0010000` ×21; `0xA2020000` ×5
(CKSYS from the DSP side); `0xA2030000` ×8; `0xA2110000`
×13; `0xA21F0000`/`0xA2200000`/`0xA2210000`/`0xA2220000`/
`0xA2230000` (the CCNI neighbourhood, §6.1); and the audio
neighbourhood bases `0xC9000000` ×9 and `0xC9020000`,
`0xC9030000`, `0xC9040000`, `0xC9050600` ×1 each — sibling
bases **outside** the modelled AFE span, in memory the
core leaves unmapped, so a dereference would bus-fault
fail-loud (none has been reached). A further family of
`0xC0000000`+small-offset literals (491 refs) is
unclassified — plausibly a region alias or constant pool
artefacts; no trajectory has reached one. Same triage work
as P-1, plus one classification pass over the `0xC000xxxx`
family.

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
9. **[work] MMIO triage** (P-1/P-2): owner + contract
   classification for every referenced family not yet
   modelled, on both cores, including the DSP
   `0xC000xxxx` family classification and the sibling
   audio bases `0xC900/0xC902–0xC905`.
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

- Modelled 10 µs completion latencies (models 2–7) —
  outcome-independent within any plausible range.
- Flash cache/prefetch unmodelled — value-transparent;
  cycle counts for cache-thrashing code read low.
- SDIV/UDIV early-termination approximation; eager FPU
  stacking — bounded cycle variance, no functional
  effect.
- DSP per-class cycle costs — for deltas and deadline
  accounting, never as hardware timing.
- Store-and-return for triaged MMIO families with no
  provable contract (once item 9 lands) — the access log
  keeps any future dependence visible and fail-loud in
  effect (a spin shows; nothing silently succeeds).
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
