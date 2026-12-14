# Evidence arrival (Task CK on-arrival): inventory, reconstruction, and the genuine boot pushed to its next wall

2026-12-14. The maintainer supplied the emulator-evidence
bundle from a real S865 **right** earbud running
V310.1.865.10.ULTRA.v1.5.0, assembled offline from one full
8 MB flash read (read-only RACE 0x0403 page reads), plus the
full redacted 8 MB image it was cut from. The bundle's
security-register leg is the honest `no-host-route` record
(Task BO/CJ: no host route exists on stock or ULTRA; not
obtained), so the register side of this report is the Task CK
reconstruction, implemented and validated here for the first
time against a real dump, exactly as
`docs/security-register-requirements.md` §5–§6 prescribe.

The evidence lives **outside the repo** (corpus evidence,
never a build input):
`~/workspace/airreps/firmware/evidence/2026-12-14-ultra150/`
— the shipped area-1 file (SHA-256
`476fdc18d6a838ab464c2139cd71165d4139462164b0f7f861d64a600c053a5a`,
verified byte-identical to the full image's slice at
0x408000), the manifest, `REDACTIONS.json`, and the full
image (SHA-256
`51eaf6b2e780ab277a8fdb3afc2a4b88ba4c769c79bce61ab3e4aca61c08acad`).
Redaction policy (per the manifest): only identifying/secret
**value** bytes were replaced, with same-length synthetic
patterns and recomputed record checksums; every record keeps
its header, names, size and position. 19 records carry
synthetic values. The evidence is emulator input and analysis
reference only — under the standing independence rule it is
never a custom-firmware build input, data source, or byte
gate.

## 1. NVDM inventory — proven by parsing, and 20F5/20F6 are present

Method: every 4 KiB sector of the full 8 MB image was
scanned for the NVDM sector magic; each sector's record
chain was then parsed (20-byte headers, group/item names,
payload, the firmware's own even/odd section checksum —
every record's checksum verified). Two independent parsers
(the project's `decomp/tools/nvdm_assemble.py` rule,
re-implemented for the inventory, and the new
`emulator/nvdmParse.ts`) agree exactly.

**Exactly two NVDM areas exist in the image** — no other
sector run carries the magic:

| Area | Flash phys | Size | Sectors | Records | Checksums |
|---|---|---|---|---|---|
| Area 1 (registry id 15) | 0x408000–0x428000 | 128 KiB | 32 | 317 live (0xFC) | 317/317 valid |
| Area 0 (registry id 7) | 0x7F0000–0x800000 | 64 KiB | 16 | 137 live (0xFC) + 1 superseded (0xF8) | 138/138 valid |

Area 1 is the shipped bundle file: 317 live AB15 records
(the manifest's count), no duplicates, no superseded copies;
294 equal the v1.5.0 package template, 23 differ (the
factory-pass items, settings, and the one redacted record —
see §4). Three template records (1839, 183A, F2E5) are absent
from the live area. Area 0 is the bud's runtime area (sector
erase counts 5–7, vs 0–1 in area 1): 138 records, the single
superseded record being the older AB15/3A00 (state 0xF8,
sector 6; its live copy sits in sector 4).

**AB15 "20F5" and "20F6" are present, genuine, and exactly
where the state-restore loader looks for them** — in area 0,
which the emulator previously modelled as blank:

| Item | Size | State | Sector | Flash offset | Checksum |
|---|---|---|---|---|---|
| AB15/20F5 | 321 B | 0xFC live | area 0 sector 5 | 0x7F5B6A | valid |
| AB15/20F6 | 161 B | 0xFC live | area 0 sector 5 | 0x7F5CCB | valid |

321 B and 161 B are precisely the sizes the loader's
verify-A calls demand (Task BV). They were **not redacted**
(the manifest lists them under "kept genuine on purpose"),
so their content is the bud's real provisioning state. The
parent triage's naive ASCII scan missed them for the reason
the tasking suspected: it scanned only the shipped area-1
file, and the pair does not live there. The loader's nine
items split across the areas: area 1 holds 20F1 (15 B),
20F2 (18 B), 20F3 (81 B), 20F4 (161 B), 2021 (85 B),
204A (18 B), 2300 (11 B); area 0 holds 20F5/20F6. BV's open
question — whether a booted bud's area carries the pair at
phys 0x408000 — is answered with a refinement: the pair is
real and present, one area over, in the runtime area at
0x7F0000 that host-init formats when blank. (Why there:
20F5/20F6 are written by runtime provisioning events, per
CK §3, and area 0 is the area the runtime writes — its
erase counts show the churn area 1 never sees.)

The factory-pass precondition is confirmed from the parse,
not the manifest: **AB15 item 2000 in area 1 is
`01 FF 00 03 68 10`** — byte 3 (the pass counter) is **3**,
so the factory pass ran on this bud and the merge items
hold register-derived entries. Reconstruction (§2) is
therefore valid for this dump.

## 2. The CK §5 reconstruction — implemented, cross-check passed

`emulator/securityReconstruction.ts` implements the §5
procedure and nothing beyond it:

- **Precondition enforced**: item 2000 byte 3 must be
  nonzero; at 0 the function throws rather than reconstruct
  from template values. On this dump byte 3 is 3.
- **Cross-check passed**: items 2016 and 2017, both merged
  from record 0x138 in the same pass, agree on entry-0
  bytes 1–6 (`56 0D 71 8E 0C 5D`) — as §5 requires.
- **The store**: validity bytes 0x01 at 0x131, 0x138, 0x13F,
  0x146, 0x14D (a proven property, not copied values), and
  the 30 byte-exact bytes from the merge items' entry 0:
  record 0x131 ← 201C (`06 07 00 A3 06 16`), record 0x138 ←
  2016 (`56 0D 71 8E 0C 5D`), record 0x13F ← 2018
  (`28 0D 6C 5B 0C 58`), record 0x146 ← 201D
  (`C0 04 1A 8E 04 04`), record 0x14D ← 201E
  (`B2 04 1A 82 04 04`). 35 non-0xFF bytes in total.
- **Offset 0x1A3 is left 0xFF deliberately**, as §5
  prescribes: it is the one completion-critical byte, it is
  provably not reconstructible from the area, and filling it
  with anything but a genuine capture would fabricate state.

### Fixed-point validation (CK §6 experiment 2)

The full-boot half of the experiment is runs A/B in §3
(the reconstruction is not exercised before reader 4, and
the park is identical — as predicted). The unit-level half
was run as prescribed, with one harness necessity made
explicit: the merge readers rebuild only when the shared
pass counter is 0, so the harness booted a **copy** of the
genuine area 1 with item 2000's counter byte set to 0 (its
record checksum repaired so the copy stays well-formed;
the genuine area itself was never mutated), the
reconstructed store, area 0 genuine, and — because the
chain cannot pass reader 4 otherwise — the single 0x1A3
property byte of §3 run C. All six merge readers ran their
verify-B write-backs (9 verify-B calls in total, including
readers 8/10 and the tail), and the chain completed.

