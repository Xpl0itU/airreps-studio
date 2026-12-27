# Boot-region dossier — flash phys [0, 0x14000) on AB1571AM

Scope: everything the in-hand firmware (decrypted S865 / S705 / S605
corpus + the decomp tree) reveals about flash phys [0, 0x14000) — the
80 KB below every FOTA mover destination — so that the region's
byte-matched decompilation is fully scoped before a hardware dump of
the region arrives (Studio dump button, separate task). The dump is
evidence, never a permanent dependency: once it lands, this region
enters the `decomp/` pipeline like the other images, and the
emulator/builds must reconstruct it from source.

Method: direct disassembly of the stock S865 CM4 image (capstone,
census extents from `decomp/census-s865.json`), a full aligned-word
scan of every segment of the S865 and S705 unpacked images, a
pc-relative literal-load census over all census function extents, an
immediate-operand census, header/TLV parsing of the stock packages,
and cross-checks against the S705/S605 images and the AB1562 corpus
analysis (`ab1562-image-analysis.md`, outside this repo). All
addresses are CM4 VMAs (XIP = 0x08000000 + flash phys) unless stated.

The region already has a name in Studio: `src/lib/dumper.ts`
DUMP_PRESETS calls it **"Bootloader & Partition Table"** —
"partition layout & FOTA bootloader", start 0x000000, length
0x00014000 — and `emulator/cpu.ts` EVIDENCED_REGIONS carries the
same name/evidence. This dossier tests that name against the code;
it holds up (§5).

---

## 1. Reference census

### 1.1 Package headers — nothing points into the region

All three AB1571AM stock packages (S865 `V310.1.865.10.CC`,
S705 `V310.1.705.59.CC`, S605 `V310.1.605.27.CC`) parse to the same
TLV set (0x0011 compression, 0x0013 version, 0x0012 movers, 0x0014
segment SHA-256s, 0x0020 chip `AB1571AM_Earbuds`, 0x0021 board,
0x00F0 flag). The mover table (TLV 0x0012, count 4, triples
[src, len, dst]):

| Mover | len (865 / 705 / 605) | dst |
|---|---|---|
| DSP0 | 0xA8000 / 0xA8000 / 0xBE000 | 0x14000 |
| CM4 app | 0x19D000 / 0x195000 / 0x199000 | 0x1CA000 |
| NVDM | 0x20000 | 0x408000 |
| ROFS | 0x32000 | 0x46F000 |

No mover writes below 0x14000, no TLV references the region, and
the header format has **no entry-point field at all** — a package
cannot name code in [0, 0x14000); whatever executes the mover table
(the FOTA apply path) is not itself delivered by a package. The
payload descriptor @0x106 ([0x1000, fileSize−0x1000]) is
package-internal. Verdict: **zero header references into the
region; the region is written by nothing in the FOTA flow** — it is
factory-programmed (or mask-ROM-managed) content.

### 1.2 The one structural consumer: the resource registry (CM4)

The only code in either image that reads fixed offsets inside the
region is a seven-function registry cluster in the CM4 app
(S865 addresses; S705 in §1.6):

| Function | VMA | Role |
|---|---|---|
| build_index | 0x081E5AC8 | scans the table, builds the sorted index |
| search | 0x081E5A68 | binary search over the index (82 B) |
| get_base | 0x081E5BF8 | search + return record[+0xC]; assert on miss (line 223) |
| get_size | 0x081E5C20 | search + return record[+0x14]; assert on miss (line 235) |
| get_pair | 0x081E5C48 | search + return both fields; −6 on null out-ptrs |
| reg_keys | 0x081E5C70 | register a caller key array after verifying all keys exist |
| range_check | 0x081E5CD8 | test [addr, addr+len) ⊆ some registered record's span |

Full semantics in §2. Every other consumer reaches the table only
through these functions.

### 1.3 CM4 literal-load census — 9 genuine loads, all classified

Resolving every pc-relative literal load in every census function
extent of the S865 CM4 segment whose loaded word falls in
[0x08000000, 0x08014000) yields exactly **9 loads**:

| Insn | Value | Meaning |
|---|---|---|
| 0x081E5ACE, 0x081E5B04 | 0x08000FF0 | registry scan end bound (build_index, ×2) |
| 0x081E5CE8 | 0x08000FFF | range_check first-page bound |
| 0x081E5AC8-cluster via mov.w | 0x08000000 | table base (immediate form, ×2 in build_index) |
| 0x08261BE0 | 0x08000000 | init: flash-window base in the memory-map struct handed to the channel-engine config (0x081D0368), span end 0x08800000 |
| 0x082662C0 | 0x08000000 | reset path: cache-controller region base (then `|0x100`, §5.3) |
| 0x0823AD48 | 0x08000000 | fn 0x0823AD38 (a resource-6 consumer): flash-base for phys↔XIP normalisation |
| 0x08267FF6 | 0x08000000 | assert/crash-dump cluster (0x08267E20 family): flash base, consistent with a memory-dump routine |
| 0x081DA51E | 0x08000073 | **false positive**: used as a bitmask (`tst` against `1 << (id − 0x606)`), not a pointer |
| 0x08283766 | 0x08010001 | **ambiguous**: passed as arg 0 (with args 1,2 = 0) to 0x081FD558 from a BT-stack function; value = phys 0x10000 with the Thumb bit set. Only literal in either image pointing into [0xFF0, 0x14000) proper. See §5.4 |

An immediate-operand census (111 raw hits) adds nothing else:
every remaining hit is the constant 0x08000000 used as the
window **bit-27 mask/test idiom** (`orr`/`bic`/`eor`/`tst`/`ands`/
`cmp` — phys↔XIP conversion and window-membership tests, e.g. in
range_check itself at 0x081E5CEA), plus two genuine window-base
constructions in the flash-driver cluster (0x081CEDD6, 0x081CEFB6,
inside the large function spanning 0x081CD7EC–0x081CF52C that also
hosts both range_check callers). **No code anywhere loads a
pointer to a fixed offset inside [0xFF0, 0x14000) other than the
one ambiguous literal above** — the rest of the region is reached
only by the boot process itself, not by the app.

### 1.4 CM4 data tables — the vector table does not point here

The app's vector table (256 words at flash 0x08342828, copied to
SRAM 0x04000000 by the app's own pre-main, which then sets VTOR)
contains **zero** entries in [0x08000000, 0x08014000): first words
are SP 0x04030000, Reset 0x081CA001, then SRAM-resident handlers
(0x040002C5, 0x040002E9, …). The app handles its own exceptions
without the boot region. The reset/boot path is analysed in §5.2.

### 1.5 Raw word scan — counts and why most hits are not references

Aligned-word scan for values in [0x08000000, 0x08014000) over every
segment (both models; S705 in parentheses):

| Segment | Hits | Dominant values / verdict |
|---|---|---|
| CM4 | 128 (133) | ~90× 0x0800F04F — an instruction-pair artifact in data (0xF04F is a common mov.w prefix halfword); the genuine loads are the 9 of §1.3 |
| DSP0 | 33 (33, identical offsets/values) | see §1.7 |
| NVDM | 29 (28) | record payload bytes (0x08000000, 0x08000800, 0x08002000, …); NVDM values are config data, not pointers |
| ROFS | 19 (19) | byte coincidences inside compressed audio (odd values like 0x0800F0AD, 0x0800A521) |

The scan is reported for completeness; only §1.3's method
(load-site resolution) distinguishes references from coincidences.

**Terminator absence, verified:** the byte pair
0x4D4D5544/0x444E4559 ("DUMMYEND") and the ASCII string occur
**nowhere** in any of the 11 unpacked corpus images or the 4
extracted DSP0 bins — the table the registry scans for is in no
package, confirming the AH4 corpus-gap claim independently.

### 1.6 S705 / S605 — identical registry design

