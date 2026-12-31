# RESULTS-OV — Task OV: full-image proof campaign for .CUSTOM v7, difference dossier, trial protocol pointer

Date: 2026-12-31. Final assembly by worker 4 under coordinator OV,
from RESULTS-OV-P0.md (Phase 0 recon), RESULTS-OV-P1.md (Phase 1
runs), STATE-OV.md, OV-ULTRA170.md and TRIAL-PROTOCOL-V7.md in this
directory, plus RESULTS-JV4.md (jv4-wt, read-only) and the tail-class
account in RESULTS-NX.md, RESULTS-OC.md and RESULTS-NX2.md.
Emulator, harness and document work only. Nothing was flashed, no
hardware was touched, no package or ledger bytes were changed.

## 1. Verdict

- v7 (Artefacts A and B) boots to the same pinned endpoint as stock
  .10, with every instruction delta attributed and the same fault
  identity as stock.
- Across the NR scenario, the MagicPairing suite and the 135-record
  audio census, v7 shows no divergence that lacks a named cause. The
  only deliberate divergence from stock is the NR fix, and it fires
  in-class only.
- FINDINGS: none. No unattributed divergence was found in any leg.
- What this does not prove: anything past the emulator's fault wall.
  Bluetooth connection behaviour, image-level RACE, a full-image
  audio render and all real-hardware behaviour remain unproven
  (sections 3 and 5).

## 2. Full-image results

All legs ran on the pre-OY emulator generation: the Studio TS
emulator plus ft_formed/ae2run as on main at f17cbfc17, and the
Unicorn module harness for MagicPairing. The OY branch `oy-emulator`
sits at Phase-0 state; its shard prototypes in oy-scratch are not
integrated into any worktree, and no OY leg was adopted anywhere in
this campaign.

### 2.1 Boot to pinned endpoint

The endpoint is the BusFault-handler spin after stock's own fault.
No image reaches scheduler idle in this emulator, so the leg is
named "boot to pinned endpoint" throughout, never "idle".

| image | instructions | cycles | end PC | IPSR | fault cycle |
|---|---:|---:|---|---|---:|
| stock .10 | 24,002,595 | 50,000,001 | 0x4000920 | 5 | 6,938,006 |
| v5 | 24,002,669 (+74) | 50,000,002 (+1) | 0x4000920 | 5 | 6,938,000 |
| v7 A | 24,002,696 (+101) | 50,000,000 (-1) | 0x4000920 | 5 | 6,938,003 |
| v7 B | 24,002,696 (+101) | 50,000,000 (-1) | 0x4000920 | 5 | 6,938,003 |

The fault identity is the same in all four images: exception 5,
unmapped read at 0x1c20b608, faulting PC 0x081e50d2. Only the cycle
shifts, with the code on the boot path. Charter correction, stated
plainly: the campaign charter quoted 6,938,003 as the fault cycle.
That is v7 A/B's figure. Stock's own fault cycle is 6,938,006 and
v5's is 6,938,000 (RESULTS-OV-P1 section 1; Phase 0's section 2.1
carried the same slip and Phase 1 corrected it).

Attribution of the instruction deltas, reproduced exactly in this
campaign: v7's +101 is JV4's recorded attribution (ring-buffer trio
+91, relocation records "new-19" +10, 0x0828be94 0), and v7 A's
numbers match JV4's independent boot record field for field. v5's
+74 reproduces JV2's recorded v5 boot trace, attributed there to
the placed ports on the boot path. The MMIO first-touch address set
is identical in all four images; the only count differences are
polls of the free-running timer registers 0xa2130218 and 0xa2130418,
which shift with the instruction delta. v7 A and v7 B boot
summaries are identical in full.

### 2.2 NR scenario (single-bud partner-absent role refresh, image level)

Corpus: 192 refresh cases and 212 handler cases per image, run per
artefact against that artefact's packaged CM4 segment, controls
clean in every row (192/192 and 212/212, 0 failures).

| image | refresh in-class diverged | refresh out-of-class identical | handler in-class diverged | handler out-of-class identical |
|---|---:|---:|---:|---:|
| stock | 0/5 | 187/187 | 0/20 | 192/192 |
| v5 | 0/5 | 187/187 | 0/20 | 192/192 |
| v7 A | 5/5 | 187/187 | 20/20 | 192/192 |
| v7 B | 5/5 | 187/187 | 20/20 | 192/192 |