Result, per item, comparing the post-chain live record
against the genuine item:

- **2016, 2017, 2018, 201C, 201E — exact fixed points.**
  The rebuilt payload equals the genuine payload
  byte-for-byte; the NVDM write layer, called with bytes
  identical to the stored record, left each record in
  place (no append, no supersede).
- **All six items reproduce the reconstructed record bytes
  exactly**: entry 0 (payload bytes 1–6) of every rebuilt
  item matches the genuine item — the 30 bytes the
  reconstruction actually claims are byte-exact under the
  firmware's own merge code.
- **201D — one derived byte drifts.** Its rebuilt payload
  differs from the genuine item at exactly one byte,
  payload offset 11 (`0x1C` genuine → `0x1A` rebuilt; the
  record-derived entry 0 is exact). Two candidate causes
  were tested: base-item dependence is **refuted** (with
  the template item as the merge base — the genuine pass's
  actual starting item — the same byte drifts
  identically); the remaining explanation is that reader
  26's interpolation for this item consumes a shared-struct
  field fed by register records the reconstruction does
  not cover (reader 5's fields from record 0x100 and/or
  reader 9's structs, which abort in the harness because
  records 0x154/0x165/0x173/0x181 are genuine-register-fed
  on the bud and absent in the harness). CK §6's premise
  that the merge is a pure function of (item, record)
  therefore needs this one refinement: for 201D it is a
  function of (item, record, one genuine-fed struct field).
  The §5 reconstruction itself — a claim about 30 bytes +
  5 validity properties — stands validated.

Item 2000's own write-back closed the pass in the harness
exactly as on the bud: the live copy's counter byte is 3
again after the chain.

## 3. The genuine boot runs

