# NC-DSP annex — honest inventory of the DSP-side audio state

Task NC-DSP (Programme NC), 2026-12-29. Report only: no conversion
claims, no code changes. Base: origin/main `b356a617d685cb24accdba83a44daecff51e31e5`.

Track law, stated once and applied in every section: **VERIFIED**
material comes from the verified Xtensa core and its pinned tests.
**ASSUMPTION** material comes from the labelled assumption track
(`assumption-track.md`, A1–A10). Assumption-track material never
feeds verified standings, the audit, or D-claims; wherever the two
tracks sit side by side below, each figure carries its track label.

Sources opened this run: `dsp-emu/docs/assumption-track.md`,
`dsp-emu/docs/dsp-firmware-map.md`, `dsp-emu/docs/fe-family-census.md`,
`dsp-emu/docs/xtensa-execution.md`, `decomp/cwork/RESULTS-IK.md`,
`RESULTS-IL.md`, `RESULTS-IO.md`, `RESULTS-IP.md`, `RESULTS-IQ.md`,
`RESULTS-IY.md`, `docs/parity-harvest.md`, `docs/firmware-analysis.md`
(flash partition table), and the 2026-12-14 full-flash evidence
(§4, searched this run).

## 1. Verified core (VERIFIED)

The interpreter is `emulator/xtensa.ts`. The DSP0 firmware uses zero
HiFi AE instructions (census, `/xtensa-execution.md` §Why); the
execution surface is the base Xtensa ISA, 228 mnemonics. Tranche
status (ibid., tranche reconciliation table):

- Implemented: T1 control flow/calls (40 mn), T2 loads/stores+L32R
  (15), T3 density `.n` (12, with the identified TIE sub-opcodes
  r=4 `l16ui.n`, r=2/r=3 `l16si.n`, r=6/r=7 `s16i.n` implemented;
  other `dens?` decodes fault), T4 integer ALU/shifts/moves (42),
  T5 multiply/divide + MAC16 (33), T6 zero-overhead loops (3),
  T9 ENTRY/windowed ABI (1), T10 boolean registers (12).
- T7 FP coprocessor (39): implemented except DIVN.S/MADDN.S, which
  decode and fault on execution (no Sleigh semantics exist to copy).
- T8 system (34): SR subset implemented; cache/sync documented
  no-ops; TLB, RER/WER, exception returns, WAITI/SYSCALL faulting
  stubs. T11 FLIX/CUST0/CUST1: faulting stubs. Fail-faithful rule:
  anything decoded but not implemented faults; nothing silently NOPs.

MAC16 (VERIFIED): the groups umul / mul / mula / **muls** are
implemented from the public tables (Ghidra Sleigh + LLVM TableGen +
xspe `mac16.lisp`). The muls group (op1 12..15) was the last gap:
Task DK closed it after the word 0x4FFC24 (`muls.da.hh.ldinc`,
op2=4, op1=15) surfaced on the stream_init path; semantics
`ACC := ACC − sext16(a)·sext16(b)` per the public mac16-op tables,
pinned in `emulator/xtensa.test.ts` (source: `emulator/xtensa.ts`
mac16 decode/exec, `assumption-track.md` §stream_init distance).

DSP audio entries executed to completion on the VERIFIED track
(`xtensa-execution.md` §"What executes (verified)"):

- Stock DSP reset path: 966 instructions from image offset 0,
  stopping at a WITLB stub at file offset 0x11A.
- ANC control path end-to-end (runtime callees stubbed at their
  exact literal-pool targets): `anc_init` (0x51130 — zeroes structs
  A/B/C, creates the timer, registers six devices, type bytes = 6);
  coefficient setters w1–w4 (0x2B0D8…0x2B148); OMIX switch
  (0x29880); CCNI pool init (0x322F4); `anc_get_device_by_mic_enum`
  (0x46590) executes until its error tail reaches a CUST0 faulting
  stub.
- The CCNI registrar path is exercised through the SoC suites on
  the verified track (`assumption-track.md` §PEQ distance).

Verified stops (the walls the assumption track exists past):

- DSP boot: fault at 0x0804A7D2 (density r=8 word) at **463,036
  instructions**.
