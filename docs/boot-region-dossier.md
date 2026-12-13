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