All runs boot the **stock** S865 image (V310.1.865.10
package, source-built boot region) with the genuine areas
loaded through the intake API — area 1 via the existing
`setNvdmArea()`, area 0 via the new `setNvdmArea0()`
(§5) — and differ only in the security-register store.
Register reads were counted at the modelled part
(`OpFlashDevice.readSecurityRegister`); page programs into
area 0 were counted the same way.

### Run A — genuine areas, blank registers (CK experiment 1)

- Host-init is reached; NVDM init accepts **both** genuine
  areas as formatted — **zero page programs into area 0**
  (the blank-part boot formats it; the genuine boot does
  not need to). The by-name directory builds with area 1's
  317 live markers.
- The calibration chain is entered (no bypass — CK §1's
  static verdict confirmed on real data).
- Register reads before the park, in order: storage offset
  **0x08** (1 B — the runtime lazy getter at 0x08266A08,
  called on the boot path before the chain; the one read
  CK §6's prediction did not enumerate, and it is not a
  chain reader), then the chain's own reads: reader 3's
  record at **0x33** (3 B), then reader 4's byte at
  **0x1A3**. Readers 1–2 read nothing, as mapped.
- The boot parks at the **line-501 assert**, entered at
  instruction **16,098,515** (LR 0x081D1F13, inside reader
  4), followed by the single deliberate-crash fault event
  and the handler-context poll park (pc 0x081CBC7C, ipsr 6)
  — the same wall as the template boot (17,307,263),
  reached 1,208,748 instructions earlier because the
  genuine area 0 needs no format pass and the genuine
  area 1 scans differently. 9 channel sends, host-init
  entry 1, Phase-3 suspects 0/0/0.

### Run B — genuine areas + reconstructed registers (CK experiment 2)

**Bit-identical to run A**: same assert entry
(16,098,515), same total instructions (19,235,390 at the
40M-cycle mark), same register-read multiset. The §6
prediction holds exactly: the reconstruction touches only
offsets ≥ 0x131, which sit after reader 4 in chain order,
so a full boot cannot exercise it — its validation is the
fixed point of §2. The park at reader 4 with the
reconstructed store in place is the experiment's predicted
confirmation that the completion residue is exactly one
byte.

### Run C — + the 0x1A3 property byte: the chain and the loader complete

One deliberate, labelled step beyond the genuine evidence:
the reconstructed store with offset 0x1A3 set to **0x00** —
the minimal value satisfying the proven ≠ 0xFF property.
Its nibbles are invented (the genuine byte is
external-only); per CK §4.2 the invented content of the
whole trajectory is thereby exactly one byte's two fields
and their consumers (reader 16's gated applies — not taken
at low nibble 0 — and the cached field at 0x1420994E).
Everything else in the machine is genuine or reconstructed
per §5. The store is loaded via `setSecurityRegisters()`,
so the synthetic-factory-state flag stays **false** — this
is not the BO pattern fill.

- **No assert anywhere in 600M cycles.** Reader 4 passes;
  the chain runs in full on genuine items and the
  reconstructed records (289 register-byte reads in total,
  including reader 5's record 0x100 sweep, reader 6's log
  sweep, reader 9's records, and the merge family reading
  the reconstructed records at 0x131–0x153). With the pass
  counter at 3, the merges take their no-rebuild path and
  the three persistence saves do not fire — the genuine
  area needs none.
- **The state-restore loader runs and completes**: all
  nine verify-A restores succeed (22 verify-A calls in the
  run, chain + loader; the loader's nine include 20F5 at
  321 B and 20F6 at 161 B, found in area 0 through the
  per-area find). The wall that ended every previous
  synthetic exploration (Task BV) does not exist on
  genuine state.
- Host-init completes and the boot proceeds into runtime:
  the channel-send wrapper fires **105,526** times (vs 9 in
  every parked boot), with the core cycling through sysram
  and flash runtime code — a live, still-progressing
  trajectory, not a spin. Phase-3 suspects remain 0/0/0
  (no host has connected; nothing in D3's scope has been
  exercised yet).