Stock and v5 are identical everywhere: the NR fix is not in v5.
v7 A and v7 B diverge in-class only. Every in-class case diverges,
every out-of-class case is identical, and the divergences are the
fix's finalising writes. No out-of-class divergence was found in
any image.

### 2.3 MagicPairing

The module slot (0x0822F300, 8,064 B) was extracted from each
packaged CM4 segment and byte-bound to its build module by hash
before any harness run. The harness then ran on the extracted
bytes.

| image | packaged module | byte-bind | harness |
|---|---|---|---|
| stock | absent; the slot holds stock bytes, no module exists | n/a | not run; recorded as absent, not a failure |
| v5 | C module, md5 ec0e6885… | yes, equals the fork-rewrite build module | 93/93 PASS |
| v7 A | Rust module, md5 95ab7cc6… | yes, equals the JV4 build module | 93/93 PASS |
| v7 B | Rust module, md5 95ab7cc6… | yes, same module as A | 93/93 PASS |

The C module in v5 and the Rust module in v7 are different bytes
and different implementations. On this 93-step suite they behave
the same: zero behavioural delta, nothing wider claimed.

### 2.4 Audio, function level

Population: the NC audio census, 135 records (CONTROL 100, DSP-IPC
17, MIC-IN 7, CODEC 7, OUTPUT 3, ANC-MIC 1). Byte-identical slices
are reported as such; differing records ran ft_formed's 6 formed
profiles with a stock-vs-stock control per profile, at the placed
span for v7 in-span records.

| image | identical-bytes | identical-formed | attributed-contained | attributed-contained-relocated | divergent |
|---|---:|---:|---:|---:|---:|
| stock | 135 | 0 | 0 | 0 | 0 |
| v5 | 134 | 0 | 1 | 0 | 0 |
| v7 A | 115 | 14 | 4 | 2 | 0 |

v5's single differing record is 0x0822f0e0, the region holding the
MagicPairing module slot: 6,091 differing bytes, 100 percent inside
the slot. v7 A carries no placed audio ports in v5's place; the
three census records v7 relocates stand byte-identical to stock in
v5.

The two attributed-contained-relocated records are 0x0825e02c and
0x0828be94. Their cave bodies make PC-relative calls that are
cave-based, so loaded at the stock address in the formed model the
calls land delta-shifted and fault on every profile, with the
control clean. The formed-at-stock-address method cannot adjudicate
them. The evidence that does exist: every differing byte sits
inside the declared change set, and their placement-level
validation rests on OA, NX-OA and OI, as recorded in JV4's
placed-a.json. That is a named method limit. It is not a measured
divergence and it is not a pass.

## 3. Blocked legs

These legs did not run. None was replaced by a weaker proof.

**Bluetooth connection establishment and teardown cycles,
full-image.** Missing, exactly: (1) a Bluetooth controller, HCI or
UART transport model in emulator/peripherals.ts (none exists);
(2) any host-event injection path into a running image; (3) a boot
that reaches a Bluetooth service at all, since boot stops at the
0x1c20b608 fault wall at about cycle 6.9M. OY leg in flight: shard
C, capture-shaped session coverage, aimed at this class of gap. It
has not landed as integrated tooling. Formed cases on individual
Bluetooth functions would not be connection establishment, so none
were run as a substitute.

**Image-level RACE surface exercise (0x2100, 0xFB05 read-backs).**
Missing, exactly: the same transport injection capability as above.
No path exists to inject RACE frames into a running image, and boot
stops at the fault wall before any RACE service runs. OY legs in
flight: shard A, formed state from harvest data, and shard B, the
RAM-resident code model, either of which could eventually form the
in-image dispatch state. Neither has landed integrated. The
protocol-model leg (VirtualTbDevice plus RaceClient) was
deliberately skipped: it executes no artefact bytes, so it would
prove nothing about these four images, and running it would only
have dressed a model up as evidence.

**Full-image audio render.** Missing, exactly: an audio stream
source and sink model for the SoC. soc.ts and dspCore.ts step the
Xtensa DSP, but no artefact ever renders a frame end to end, and
boot stops at the fault wall before the audio path runs. OY leg in
flight: shard D, an assessment of DSP assurance, with no engine
work. The function-level audio leg in section 2.4 is the strongest
artefact-byte evidence the current generation supports, and it is
not a render.

## 4. Difference dossier

Numbers first. Where a figure is an estimate, the basis is stated
next to it.