- stream_init: fault at maddn.s at **78,586 instructions**.
- ANC process kernel: fault at the TIE MAC word 0x601514
  (0x0806764A) at **228 instructions**.

Not verified, and not claimed here: the per-frame filtering
callback behind the runtime vtable at 0x045451F0 is not statically
enumerable and has not executed; it needs registration state a
live boot would have built, which the verified track does not
reach.

## 2. Assumption track (ASSUMPTION — all of this section)

Register: `assumption-track.md`. Default OFF; with the switch
absent/null/false the core is the verified core, bit-identical.
A1–A6 live in the TS core (`emulator/xtensaAssumptions.ts`);
A7–A9 are default-off override families in the Rust core
(`decomp/tools/xtensa-rs/src/assumptions.rs`); A10 is a per-drive
call stub, not a semantics.

| ID | Assumes | Unblocks | Verdict / status |
|---|---|---|---|
| A1 | density r=8 = `sext16` (candidates {sext16, zext16, clamps16, clampu16}; tilt sext16) | DSP boot passes the 0x824D wall (×2) | Unsettled. Candidates diverge measurably only in the /100 helper (file 0x367BC) on negative inputs; settling observation = hardware differential on that helper |
| A2 | density r=9 = `zext16` (same candidate set; tilt zext16) | PEQ handler body executes past its first instruction | Unsettled; does not fire during standalone boot |
| A3 | maddn.s = `fr := fr + fs·ft` (xspe formula; candidates plus/residual/negsum/diff/nop-QEMU) | stream_init passes the word (×1) | Indistinguishable on corpus data: every censused maddn.s result is dead, so the choice cannot move any reached number. Sibling divn.s = no-op under the switch |
| A4 | TIE MAC word 0x601514 = LDINC, `M[bits13:12] := mem32[a_s+4]; a_s += 4` (selector position per xspe; indistinguishable at the reached site, separated only by a synthetic pin) | ANC process entry advances into the kernel loop body | Unsettled; vendor slot (stock LDINC lives at op2=8) |
| A5 | FE vendor unary family 0xFE8s0F = identity / no-op (`tiefe.nop`) — the register's **weakest** assumption, least-committal by design | Vivid path passes its FE word; kernel body advances 3 instructions to its store | Does NOT resolve the kernel: the loop body's only store takes its base from a6 = 1, so under identity the store targets address 1 and faults. Task AV's store-addressing puzzle stands |
| A6 | trace-hook word 0x0B74A0 = no-op (`tiehook.nop`); destination fields proven dead at the only reached site | Boot passes the word (×5); library_load's wait no longer stops there | Indistinguishable from every move-class alternative at the reached site |
| A7a–e | Five FE-word semantics that read state beyond the operand register (TrackLoad, TrackLoadPlus4, PortSweep, WorkWindow, TableLoad), graded before running, judged by pre-stated falsification gates | ANC process entry completes full frame periods under a7a–d (902 insns, 128 FE executions, 148 stores/period) | IK: **all five convicted** (a–d at gate (ii), e at gate (i)). IL, under a corrected gate set declared before its runs — IK's gate (ii) had convicted candidate-independent framework bookkeeping stores — **A7a–d SURVIVE all four gates; A7e's conviction stands**. Survival is not adoption: A5 identity remains the default, A7a–d remain default-off overrides, none adopted |
| A8a–f | Six semantics for export[2]'s kernel word **0xFB842F as loaded** (0x00842F in the unloaded segment; the genuine load path patches byte 3, 0x00→0xFB — measured, RESULTS-IO) | Both word sites pass (2 executions/period) | **All six convicted** at gate (i), same deciding measurement: 807 instructions, fault at 0x04694622 — the second vendor word 0x42FC24, outside the search's scope. None adopted |
| A9a–b | Two semantics for 0x42FC24 (a9a UMUL.DA.LH.LDINC, analogous; a9b no-op, analogous), stacked on A8: 12 stacks | Every stack passes both vendor words and reaches the Item-1 call site in all 8 periods of all drives (808 insns, 130 stores, stopped at the call) | **All 12 stacks convicted** at gate (ii) as chartered (store target sets rotate per period). IQ later showed the rotation is the function's own buffer placement and the corrected gate (ii) passes for all 12 — but gate (iii)/Part 2 then failed on coupling (§3, export[2]). No stack adopted |
| A10 | Call stub at export[2]'s Item-1 call site (0x04694625): return to caller, write no memory, change no register except leaving a10 as the caller placed it. **Weakest kind** — a stub for an absent callee, not a decode/exec semantics; does not model window rotation | export[2] executes past the call for the first time: completes (865 insns, return 0; A8f+A9a stack 88/88 periods, A8a+A9a period 0 of each input) | IY gates: (i) completion PASS, fault hygiene FAIL (two non-vendor fault classes); (ii) coupling FAIL — 0 diverging non-copy words across 11 input classes; (iii) stability FAIL as written. The post-call remainder's entire observable effect is 5 input-invariant stores. RESULTS-IQ's verified-track closure stands and is not reopened by A10 |