- **The next wall**: at cycle **502,430,294** (instruction
  **248,925,385**) the core takes a **BusFault (exception
  5) on a read at address 0x800000** — the first address
  past the modelled 8 MiB flash array — and parks in the
  BusFault handler's poll loop (pc 0x081CBC7E, ipsr 5) for
  the remaining budget (303,738,557 instructions at the
  600M-cycle budget end). Sends freeze at 105,526 from
  that cycle. The faulting site is fully identified
  (snapshot taken at the raise, before the handler ran):
  the load is `ldrb.w r3, [r0], #1` at **0x081CB202**, the
  tail loop of the memchr-shaped routine at 0x081CB1A0,
  called from **0x08305F68** in a record-field walker that
  measures a string field as `memchr(value, 0, declared
  length)` and clamps the field length to the NUL position
  when one is found. Here no NUL was found: the scan
  pointer walked the flash array to its end (r0 =
  0x800001, post-incremented, at the raise; the searched
  byte is 0). What filled the walker's table and declared
  length — and what the real XIP window does at phys
  0x800000 — are not established by any evidence in hand;
  see the Task CR addendum in
  `emulator/docs/fault-model.md`.

## 4. Redacted records and the boot path

19 records carry synthetic values (manifest field list).
**None of them sits on the boot path.** Area 1's only
redacted record is AB15/F203 (the user-set device name,
flash 0x419FD0) — read on demand by the Bluetooth stack,
not by bring-up, the chain, or the loader; every area-1
record the boot consumes (2000–2022, 20F1–20F4, 2021,
204A, 2300, FC06) is byte-for-byte genuine per the
manifest's kept-genuine list, and the inventory confirms
their sizes and checksums. Area 0's redacted records are
the paired-host tables (1818/1819/183D/183E/1874, F304),
per-unit key-like values (1004, F31E, F32C, F32D, F33E,
F33F, FB01, FB19, FC0C, 1854), and the MagicPairing record
FC20 (magic, flags and pad genuine; key/hint/ratchet/cloud
fields synthetic — well-formed, but it cannot complete a
MagicPairing exchange with a real host). Those are
connection-lifecycle inputs: a future D3 run on this area
would exercise pairing state whose secret values are
synthetic, and any result there must be read with that
label. The boot path itself — chain, loader, host-init,
and the runtime activity of run C — consumed no synthetic
value except the single labelled 0x1A3 property byte.

## 5. Emulator changes staged with this report

- `emulator/machine.ts`: the second NVDM area is now
  loadable — `NVDM_AREA0_PHYS`/`NVDM_AREA0_LENGTH`,
  `nvdmArea0Image`, `setNvdmArea0()` (length-checked like
  its siblings), served by the flash byte/read paths with
  the program overlay above it, exactly as area 1.
- `emulator/nvdmParse.ts` (new): the NVDM area parser
  (sectors, record chains in both live and superseded
  states, the firmware's checksum rule) — the read side
  the inventory and the reconstruction are built on.
- `emulator/securityReconstruction.ts` (new): the CK §5
  reconstruction (§2), with its precondition and
  cross-check enforced as throws.
- `emulator/evidenceBoot.test.ts` (new): the pinned form
  of everything above — intake mechanics, the inventory,
  the reconstruction, the fixed point, and runs A/B/C.
  Skip-if-absent on the evidence + corpus, like the other
  corpus tests; **no evidence bytes are in the repo** —
  the tests read them from the corpus evidence directory.
- `emulator/docs/fault-model.md`: the Task CR addendum
  recording runs A–C and the new wall.

## 6. What D1 still needs

D1 (genuine boot completes host-init to a characterised
steady state) is **not yet claimed**:

1. **The 0x800000 BusFault must be dissected.** Its
   mechanism is characterised (a memchr string-field
   measure running off the end of the flash array, §3);
   its cause is not. Whether the walker's table/length
   state is a product of a subsystem the emulator models
   only partially (so genuine hardware, with that
   subsystem live, never sends the scan there), or the
   genuine firmware would march off the end on this data
   too — and what the real flash window returns at phys
   0x800000 if it did — is the next dissection, not
   settled here.
2. **The genuine 0x1A3 byte remains external-only.** Run C
   proves the boot completes the chain and the loader with
   the property satisfied by an invented byte; a
   fully-genuine completing boot still needs the byte
   itself (or a bud whose registers are read externally).
   Its two nibble fields shade reader 16's applies and one
   cached field; nothing else in the trajectory depends
   on them.
3. Past the BusFault, whether the trajectory reaches a
   steady state (and what that state is) is unobserved —
   the sends were still climbing when the fault hit.

What is settled: the evidence was sufficient for every
input D1 was waiting on except that one byte. The genuine
areas parse, load, and carry the boot through both of its
genuine-state walls; the register residue is reconstructed
and validated to the limit CK set for it.