### 4.1 v7 against stock .10

**The tail-call defect, and what v7 carries instead.** The largest
defect class this programme has found in its own ports worked like
this. Stock often leaves a function through a tail call: it pops
its registers and branches to a real callee, which then runs. The
C conversions rendered many of those exits as a plain return. The
callee never ran. The Rust ports copied the C faithfully, so both
languages dropped the same work. The dropped callees were not
decoration. In the named cases they write state, clear gating
bytes, copy data, submit records, or produce the value the function
was supposed to return (RESULTS-NX section 1.1).

The audit that found this (NX) convicted 77 of the 665 conversion
ports in its pool. The fix programme (OC) then sorted the 77: 60
fixed, 16 pulled back to stock standing, and 1 parked fail-closed
as a blocker, record 0x082d4b00, which sits in no cleared set. Each
fix went into the C twin first and was mirrored into the Rust port,
then re-gated under a repaired runner that can see tail calls. The
re-validation pass (NX-2) cleared 59 of the 60: 44 validated and 15
validated with named residue. It also convicted one record OC had
counted as fixed, 0x082d4e24, whose dispatch table bytes had been
misread as code. OE fixed that record and OE-CHECK validated it,
which brings the placeable set back to exactly 60. One accounting
note: JV4's reconciliation table calls the wider Rust pool 666.
NX's audited pool is 665 ledger rows, with the MagicPairing module
counted separately. The 77 convictions are stated against the 665.

What v7 carries: every record it places comes from the validated
population, and the placed records whose sources went through the
fix programme carry the fixed sources. The 16 pulled records and
the blocker are not placed as ports. The fix's observable effect,
per record, is that the exit callee runs again with the register
state stock holds at the exit branch, and returns its result where
stock's flow returns it. Nothing about the fix changes any other
path, and the gates that cleared it run the tail target's body
instead of modelling the arrival as a call.

A static census also exists and needs careful reading: 2,095 of
the 7,441 C records carry the tail-call pattern on paper, 2,029 of
them new beyond the convicted set, plus 122 register-indirect
exits classed UNKNOWN. That is a queue for dynamic confirmation.
It is not 2,095 proven defects, and v7's placed set does not draw
on it.

**The NR double-connection fix.** On stock firmware a lone bud can
adopt its role state from a local mirror with no partner present,
then tear its own link down. v7 carries one deliberate divergence
from stock, 702 bytes in the shared cluster source: the refresh
unit 0x081FA540 and the handler unit 0x081FAB14 skip the
role-adoption finalising writes when the adopted value is 0x40 and
no AWS link exists. The scenario evidence from this campaign
(section 2.2): stock and v5 are identical on all 404 cases, so the
bug stands in both. v7 diverges on all 25 in-class cases (refresh
5/5, handler 20/20) and on nothing else (187/187 and 192/192
out-of-class identical). The divergences are exactly the finalising
writes. One named residual from JV4: the refresh unit's re-encoding
dropped one never-read stack-slot store to make room. No functional
state is affected, and the differential shows zero out-of-class
divergence through that position.

**MagicPairing, C to Rust.** Stock .10 has no MagicPairing module.
v5 carries the module written in C. v7 carries the rewrite in Rust.
Both packaged modules were extracted from their own packages,
byte-bound to their build modules, and run through the same
93-step harness: 93/93 each, zero behavioural delta on the suite
(section 2.3).

**Placed-port performance.** These are JV4's measured figures,
restated as estimates with their basis. The basis is executed
instruction counts over the placed set, converted at 208 MHz and
CPI 1.0. They are lower-bound estimates from instruction counts.
Nobody has measured wall-clock time on hardware. The population is
169 of the 170 placed records; 0x082eb4f2 is unmeasured, ships
standing, and is excluded.

- Placed records: 170 (116 in-span, 54 relocated), plus the
  MagicPairing module in Rust.
- Rust: 3,902,701 instructions standing, 2,887,769 at the adopted
  recipes. That is 26.0 percent fewer, an estimated 0.01876 s
  against 0.01388 s on the stated basis.
- C twins: 12,506,549 instructions standing, 7,616,912 at the
  adopted recipes. That is 39.1 percent fewer, an estimated
  0.06013 s against 0.03662 s.