Distances (ASSUMPTION track, standalone S865 core, defaults;
source `assumption-track.md` §Distances, RESULTS-IO §ship-it (b)):

- DSP boot: **541,424 instructions**, 744,653 cycles, stopping in
  the RTOS window-overflow spill path at RAM 0x0469158A (store
  through spill base 0xFFFFFFF1) — a window-state gap, root-caused
  in Task DK as firmware state, not a core defect and not an
  unidentified encoding. **The boot does not reach a steady state
  even on the assumption track.** Boot is candidate-blind:
  identical under every A1/A2 variant, `maddnS: "nop"`, and
  `feVendor: false`.
- stream_init: **returns (value 1) after 278,932 instructions** —
  ASSUMPTION only (rests on A3, dead at its site; A5 identity;
  one A2 word). Supports no D-claim.
- PEQ handler (A2): returns after **577 instructions** on the
  booted core with a constructed descriptor.
- ANC process kernel (A4+A5): **232 instructions**, stopping at
  the loop body's `s32i.n` at XIP 0x08067656 — unaligned 4-byte
  store at address **1** (the A5 wall).
- **No audio frame has ever run.** The ANC kernel stops at 232
  instructions at the A5 store wall on the ANC-kernel drive; the
  A7 drives complete *frame periods of the process entry* only
  under convicted-then-surviving-but-unadopted candidate semantics
  in a constructed ctx whose kernel output is input-independent
  (§3). **No per-mode metrics exist** (ANC / transparency /
  Adaptive / conversation awareness / ENC) — measured reasons in
  §4 of this annex and RESULTS-IK §3, RESULTS-IL §metrics,
  RESULTS-IQ Part 3.

## 3. DSP function census — known DSP-side audio functions

What is proven vs assumed is stated per row. Addresses are
unpacked-image file offsets unless marked runtime/XIP.

