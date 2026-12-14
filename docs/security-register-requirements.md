# Are both genuine-boot inputs really needed? — the security-register requirement map

Task CK (2026-12-14). Question put by the maintainer: with the
NVDM-area dump in hand, could the SPI flash security registers
be *reconstructed* from it — and is the second input (the
registers themselves) really needed at all?

All findings are static, from the S865 CM4 image
(V310.1.865.10; CM4 segment at flash 0x081CA000), cross-checked
against the emulator record in `emulator/docs/fault-model.md`
(addenda BN / BO / BV) and a fresh parse of the FOTA template
NVDM segment. Addresses below are S865 flash VAs unless noted.
The module under analysis is the factory configuration /
calibration module whose init chain sits at flash 0x081D6A90.

## Verdict, up front

**(B) — a residue is genuinely external-only, and it is exactly
one byte.**

- The calibration chain is **not guarded by NVDM state**: it is
  entered unconditionally on every boot that reaches host-init
  (§1). A provisioned bud's live area does not bypass it. The
  strong form of the caching hypothesis is refuted.
- The caching pattern the hypothesis predicted **does exist** —
  one level down. On the first boot whose AB15 item "2000"
  counter byte is 0, the chain merges the factory register
  records into AB15 working tables and writes them back, then
  sets the counter to 3 (§3). A provisioned bud's area
  therefore *does* carry the factory calibration — in derived,
  persisted form.
- For a **completing** boot, the entire 768-byte register
  space reduces to **one byte with one property**: offset
  **0x1A3** (security register 2, byte 0xA3) must not be 0xFF.
  Every other register byte is either never read, read only
  to be logged, consumed with a silent default/skip when
  absent, or reconstructible from the area (§2, §4).
- That one byte is **not reconstructible from the dump**: its
  two nibble fields are cached only in RAM, and a whole-image
  reference census proves nothing ever writes them to NVDM
  (§4.2). Its exact value is also consumed as configuration,
  so for a *genuine-behaviour* boot it is needed-exact, not
  just as a property.
- **30 register bytes are reconstructible byte-exactly** from
  the dump, plus 5 validity bytes as a proven property (§5,
  with the procedure). The remaining read bytes (154) are
  consumed as calibration values on boot/runtime paths; their
  absence changes applied parameter values, never boot
  completion — and on a provisioned bud the persisted tables
  already carry what those bytes produced at the factory pass.
- The two inputs gate **two different walls in sequence**:
  the chain (registers) runs before the state-restore loader
  (area). Neither substitutes for the other (§6).

Byte accounting for the 768-byte space (3 pages × 256):

| Class | Bytes |
|---|---|
| Never read by any code path | 578 |
| Read (all paths, boot + runtime) | 190 |
| — of which completion-critical | **1 (as a property: ≠ 0xFF)** |
| — reconstructible byte-exact from the area | 30 (+5 validity bytes as proven property) |
| — consumed as values, not completion-critical, not reconstructible | 154 |

Register 3 (offsets 0x200–0x2FF, 256 bytes) has **no reader
anywhere in the image**.

## 1. The chain's entry guard: there is none

The chain (0x081D6A90) is a straight-line sequence of 27 BL
calls plus a tail branch to a 28th function (0x081D6A4C). Its
only caller is a thunk at 0x081D0ECC, itself called only from
a log-and-call step function (0x0823D3F8 — a log line, then
the call; no branch over it), itself called from exactly one
site, 0x08261C7E, inside host-init proper (0x08261B58;
`main` at 0x08261ABC calls it unconditionally as its first
action).

Every conditional on that path tests a **loop counter
initialised from an immediate inside host-init itself**: a
pre-loop walks r4 = 2..15 calling a per-index getter, the main
walk processes table entries with r5 = 0..5 on one path and
6..7 on another, and then falls through into the block that
calls the chain step. The table being walked is built on the
stack from literal-pool constants. **No NVDM read, no flag
byte, no magic check, no version comparison gates the chain's
entry.** The chain runs, in full, on every boot — blank part,
template area, or provisioned area alike. (In the erased
configuration the boot faults at the registry search before
host-init, so the chain is never reached there at all; BN's
record. Everything in this doc is the mapped configuration.)