- Recipes shipped in Artefact A, per JV4: Rust per-record target
  JSON 145, Rust -O3 8, Rust standing 17; C -O2 135, C -O3 9, C
  standing 26. Artefact B differs only in one pin: its extra
  record 0x082a13e4 ships Rust standing, so B reads Rust standing
  18 and C -O2 136.
- 46 validated records remain unplaced, every one named in JV4's
  relocation record. Their route is the extended-segment block
  build, the mechanism Artefact B proves for one record.

**Package-level identity against stock.** JV4's bindiff of
Artefact A against stock .10 attributes every differing byte: CM4
22,300 bytes by class, DSP0 0 bytes, NVDM payload-changed records
exactly {3901, F202, F203, FC06}, with FC06 reading
V310.1.865.10.CUSTOM.v7, and 0 unattributed bytes. Section 4.3
covers the ROFS comparison.

### 4.2 v7 against v5

v5's standing is weak, and the record says so plainly. NX convicted
64 of the 150 records v5 places. One of them, 0x081d9e5c, is a
placement defect as well as a port defect: its 16-byte placed span
overwrites the live neighbouring block at 0x081d9e68 in the shipped
v5 bytes. v5 as a whole is not validated. It stays byte-frozen as a
historical artefact, defects recorded, not retro-edited.

v7 was built after those convictions, and every record it places
comes from the validated population described in section 4.1. The
head-to-head legs from this campaign:

- Boot: v5 runs +74 instructions against stock, v7 runs +101. Both
  deltas are attributed (section 2.1). Both end at the same pinned
  endpoint with stock's fault identity.
- NR scenario: v5 is identical to stock on all 404 cases, which
  means the double-connection bug is present in v5 exactly as
  shipped. v7 carries the fix and diverges in-class only.
- MagicPairing: C module in v5, Rust module in v7, 93/93 on the
  same suite, zero behavioural delta.
- Audio census: v5 differs from stock in 1 of 135 records, the
  MagicPairing region. v7 A differs in 20 of 135: 14 placed ports
  proven identical on the formed corpus, 4 region records with
  every differing byte inside the declared changes, and the 2
  relocated records named in section 2.4 with their method limit
  stated. v7 places audio-census ports that stand as stock bytes
  in v5.

### 4.3 The ULTRA 1.7.0 line

Short form of OV-ULTRA170.md, which carries the full account with
sources.

Known about ULTRA 1.7.0 as a build: it is upstream Studio v1.11.0's
recommended Pro 3 V7 TB build for S865, shipped as revision 5, and
it sits on the same stock .10 base as v7. DSP0 is byte-identical to
stock, and the mover table matches stock. Against stock, exactly 4
of the 320 NVDM records change: 3901, F202 and F203 carry the name
"AirPods Pro", and FC06 carries the build's version tag. v7's NVDM
payload-changed records are exactly the same set, {3901, F202,
F203, FC06}, with FC06 reading the v7 tag instead. Of v7's 34 ROFS
files, 26 are byte-equal to ULTRA 1.7.0's adopted set, 7 are stock,
and 1, Slide_Up, is our own synthesis. The catalogue counts ULTRA's
own ROFS as 35 contents; that is a different object from v7's
34-file set, and the 26 figure belongs to the 34. ULTRA 1.7.0 also
adds six CM4 hooks over its 1.5.0 delta, one of them a link-key
record counter and checksum. No record shows v7 carrying those six
hooks.

Not known about the maintainer's own pair: whether the installed
build byte-matches the catalogued revision 5 package. No read-back
has been taken from the pair since he reported it runs ULTRA 1.7.0,
and the version string alone cannot separate revision 5 from
revision 1 or 4, because CM4 and NVDM are byte-identical across
revisions and only ROFS contents differ. The install route is not
recorded either, and it decides whether the pair still has the
popup and serial menu a vendor app update removes. His settings
state on top of the build, his pairing records, and whether the
pair shows the Mac-start, Forget This Device or single-bud drop
behaviours on ULTRA 1.7.0 are all unrecorded. The only single-bud
capture on file was taken on stock .8.

## 5. Only hardware can settle this

No softening. Each item below is open because no emulator leg can
close it.

- Real-silicon boot and runtime behaviour past the emulator's fault
  wall. Every image in this campaign stops at the same BusFault
  spin; what any of them does on real silicon after that point is
  unmeasured.
- Bluetooth connection behaviour at image level: establishment,
  teardown, and repeat cycles on a real link.
- RACE and FlyEQ behaviour of the shipped bytes on a real link,
  including the 0x2100 surface and the 0xFB05 read-backs.