| Function / module | Where | Proven | Assumed / open |
|---|---|---|---|
| DSP0 image itself | FOTA segment 0 (unpacked 0x000000–0x0A8000, flash dst 0x14000, len 0xA8000) | It is the DSP0 (HiFi Mini) firmware, not a CM4/FOTA-mover region: 0.00% ARM decode coverage, Xtensa windowed-ABI structure throughout, HiFi ops, DSP0's own source-path strings (`dsp-firmware-map.md`). Segment-0 SHA-256 identical across CC/ULTRA/ARCADE/PATCH S865 variants | Header table semantics at 0x48 not proven; loader exposes raw words only |
| anc_init + ANC control path | main image (anc_init file 0x51130; setters 0x2B0D8…; OMIX 0x29880; CCNI pool init 0x322F4) | Executes end-to-end on the VERIFIED track (§1). ANC control code is in the main image (`anc_control.c`, `dspfw/anc_protected`), incl. an adaptive path (ADAP_PT strings); coefficients are set programmatically (`hal_anc_set_fir_biquad_coef`) and read back from coefficient RAM | No standalone static ANC coefficient table was identified in the image; NVDM payloads not decoded for ANC calibration. Anyone claiming "the ANC coefficients" from this image alone is guessing (`dsp-firmware-map.md`) |
| ANC process kernel (process entry) | main image, entry XIP 0x08067608; loop body 0x08067650–0x0806765E, loop count 64 | Structure proven (FE census site 1, entry-anchored): A4 prime, `loop`, FE word, `mul.ad.ll`, the body's only store `s32i.n a0, a6, 0`. VERIFIED stop at 228 insns; ASSUMPTION stop at 232 insns (§2) | The FE word's semantics and the store-base puzzle (a6 = 1) are unresolved; no frame has run (§2) |
| ANC-gain handler | main image, 0x0805D18C | ASSUMPTION-track drive (IK §4): 15 cases all return, identical 784 insns / 1129 cycles, 28-word footprint; gains forwarded unchanged and consumed beyond the drive's observable boundary | The consuming framework apply step is not observed |
| PEQ handler | main image, thunk runtime 0x08044068; body begins with the A2 r=9 word | ASSUMPTION-track drive (IK §4): 34 cases all return, identical 577 insns / 834 cycles, 20-word footprint, fixed bookkeeping cost. Its module is DSO #10 (PEQ strings, below) | Its field-consuming path is NOT exercised in the boot+anc_init constructed state (staged-block pointers read 0/0; documented control struct never written) — it needs PEQ session / stream-open state the drive does not establish |
| Vivid module = DSO #00 | seg0 offset 0x5A80C, len 58,404; loaded text at IRAM region base + 0x40 in the genuine single-stream drive | ELF32 ET_DYN EM_XTENSA, 11 sections, no usable symbol names (no .symtab/.dynsym, DT_STRSZ = 1). Genuine stream-open loads exactly this one module: one get_handle + one pisplit_load, three copy descriptors = its two PT_LOADs + param block; the load is complete and single-shot (IO Item 1, measured incl. resume experiment). Seven exports; stream_init is its init export | "Vivid" is the project's working name from its stream role; the DSO carries no naming strings |
| stream_init (vivid export) | DSO #00 | VERIFIED: faults at maddn.s at 78,586 insns. ASSUMPTION: returns (1) at 278,932 insns (§2) | Completion is assumption-track only |
| export[2] (vivid per-frame processing export) | DSO #00, runtime 0x04694588; body 797 B | Characterised (IN/IO/IP/IQ, ASSUMPTION track): with measured arguments on genuine stream-open state it stages the fed block into a rotating work-buffer block, advances its counter, runs its MAC window (808 insns under A8+A9 stacks). On its executed path to the Item-1 call there are exactly 2 distinct undecodable words (3 sites): 0xFB842F (×2) and 0x42FC24. IQ Part 2 (buffer contents, 2 primary stacks × white/tone/silence × 8 periods): every word export[2] itself writes is input-identical; its one kernel store is an input-independent pointer; all white↔tone divergence in captured regions is verbatim fed words in the staging/history area. IY (A10): the post-call remainder (57 insns) writes only 5 input-invariant stores | The sample-transforming work, if this function performs it in this configuration at all, sits at or behind the Item-1 call (§4). The branch around 0x046946A8 (word 0x428C14) has never been taken by any driven state and is not assumed |
| library_load | main image, 0x08067AE0 (wrapper cluster 0x08052xxx–0x08059xxx, one wrapper per module) | Each of the 11 DSOs is referenced by exactly one l32r site in the loader cluster; the registry at 0x045479EC holds the module table (11 entries × 0xA8 at 0x04550DE0); after the genuine open only ELF #00's entry carries load state (IO Item 1) | Which module a multi-stream open places at a given IRAM offset depends on stream-open order — not recorded in any held artifact (§4, §5) |
| DSO #01 | seg0 0x68C30, 39,440 B | ELF structure as #00 | Unidentified (no naming strings) |
| DSO #02 | seg0 0x72640, 11,148 B | ELF structure as #00 | Unidentified |
| DSO #03 | seg0 0x751CC, 6,144 B | ELF structure as #00 | Unidentified |
| DSO #04 | seg0 0x769CC, 11,692 B | ELF structure as #00 | Unidentified |
| DSO #05 | seg0 0x79778, 12,020 B | INS + compander (`INS_Init/Prcs`, `compander_AU_SetINS_proc`, `get_LEQ_gain` strings) | — |
| DSO #06 | seg0 0x7C66C, 34,592 B | Voice echo-cancellation family (`Voice_EC_Prcs`, `Voice_SWB_EC_Inear_Prcs`, NB/WB/SWB RX processing strings) | — |
| DSO #07 | seg0 0x84D8C, 48,968 B | "IGO" module logging `ff_eq_table[0..127]` (NB) / `[0..255]` (WB) — an EQ-table-driven voice module | The table's `.data` array was not pinned by disassembly cross-reference; "ff" is NOT claimed as ANC data |
| DSO #08 | seg0 0x90CD4, 6,164 B | ELF structure as #00 | Unidentified |
| DSO #09 | seg0 0x924E8, 9,360 B | ELF structure as #00 | Unidentified |
| DSO #10 | seg0 0x94978, 2,988 B | PEQ (`PEQ_SVN_version`, `get_PEQ_memsize` strings) | — |
| FE vendor family sites | main + DSOs 00/01/02/04/05/06 | Census (DK): 51 raw pattern hits → 10 chain-boundary candidates → **exactly 2 boundary-confirmed sites** (ANC kernel 0xFE860F; vivid 0xFE820F). Pattern at both: operand set to a small constant immediately before; FE word directly precedes a MAC16 M-file multiply; no arithmetic result observably consumed | The 8 unconfirmed candidates are table-data-shaped and are NOT sites. Family semantics unproven; proposal (datapath mode-set) recorded, not implemented |

