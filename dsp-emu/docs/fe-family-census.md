# FE vendor family census (Task DK)

Census of the unary vendor-op family `0xFE8s0F` (fields op0=0xF,
op1=0xE, op2=0xF, r=8, t=0, single register operand s at bits[11:8])
across the S865 main DSP image and DSOs 00/01/02/04/05/06. This is
analysis only: no semantics are implemented from it. The family's
assumption-track entry is A5 in `assumption-track.md`; this note is
the site evidence behind it.

## Method

Three-stage funnel, all stages run against the corpus binaries with
the project's own decoder (`emulator/xtensa.ts`):

1. **Raw scan** — every byte offset in each code region whose 24-bit
   word matches the family pattern. Raw counts: main 14, DSO00 9,
   DSO01 11, DSO02 1, DSO04 1, DSO05 3, DSO06 12 — 51 total. A
   20-of-24-bit pattern in ~520 KB of code-like bytes and tables
   produces many coincidences; a raw hit is not a site.
2. **Chain-boundary candidates** — a linear-sweep decode chain
   (stock decodes, with the family's own words and the other
   dynamically proven unimplemented words — the MAC16-space TIE
   pattern, the trace-hook word, the r=8/r=9 density words — carried
   as pseudo-instructions) that lands exactly on the word and
   continues past it. 10 candidates: the 2 known sites + 8 new.
3. **Confirmation** — a candidate counts as a site only if it is
   (a) dynamically executed in a recorded drive, or (b) reached by
   an unbroken chain anchored at a function `entry` (frame size
   ≤ 1024) that runs ≥ 10 instructions before the site and continues
   unbroken to the function's return. Control: the same test
   confirms the MAC16-space TIE word at main 0x0806764A (entry
   0x08067608, 157 instructions to return, site index 25), so the
   test passes real code in an unclassified region when it is there.

**Result: exactly 2 boundary-confirmed sites.** All 8 new candidates
fail confirmation — every one sits in bytes the byte census left
class 0 (opaque/undecided), none has an entry-anchored chain. They
are listed below as candidates, not sites.

## Confirmed sites

| # | Image | Address | Word | s | Operand provenance | Next instruction | First later read of a_s |
|---|-------|---------|------|---|--------------------|------------------|--------------------------|
| 1 | main | XIP 0x08067650 | 0xFE860F | 6 | a6 := 1 (`movi` at 0x08067647) | `mul.ad.ll` (0x34FC24) | store base, 2 insns later (see below) |
| 2 | DSO00 (.text) | vaddr 0x6E7B (runtime RAM 0x04698E1B) | 0xFE820F | 2 | a2 := 2 or 13, selected by a mode byte just before (Task DJ drive) | `muls.da.hh.ldinc` (0x4FFC24) | none observed in the following window (Task DJ) |

### Site 1 — ANC process kernel, main image

Function entry 0x08067608. The FE word is the **first instruction
of a zero-overhead loop body** (loop count 64, from `movi a7, 64`):

```
0x08067644 movi   a7, 64
0x08067647 movi   a6, 1
0x0806764A <MAC16-space TIE word 0x601514 — assumption A4>
0x0806764D loop   a7, ->0x0806765E
0x08067650 FE860F a6                  <-- site 1
0x08067653 mul.ad.ll        (0x34FC24, M-file multiply)
0x08067656 s32i.n a0, a6, 0           (the loop body's only store)
0x08067658 <TIE word 0x624504>
0x0806765B <TIE word 0x601514>
0x0806765E (loop end)
```

The first read of a6 after the FE word is the store at
0x08067656, which takes its **base** from a6. Under the A5 identity
reading a6 stays 1 and the store targets address 1 — Task AV's
store-addressing puzzle. The census does not resolve it: any
semantics that writes a6 must say with what; none is evidenced.

### Site 2 — "Vivid" module, DSO00

The FE word is followed immediately by the MAC16 word 0x4FFC24
(`muls.da.hh.ldinc`, implemented on the verified track in Task DK).
Per Task DJ's dynamic drive, a2 is loaded with a small
mode-selected constant (2 or 13) just before, and a2 is not
observably read in the instructions that follow.

## Unconfirmed candidates (not sites)

All share the surface pattern of the confirmed sites — an FE word
immediately followed by a MAC16 M-file multiply word — but none is
boundary-confirmed, and most carry positive signs of being table
data read in a shifted alignment:

| Image | Address | Word | s | Following word | Doubt |
|-------|---------|------|---|----------------|-------|
| main | XIP 0x08069184 | 0xFE8F0F | 15 | `muls.dd.hh` 0x2FFC24 | identical context repeated at 0x328 stride (also 0x080694AC, 0x080697D4) — a table signature, not code |
| main | XIP 0x080694AC | 0xFE8F0F | 15 | `muls.dd.hh` 0x2FFC24 | same repeated block |
| main | XIP 0x080697D4 | 0xFE8F0F | 15 | `muls.dd.hh` 0x2FFC24 | same repeated block |
| DSO00 | vaddr 0x7A6 | 0xFE870F | 7 | `muls.da.hh.ldinc` 0x4FFC24 | class 0 bytes, no entry anchor |
| DSO01 | vaddr 0x27D1 | 0xFE850F | 5 | `mul.dd.ll.ldinc` 0x04FC24 | class 0 bytes; near-identical context to the next row |
| DSO01 | vaddr 0x28A4 | 0xFE880F | 8 | `mul.dd.ll.ldinc` 0x04FC24 | class 0 bytes; near-identical context to the previous row |
| DSO06 | vaddr 0xFE5 | 0xFE820F | 2 | `muls.dd.lh` 0x2EFC24 | class 0 bytes in a segment the byte census found to be mostly coefficient/program tables |
| DSO06 | vaddr 0x536A | 0xFE8A0F | 10 | `muls.dd.ll.ldinc` 0x0CFC24 | class 0 bytes, no entry anchor |

DSOs 02, 04 and 05 produced no chain-boundary candidates at all.

## Pattern verdict

Across the two confirmed sites a consistent shape holds:

- the operand register is set to a **small constant** immediately
  before (1; or a mode-selected 2 or 13) — a mode/count-shaped
  operand, not an address;
- the FE word **directly precedes a MAC16 M-file multiply** at both
  sites (and at all 8 unconfirmed candidates);
- **no arithmetic result is observably consumed**: at the vivid
  site the operand register is not read afterwards; at the kernel
  site its only later use is as the loop store's base, which is
  precisely the open puzzle.

**Proposal (for the register; NOT implemented):** the family is a
unary vendor datapath op keyed by the small operand in a_s, executed
immediately before a MAC16 sequence — most consistent with a
MAC/vector datapath setup or mode-set operation (e.g. an M-file
source/mode select or a saturation-mode set) rather than a
data-producing operation. No AR write is evidenced at either
confirmed site. Assumption A5's identity/no-op reading remains the
least-committal implementation choice, and the kernel store-base
puzzle stands unresolved: the census adds no site that discriminates
between identity and a semantics that writes a_s.