- Audio rendering through the real DSP and codec path. The audio
  evidence here is function-level; no frame has been rendered end
  to end by any artefact.
- ANC transitions on the real pair.
- The double-connection fix's effect on the real insertion event.
  The scenario differential proves the finalising writes are
  skipped in the formed model; the insertion trigger hop that leads
  there was never proven in emulation.
- On-device FOTA mover behaviour for Artefact B above the old CM4
  length. B's mover length is 0x19D084 against the old 0x19D000;
  emulator viability is not device validity.
- Post-commit boot-failure fallback. It is UNKNOWN. NJ's pre-flight
  could not establish one, and nothing since has.
- Whether the maintainer's ULTRA 1.7.0 install byte-matches the
  catalogued revision 5 package (section 4.3).

## 6. Trial protocol pointer

TRIAL-PROTOCOL-V7.md, in this directory, is the companion document
to this report. It was revised on 2026-12-31 for the ULTRA 1.7.0
starting state: baseline captures are taken on ULTRA 1.7.0, test
expectations are scored against its catalogued behaviour, and the
rollback section restores ULTRA 1.7.0 first. The primary rollback
target is the ULTRA 1.7.0 package in the firmware corpus, SHA-256
a850748433a7964193827d4a6d7c744f2268cc19f2bb91d478219970c91ad252.
Stock .10 is the fallback only; flashing it does not restore ULTRA,
it lands the pair on plain stock with the whole ULTRA delta gone.
Executing any step of the protocol needs the maintainer's separate
per-step approval. Nothing in Task OV executed any step of it.

Documentation caveat, stated plainly: RESULTS-NJ.md could not be
located in any tree or branch during this campaign. The worker
assembling this report searched ov-wt and jv4-wt and the ov-proof
git history again and found nothing. The protocol's NJ-derived
facts (the flash pre-flight, the 5 to 11 minute pair timing, the
UNKNOWN post-commit fallback) rest on the coordinator brief's
summary plus verbatim corroboration in RESULTS-JV4.md section 7.
The flasher-route name in the protocol, the Studio/FlyCC FOTA
route, may need one phrase corrected when NJ is located.

Source-location note: RESULTS-OC.md and RESULTS-NX2.md were not in
this worktree's decomp/cwork/ as the campaign brief stated. They
were read in full at oc-wt/decomp/cwork/oc/RESULTS-OC.md and
nx2-wt/decomp/cwork/RESULTS-NX2.md. RESULTS-NX.md was present in
ov-wt as stated. No figure in this report comes from a file that
was not read this run.

## 7. Artefact identity block

All four campaign images, as recorded in RESULTS-OV-P0 section 1
and re-verified by the assembling worker this run (SHA-256 and size
recomputed; every value matches the Phase 0 record):

| artefact | path | size (B) | sha256 |
|---|---|---:|---|
| stock .10 | ~/workspace/airreps/firmware/V310.1.865.10_fota.bin | 1,624,576 | 47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615 |
| v5 (.CUSTOM v5) | ~/workspace/airreps/fork-rewrite/public/firmware/custom/V310.1.865.10_custom_fota.bin | 1,618,432 | 2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee |
| v7 Artefact A | ~/workspace/airreps/jv4-wt/public/firmware/custom/V310.1.865.10_custom_fota.bin | 1,621,504 | ceb2786692f056dfa6b84ff805bac95475301c494d770c692ce9770e2652c471 |
| v7 Artefact B (extended) | ~/workspace/airreps/jv4-wt/decomp/cwork/jv4/extended/V310.1.865.10_custom_fota_v7-extended.bin | 1,621,504 | 7cc5594498354df92c0d055a4e81f7c6ae018384cf5f850e81998b36529f8429 |

v5 has a second copy at ~/workspace/airreps/ns-scratch/v5.bin,
byte-identical to the copy above (same SHA-256). The ULTRA 1.7.0
rollback package named in section 6 re-verified this run at
1,615,360 B, SHA-256
a850748433a7964193827d4a6d7c744f2268cc19f2bb91d478219970c91ad252.

Branch: ov-proof, tip before this document's commit
cc41994acb385045a510a7711b5e05e267edbf9a. All packages were treated
as read-only inputs throughout the campaign, hashed before and
after the runs, and are unchanged (RESULTS-OV-P1 section 7; the
assembling worker's re-hash above is the third check).