Identification limit for the whole DSO table: identities come only
from embedded log/format strings. **No DSO is identifiable as "the
ANC module"**; ANC control is in the main image.

## 4. The IK–IQ reopening check — full-flash search for the companion module

### The closure being checked

RESULTS-IQ closed the ANC/transparency/Adaptive/CA audio hunt on
two measured reasons: **(1)** export[2]'s call at 0x04694625 targets
vivid text base + 0x149C8, which no legitimate load places — the
companion module that a multi-stream open would place there is
never loaded in any held image (11 DSOs held; a 12th could live
outside the FOTA image's 0x297000 of the 8 MB flash); **(2)** the
completable prefix of export[2] produces no processed output
(IQ Part 2, §3 above). This section checks only the *inventory
half* of reason (1) against the one real-device full-flash capture
held. Reason (2) is untouched by any inventory result.

### The evidence image and its redactions (read first)

`~/workspace/airreps/firmware/evidence/2026-12-14-ultra150/`:
`v7tb-865.10-ultra-v1.5.0-full-8mb-redacted.bin` (8,388,608 B;
SHA-256 `51eaf6b2e780ab277a8fdb3afc2a4b88ba4c769c79bce61ab3e4aca61c08acad`,
re-computed this run and matching `manifest.json` / `REDACTIONS.json`),
`manifest.json`, `REDACTIONS.json`, and
`flash-nvdm-area_0x408000-0x428000.bin` (the NVDM area-1 leg).

Provenance (manifest): one full 8 MB read (0x000000–0x7FFFFF) of a
real S865 right earbud running V310.1.865.10.ULTRA.v1.5.0, taken
with read-only RACE 0x0403 page reads.

Redactions (REDACTIONS.json, read in full this run): **only
identifying or secret value bytes inside NVDM records were
replaced** — 19 named records, all in NVDM area 0 (flash
0x7F0000–0x800000) plus one (AB15/F203, the device name) in NVDM
area 1 (flash 0x408000–0x428000). Synthetic patterns: RFC 7042
documentation-block Bluetooth addresses, `SYNTHETIC-KEY-nn`,
`SYNTHETIC-<TAG>-` blobs, fixed synthetic strings — all inside
record payloads; every record keeps its header, group/item name,
size and flash position, and touched checksums were recomputed.
Factory-calibration/boot-chain items and the RF/ANC/DSP
calibration tables are kept genuine on purpose. **No code region
was redacted**: the DSP image, CM4 application, ROFS and
bootloader partitions are byte-for-byte genuine. The redaction
therefore does not touch any region this search needs — a DSO is
code, and no code byte was replaced.

### Method

The loader loads ELF DSOs (IO Item 1: get_handle on an ELF XIP
address, pisplit_load of its PT_LOADs), so a companion module must
exist in flash as a DSO-shaped image. Search patterns, from the 11
known DSOs' structure (`dsp-firmware-map.md`): ELF magic
`\x7fELF` with e_type = ET_DYN (3) and e_machine = EM_XTENSA (94).
This run, on the evidence image:

1. Census of every `\x7fELF` occurrence in the 8 MB image, with
   header fields parsed at each hit.
2. Byte-search for the target word 0x046B6968 (the single-stream
   drive's computed target) — re-run this run; IO had searched the
   same dumps with the same result.
3. Region inventory: every non-blank (not 0x00/0xFF) 64 KiB block
   of the image mapped against the flash partition table
   (`docs/firmware-analysis.md` §flash layout), and a 4 KiB
   block-hash comparison against the held unpacked images
   (stock CC and ULTRA reference) to flag content no held image
   accounts for.

### Results (measured this run)

1. **Exactly 11 ELF magics exist in the full 8 MB image** — at
   flash 0x6E80C, 0x7CC30, 0x86640, 0x891CC, 0x8A9CC, 0x8D778,
   0x9066C, 0x98D8C, 0xA4CD4, 0xA64E8, 0xA8978. Every one parses as
   e_type=3 / e_machine=94, sits at flash 0x14000 + the known
   seg0 offset of DSO #00–#10 in order, and is **byte-identical
   over its full known length to the corresponding DSO in the
   packaged DSP image** (`dsp0_s865_V310.1.865.10.CC.bin`). There
   is no 12th ELF anywhere in the 8 MB.
2. **The target word 0x046B6968 occurs nowhere in the image**
   (0 hits), re-confirming IO Item 1 search point 4.
3. **Every non-blank region of the flash is a named partition
   whose content is identified**: bootloader & partition table
   (0x000000–~0xD000 used); DSP0 image (0x14000–0xBC000 —
   **byte-identical over its full 0xA8000 to the packaged
   segment**, 0 differing bytes, measured this run); CM4
   application (0x1CA000–0x366C82); NVDM area 1
   (0x408000–0x427FFF); ROFS (0x46F000–0x4A0859 — its directory
   strings name the MP3 chime/voice-prompt files); a 32-byte
   version marker at 0x7EF200 (ASCII `V310.1.865.10.ULTRA.v1.5.0`
   + checksum); NVDM area 0 (0x7F0000–0x800000). The FOTA staging
   partition (0x4A0000, len 0x260000) is blank. The 4 KiB
   block-hash comparison leaves unmatched blocks only inside
   those named partitions — small byte deltas of this unit's
   ULTRA v1.5.0 build against the stock/ULTRA reference images
   (e.g. blocks differing by 3, 4, 11 bytes inside the CM4
   partition) plus the live/redacted NVDM blocks. No unidentified
   code-shaped region exists outside the FOTA image area.

### Verdict

**(b) NOT FOUND, with coverage stated.** Patterns: ELF magic +
ET_DYN/EM_XTENSA header validation (the structure of all 11 known
DSOs and the only shape the measured loader path consumes), the
target-word byte search, and a full non-blank region inventory
against the partition table. Coverage: the entire 8 MB image;
redactions touched only NVDM record payload bytes in
0x408000–0x428000 and 0x7F0000–0x800000, so code-region coverage
is complete for this image. **The inventory half of reopening
condition (1) is settled negatively for this image**: no
companion-module bytes, and no unidentified code that could be
one, exist in this unit's flash outside the FOTA image — the
flash outside the FOTA image's 0x297000 holds only the
bootloader area, the segments at their flash destinations, the
two NVDM areas, ROFS, a blank FOTA staging partition, and a
32-byte version marker.

Caveats, exactly as far as they reach:

- This is an **ULTRA v1.5.0** image from one right earbud, not a
  stock image. The DSP segment in it is byte-identical to the
  stock packaged segment (measured above), so the DSP-side
  inventory is the stock DSP inventory for this unit; a stock
  unit's non-DSP partitions were not searched here.
- The search proves absence of a *stored* companion in this
  flash. It does not prove no companion can exist: RESULTS-IO's
  loader verdict already established that the only code that can
  occupy IRAM is the 11 DSOs, each loaded by its own stream's
  open — the companion at vivid base + 0x149C8 would be **one of
  the 11 known DSOs**, placed there by a different stream
  opening first. Its bytes were never missing; its *placement*
  is what is missing.
- **Stream-open ORDER is not servable from a static dump** (the
  docs say so: `parity-harvest.md` needs-audit table — DSP RAM
  and the module table are not host-readable through any surface
  in-tree). That half of condition (1) remains open regardless
  of this verdict.
- **Condition (2) stands regardless**: IQ Part 2 measured no
  processed output in the completable prefix, and IY measured
  none in the post-call remainder either. This verdict does not
  reopen the closure, and nothing in it closes the closure
  further than IQ already did — it removes one hypothetical
  (a 12th module stored outside the FOTA image) from condition
  (1)'s inventory half, for this image.

Method limits, stated: the ELF census cannot see a module stored
compressed, encrypted, or as raw non-ELF code. Against that: the
measured loader path consumes ELFs only; every non-blank flash
region is accounted for by an identified partition (ROFS content
is named audio files, NVDM is the record store, staging is
blank), leaving no unidentified bytes for such a form to hide in
on this image.

## 5. What a future real-device parity harvest would still settle

From `docs/parity-harvest.md` (Task GO, format v2 refinement by
Task JA). The harvest is one Lab-tab button; no real-device run
has happened yet — all its verification is simulator-side, and
the maintainer runs it on real hardware himself. This annex did
not run it.

It would settle, that this annex cannot:

- **Per-bud differences (left vs right)**: the partner bud read
  through the RACE relay — its 13 identity records, its DSP NVKEY
  state (ANC status + runtime gain, A2DP latency, chime volume,
  the four custom PEQ coefficient slots), and its four flash legs
  (boot region, both NVDM areas, full flash). The evidence image
  in §4 is one right earbud only; whether the left bud's flash
  and DSP state match it is unmeasured. (Relayed 0x0403 is
  implemented in-tree but was not capture-proven on AB157x before
  the first real run; a refused leg is itself recorded surface
  evidence.)
- **On-device DSP0 vs packaged DSP0, as a standing comparison on
  a stock pair**: §4 measured this for the one ULTRA v1.5.0 unit
  (byte-identical). The harvest's agent + partner full-flash legs
  give the same comparison for both buds of a real pair, diffed
  against the FOTA raw image — and the complete per-bud
  NVDM/identity/DSP-state difference set.
- **The runtime gain the DSP reports in each hear-through mode**:
  stream-state probes (ANC status NVKEY, raw + parsed runtime
  gain, packet-log high-water marks) bracket the harvest's ANC
  mode cycle — the host-visible shadow of the DSP stream
  framework's transitions, segmented per mode.

It would NOT settle, by design of the surface (parity-harvest
needs-audit table):

- **Stream-open module load order** — the second half of
  reopening observation 1. No phase can add it: DSP RAM and the
  module table are not host-readable through any surface in-tree;
  the firmware's DSP fault-dump facility is a speculative window
  only. The full-flash legs + stream-state probes narrow the
  inventory half (and §4 of this annex has now settled that half
  negatively for the 2026-12-14 ULTRA image); the order half
  stays open after the run.
- **Vendor encoding-row semantics** (A1/A2 density words,
  maddn.s, the MAC word, the trace-hook word, the FE family):
  needs a hardware differential with a consumed result, a vendor
  TIE definition, a symbolised build, or a licensed ISS — none
  producible by the RACE surface; a full-flash dump adds bytes,
  not semantics.
- The flash security registers (proven no host route; external
  SPI read only) and the B-1 first-exception source (hardware
  boot trace only).

There is no host-side control that opens an A2DP stream
(playback belongs to the phone), so the harvest's ANC cycle
remains the stream-framework exercise this surface offers.

## Closing statement

Verified: a base-Xtensa core with the MAC16 muls group closed,
executing the ANC control path end-to-end, stopping at named
walls (boot 463,036; stream_init 78,586; ANC kernel 228).
Assumption track: boot to 541,424 without reaching steady state,
stream_init returning at 278,932, PEQ returning at 577, the ANC
kernel stopped at 232 at the A5 store wall — **no audio frame
has ever run and no per-mode metrics exist**, for the two
measured reasons RESULTS-IQ recorded. This annex adds one
measurement to that record: the companion module's bytes are
not hiding outside the FOTA image in the one real-device
full-flash capture held (§4, verdict (b)) — the missing thing
was never a 12th module's bytes, it is the placement of a known
module by a stream-open order no held artifact records, plus a
completable prefix that produces no processed output either
way.