S705 carries the same implementation at nearly the same addresses:
search at 0x081E5A60, build at 0x081E5AC0, same descriptor
(0x04024694), same end bound (0x08000FF0 literal at 0x081E5BCC),
same magics (literals at 0x081E5BD0 / 0x081E5BEC), and its
registered key array {1, 0, 8, 3, 4, 9} sits at 0x0831A1E0 (S865:
0x083222E4). Only the log veneer targets differ (0x08301288 vs
S865's 0x08309E10 — different sysram string-window layout). S605
shows the same literal pair (0x08000FF0 at raw 0xD9C0C, magic at
raw 0xD9C10 → pool at VMA ≈ 0x081E5C0C), i.e. the same design; its
registry functions were not separately disassembled. **One format
covers all three AB1571AM models.**

### 1.7 DSP0 — low-address literals, one open question

The DSP0 segments of S865 and S705 produce identical hit sets.
Thirteen hits lie in the DSP main image (file offsets < 0x5A80C,
before the 11 relocatable ELF DSOs); the rest are inside DSO
file ranges, whose contents are relocation-based and not absolute
pointers. Distinct values in the main image: **0x080000C0**
(off 0x9FB0), **0x0800908A** (0xA8B4), **0x0800069D** (0x1000C,
0x106E8), **0x08000985** (0x11A78), **0x08002010** (0x11FF0), and
**0x08000800** (7 copies, 0x4C908–0x4D03C — a repeated table or
pool constant). At least three of these words are demonstrably
loaded by L32R-shaped encodings at file offsets 0x49F1B
(→0x080000C0), 0x12011 / 0x4FF62 (→0x0800069D), 0x4EC7D
(→0x08000985), 0x12012 (→0x08002010) — so the DSP main image
genuinely loads pointers whose values fall at phys
0xC0 / 0x69C / 0x800 / 0x984 / 0x2010 if the DSP shares the CM4's
flash XIP window.

**Open question (flagged):** whether those values denote this
flash region (shared XIP window — the DSP0 segment itself is
addressed phys + 0x08000000 in the established DSP map) or a
DSP-private ROM/RAM window that happens to occupy the same
addresses in the DSP's own map cannot be decided from the corpus.
Discriminator once the dump lands: if phys 0xC0 / 0x69C / 0x800 /
0x984 / 0x2010 land on plausible structures in the dumped bytes
(e.g. 0xC0 = record 4's first word on the 0x30 grid), the
shared-window reading wins; if they land mid-record or on
implausible bytes, the DSP-private reading does. Either way the
DSP has a live dependency on *something* at those low addresses,
which the emulator's DSP map currently does not model.

---

## 2. Format reconstruction — the resource registry

Everything in this section is read off the S865 registry code
(build 0x081E5AC8, search 0x081E5A68, wrappers 0x081E5BF8–0x081E5D7C);
parsing a dump with it is mechanical.

### 2.1 The table

- Location: flash phys **[0, 0xFF0)**, XIP [0x08000000, 0x08000FF0).
- Geometry: **85 slots × 0x30 bytes**. The scanner walks from
  0x08000000 in 0x30 strides; slot *k* is at phys *k*×0x30.
- Termination: the first slot whose word0 == 0x4D4D5544 ("DUMM")
  **and** word1 == 0x444E4559 ("YEND") is the terminator and is
  not counted; reaching phys 0xFF0 also stops the scan. So data
  records ≤ 84 with an in-window terminator, or 85 if the window
  end is the only stop. ("85 records" in earlier notes = the slot
  count including the terminator slot.)
- A table with **zero** data records is a fatal assert in
  build_index (assert handler 0x08267E20, line 164).
- Keys (word0) must be **unique**: a duplicate makes the build
  fail with −5 and leaves the descriptor's built flag clear.

### 2.2 Record layout (0x30 bytes)

| Offset | Field | Evidence |
|---|---|---|
| +0x00 | **id / key** (u32) | the sort key and the search key; unique; the flash order is scanned as-is and the index is sorted by this field |
| +0x04 | unknown | never read by any app registry consumer; the terminator's second magic word lives here, so the boot stage treats +0x00/+0x04 as the terminator's signature pair |
| +0x08 | unknown | never read by app registry code |
| +0x0C | **base address** (u32) | returned by get_base; consumed as a memory-space base (flash XIP, RAM, shared-buffer and MMIO bases all occur — the registry is space-agnostic) |
| +0x10 | unknown | never read by app registry code |
| +0x14 | **size** (u32) | returned by get_size; consumed as a byte size; one consumer stores size>>12 (4 KiB page count) |
| +0x18…+0x2C | unknown (24 B) | never read by app registry code |

Fields +0x04/+0x08/+0x10/+0x18… are therefore owned by the boot
stage (or by consumers outside this image — the DSP, §1.7): the
app-side contract is exactly {id, base, size}. The terminator's
fields beyond +0x04 are unconstrained by the code.

**Payloads are pointed-to, never inline:** a record is a pure
descriptor for the span [base, base+size). Whether any record's
span lies inside [0, 0x14000) itself is unknowable until the dump;
the consumers in §3 point at spans all over the memory map.

### 2.3 Runtime descriptor and index (RAM)

Descriptor at sysram **0x04024694** (BSS — inside the app's
zero-fill span, so it starts zeroed):

| Offset | Field |
|---|---|
| +0x00 | u8 built flag (1 = index built and keys unique) |
| +0x04 | u32 record count |
| +0x08 | u32 index array pointer (heap: count×8 bytes via the allocator veneer 0x083096B0; in the AH4 emulator run it landed at RAM2 0x1420B610) |
| +0x0C | u32 registered key-array pointer (set by reg_keys) |
| +0x10 | u32 registered key count |

Index entry (8 bytes): **{+0: key, +4: record flash address
(XIP form)}**, insertion-sorted ascending by key at build time.
The builder also emits one trace log per record passing
(record+0xC, record+0x14) as varargs — the boot log of a real
device would enumerate every record's base/size, if it were ever
captured at level 4.

### 2.4 Search and wrapper semantics

- search(key, &out_ptr, &out_index): binary search over the
  sorted index; on a hit writes the record's flash address to
  *out_ptr and the sorted position to *out_index, returns 0. An
  index entry whose pointer word is 0xFFFFFFFF is treated as
  absent (tombstone convention of the underlying table library).
  On a miss: logs and returns **−3**.
- get_base / get_size: on a miss they invoke the fatal-assert
  handler (lines 223 / 235) — the firmware is not designed to run
  with a consumer's record missing; the lookup keys in §3 are
  **required records**.
- get_pair: returns the search's code (−3 on miss), −6 on null
  out-pointers; no assert (range_check handles absence).
- reg_keys(array, n): −6 null args, −2 index not built, −3 if
  any key is missing; on success stores {array, n} into the
  descriptor. Init calls it once with the array at flash
  0x083222E4 = **{1, 0, 8, 3, 4, 9}** (in that stored order).
- range_check(addr, len, &flag): normalises addr with
  `| 0x08000000`; **an address inside the first page
  [0x08000000, 0x08001000) is always "contained"** (the registry
  page itself is trusted); otherwise sets *flag = 1 iff
  [addr, addr+len) ⊆ [base, base+size) for some *registered*
  record. Callers: two wrappers at 0x081CF2D0 / 0x081CF498 in the
  flash/DMA cluster, themselves called from 8 sites
  (0x081E1DFA/DFE, 0x081E5472/7A, 0x081E9326/3C, 0x0823ACC8/CF4);
  one call passes len 0x1000 (a flash page).

All registry log calls pass format strings in the 0x0600xxxx
window (0x0601ADAC…0x0601B56C) — the BT subsystem string window,
a **separate corpus gap** (also absent from every package),
noted here because it means the registry's own log strings,
which would name the records, are not in hand either.

### 2.5 Reconciled against the S865 dump (2026-12-13)

The dump arrived (the maintainer's Studio dump of a real S865
bud; stored with the corpus outside the repo as
`bootregion_s865_V310.1.865.10.bin`, exactly 0x14000 bytes,
SHA-256 `2bc618c59d04f4f2cfc1bd9d6396b638c6423be61c44004d7da22c897a0479a2`).
Sections 2.1–2.4 above are the static prediction, kept as
written; this section is the reconciliation. The headline:
**the predicted format was right in every field** — and the
quick preliminary parse that seemed to contradict it (ids
apparently at +0x01, "DUMMYEND" apparently at phys 0x211) was
an artefact of a defect in the capture itself, not a different
format.

**The capture is frame-shifted by the dumper.** The Studio
dumper (`src/lib/dumper.ts`) parses the RACE
STORAGE_READ_PAGE (0x0403) response as a 7-byte header
[status, storageType, pageCount, addr(4)] + 256 data bytes.
Real hardware returns an 8-byte header (one extra byte, value
0x00 in all 320 pages of this capture, between the address
field and the data). The virtual device
(`emulator/virtualDevice.ts`) models the same 7-byte layout
the library assumes, so the library's own round-trip test
cannot see the defect. Net effect on every page of every
real-hardware Studio dump (this one and the earlier preset
dumps alike): file byte 0 of each page is the spurious header
byte (0x00), file bytes 1..255 are the true page bytes
0..254, and **the true byte 255 of each page is absent from
the file** — 320 bytes of the region are not in the capture
at all. The intake parser (`decomp/tools/bootregion_parse.py`)
undoes the shift per page (a single global +1 shift would be
wrong: it would fill each hole with the next page's spurious
byte) and recovers the missing bytes by the rules in §9.

**The reconciled table.** 11 data records; the terminator is
at slot 11 (phys 0x210), exactly where the format puts it.
Every field outside {id, base, size} — +0x04, +0x08, +0x10,
+0x18…+0x2C — is **zero in all 11 records and in the
terminator** (whose bytes past the magic pair are also zero).
§2.2's "owned by the boot stage" is therefore refined: in
this build those fields are reserved-zero; no boot-stage data
hides in them. The record spans **tile flash [0x1000,
0x800000) exactly** — no gaps, no overlaps; the only span no
record covers is the registry page itself, matching
range_check's first-page rule (§2.4).

| Slot | id | base (XIP) | size | span (phys) | app consumer |
|---|---|---|---|---|---|
| 0 | 0 | 0x08001000 | 0x1000 | [0x1000, 0x2000) | registered only |
| 1 | 8 | 0x08002000 | 0x1000 | [0x2000, 0x3000) | registered only |
| 2 | 1 | 0x08003000 | 0x10000 | [0x3000, 0x13000) | registered only |
| 3 | 3 | 0x081CA000 | 0x23E000 | [0x1CA000, 0x408000) | init channel-engine config (the CM4 region itself) |
| 4 | 4 | 0x08014000 | 0x1B6000 | [0x14000, 0x1CA000) | CCNI shared staging (the DSP0 region) |
| 5 | 6 | 0x084B1000 | 0x33F000 | [0x4B1000, 0x7F0000) | fallback chain / fn 0x0823AD38 |
| 6 | 7 | 0x087F0000 | 0x10000 | [0x7F0000, 0x800000) | region-table builder |
| 7 | 15 | 0x08408000 | 0x20000 | [0x408000, 0x428000) | region-table builder (the NVDM region) |
| 8 | 9 | 0x0846F000 | 0x42000 | [0x46F000, 0x4B1000) | structured config table (ROFS + FOTA staging) |
| 9 | 10 | 0x08428000 | 0x47000 | [0x428000, 0x46F000) | none in the app image |
| 10 | 16 | 0x08013000 | 0x1000 | [0x13000, 0x14000) | none in the app image |

Acceptance against §8 step 1: terminator at the predicted
slot ✓; ids unique ✓; registered set {0,1,3,4,8,9} ⊆ records
✓; every consumer key in §3 {0,1,3,4,6,7,8,9,15} present ✓.
Two records (ids 10, 16) have no app consumer — platform-enum
records the app never looks up; id 16's span is the boot
region's own last page. One §3 nuance the dump sharpens: the
"6/7/8 fallback chain" description stands, but the heaviest
key-6 consumer (fn 0x0823AD38, case 0x0A) computes
get_base(6) − 0x08000000 and get_size(6) into a RAM2 table —
it requires the base in XIP form, which is also what proves
record 5's recovered top byte (0x08): of all 256 candidates
for the byte the capture lost at phys 0xFF, only 0x08 makes
the base XIP-form *and* completes the exact flash tiling
(the intake parser proves this by enumeration, §9).

**Region layout as measured** (the §5 predictions scored in
§9): [0, 0x240) registry; [0x240, 0x3000) erased;
[0x3000, 0xC4F0) the first-stage bootloader (code + rodata,
§9); [0xC4F0, 0x14000) erased. Phys 0x10000 is erased, so
§5's ambiguous-literal hypothesis (a structure at 0x10000)
is **retired**. Of §1.7's DSP low-pointer candidates, phys
0xC0 lands exactly on record 4's id word; the rest land on
erased or mid-record bytes — not decisive, and the
DSP-private reading gains weight.

---

## 3. The key space — what the records are

Union of every key referenced in code: **{0, 1, 3, 4, 6, 7, 8, 9,
15}**. Per-key consumers (all verified by disassembly):

| Key | Consumer | Use |
|---|---|---|
| 0 | registered set only | no direct get_* site; validated via range_check |
| 1 | registered set only | same |
| 3 | init 0x08261B58 | base+size passed (with RAM2 0x14200000 / span 0x77000) to the channel-engine config calls 0x081D029C / 0x081D0214 / 0x081D0168 for channels 0 and 1 — this is the lookup whose failure blocks BT bring-up (AH4) |
| 4 | CCNI funnel builder 0x081D92F8 (via ack wrapper 0x081D9428) | base = CCNI shared-staging address (the CM4↔DSP mailbox region) |
| 6 | fallback chain head; fn 0x0823AD38 | base+size arithmetic into a caller struct |
| 6/7/8 | fns 0x081E5230 (base) / 0x081E5254 (size) | first-found fallback chain; the size variant additionally requires size ≥ 0x2000. Validator 0x081E52C4 re-checks the found record's size against 0x8000 / 0x20000 / 0x28000 / 0x2000 thresholds |
| 7 | region-table builder 0x081E62B0 | entry 0 = {base, size>>12} |
| 9 | getters 0x081E1E54 / 0x081E1E94 + direct site in 0x081F7AFC | base of a structured configuration table walked by the 0x081E1Exx cluster (variable-length entries, count byte at +2, flag word at +0x24, next-entry size at +8) |
| 15 | region-table builder 0x081E62B0 | entry 1 = {base, size>>12} |

The region-table builder writes its two entries (stride 0x1C:
{+0 base, +8 page count}) into a table at RAM2 0x14206EB4 and
publishes the entry count (0, 1 or 2) at 0x14230358 — a
memory-region table handed to another subsystem.

Keys 2, 5, 10–14 are never referenced by the app: the id space
is a platform-wide enumeration, and this build's table may hold
records the app never reads (candidates: records consumed by the
boot stage itself or by the DSP, §1.7).

**Finding:** the 85 slots are a **platform resource registry** —
one record per named memory/resource region of the SoC (flash
spans, RAM spans, the CCNI shared buffer, configuration tables),
published by the boot stage in page 0 of flash and consumed by
the app exclusively as {id → base, size}. It is not a partition
table in the FOTA sense (the movers already encode partitions);
it is the boot stage's contract with the application about the
memory map. This is also why the app cannot boot past BT
bring-up without it: resource 3's span configures the channel
engine the host stack runs on, and resource 4 is the DSP
mailbox.

---

## 4. Reset / boot path — what executes first

Proven from the app image (decomp/s865-app-map.md):

- The CM4 app segment **begins with code, not a vector table**:
  its first instruction loads SP from a literal (0x04030000)
  and its pre-main copies its own vector table from flash
  0x08342828 to SRAM and sets VTOR itself. An image that sets
  its own SP and VTOR is entered by a **jump**, not by reset
  vector fetch: something else runs first, places the segments
  (the movers), and jumps in.
- The DSP0 segment likewise begins with its Xtensa reset stubs
  at its segment base (phys 0x14000; the identical stub bytes
  head the AB1562 main image) — the first stage releases the
  DSP at that address; the DSP image is position-dependent
  there and is not itself moved by any code in the corpus.
- Nothing in any package can play the first-stage role (the
  packages are inert until moved). The executor of the mover
  table, the SHA-256/AES/LZMA verification chain, and the
  dual-core launch therefore lives in mask ROM and/or in
  [0, 0x14000) — and the registry table proves at least part
  of that region is persistent, structured, and read at
  runtime by the app.

## 5. Content prediction for [0, 0x14000)

| Occupant | Span | Grade | Evidence |
|---|---|---|---|
| Resource registry table | [0, 0xFF0) | **Proven** | §2: the app scans exactly this window with exactly this geometry |
| First-stage bootloader code (FOTA apply: header parse, SHA-256, AES-CBC, LZMA, mover copies; flash driver; DSP release; CM4 launch) | within [0xFF0, 0x14000), ≤ 0x13010 B | **Strong** | §4: the role must be filled outside the packages; Studio's own preset names the region "Bootloader & Partition Table — partition layout & FOTA bootloader"; 77.8 KB is a plausible budget (LZMA decoder, SHA-256, AES, SPI-flash driver, launch code) |
| A partition-layout block | unknown, small | **Medium** | Studio preset name ("partition layout"); the AB1562 config page embeds an analogous layout table (§6). The registry table itself may be what the preset's name refers to |
| CM4 vector table at phys 0 | — | **Refuted** | phys 0 is record data (the scanner treats it as such, and id 0 is a registered, required key); the app's vectors are in its own segment. The boot entry mechanism (mask-ROM dispatch vs a header-declared entry inside the region) stays **open** — the dump's first bytes discriminate: a small-integer word0 (= id 0) with the 0x30 record grid intact confirms table-at-0 |
| Special treatment of [0, 0x100) | [0, 0x100) | **Weak–medium** | the app's reset path programs the cache controller's XIP region as [0x08000100, +0x800000) — the first 0x100 bytes are deliberately excluded from the cached window while the rest of flash is included. No stronger claim: the table spans this boundary, so the split is about cacheability, not content class |
| A structure or entry at phys 0x10000 | at 0x10000 | **Weak** | the single ambiguous literal 0x08010001 (§1.3). Discriminator: the dump's bytes at 0x10000 (a plausible entry stub/table there resolves it; erased or mid-code bytes retire it) |
| DSP-consumed low structures | phys 0xC0 / 0x69C / 0x800 / 0x984 / 0x2010 | **Open** | §1.7: real DSP loads, undecidable address map |
| Factory / NV data beyond the table | unknown | **Speculative** | no code in the corpus reads any other fixed offset in the region; NVDM proper is a separate segment at 0x408000. Anti-rollback or boot-config state, if any, would be boot-stage-private |
| Erased / padding extents | unknown | **Unknown** | to be measured from the dump. AB1562's config page was 93.7% 0xFF; if the stage-1 image is compact, much of [0xFF0, 0x14000) may be erased padding. Bounds for stage-1 code: > 0 and ≤ 0x13010 bytes |

## 6. AB1562 cross-check — where the analogy holds

Holds:

- Same package format, header and mover semantics; AB1562
  packages likewise contain **nothing below phys 0x14000**
  (first dst 0x14000) and ship **no bootloader**.
- A low-flash "config / partition" concept exists there too:
  AB1562's segment 0 (a 0x1000 page at flash 0x14000) embeds a
  partition/layout table (other segments' dst/size at +0x000)
  and a resource/address table at +0xC00 — the same *idea* as
  the AB1571AM registry, in a different place and format.
- AB1562's main image starts with the same Xtensa stub bytes
  as AB1571AM's DSP0 segment — same boot-stub lineage.

Does not hold:

- AB1562's segment 0 is a 0x1000 **data** page (93.7% erased);
  AB1571AM's segment 0 is 0xA8000 of DSP0 **code**. There is no
  AB1562 analogue of a phys-0 table: its registry-like data
  lives inside its package at flash 0x14000, its table values
  are 0x282xxx-range RAM addresses, and its CPU is a single
  Xtensa app (no CM4/DSP split, no AES on packages). The
  AB1571AM registry — boot-stage-published, flash-page-0,
  consumed via a sorted-index library — has no AB1562
  counterpart to copy a format from. The reconstruction in §2
  stands on the AB1571AM code alone.

## 7. AH4 verification

Every load-bearing AH4 claim was re-derived from the code, not
assumed:

| AH4 claim | Verdict |
|---|---|
| Table in phys [0, 0xFF0), 0x30-byte records, DUMMYEND magics 0x4D4D5544/0x444E4559 | **Verified** (build_index disassembly) |
| Descriptor in sysram 0x04024694; index array in RAM2 (0x1420B610 in that run) | **Verified** (descriptor literal; index is heap-allocated count×8 — the RAM2 address is the run's allocation, not a fixed address) |
| Binary search at 0x081E5A68; boot lookup is key 3 from the get_base wrapper | **Verified** (init 0x08261B58 calls get_base(3) at 0x08261B98; the wrapper's return address 0x081E5C03 matches AH4's trace) |
| Region in no corpus package; terminator magic absent corpus-wide | **Verified** (§1.5, independent scan of all 11 raws + 4 DSP0 bins) |
| Erased-flash reads collapse the boot at this point | **Verified in substance** — see refinement 2 |

Two refinements (neither changes the conclusion or the settling
evidence):

1. **Builder entry.** The scanning function's entry is
   **0x081E5AC8** (census extent 264 B); AH4's 0x081E5AD0 is its
   third instruction (the first literal load). Same routine.
   Relatedly, "85 records" is the **slot** count: ≤ 84 data
   records plus the terminator, or 85 data records if the
   window end is the only stop.
2. **Failure mechanics under erased flash.** Statically, with
   every word 0xFFFFFFFF the builder does *not* diverge: it
   counts 85 pseudo-records (no terminator match), builds the
   index, detects **duplicate keys** (all 0xFFFFFFFF) and
   returns −5 with the built flag clear; reg_keys then returns
   −2 and get_base(3)'s search returns −3 over the all-equal
   index, reaching the wrapper's assert path. AH4's trace
   instead shows the search itself diverging (probe load at
   0x081E5A82 reading 0x1C20B608) — which implies the model's
   descriptor state at that moment (count / index pointer)
   differed from the static prediction, e.g. the build's
   results were not in the descriptor the search read. The
   discrepancy is in the model's dynamic state, not in the
   table format, and is pinned as a re-check item for §8: when
   the reconstructed region is mapped, the boot trace must
   show build returning 0 and search(3) found; separately, the
   erased-flash run should be re-examined against the −5/−3
   prediction. A short addendum recording this has been added
   to `emulator/docs/fault-model.md`.

## 8. Decomp plan — when the dump arrives

Intake: the dump (Studio dump button output,
`flash-boot-region_0x00000-0x14000.bin`, exactly 0x14000 bytes)
is stored with the firmware corpus **outside the repo**, SHA-256
recorded, treated like every other hardware-evidence artifact.

1. **Mechanical parse (day one).** A parser under
   `decomp/tools/` implements §2 exactly: walk the 0x30 grid,
   stop at DUMMYEND, emit the record set as JSON. Acceptance:
   terminator present, keys unique and flash-ordered,
   registered set {0,1,3,4,8,9} ⊆ records, every consumer key
   in §3 present. This settles §1.7's discriminators (record
   grid vs DSP pointer targets; word0 at phys 0; bytes at
   0x10000) in the same pass.
2. **Census of [0xFF0, 0x14000).** Entropy/erasure map;
   vector/entry hunt; Thumb-2 decode census (and Xtensa
   sampling if the content demands it) into
   `decomp/census-bootregion.json`, same schema discipline as
   `census-s865.json`; strings and log-format hunt (the stage's
   own strings, unlike the app's, should be in-region).
3. **Source forms.** The table becomes a **source-defined data
   asset** (`decomp/src/data/`, same pattern as
   `nvdm-defaults.json`): records authored as data, assembled
   by the build — never a checked-in dump slice. The code
   becomes promoted functions under `decomp/src/boot/` with
   the standard tiered proofs (C-byte / C-semantic / asm leaf)
   recorded in `decomp/ledger.json`. Padding/erasure is
   emitted by the build as such, with its extents declared in
   the source manifest, so the build emits exactly 0x14000
   bytes from source inputs only.
4. **Gate.** The reconstructed region must equal the dump
   **byte for byte** (this region's "stock" is the dump; the
   gate is reconstruction == dump, the same byte-identity
   discipline as the segment builds).
5. **Emulator consumption.** The memory model maps the
   **build output** (never the dump file) at XIP 0x08000000.
   Boot acceptance on the stock package: build_index returns
   0, reg_keys returns 0, search(3) found, the init slice
   completes with zero fault events, and the run passes the
   point where it currently parks — replacing the erased-flash
   expectation in the boot tests. `emulator/phase3-instrument.ts`
   is then re-run (its RHOS/AWS breakpoints finally become
   reachable), and the §7 refinement-2 re-check is closed out.
   If §1.7 resolves to a shared window, the DSP map gets the
   same reconstructed bytes; if DSP-private, it does not.

**Done means:** census + ledger entries complete; the source
build emits the region byte-identical to the dump; the emulator
boot crosses the table scan on the reconstructed bytes; and
**no test or build path reads the dump file** (grep-level
guarantee — the dump remains corpus evidence only, exactly
like the stock packages' role in the source-only builds).

Safety: this region joins the bootloader class under the
standing rule — reconstruction only, no modification work, and
nothing in this plan produces a flashable artifact.

## 9. Completion — the region as source (Task AU, 2026-12-13)

The §8 plan has landed, with two deviations forced by the
evidence, recorded here rather than silently absorbed:

1. **The gate compares against the reconstruction, not the raw
   capture.** §8 step 4 assumed the capture would be a complete
   byte image. It is not: the dumper's frame defect (§2.5)
   means the capture lacks the true byte 255 of every page.
   The build gate is therefore: build output ==
   **reconstruction** byte-for-byte, where the reconstruction
   is the capture with the shift undone and each missing byte
   recovered by a stated rule or explicitly flagged. A
   byte-compare against the raw file would be meaningless —
   the file's own bytes are shifted.
2. **The ledger is `decomp/ledger-bootregion.json`**, a
   separate file with the same schema as `ledger.json`, so the
   boot region's entries (and its different evidence basis)
   never mix into the app segment's build.

**Pipeline (all under `decomp/tools/`).**
`bootregion_parse.py` — intake: verifies size/SHA-256, undoes
the per-page frame shift, recovers holes by extent rules,
parses the registry with §2's format and mechanises the §8
step-1 acceptance (all pass; §2.5). `bootregion_recover.py` —
the remaining holes, by the channels below.
`bootregion_census.py` — census of the code extent into
`decomp/census-bootregion.json`. `bootregion_gen.py` — emits
the source tree. `bootregion_build.py` — the gate.

**The 320 missing bytes: 211 proven, 109 enumerated.**
Recovery rules, each mechanical: erased-extent (a hole inside
a measured ≥16-byte run of 0xFF is 0xFF) — 170; corpus-match
(the hole's 33-byte context occurs in the S865/S705/S605 app
images — shared IoT SDK library code — with every occurrence
agreeing) — 24; constant-extent — 4; string-forced (the byte
completes a word/format token of the string table with
exactly one possible character, or is the NUL terminator of a
complete CRLF-terminated string) — 11; registry-tiling (the
phys-0xFF byte, §2.5) — 1; pool-usage (the word 0xA2020000:
11 read-modify-write users at offsets 0x200–0x304, and the
only candidate block containing the app's known CKSYS
register 0xA2020250) — 1. The remaining **109 bytes** (103 in
code, 4 literal-pool top bytes narrowed to a candidate set, 2
in strings) are **not uniquely determined by this capture**:
a Thumb-2 opcode byte admits ~200 decode-consistent values,
and no corpus copy of the bootloader-specific functions
exists. Each is recorded in
`decomp/build/bootregion/holes.json` (and in the ledger for
the 103 in function spans) with its surviving candidate set;
the reconstruction carries the first surviving candidate,
marked as a choice, never as a recovery. **A re-capture with
the dumper's header parse corrected retires all 109 at once**
— every byte is then read directly, and the new capture must
agree with all 211 proven bytes and land inside every
candidate set, which makes the re-capture self-verifying.
Fixing `src/lib/dumper.ts` (and the virtual device's response
model, which mirrors the wrong header) is the one
Studio-side follow-up this task leaves behind; it was out of
this task's scope and is flagged for the maintainer.
**Follow-up landed (Task AY):** `dumpFlashRegion` now parses
the 8-byte header (data at payload offset 8, frames shorter
than 264 payload bytes rejected), and both device models —
the virtual device and the DemoTransport — emit the
hardware-true layout. The wire format is pinned in
`src/lib/dumper.test.ts` (raw response frames asserted
header-included, plus a synthetic-transport parser pin and a
loud-rejection test for the old 7-byte layout) and in
`src/lib/protocol.test.ts` for the DemoTransport. A
re-capture with the fixed dumper now reads all 320 missing
bytes directly and self-verifies as described above.

**Census outcome.** The code extent [0x3000, 0xC4F0) holds
the Airoha IoT SDK first-stage bootloader (its own strings:
`bl_fota_process`, "Begin FOTA upgrade", "FOTA upgrade
complete", "Jump to addr %x"; build stamp 2026/10/12,
`IoT_SDK_for_BT_Audio_V3.10.0.c43sp_YFY_1`, board
`ab157x_evb`): **149 functions** (75 leaves) by the
span-partition census, a string table at [0x918C, 0x9EAA),
pattern/data tables at [0x9EAA, 0xA30A), and a trailing data
block at [0xC150, 0xC4F0). The entry at phys 0x3000 is the
reset code (loads SP from a literal, `cpsid i`, calls through
pointer slots) — §5's "executor of the mover table… lives in
[0, 0x14000)" is confirmed in substance, with the measured
correction that the code is 0x94F0 bytes starting at 0x3000,
not a near-full region: [0x240, 0x3000) and [0xC4F0, 0x14000)
are erased (≈ 52.7% of the region). No separate
partition-layout block exists — the registry is what the
Studio preset's name refers to. §5's vector-table row stays
refuted (phys 0 is record data, word0 = id 0, as predicted);
the 0x10000 structure row is retired (§2.5); the DSP-pointer
row stays open with the DSP-private reading favoured.

**Source tree.** The registry is the data asset
`decomp/src/data/bootregion-registry.json` (records as
{id, base, size}; generated from the parse by
`bootregion_gen.py`). The code extent is
`decomp/src/boot/boot_*.S` (one file per 0x1000 band; each
function a `.text.func_<vma>` section) plus
`decomp/src/boot/extents.json` declaring the four extents
(registry / erased / code / erased). Function bodies are at
tier **asm-bytes**: the recovered bytes as `.byte` rows with
the full disassembly as comments (pool words as `.word`).
This is the residue tier, entered deliberately: emitting
instruction-level assembly — let alone C — for functions
whose bytes are partly undecided would bake guesses into
code. Promotion to instruction-level .S and then C follows
the standard ladder once a re-capture retires the 109
uncertain bytes; that promotion tranche is what remains of
this region's decompilation.

**The gate.** `bootregion_build.py` assembles the .S bands
with the pinned Arm GNU toolchain, links every section at
its VMA, emits the registry from the asset, fills the erased
extents, and composes exactly 0x14000 bytes.
`--verify`: **PASS — byte-identical to the reconstruction.**
The build reads nothing from the capture or the corpus; the
capture's filename occurs in exactly one file in the repo,
the intake parser (grep-verified across tools, tests and
build paths; the dossier's mentions are provenance text, not
read paths).

**Boot acceptance (emulator, build output mapped).** The
machine gained `setBootRegion()` (`emulator/machine.ts`);
default (null) keeps the erased behaviour and the AH4 pins.
On the mapped configuration (`emulator/bootregion.test.ts`):
build_index **returns 0** (descriptor at 0x04024694 reads
built=1, count=11, registered-key count=6); **search(3) is
found** — two searches (get_base at insn 1,421,852, get_size
at 1,421,899) with no fault; all nine type-2 channel sends
complete; **zero fault events and zero asserts over the full
120M-cycle budget** (and over a 240M-cycle diagnostic run).
The §7 refinement-2 re-check is **closed**: under erased
flash the builder did fail as statically predicted (returned
−5, built flag 0) — but it leaves count=85 and a valid index
pointer (0x1420B610) in the descriptor, and the consumer path
that calls search(3) does not gate on the built flag, so the
search ran over the 85-entry all-0xFFFFFFFF index and
diverged. Both the static prediction and the AH4 trace were
right; the firmware's missing-table behaviour is a latent
robustness bug that only an absent table triggers.

**New furthest point.** The mapped boot does not park in a
fault handler any more; it settles into a sysram status poll
— the loop at 0x04001696 reading MMIO **0xA0070044** (sampled
at pc 0x0400169C, thread mode), consuming the rest of the
budget at a steady 15M instructions per 30M cycles. The
sysram host-init task is not reached in this configuration:
under erased flash it ran only because the fault path
scheduled it. Characterising the 0xA0070044 contract (which
peripheral, which bit, what posts it) is the next
emulator-fidelity item, of the same class as AH4's completion
contracts. The Phase-3 instrument, re-run on the mapped
configuration, reports the nine sends and zero RHOS/AWS
suspect hits — the connection lifecycle is still ahead of
the furthest point, but the registry wall in front of it is
gone. Detail: `emulator/docs/fault-model.md`, Task AU
addendum.

**Safety.** Unchanged and absolute: this region is
reconstruction-only. The build output exists so the emulator
can map the region from source; nothing here is a flash
target, and the bootloader segment stays untouchable for
modification.

### 9.1 Re-capture retirement (Task BC, 2026-12-13)

The maintainer re-captured the region with the corrected
dumper (Task AY's fix). The re-capture
(`bootregion_s865_V310.1.865.10_fixed.bin`, exactly 0x14000
bytes, SHA-256 `f0860892721a4311…`, corpus evidence outside
the repo) was cross-checked by the new evidence-side tool
`tools/bootregion_retire.py` against everything the first
capture established, before any byte was folded in:

- **Registry identical** — the same 11 records, DUMMYEND at
  slot 11 (offset 0x210).
- **Non-hole agreement total** — the re-capture equals the
  reconstruction at all 81,600 directly-read positions.
- **Proven bytes: 211/211 agree.** Every byte the extent
  rules, corpus-match, string forcing, registry tiling and
  pool usage claimed as proven is confirmed. No recovery
  proof was wrong.
- **The 109 ambiguous bytes are retired** with their true
  values. 6 of the first capture's marked choices were
  already right; 103 were wrong, all in the code extent.

**The one prediction that failed — and why.** §9 said the
re-capture would be self-verifying because every true byte
must "land inside every candidate set". 83 of 109 did; **26
landed outside their recorded sets**. The sets were
predictions, not proofs, and the misses trace to two flaws
in the set generators (recorded per-hole in `holes.json` and
in the ledger's `recapture` block, and flagged in
`bootregion_recover.py` so future captures don't repeat
them):

1. **Decode-resync sets (25 misses).** Channel 4's survivor
   test anchored on a lattice decoded with the hole byte =
   0x00 (a 16-bit decode) and required the post-hole decode
   to re-align with that lattice at the next boundary, plus a
   branch-target-in-that-lattice filter. Any candidate
   ≥ 0xE8 — every value making the halfword at hole−1 a
   32-bit Thumb-2 prefix (hw1 ≥ 0xE800) — shifts the boundary
   by two and was systematically rejected; every affected set
   caps at 0xE5..0xE7. All 25 true bytes are byte #1 or #3 of
   a 32-bit instruction (`sub.w`, `str.w`, `ldr.w`, `bl`,
   `bne.w`, `bfc`, `strd`, …). The sets were labelled
   decode-consistent survivors; they were not the full
   decode-consistent superset.
2. **The hand-narrowed pool set at phys 0xA3FF (1 miss).**
   The candidate list {0x14, 0x40, 0xA2} missed the 0xA0
   MMIO address space: the true byte is 0xA0 and the pool
   word is **0xA0070800** — an address in the same
   0xA007xxxx block as the status-poll register 0xA0070044,
   loaded by the `ldr` at phys 0xA3DE.

That the re-capture (not the sets) is right at these 26
bytes is corroborated independently of the sets: total
non-hole agreement, 211/211 proven agreement, an identical
registry, and true bytes that decode into coherent wide
instructions whose BL/B.W targets land on census function
starts or valid instruction boundaries of the true decode.

**Source + gate, upgraded.** The retirement folded the true
bytes into `holes.json` (each retired hole keeps its
candidate set, its first-capture choice, and a containment
flag) and into the reconstruction; `bootregion_gen.py` then
regenerated the `.S` bands and the ledger — 46 functions now
carry `retired_detail` covering the 103 in-span bytes, and
no `uncertain_detail` remains. **Deviation 1 above is
retired:** `bootregion_build.py --verify` now compares the
build output against the **re-capture itself** (and, for
consistency, the reconstruction, which the retirement made
identical to it) — **PASS: the source build emits exactly
0x14000 bytes byte-identical to the hardware-read region.**
The new build differs from the old in exactly 103 bytes, all
in the code extent. The capture stays outside the repo and
out of the build path: its filename occurs only in the
intake/retirement tools, the build's verify-only default,
the ledger's provenance record, and this dossier
(grep-verified; no test, emulator or build path reads it).

**Boot acceptance, re-run.** Unmoved, as expected: the 103
corrected bytes sit in the bootloader code extent, which the
CM4 boot never executes (only the registry page is read), so
`emulator/bootregion.test.ts` passes unmodified (index
builds, search(3) found, zero faults/asserts over the
budget) and the Phase-3 instrument reports the same
milestone state (host-init entry hit, 9 channel sends, all
RHOS/AWS suspects 0). No fault-model numbers moved.

**Promotion gate: satisfied.** With every byte of the
region now capture-exact, the re-capture gate for the
instruction-level promotion tranche (asm-bytes →
instruction-level .S → C, §9's "what remains of this
region's decompilation") is **satisfied**; the ledger
records this (`promotion_gate`). The tranche itself is
queued, not done — the tier stays asm-bytes until it runs.

### 9.2 C promotion, tranche 1 (Task BY, 2026-12-14)

The tranche §9.1 queued has run. Scope was set the way the CM4
programme set it — leaves and small functions first — with one
refinement: the census's 149 entries are not all callable units.
A CFG-closure pass over the extents (recursive descent with
literal-pool skipping and manual IT-predication tracking) found
**46 independently callable units** in the leaf/small band; the
other 103 are mid-routine fragments (fall-through or
conditional-branch continuations), 7 entry-flag consumers and 1
boundary-IT consumer (entered with live flags from a preceding
fragment), an indirect-jump trampoline, entries into the shared
soft-float body, and closed non-leaves beyond the tranche's
64-byte boundary. Every one of the 149 now carries a
`c_conversion` record in the ledger stating its outcome or its
exclusion reason.

Tool: `decomp/tools/bootregion_probe.py` — the cprobe ladder
(GCC 13.2.1 / GCC 15.2.1 / LLVM-ET 19.1.5 × −Os/−O2/−O1/−O0)
plus a Unicorn seeded differential generalised from the CM4
pipeline (pages mapped on demand at any absolute address, so
MMIO/RAM accesses execute; final r0–r12 + sp + all touched
memory compared; INCONCLUSIVE never a pass). One tooling bug
was found and fixed on the way: the differential originally
placed the original code at a 0-mod-4 address, which shifts
`Align(PC, 4)` for functions living at 2 mod 4 and made their
literal-pool loads read two bytes off (a false FAIL on
0x08003f3e, whose transcription was exact). The original now
runs at the real VMA's alignment parity. Full per-function
records: `decomp/cwork/results-bootregion-by.json`.

Results over the 46 attempted:

- **9 C-byte** — 0x08004db0, 0x08008624, 0x08008af8,
  0x08008b38, 0x0800a348, 0x0800a4ac, 0x0800a7e0, 0x0800b7b8,
  0x0800b808. All nine byte-pass at gcc13 −Os. These are
  compiled by the build: `decomp/src/boot/cbuild.json` records
  compiler/optimisation/census size per function,
  `bootregion_build.py` compiles and links their sections at
  their VMAs (asserting the compiled size), and their .byte
  bodies were removed from the band files.
- **12 C-semantic** — 0x08003174, 0x08003230, 0x0800326e,
  0x080032d4, 0x08003f3e, 0x08005e48, 0x08008524, 0x08008938,
  0x08008960, 0x08008b00, 0x0800a5c4, 0x0800b818. Sources land
  in `decomp/src/boot/`; the .byte bodies stay as the build
  input (the same relationship as the CM4 programme's semantic
  tier). Caveat on 0x0800326e: the seeded families never
  exercise its base-16 hex-digit branch.
- **25 stay asm** — 23 attempted and failed a proof, 2 deferred
  at boundaries (0x08005e64, the 632-byte soft-float routine —
  the float blob is the promotion unit, not this function;
  0x0800a644, the 280-byte 22-case dispatch). The dominant
  failure class in this SDK vintage is not mistranslation: most
  failures are AAPCS-exact C whose exit state differs in one
  scratch register the original happens to leave a temp in
  (the strict model compares the full register file and whole
  touched pages, stack push residue included). Two are
  INCONCLUSIVE by construction (an indirect call through a
  firmware context pointer; a busy-wait on device status bits
  the runner does not model). Each reason is recorded per
  function in the ledger. One correction to earlier notes:
  0x0800a360 is not a plain memcpy — its first argument is an
  offset into the 0xA0070800 data window.

Per-compiler byte rates for the tranche (functions with a byte
pass at any optimisation level, of 44 probed): GCC 13.2.1
9/44, GCC 15.2.1 9/44 (the same nine), LLVM-ET 19.1.5 4/44.
The two GCCs agree everywhere in this band; LLVM-ET diverges
on the small idioms (BASEPRI/abs forms) where GCC matches.

Gates after integration: `bootregion_build.py --verify`
**PASS** — the build, with the nine C-compiled sections linked
in, is byte-identical to the re-capture and to the
reconstruction; the no-dependency grep is clean (the capture
is named only by the sanctioned `--verify` comparison and the
intake/retirement tools, never by a build or test path); the
emulator bootregion tests pass 3/3 on the rebuilt region.

What the next boot-region tranche takes: (1) a call-stubbing
differential runner for non-leaves (the CM4 band runner is the
model) — it unlocks the 8 attempted non-leaves and then the 31
larger closed non-leaves; (2) 0x0800a644 with per-case
pool-target extraction; (3) the soft-float blob (0x08005e64 +
0x080065f4 + 0x08006834 + the shared-body entries) as one
float-library unit; (4) the fragment families only as whole
parent extents. The register-residue asm records are accepted
at this tier — they are the strict model working as designed,
not mistranslations.

### 9.3 C promotion, tranche 2 — the non-leaf band (Task CE, 2026-12-14)

The follow-up §9.2 queued has run. Population: the 8 non-leaves
tranche 1 attempted and failed for lack of a call-stubbing runner
(plus 0x08004104, whose failure was codegen shape), the 27 closed
non-leaves beyond tranche 1's 64-byte boundary, the 0x0800A644
dispatch, and the soft-float unit — 40 functions addressed, 31
probed with candidates, 9 blocked at candidate generation.

**The runner.** `bootregion_probe.py` gained a call-stubbing
differential (the CM4 band runner is the model): both sides run
at the function's real VMA over the mapped baseline region, so
PC-relative pool loads keep the real VMA's alignment parity;
execution leaving the span at a call site — a BL/BLX ending at
LR, or any transfer to a target in the function's callee set
(the tail-call form) — resumes at LR with callees abstracted
identically for original and candidate. Steering plans set r0
at a call exit and key on (callee, occurrence), then callee,
then a default (the indirect-call form), never on a global exit
index. Compared state is the AAPCS-observable state (r0 when
the function returns a value, r4–r11, SP, non-stack memory;
frame-private stack bytes recorded, not gated), and a
C-semantic verdict requires differential agreement *and* full
basic-block coverage of the original — including the
verify_band frame-address caveat (r0 = the function's own frame
address on both sides with one constant orig−cand delta),
which 0x08004A00 needed. Candidates came from the CM4
programme's band generator rebound to the boot baseline
(`gen_bootregion_ce.py`; the SIM register-file backend, the NAT
backend where its schemas fit, one hand-written candidate);
one generator bug was fixed on the way (the SIM/NAT backends'
IT-mnemonic lists missed `itete`/`ittee`/`ittet`).

**Validation — and two tranche-1 refutations.** Tranche 1's 21
proven functions were re-probed through the new runner first:
9/9 C-byte reproduced at the byte tier; 7/12 C-semantic pass
outright with full coverage; 3 (0x08003174, 0x08003F3E,
0x08008524) agree differentially on all 96 cases but are
coverage-incomplete under this runner's stricter case set —
their tranche-1 proofs stand. Two do not: **0x08003230 is
refuted** (the candidate treats the argument as the TBB index
directly; the original subtracts 1 first — at arguments 7 and 8
the candidate's results are swapped, a case tranche 1's seeded
families never hit with the table word non-zero), and
**0x0800326e diverges on a degenerate input** (base 0: the
original's UDIV-by-zero lets its loop exit; the candidate's
transformed loop condition never terminates). Both are
downgraded to asm-bytes in the ledger with the refutations
recorded, and their C sources are removed. Neither was a build
input (C-semantic sources never are), so the region gate is
unmoved — but the proofs were wrong, and the ledger now says so.

**Results: 13 new C-semantic, 0 C-byte.** Of tranche 1's 8
attempted non-leaves, 6 are promoted (0x08004930, 0x08004A00 —
via the frame-address caveat, constant delta 0x418 —
0x080051EC, 0x0800854C, 0x0800B650, 0x0800B7C8), plus
0x08004104. Of the closed non-leaves, 5 are promoted
(0x080040A4, 0x08008658, 0x0800A874, 0x0800BAB4, 0x0800C0E0).
0x0800A644 is promoted on its dedicated proof
(`boot_ce_a644.py`): the TBB table decodes to 22 case entries
(cases 0–13 and 18–21 read base 0xA2020000, cases 14–17 base
0xA2220000, each extracting a bit field; the default path
returns a byte from 0x04015000 + index + 0x17E for indices
22–30), and the hand-written candidate agrees on 219 cases
with coverage measured as 22/22 case entries + the default
path. No candidate in the tranche byte-matched under any
compiler (byte rates: GCC 13.2.1 0/34, GCC 15.2.1 0/32,
LLVM-ET 19.1.5 0/32 probed candidates) — for call-bearing
functions the byte tier stays as out of reach as the CM4 band
found it. Sources land in `decomp/src/boot/`; the .byte bodies
stay as the build input. Full records:
`decomp/cwork/results-bootregion-ce.json`.

**What stayed asm, and why (each recorded per function).**
9 functions agree differentially on every comparable case but
leave 1–2 blocks unexercised (the blocks sit behind memory
states, not callee returns — the named next lever is
memory-poke steering); 4 complete on 0 of 96 seeded cases and
need a valid-object seed family; 2 candidates are genuinely
defective (0x0800A47C does not return where the original
completes; 0x08008A2A's final SP differs); 2 were rejected on
the extent-unit rule — 0x0800A4FA's entry body is proven but
its census extent contains a second routine at 0x0800A524,
and 0x08006834 is a shared-body entry whose entry fragment
returns in 6 bytes (an entry-anchored proof would cover 8 of
124 bytes). The soft-float unit does not close: 0x080065F4
agrees everywhere but covers 5/7 blocks, and the generator
refuses 0x08005E64 (a predicated sp-changing instruction), so
the unit stays together for a float-library tranche. 8 closed
non-leaves were never attempted because the generator cannot
render them yet: TBB (0x0800495A), addw (0x08004114,
0x0800521E), VFP (0x080045E0, 0x08006BA8, 0x0800C008), and
conditional branches in non-final block positions (0x0800ACF8,
0x0800BB28) — the generator-extension list for the next
tranche, alongside the fragment families, which still only
move as whole parent extents.

**Running total: 9 C-byte + 23 C-semantic of 149; 117 remain
asm-bytes.** Gates after integration:
`bootregion_build.py --verify` **PASS** (byte-identical to the
re-capture and the reconstruction, with the tranche's sources
in place and the two downgraded sources removed); the
no-dependency grep is clean (the capture is named only by the
sanctioned verify comparison, the intake/retirement tools,
the ledger's provenance record, and this dossier); the
emulator bootregion tests pass 3/3.

### 9.4 C promotion, tranche 3 — the CE remainder (Task CN, 2026-12-14)

Population: CE's recorded remainder — 9 coverage-incomplete,
8 generator-blocked, the soft-float unit, 2 defective
candidates, 2 extent-unit rejections, 4 zero-comparable —
28 functions addressed counting the split half below, 27
probed with candidates, 1 blocked at generation.

**Generator extensions** (`gen_band.py`): TBB/TBH jump tables;
addw/subw; a VFP subset (vpush/vpop, vmov, vldr/vstr, vcvt,
vadd/vsub/vmul/vdiv, vcmp, vmrs) over an `_s[32]` bit-pattern
register file with integer IEEE-754 binary32 helpers (the
soft-float ABI would otherwise emit unbindable `__aeabi_*`
libcalls; helpers host-verified on 3,768 directed/random
cases); wide conditional branches — capstone renders `bne.w`,
which the branch table missed, silently truncating CFGs at
wide branches; a dynamic-SP model for predicated sp-changing
instructions (the soft-float unit's blocker); IT-arm APSR
rules pinned both ways by the soft-float unit (a narrow or
non-last arm's S bit does not update APSR — `ble` after
`it lt; rsbs` uses pre-block flags — while a wide flag-setting
last arm does, and a compare/test arm's update governs later
arms, the `itte eq; orrs; teq; orrne` quiet-bit sequence in
`__adddf3`); adc/sbc flag emission keyed on the mnemonic, not
capstone's `update_flags` (wrong for adc/sbc with S clear —
the tie-to-even idiom `cmp; adc.w; it eq; biceq`); register
shifts always via helpers (amount ≥ 32 is defined in ARM, UB
as a raw C shift); helpers forced always-inline (outlined
copies landed outside the extracted section and calls to them
read as call exits); 64-bit return-pair gating so
`__adddf3` proves r1 as well as r0.

**Runner extensions** (`bootregion_probe.py`): memory-poke
directed cases (provenance-derived regs/pokes/steering applied
identically to both sides); callee-write steering (a stubbed
callee filling a caller buffer abstracted as directed writes
through its argument registers, applied before r0 steering so
arg0 writes use the caller's pointer); defined stack-pattern
seeding matching the candidate's frame init byte for byte, so
reads of callee-filled stack buffers agree by construction of
the abstraction; a bx-lr overlay at out-of-span callee entries
fixing a stub leak (Unicorn sometimes executed the first
callee instructions before the hook redirect landed, corrupting
the caller frame — this alone had made 0x08005170 look
zero-comparable); an incomplete CFG can no longer PASS.

**Validation.** All 32 previously proven functions re-probed
through the extended runner: 9/9 C-byte, 22/23 C-semantic
outright, 0x0800A644 on its dedicated driver (227 cases,
22/22 case entries + default). No refutations.

**Results: 21 new C-semantic, 0 C-byte** (byte rates GCC
13.2.1 0/21, GCC 15.2.1 0/21, LLVM-ET 19.1.5 0/21). All 9
coverage-incomplete functions promoted via directed cases;
of the generator-blocked, 0x0800495A (TBB), 0x0800521E
(addw), 0x08004114 and 0x0800ACF8 (wide branches; 4114 needed
an 11-case directed family over its entry gate, NVDM reads
and switch byte, 50/50 blocks); the soft-float entries
0x08005E64 (`__adddf3`, whole extent, r1 gated, special-value
directed cases) and 0x08006834 (`__floatdisf`, whole extent,
exact-halfway ties); both defective candidates resolved —
0x0800A47C promoted (valid-object directed family; the
candidate was never defective), 0x08008A2A diagnosed as
callee-cleanup (`add sp,#8` epilogue, SP = entry+8 constant)
and inherently unpromotable in pure C; all 4 zero-comparable
functions resolved by the valid-object invariant
`word[obj+0x14] == ~word[obj]` plus directed families —
0x08005170, 0x0800AFF8 (elapsed-expired block via callee-write
timestamps), 0x0800B0F8 promoted, 0x0800B16C entry-proven but
extent-blocked (below). The extent-unit case 0x0800A4FA was
split soundly: 42-byte entry + second routine 0x0800A524
(160 bytes, pool contained, no fallthrough either way; census,
ledger and band file updated together, bytes unchanged),
denominator 149 → 150, and both halves promoted (a524 with
slot directed cases, 14/14 blocks).

**What stayed asm, and why.** 0x080065F4 (`__truncdfsf2`) is
entry-proven (109 cases, 8/8 blocks, halfway ties) but its
576-byte extent contains the `__addsf3` family and floatsi
stubs at 0x08006692–0x08006834 with overlapping shared bodies;
0x0800B16C likewise (64-byte entry proven, routines at
0x0800B1AC/0x0800B358 inside the extent). Both have sound
split specs; neither was split in this tranche — the split
decision was scoped to 0x0800A4FA, and these two need the
shared-body extent treatment decided consistently.
0x0800BB28 agrees at 59/81 blocks with directed cases; the 22
remaining blocks sit behind MMIO busy-bit polls hardware
clears, and the candidate's non-volatile poll loads let the
compiler prove the loop cannot exit — it needs volatile
memory accesses in the generator plus a poll-clear runner
model. 0x08006BA8 agrees at 326/401 blocks with a 42-case
directed family; the rest is parser/decompressor loop-carried
state (61), parser-adjacent (7), absolute-address callee fill
(4), flash-content-determined (2) and dead by construction
(1). 0x0800C008 polls the GPT counter at 0xA2130418, which
static seeded memory never advances (0 comparable).
0x080045E0 dispatches through a sysram jump table
(`ldr.w pc,[r2,r3,lsl#2]`, targets 0x040017DD…) whose case
bodies are outside the flash CFG. 0x08008A2A as above.

**Running total: 9 C-byte + 44 C-semantic of 150; 97 remain
asm-bytes.** Gates after integration:
`bootregion_build.py --verify` **PASS**; the no-dependency
grep is clean; the emulator bootregion tests pass 3/3;
all promoted sources spot-compile. Full records:
`decomp/cwork/results-bootregion-cn.json`.

### 9.5 C promotion, tranche 4 — the standalone remainder (Task HN, 2026-12-27)

Population: the 15 standalone callable units whose tranche-1
outcome was a known-fix candidate defect or a compare-model
artefact — the 2 CE-downgraded functions, 10 register-residue
stays, 2 INCONCLUSIVE, and the 0x0800A360 offset memcpy.
All 15 are hand-written transcriptions of the band-file
disassembly, probed through the call-stubbing runner with
directed cases added where seeded families cannot reach the
deciding state. **Results: 15 C-semantic, 0 C-byte.**

Both CE refutations are discharged with corrected
candidates: 0x08003230's TBB index is arg−1 (cases 7/8 were
swapped at the top end), and 0x0800326E gains the base==0
arm the original's UDIV-by-zero semantics require. One gate
fix landed on the way: `_tbb_targets` over-read short tables
into the following code and invented a target at the
literal pool (0x08003230's 0x3268 block, unexecutable);
the parse is now capped by the compare bound on the index
register, with 0x0800495A's CFG verified unchanged.
0x0800A360's semantics are now measured, not guessed: the
word/halfword paths copy ceil(len/4)*4 bytes, and the byte
path flushes full words from a persistent stack buffer
initialised to the entry src pointer (tail bytes carry
between chunks). 0x080031FC is promoted on its entry
routine; its extent's second routine (from 0x08003214) is
recorded in RESULTS-HN as an open split question in the
A4FA pattern.

**Running total: 9 C-byte + 59 C-semantic of 150; 82 remain
asm-bytes.** Gates after integration:
`bootregion_build.py --verify` **PASS**; the no-dependency
grep is clean; the emulator bootregion tests pass 3/3.
Full records: `decomp/cwork/results-bootregion-hn.json`,
write-up `decomp/cwork/RESULTS-HN.md`.

### 9.6 C promotion, tranche 5 — the fragment families and extent splits (Task HO, 2026-12-27)

The 82 asm rows left by HN are adjudicated under one
shared-body rule: a fragment family sharing one body is
converted as ONE unit at the whole parent extent, every
recorded entry point proven as an entry (the probe gained
a per-entry form), coverage accounted over the union body,
landings per entry. 56 families cover the 74 in-scope rows
(the grouping derivation is in RESULTS-HO). **44 rows
promote**: 13 unit families (incl. the soft-float cluster's
six entries into the 0x08005E64 body, landed on union
coverage with the head's CN proof), 15 singles, both
recorded splits (0x080065F4 proper promotes; the
0x0800B16C pieces stay magic-gated), the 0x08006692 piece
split further at 0x080067E0 (both rows promote), and
0x080031FC's second routine (entry 0x08003216) is proven
and appended to its source, closing HN's open question.
Tooling: ~90 directed cases; `cfg_blocks` treats
`ldr pc, [sp, ...]` as a return (six wrapper rows were
unprovable before it; HN regression pair re-verified);
`gen_band` gains umlal/smlal/umaal. The 34 stays are
classed in RESULTS-HO (divergences 4, data extents 5,
parser-entangled 2, startup 2, harness-limit 3,
coverage-partial 10, magic-gated split pieces 3,
non-completion 4, blocked 1).

**Running total: 9 C-byte + 103 C-semantic of 154; 42
remain asm-bytes** (denominator 150 → 154 by the splits).
Gates after integration: `bootregion_build.py --verify`
**PASS**; emulator bootregion tests 3/3. Full records:
`decomp/cwork/results-bootregion-ho.json`, write-up
`decomp/cwork/RESULTS-HO.md`.

### 9.7 C promotion, tranche 6 — the carry-chain divergences and the parser family (Task HP, 2026-12-27)

HO's four divergence records and the parser family are
adjudicated. Two tooling defects are convicted and fixed:
the shared generator's umlal/smlal/umaal render dropped the
low word's carry into the high word (unparenthesised
accumulator — the HM-class flag defect is NOT in the boot
path; the boot candidates were generated with HM's fixed
generator), and the stub runner executed a candidate's own
bytes at a callee address inside its compiled span instead
of abstracting the call (fixed: call-exit arrivals at
declared callees are abstracted before the span test).
**3 rows promote**: 0x080061D0 (standard gate, 207 cases,
15/15, directed double-pattern family for its shift arms),
0x08006424 (assembled proof: the identity family's only 2
divergences in 104 cases are mechanically attributed to the
entry value of r5 read across the stubbed, never-returning
call to 0x08006592; r5-zeroed family 104/104, directed
103/103, steered 224/224, coverage 20/20), and 0x080068B0
(standard gate, 104 cases, 5/5). The tail entries
0x080063AC / 0x08006592 stay asm, re-classed: not AAPCS
entries (no prologue; exits are the caller's shared pop
sites or shared tails); standalone entry diverges only on
callee-saved r5/r6 residue and does not return at all in 56
of 104 seeded cases. 0x080068E0 stays asm,
agreement-proven: its FAIL was a stack-argument entry-model
artefact, fixed by the probe's new ENTRY_POKES model (both
sides' fifth-argument slots seeded with one pointer);
identity + directed agree on 210 cases, coverage 63/72
after 25,000+ search cases — the second-correction arms,
an alternate-entry tail and the udf trap arm stay
uncovered, route recorded. The parser 0x08006BA8 stays asm
with CN's baseline corrected: with the sysram state pages
zeroed by entry pokes all 104 seeded cases complete and
agree (unpoked only 20 complete); coverage 91/401, the
remaining ~309 blocks classed per cluster behind the
registry-dispatch loop's carried state, with the
planted-registry route recorded as a tranche of its own.

**Running total: 9 C-byte + 106 C-semantic of 154; 39
remain asm-bytes.** Gates after integration:
`bootregion_build.py --verify` **PASS**; emulator
bootregion tests 3/3. Full records:
`decomp/cwork/results-bootregion-hp.json`, write-up
`decomp/cwork/RESULTS-HP.md`.

### 9.8 C promotion, tranche 7 — the parser shapes and the division arms (Task HR, 2026-12-27)

The two analytic-input constructions HP recorded are
adjudicated. **1 row promotes**: 0x080068E0, on an
assembled proof — the gate agrees on 212 cases with
0 divergences at 65/72 blocks; a supplementary
zero-remainder-pointer run covers the r5 == 0 tail
(66/72 effectively); and every remaining block is
disposed: the single-limb path's first-digit correction
chain and second-digit subtract-2 arm are proven
unreachable by the normalisation coupling (v_low != 0
forces clz < 16, which zeroes the first estimate and
bounds the second product below the divisor), and the
udf arm faults by construction. The one reachable arm
HP's search missed, the two-limb subtract-2 0x8006AFA,
is covered by an analytic Knuth-D construction now in
DIRECTED_CASES (quotient verified against bignum
division). The parser 0x08006BA8 stays asm: its winning
exploration shapes are encoded (ENTRY_POKES zero state +
88 directed cases over 44 shapes) and the full gate run
agrees on 188 cases, 0 divergences, coverage 159/401
(HP baseline 91/401). The orig-only exploration union
reached 275/401; the gap is seed variance the
directed-case mechanism cannot express. The remainder is
re-classed: the session magic-byte chain (its gating
bytes are overwritten from the header buffer mid-run),
the apply-phase misc arms, and the apply body tail
behind multi-iteration carried state — the body memsets
the sysram callback struct at 0x040093B0 before calling
through it, so planted pointers are overwritten mid-run.

**Running total: 9 C-byte + 107 C-semantic of 154; 38
remain asm-bytes.** Gates after integration:
`bootregion_build.py --verify` **PASS**; emulator
bootregion tests 3/3. Full records:
`decomp/cwork/results-bootregion-hr.json`, write-up
`decomp/cwork/RESULTS-HR.md`.

### 9.9 Tranche 8 — the parser's two mechanism gaps (Task HS, 2026-12-27)

No row promotes. The parser 0x08006BA8 stays asm with
its gate baseline raised from 159/401 to **288/401**
(207 compared cases, 0 divergences), and both
mechanism gaps §9.8 named are closed in
`bootregion_probe.py`. (1) Directed cases carry a
per-case `"seed"` (default unchanged), and the
diff_run poke order is fixed — entry pokes land first;
the old order let this entry's page-zeroing entry pokes
wipe the segment tables its directed shapes plant
inside the zeroed pages, which was part of what §9.8
attributed to seed variance alone. A greedy set cover
over (shape, seeded case) gains added 14 seeded entries.
(2) The even-target call abstraction
(`CALL_ABSTRACT_EVEN`, this entry only): a
register-indirect call whose target has bit0 clear can
never execute on M-class hardware (INVSTATE), so when a
run stops at such a target with LR pointing back at a
bl/blx to exactly it, the call is abstracted with the
standard stub contract and execution resumes at LR —
this carries runs past the blx at 0x08007DC8, whose
target is the data word the apply body's own memset
wrote over the callback table at 0x040093B0 (28
abstractions in the final gate, all in agreeing runs).
The session magic-byte chain is closed as coverage: the
record index is the low halfword of the matched name
pointer (28293 for the encoded case), the record is
planted at 0x040070F4 + 0x48×28293, and the expected
bytes are planted directly — nothing overwrites them
before the check on this path. The 113 remaining blocks
are classed: 4 model-unreachable (the [sl] MMIO
read-back arm, whose only writer under the model is an
abstracted callee no argument register can address),
6 foreclosed from this entry (the ldrd pair compared
at 0x08007D76 is written as unequal constants by the
only setup that reaches it), 2 unformed field
combinations, and 101 behind phase evolution of
[sp+0xF4] (the reaching setup writes only 0x114).
Regression set reproduces every recorded outcome
(HP's regress.py set; 0x080068E0 re-probe 212 cases,
65/72 verbatim).

**Running total: 9 C-byte + 107 C-semantic of 154; 38
remain asm-bytes.** Gates after integration:
`bootregion_build.py --verify` **PASS**; emulator
bootregion tests 3/3. Full records:
`decomp/cwork/results-bootregion-hs.json`, write-up
`decomp/cwork/RESULTS-HS.md`.

### 9.10 Tranche 9 — the peripheral/dispatch models (Task HU, 2026-12-27)

Two promotions under one new runner mechanism, and one
row closed as evidence-walled.
`bootregion_probe.MMIO_POLL_MODELS` (declared per
record, default-off) serves polled registers through a
MEM_READ hook that fires before the load latches, so
the transformation is a pure function of (stored word,
per-run read count), identical on both sides: a
**settle** form (declared mask bits read back cleared
from a declared read count — the self-clearing busy-bit
contract) and an **advance** form (a free-running
counter observing base + k·step at read k).
0x0800BB28 (pinmux/GPIO config at 0xA2020000, uniform
4×8-bit field layout) promotes: each case sets the
command trigger bit it then polls — no seed or poke can
clear it, the settle model (mask 0x01010101 at the six
command/status registers, clear from the third read)
can. 128 cases, **81/81 blocks**. Its candidate needed
the polled loads volatile-qualified (gcc had compiled
every poll loop to a `b .` spin) and its directed
descriptor family, never committed by CN, was
reconstructed and committed. 0x0800C008 (calibrated
delay) promotes under the advance model on the GPT
counter at 0xA2130418 (step 0x100000): 72 cases,
**11/11 blocks**; its candidate needed the same volatile
correction plus `always_inline` on the two conversion
helpers gcc had emitted outside the extracted image.
0x080045E0 stays asm, **evidence-walled**: its printf
dispatch (`ldr.w pc` at 0x0800465c) jumps through a
22-entry table to case bodies in sysram
(0x0400164d…0x0400187f, a uniform −0x7C030000 delta
from the function's own flash arms — the same source
linked for sysram, not a verbatim copy, and present in
no capture this track holds). No instruction in the
region writes that range as code; the writer is the
pre-boot sysram load (mask-ROM/preloader stage), which
would have to run — or its image be supplied — before
any dispatch case can be adjudicated. Regression set
reproduces every recorded outcome (HP's regress.py
set; 0x080068E0 re-probe 212 cases, 65/72 verbatim).

**Running total: 9 C-byte + 109 C-semantic of 154; 36
remain asm-bytes.** Gates after integration:
`bootregion_build.py --verify` **PASS**; emulator
bootregion tests 3/3. Full records:
`decomp/cwork/results-bootregion-hu.json`, write-up
`decomp/cwork/RESULTS-HU.md`.

### 9.11 Tranche 10 — the tail sweep (Tasks HV + HV2, 2026-12-27)

Seventeen promotions and seven evidence re-classes clear
the tail. HV's segment (cut short mid-turn, completed by
HV2 from its checkpoint commits) landed seven: 0x0800B8D4
under HU's MMIO advance form (GPT2 counter at
0xA2130218); 0x08008A28, the 2-byte preset entry of a
shared body, under **dual-slot stack-argument steering**
— caller stack-arg slots poked at both the original's
real-stack address and the candidate's `_frame` address,
the 0x080068E0 ENTRY_POKES pattern generalised;
0x08004FE8 and 0x08005780 as dead-arm landings (the
4FE8 record also corrects HO: 0x0800508c IS reachable
via the drained-count path and is now covered by a
directed case; 0x80050C8 is the proven-unreachable
block); and the coverage-partial extents 0x080053BC,
0x08005658, 0x08005564 under directed families.

HV2's segment landed ten. 0x08004A9C's blocker was
two-layered: HV's directed pokes were 8 bytes low (the
candidate's `_frame` sits at entry_sp−2088, not −2096),
and pokes cannot survive there at all — the slots lie
inside the candidate's zeroed frame — so the family now
plants the sub-reader outputs by **callee-write
steering** through their own pointer arguments (the
same mechanism then carried 0x08004C54 and the
0x08004D80/0x08004D98 lookup wrappers). 0x080032FC
(arithmetic coder) and 0x08005984 (session command
handler) fell to planted-struct directed families;
5984's census extent is corrected in its record (868
bytes include a literal pool + data table past the true
code end 0x08005C5C). 0x0800C140 promotes as an
**assembled proof**: the census row was a 16-byte
fragment of the true body [0x0800C140, 0x0800C398)
(ledger size corrected 16 → 0x258); the standard gate
FAILs on exactly one word — the ring-enqueue store of
the function's own stack-descriptor address,
frame-layout-dependent by construction — and a custom
differential proves registers identical on all 9
directed cases with the descriptor bytes byte-identical
at both addresses; the sole uncovered block is
dead-arm-proven. 0x08008564 (dual-slot steering) notes
a trap for the record: its true shared-body span is
[0x08008564, 0x08008630); a candidate generated at the
census extent truncates mid-body and FAILs. The
magic-gated pair 0x0800B16C / 0x0800B1AC fell to
field-varied families over the valid-object space.

Re-classes: 0x08003720 stands at 90/91 with the
remainder named (phase-2 exit on coder low ==
0xFFFFFFFF, not provably unreachable). 0x08004CE0 and
0x0800A40C are traced to one ceiling — **entry-state
observability**: the original's behaviour depends on
entry register/stack state the candidate render cannot
be presented with identically (r8/sb leftovers on the
miss path; a caller stack halfword whose two slots sit
on different seeded pages). Both have directed-only
PASSes at full coverage (16/16, 11/11) recorded in
their ledger entries. 0x08003000/0x08003044 are
re-classed with fresh evidence (generator refuses
`ldr sp, [pc]`; self-call hang). 0x0800B5E8 was
examined for an MMIO_POLL_MODELS extension and refused
one: its four polls on 0xA0070000 include a
wait-for-bit-SET that neither existing form expresses,
and a set-after-N form has no corpus evidence.
0x0800B358's directed scans raise its union from 6/46
to 31/46; the remaining 15 blocks sit in two named
clusters behind mid-body state.

**Running total: 9 C-byte + 126 C-semantic of 154; 19
remain asm.** Gates after integration: HP regression
set reproduces (0x080060DC agrees at its standing
union-coverage shape, no flips); shipped-source
re-probes of 0x080068E0 (212 cases, 65/72 verbatim),
0x0800BB28 and 0x0800C008 PASS; `bootregion_build.py
--verify` **PASS**; emulator bootregion tests 3/3.
Full records: `decomp/cwork/results-bootregion-hv.json`,
write-up `decomp/cwork/RESULTS-HV.md`.