Two per-reader latches exist, both RAM-only and neither an
entry guard: reader 4 caches its byte in RAM and skips
re-reading within the same boot (§2, #4), and the merge
family is gated on a RAM byte mirrored from AB15 item 2000
(§3) — a gate on *rebuilding the tables*, not on entering
the chain.

## 2. The requirement map

### 2.1 The storage layer and the validity convention

All register reads go through one dispatch (0x081CF5A8) whose
only caller is the raw read (0x081CF610, flag 1). BN's
whole-image scan and this task's BL census agree: exactly one
dispatch caller exists, so **no code in this firmware ever
programs or erases the registers at runtime** — they are
factory-programmed OTP, written before this firmware first
runs.

Most readers use the checked wrapper (0x081D4DA8;
args = offset, buffer, length). Its contract, from the code:

- raw read fails → return 0;
- offset ∈ {0x14, 0x19, 0x33, 0x1A3} (the raw-value records)
  → return 1 on read success alone;
- any other offset → return 1 **iff buffer[0] == 0x01** (the
  programmed-record marker), else log and return 0.

So a record is "present" iff its first byte is 0x01, except
the four raw records, which are always "present" when the
SPI read succeeds. On a blank part every byte is 0xFF, so
every non-raw record reads as absent and every raw record
reads as 0xFF-filled. Readers treat "absent" as *skip*, with
exactly one exception (#4).

The apply sink used by many readers is 0x081D1588
(parameter-id, …, value) — a parameter-set call into the
audio/RF machinery. The interpolation helpers are
0x081D4C04 (linear), 0x081D4C48 (two-segment) and 0x081D4BC8
(fixed-point divide; asserts on a zero divisor, an
item-data-dependent path that genuine data never triggers).

The AB15 helpers are verify-A (0x081D4CD8: check-and-read —
the item must exist at exactly the expected size, else the
module assert stub fires) and verify-B (0x081D4D40:
check-and-write — same existence/size gate, then overwrite).

### 2.2 Per-reader map (chain order)

"Reg" offsets are storage-space offsets (page = offset >>
8). "Item" ids are AB15 item names as the firmware formats
them (e.g. "2016"). Consumption classes: **P** property check,
**X** copied/applied as exact values, **L** log-only,
**N** none. Assert column = a boot-stopping assert on absent
or blank data.

| # | Function | Reads | Consumption | Assert? |
|---|---|---|---|---|
| 1 | 0x081D4E2C | — | Classifies a RAM byte (driver-filled chip/board id) into mode byte 0x14206D69; log. **N** | no |
| 2 | 0x081D4E88 | — | Caches a driver getter's byte at 0x14209F24; log. **N** | no |
| 3 | 0x081D4EB0 | reg 0x33, 3 B (wrapper) | **P**: byte0 == 0x50 ∧ byte1 > 4 → sets flag byte 0x14209ADE; all three bytes logged | no |
| 4 | 0x081D1EE0 | reg **0x1A3**, 1 B (wrapper, return ignored; byte tested directly) | **P for completion** (byte ≠ 0xFF); **X**: high nibble → RAM 0x1420994E, low nibble → RAM state byte 0x14209954 (also the once-per-boot latch: if the state byte is already nonzero the read is skipped); two fixed parameter applies run in both branches | **YES — line 501, the wall** |
| 5 | 0x081D54E4 | items 2000 (6), 2004 (42), 2005 (42) verify-A; reg 0x100, 13 B (wrapper, return ignored; self-checks buf[0]==1) | Fills shared struct 0x14209EF1 (bytes +0..+3 and halfword +4 from item 2000 — byte +3 is the pass counter, §3). If the reg record is valid, its halfwords at buf +5/+11 → struct fields +8/+12; else defaults + error log. Items 2004/2005: index bytes select coefficients from the flash table at 0x0830C92C into struct 0x14209F00; a comparison drives apply(0x320, …) + a flag byte. **X** (reg bytes only when valid) | no (defaults path) |
| 6 | 0x081D4EFC | 22 wrapper reads (165 B): 0x100/13, 0x10D/13, 0x11A/3, 0x11D/5, 0x122/13, 0x131/7, 0x138/7, 0x13F/7, 0x146/7, 0x154/7, 0x15B/7, 0x165/13, 0x173/13, 0x181/7, 0x188/4, 0x18C/4, 0x190/3, 0x193/13, 0x1A0/3, 0x1A3/1, 0x1A4/2, 0x1A6/13 | **L** — every field of every record is a log argument; no stores, no applies (call census: wrapper + log only) | no |
| 7 | 0x081D5630 | reg 0x1A6, 13 B | Defaults-then-override: struct 0x14209F26 is filled with constants, then fields +2/+6 are overwritten from reg halfwords +5/+7 when the record is valid. **X** when valid | no |
| 8 | 0x081D5FAC | item 2001 (48) verify-A + verify-B | No register read. Counter-gated recompute of the item (lerps over the shared struct's endpoints), write-back; applies params 0x302/0x304/0x308 from item fields. One of the three "saves" | no |
| 9 | 0x081D695C | reg 0x154/7, 0x165/13, 0x173/13, 0x181/7 | All-or-nothing: any record invalid → whole reader aborts. Fields → RAM structs 0x14209F12 / 0x14209F06 / 0x14209F30. Then six sub-functions (0x081D6164…0x081D678C) interpolate items 2002 (16), 2003 (42), 2004 (42), 2005 (42), 2006 (21) and the argument items 200A/200B (38, with header item 2009 (8) and item 2001 read) against those structs, verify-B write-backs, counter-gated. **X** | no |
| 10 | 0x081D568C | item 2021 (85) verify-A + verify-B | No register read. Counter-gated recompute + write-back (second "save"); item fields → struct 0x14209E82 | no |
| 11 | 0x081D5CF0 | item 2007 (4) verify-A + verify-B; reg 0x15B, 7 B | Counter-gated: recomputes the item's two halfwords by lerp from reg fields (buf +1 hw, +3 B, +4 hw, +6 B) and the struct +4 halfword; write-back. Applies param 0x326 from the item either way. **X** as lerp inputs (not copied) | no |
| 12 | 0x081D5D74 | reg 0x162, 3 B | Applies 0x328 ← buf+1, 0x326 ← buf+2, when valid. **X** | no |
| 13 | 0x081D5868 | item 2022 (5) verify-A | No register read. Applies 0x106/0x116 from item bytes 0/1; item byte 2 → RAM 0x14209F25 | no |
| 14 | 0x081D575C | reg 0x10D, 13 B | Applies 0x104 ← B9, 0x102 ← B12, 0x114 ← B3, 0x112 ← B6, when valid. **X** | no |
| 15 | 0x081D57D0 | reg 0x11A, 3 B | Applies 0x102 ← buf+2, 0x112 ← buf+1, when valid. **X** | no |
| 16 | 0x081D5808 | reg 0x11D, 5 B | Additionally gated on reader 4's state byte (0x14209954) > 1. Applies 0x102 ← buf+4>>2, 0x106 ← buf+4&3, 0x116 ← buf+2, when valid. **X** | no |
| 17 | 0x081D58A8 | — | Crystal value select (17300 / 17500) from readers 1/2's RAM bytes; applies 0x11C. **N** | no |
| 18 | 0x081D5904 | reg 0x18C, 4 B | Applies 0x190 ← B1, 0x184 ← B2, 0x182 ← B3, when valid. **X** | no |
| 19 | 0x081D58FC | — | Tail thunk: sets a fixed parameter (10500) via 0x081D1AD8. **N** | no |
| 20 | 0x081D596A | reg 0x190, 3 B | Applies 0x190 ← buf+2, 0x182 ← buf+1, when valid. **X** | no |
| 21 | 0x081D59A2 | reg 0x1A0, 3 B | Applies 0x192 ← buf+2, when valid. **X** | no |
| 22 | 0x081D59CC | item 2016 (49) verify-A + verify-B; reg 0x138, 7 B | Merge family (§3). Applies 0x200 from the item | no |
| 23 | 0x081D5A80 | item 2017 (49) verify-A + verify-B; reg 0x138, 7 B | Merge family; applies 0x202 | no |
| 24 | 0x081D5B34 | item 2018 (49) verify-A + verify-B; reg 0x13F, 7 B | Merge family; applies 0x204 | no |
| 25 | 0x081D5BE8 | item 201C (49) verify-A + verify-B; reg 0x131, 7 B | Merge family (two-segment lerp); reg bytes 3/6 also → RAM 0x14209F2E/2F; applies 0x206 | no |
| 26 | 0x081D5DAC | item 201D (19) verify-A + verify-B; reg 0x146, 7 B | Merge family; an entry byte → RAM + apply (14, …) | no |
| 27 | 0x081D5EB8 | item 201E (19) verify-A + verify-B; reg 0x14D, 7 B | Merge family | no |
| tail | 0x081D6A4C | item 2000 (6) verify-A + verify-B | If the shared counter byte is 0: sets item byte 3 = 3 (and its RAM mirror) and writes back — the pass-complete marker. Third "save" | no |

Non-chain consumers of the register space (complete — the
raw read has exactly five call sites in the image):

| Site | Read | Consumption |
|---|---|---|
| 0x081CE50C (driver init; called from the host-init block immediately after the chain step) | reg 0x09, 1 B, raw | Buffer pre-filled 0x1F; bits [4:0] inserted into a hardware register field. No validity check, no assert. **X** with a default |
| 0x08266A08 (runtime lazy getter; caller 0x081F8F1C) | reg 0x08, 1 B, raw | Cached into RAM on first use. No check. **X** |
| 0x081D6ED4 (runtime worker; callers 0x0822A7A4, 0x082409CA) | reg 0x14, 5 B and 0x19, 5 B, raw | **P**: byte 4 == 1 gates use of the packed fixed-point fields (two float pairs, and an 11-bit value with default 1401); defaults stored to RAM globals otherwise |
| Module runtime API (0x081D27xx–0x081D38xx) | reg 0x122/13, 0x193/13, 0x14/5, 0x19/5 (wrapper) | Runtime re-reads of records already in the map; not on the boot path |

## 3. The NVDM side: the cache exists — as a first-boot build pass

The merge family (readers 22–27) is one repeated shape:

1. verify-A the item (must already exist at the exact size);
2. wrapper-read the register record — invalid → return;
3. **iff the shared counter byte is 0**: copy the record's
   bytes 1–6 verbatim into the item's entry 0 (item bytes
   1–6, identity offsets), interpolate the item's remaining
   entries from those endpoints, verify-B the item back;
4. either way, apply a parameter from the item's current
   contents.

The counter byte is AB15 **item 2000 byte 3**, loaded into
the shared RAM struct (0x14209EF1 +3) by reader 5, tested by
readers 8, 9's sub-functions, 10, 11, 22–27, and set to 3 —
with a verify-B write-back of item 2000 — by the chain's
tail function at the end of the same boot. Readers 8 and 10
(the item-2001 and item-2021 recomputes) are gated on the
same byte, which is why BV's "three persistence saves"
(2000 / 2001 / 2021 write-backs) all fire or all don't.

A fresh parse of the template segment (this task; the
assembler's `parse_records`, all 320 record checksums
valid) shows the pre-pass state:

- **Every item the chain touches is already in the
  template**, at exactly the size the chain demands: 2000
  (6), 2001 (48), 2002 (16), 2003 (42), 2004 (42), 2005
  (42), 2006 (21), 2007 (4), 2009 (8), 200A (38), 200B (38),
  2016/2017/2018/201C (49), 201D/201E (19), 2021 (85), 2022
  (5) — and the restore loader's 20F1–20F4, 204A, 2300.
- **Item 2000 in the template is `01 FF 00 00 68 10`** —
  byte 3 (the counter) is **0**: the template is the
  *pre-first-boot* state. The pass has not run on it.
- The only items a provisioned area holds that the
  template lacks are **20F5 (321 B) and 20F6 (161 B)**
  (BV). This task adds their provenance: the module's
  runtime API holds the verify-B **writers** for exactly
  those two items (call sites 0x081D392A / 0x081D39DE) —
  they are written by runtime provisioning events, never
  shipped, never written on the boot path.

So a provisioned bud's area differs from the template in
*contents*, not inventory (plus 20F5/20F6): counter = 3,
merge items holding the register-derived entries, derived
tables holding the interpolated outputs. That is the
factory pass's receipt, and item 2000 byte 3 is its
provenance marker — readable from the dump in seconds,
before any boot is attempted.

## 4. The verdict in detail

### 4.1 What a completing boot actually needs from the registers

Exactly one byte, as a property: **offset 0x1A3 ≠ 0xFF**
(reader 4). Everything else in the space fails soft:

- absent records are skipped (wrapper returns 0; readers
  return or take defaults) — readers 3, 5, 7, 11, 12, 14–16,
  18, 20–27, reader 9 (whole-reader abort), reader 6 (logs
  nothing);
- item-driven readers (8, 10, 13, tail) don't touch the
  registers at all;
- the two raw boot-adjacent reads (0x09, and 0x14/0x19 at
  runtime) carry defaults.

This is corroborated dynamically by the existing record:
BN's one-byte diagnostic and BO's synthetic run both show
the chain completing with every register byte invalid
except a non-0xFF 0x1A3. The chain's verify-A calls are the
other hard gate in the chain, and they gate on the **area**
(all items present at size — true of template and
provisioned areas alike), not on the registers.

### 4.2 Why 0x1A3 is not reconstructible

Reader 4 is the byte's only boot-path consumer; its
nibbles land in RAM cells 0x1420994E (high) and 0x14209954
(low, the state byte reader 16 tests). A whole-image
literal census finds those two cells referenced from
exactly three places: reader 4 (writes both) and reader 16
(reads the state byte). **No function in the image copies
either cell — or the byte — into any NVDM item, and §2.1
shows no firmware path writes the register space at all.**
The byte is factory OTP whose only copies live in the
part. There is no traceable source for it in the dump, in
any package, or in the boot-region capture (which reads
the main array only). Any value we supplied would be
invention, which the standing rules forbid presenting as
genuine state.

For boot *completion* any non-0xFF value satisfies the
property; for *genuine behaviour* the exact byte matters
(the low nibble selects reader 16's apply branch; the high
nibble is a cached configuration field). The residue is
therefore stated precisely: **1 byte, needed-as-property
for completion, needed-exact for genuine behaviour,
external-only.**

### 4.3 What the dump does supply

- The restore loader's missing state (20F5/20F6) — the
  second wall, §6.
- The persisted calibration itself: on a counter-3 area,
  the chain applies from the items; the factory pass's
  outputs are the bud's real calibration, carried in the
  area.
- 30 register bytes byte-exactly (§5) — the entry-0 fields
  the merges copied — which matter for the counter-0
  regime and for fidelity of the merge/log paths, not for
  completion on a provisioned area.
- The provenance marker (item 2000 byte 3) that says which
  regime the source bud is in.

What it does not supply, beyond 0x1A3: the every-boot
direct-apply records (0x100, 0x10D, 0x11A, 0x11D, 0x15B,
0x162, 0x18C, 0x190, 0x1A0, 0x1A6, 0x33 and reader 9's
0x154/0x165/0x173/0x181). In an emulator boot fed the area
with a blank register space, those applies are skipped —
the boot's control flow and NVDM state stay genuine; the
post-boot parameter state differs from the genuine bud's
in those enumerated trim values (RF/audio calibration
trims, plus the two runtime bytes 0x08/0x09 and the
0x14/0x19 packed fields, which likewise fall back to
defaults). That is a fidelity delta to record, not a
blocker.

## 5. Reconstruction procedure (specification — not implemented)

Scope: the 30 byte-exact bytes + 5 validity properties.
First test is the real dump, per the tasking.

**Precondition (provenance).** Parse the captured area;
read AB15 item 2000, byte 3.

- Byte 3 ≠ 0 (3 in practice): the factory pass ran on this
  firmware; the merge items hold register-derived entries.
  Proceed.
- Byte 3 == 0: the pass never ran; the items hold template
  values, **not** register copies. Reconstruction from
  them is invalid — stop; the register records remain
  unknown (and the area is otherwise still fully usable:
  the loader's items and the chain's verify-A items are
  unaffected).

**Mapping** (store = the machine's 0x300-byte
security-register store; item payloads from the area parse):

| Store offsets | Source |
|---|---|
| 0x131, 0x138, 0x13F, 0x146, 0x14D | 0x01 — *property, proven*: the merges ran only after the wrapper returned valid, which for these offsets requires byte 0 == 0x01 |
| 0x132–0x137 | item 201C payload bytes 1–6 |
| 0x139–0x13E | item 2016 payload bytes 1–6 |
| 0x140–0x145 | item 2018 payload bytes 1–6 |
| 0x147–0x14C | item 201D payload bytes 1–6 |
| 0x14E–0x153 | item 201E payload bytes 1–6 |

**Cross-check.** Items 2016 and 2017 were both merged from
record 0x138 in the same pass (readers 22/23), by functions
whose copy blocks are instruction-identical, and the
verify-B call census shows no other writer of either item
in the image. Their entry-0 bytes 1–6 must therefore agree;
disagreement invalidates the 0x138 recovery (it would mean
the items were modified outside this firmware's paths).

**Everything else stays 0xFF** — in particular 0x1A3 is
left blank *deliberately*: the reconstructed store is
expected to park the boot at reader 4, and that park is
the experiment's predicted confirmation that the residue
is exactly one byte (§6). Filling it with anything but a
genuine capture would convert a labelled gap into
fabricated state.

## 6. The arrival experiment, and the other path

The two inputs gate two sequential walls — chain first
(thunk order at 0x081D0ECC: chain 0x081D6A90, then the
restore loader 0x081D1D74, then 0x081D235C / 0x081D34A4):

1. **Area only, registers blank** (mapped configuration).
   Prediction from this map: the chain is entered (no
   bypass); the only register reads issued before the park
   are reader 3's (offset 0x33, 3 B) and reader 4's
   (offset 0x1A3, 1 B) — readers 1–2 read nothing — and
   the boot parks at the line-501 assert. The model-7
   opcode-0x48 log is the counter. (The strong
   bypass hypothesis would predict zero reads and no park;
   the static guard analysis already refutes it, and this
   run is its on-real-data confirmation.)
2. **Area + reconstructed store** (§5). Prediction:
   identical park at reader 4 — the merge readers sit
   after #4 in chain order, so the reconstruction is not
   yet exercised by a full boot. Its validation is
   unit-level: drive the wrapper + one merge reader
   (harness/callLive-style) with the area's item and the
   reconstructed record; the merge is a pure function of
   (item, record), and feeding the reconstructed pair must
   reproduce the area's item byte-for-byte (a fixed
   point) — because that is how the item was produced.
   Any divergence falsifies the reconstruction or the
   provenance assumption.
3. **Area + reconstruction + a genuine 0x1A3** (only from
   an external read, whenever one exists): the fully
   genuine completing boot — chain passes on genuine
   state, loader restores 20F5/20F6, boot proceeds.

**The synthetic path under these findings** (synthetic
registers + real area): it passes the restore loader on
genuine items, and the chain's item-driven half runs on
genuine data; the register-driven half runs on pattern
bytes that fail validity everywhere (skips/defaults —
harmless) **except reader 4**, whose pattern byte passes
the ≠ 0xFF test with invented nibbles. The invented
content of the whole trajectory thereby shrinks to one
byte's two fields and their consumers (reader 16's
branch; the 0x1420994E field). It remains exploration,
labelled — but it is now *quantified* exploration.
Conversely, genuine registers (hypothetically) + the
template area would pass the chain genuinely and park at
the loader: the area is independently necessary.

**Consequence for the combined dump button (Task CJ):**
the NVDM leg remains necessary and now carries more than
the loader's two items — it is also the reconstruction
source and the provenance record. The register leg's
external-only residue is, after this analysis, exactly
one byte that matters (0x1A3), and BO's no-host-route
verdict stands for it unchanged.

## 7. Evidence index

- Chain + path: disassembly of 0x08261ABC (main),
  0x08261B58 (host-init), 0x0823D3F8, 0x081D0ECC,
  0x081D6A90, 0x081D6A4C; BL census of the full CM4
  segment (this task's scanner): the chain and the thunk
  have exactly one caller each, the register dispatch
  exactly one caller (the raw read), and the raw read
  exactly five call sites (the wrapper plus the four
  non-chain consumers of §2.2).
- Readers: full disassembly of every function in §2.2 and
  the helpers 0x081D4DA8 / 0x081D4CD8 / 0x081D4D40 /
  0x081D4C04 / 0x081D4C48 / 0x081D4BC8, the device
  dispatch 0x081CF5A8 and its init 0x081CF638, and the
  non-chain consumers 0x081CE50C / 0x08266A08 /
  0x081D6ED4. Function boundaries corroborated by
  `decomp/census-s865.json`.
- Template state: `decomp/tools/nvdm_assemble.py`
  `parse_records` over the stock S865 NVDM segment — 320
  records, all checksums valid; item inventory and item
  2000's bytes as quoted in §3.
- Dynamic corroboration (existing record, not re-run):
  BN's one-byte diagnostic and BO's synthetic-factory-state
  run (`emulator/docs/fault-model.md`), BV's template
  parse and loader dissection (ibid.).
- Scope: S865 image. The module is near-identical on
  S705/S605 per the censuses, but every address and offset
  above is S865's and was verified only there.
