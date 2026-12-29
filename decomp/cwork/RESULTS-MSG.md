# RESULTS-MSG — Programme MS Phase 1 follow-on (Task MS-G): recovery of the 77 records the extended contained-entry guard newly refused

Date: 2026-12-29. Tree: msg-wt (branch msg-work, base
origin/main b673f8a09 — MS-F's tip; MS-E had not landed
RESULTS-MS5 when the closing numbers were measured).
Approval: the maintainer's plain go-ahead 2026-12-29 07:57
on top of the standing authorization in ~/AGENTS.md.
Directive: v5 working 100%, blockers fixed not excluded,
nothing waived.

## 1. Outcome

| class | count |
|---|---|
| TRUNCATE | 0 |
| SHRINK — recovered and placed | 6 |
| RESIDUE | 71 |

Placed set restated from the verification ON build's own
report.json: **116 → 122** (segment sha256 e4d6d1bdcdfd…,
confinement PASS, truncated placements unchanged at 17).
Closing boot on the build's own placed set: §5.

Daemon: built in-worktree via tools/ae2run/build.sh
(native sha256 991f7240… — a fresh host build, not the
recorded 631b702d… binary; cross-validated before gating
by re-running the standing port of 0x08296b54 to MS2's
recorded figures to the digit: C-semantic, 103 comparable,
0 failures, 7/7 blocks, cand_text 110 B). The worktree's
missing decomp/cwork/fp-band1/ was copied from the main
tree before gating (MS-B/MS2 precedent). The iv4-wt binary
was never used; no AE2RUN_HOST_OFF adjudication; no Python
fallback.

## 2. TRUNCATE — why the landed machinery catches none of the 77

The build already attempts truncate_proof for every
contained-refused record; all 77 fail it. Per-record leg
diagnosis (cwork/msg/trunc-diag.json, objdump-based,
mirroring the proof's own legs — the proof was NOT
loosened):

- 0 pass. The dominant leg is "G not an instruction
  boundary": the first contained census entry sits at a
  stock offset that falls mid-instruction in the port's
  own codegen (the port's layout is not the stock layout),
  so there is no head [entry, entry+G') that is even a
  whole number of port instructions.
- Next: relocation sites at >= G' and fallthrough into G'
  — the port's tail past G' is its own live code (later
  basic blocks, literal pools, call sites), not dead bytes
  and not a victim-entry-only region.
- 0x0828b604 additionally contains TBB/TBH (independent
  fail-closed leg).

So the machinery is not missing these records by a bug:
the MS-A proof's conditions genuinely do not hold for any
of them. The victims are alternate/independent stock
entries inside the port's span whose offsets do not align
with the port's instruction stream, and the port's code is
live across the victim offset in nearly every case.

## 3. SHRINK — recovered (6), each re-gated on an exact hold

Gate figures baseline → variant (comparable / failures /
blocks, cand_text bytes), artefacts in cwork/msg/gates/;
restated rows in adjudication-msg.json (6 rows).

| record | S → final | G' | technique | gate (base → variant) |
|---|---|---|---|---|
| 0x082dec90 | 46 → 38 | 44 | two halfword stores at slot+1676/+1678 as one word store (first \| second << 16); store address 4-aligned by construction; reads unchanged | 29/0 1/1 → 29/0 1/1 |
| 0x081ed070 | 60 → 36 | 52 | range restatement: the branch tree over value & 3 is exactly value & 3 (truth table over the only bits read) | 103/0 6/6 → 103/0 6/6 |
| 0x082131d4 | 84 → 62 | 76 | four unrolled table probes as one loop, same order/calls/results | 113/0 6/6 → 113/0 6/6 |
| 0x08364062 | 62 → 44 | 50 | per-byte lowest-set-bit scan as trailing_zeros | 35/0 9/9 → 35/0 9/9 |
| 0x082383c8 | 64 → 60 | 60 | accepted bytes {0x10,0x20,0x40} map by (b<<1)\|(b>>1); match replaced by membership + expression | 33/0 10/10 → 33/0 10/10 |
| 0x082bef30 | 176 → 154 | 164 | byte pair dst+5/+6 as one halfword store; four word copies glob+564.. → dst+7.. as one walking loop | 87/0 9/9 → 87/0 9/9 |

All six are PLACED in the verification ON build (§4).
One rejected variant on the way: merging 0x082dec90's two
halfword READS into one word read was measured (34 B) and
discarded — the record address is not provably 4-aligned,
so a word read could fault where the stock halfword reads
cannot. Only the store merge (address provably aligned)
was kept and gated.

SHRINK attempted, measured floor still > G' (10, counted
as RESIDUE in §6): 0x08294ecc 62→62 (G' 56),
0x082e8c66 52→52 (G' 42), 0x081d8d58 132→132 (G' 128;
base+delta call constants rematerialise — MS2 class D),
0x0834a2cc 54→54 (G' 52; single-write-site form identical),
0x082124a4 56→56 (G' 52), 0x08239dc0 78→78 (G' 70;
min() form identical), 0x0836173c 94→92 (G' 84; u8-index
form), 0x0823d220 70→64 (G' 56; word-store zeroing of the
8-byte buffer — the remaining zeroing is the callee's
handoff and stays), 0x082609b8 104→98 (G' 88; unified
target-flag form), 0x082e28c4 72→68 (G' 56; walking-slot
form). Variants that did not fit were not installed and
not gated.

## 4. Verification ON build (this tree, report.json)

| stage | MS-F after | MS-G after |
|---|---|---|
| candidates | 480 | 480 |
| placed | 116 | 122 |
| refused total | 364 | 358 |
| truncated placements | 17 | 17 |

Segment sha256 e4d6d1bdcdfd53c4e9a684aa7bd8006b89f2e3eb29fe78d9a2a6489ec9adab8d,
confinement PASS. All six recovered records are in the
placed list (cwork/msg/placed-after.json, re-derived from
this build's report).

## 5. Closing boot (full ON build on this tree, JV packaging path, audits skipped, internal evidence only)

| | stock | MS-G placed set (122) |
|---|---|---|
| segment sha256 | — (OFF 3996c307…) | e4d6d1bdcdfd… |
| package sha256 | — | 8211bb228454… |
| stop reason | budget | budget |
| cycles | 50,000,001 | 50,000,002 |
| instructions | 24,002,595 | 24,002,669 (+74, explained) |
| end PC | 0x4000920 | 0x4000920 |
| fault events | exactly one: cycle 6,938,006, BusFault read of 0x1c20b608 at PC 0x081e50d2 | exactly one: cycle 6,938,000, BusFault read of 0x1c20b608 at PC 0x081e50d2 |

Verdict: identical-or-explained vs stock — the +74 delta
and fault profile are exactly MS-F's on the 116 set; the
six newly placed records contribute no boot-path
divergence at this profile. No bisection was needed and
nothing was waived.

## 6. Per-record table (all 77)

S = audited span of the standing port (chain-recipe
compile), G' = offset of the first contained census entry
of any form, overshoot = S − G'. Truncate legs are the
failing truncate_proof legs from §2's diagnosis.

| container | S | G' | overshoot | first victim | route | truncate legs |
|---|---|---|---|---|---|---|
| 0x081d8d58 | 132 | 128 | 4 | 0x81d8dd8 | RESIDUE — shrink attempted, floor 132 > G' | G not an instruction boundary |
| 0x081dc1c0 | 124 | 100 | 24 | 0x81dc224 | RESIDUE | fallthrough into G (insn at 0x60: movw r0, #36284	@ 0x8dbc); relocation site 00000078 >= G |
| 0x081e5378 | 158 | 132 | 26 | 0x81e53fc | RESIDUE | G not an instruction boundary; relocation site 00000088 >= G |
| 0x081e7abc | 198 | 164 | 34 | 0x81e7b60 | RESIDUE | relocation site 000000a4 >= G |
| 0x081e7d04 | 116 | 80 | 36 | 0x81e7d54 | RESIDUE | G not an instruction boundary; fallthrough into G (insn at 0x4c: ldr.w r3, [r8, #8]); relocation site 00000054 >= G; relocation site 0000006a >= G |
| 0x081e95cc | 158 | 108 | 50 | 0x81e9638 | RESIDUE | relocation site 00000074 >= G; relocation site 00000080 >= G |
| 0x081e9ff8 | 104 | 84 | 20 | 0x81ea04c | RESIDUE | G not an instruction boundary |
| 0x081eaea8 | 114 | 76 | 38 | 0x81eaef4 | RESIDUE | fallthrough into G (insn at 0x48: bl 0 <ext_082665c0>); relocation site 00000056 >= G |
| 0x081eb1b8 | 148 | 128 | 20 | 0x81eb238 | RESIDUE | G not an instruction boundary; relocation site 00000086 >= G |
| 0x081ed070 | 60 | 52 | 8 | 0x81ed0a4 | SHRINK — recovered, PLACED | G not an instruction boundary |
| 0x081f061c | 90 | 56 | 34 | 0x81f0654 | RESIDUE | G not an instruction boundary |
| 0x081f67d4 | 134 | 96 | 38 | 0x81f6834 | RESIDUE | G not an instruction boundary; relocation site 00000080 >= G |
| 0x081fcf2c | 190 | 128 | 62 | 0x81fcfac | RESIDUE | G not an instruction boundary; relocation site 00000098 >= G; relocation site 000000ac >= G |
| 0x08201074 | 192 | 124 | 68 | 0x82010f0 | RESIDUE | G not an instruction boundary; relocation site 00000082 >= G; relocation site 00000092 >= G; relocation site 000000aa >= G |
| 0x082030dc | 250 | 184 | 66 | 0x8203194 | RESIDUE | G not an instruction boundary; relocation site 000000c4 >= G; relocation site 000000da >= G; relocation site 000000ea >= G |
| 0x082096c0 | 80 | 52 | 28 | 0x82096f4 | RESIDUE | relocation site 00000044 >= G |
| 0x08210f54 | 170 | 112 | 58 | 0x8210fc4 | RESIDUE | relocation site 00000070 >= G; relocation site 00000088 >= G; relocation site 0000009c >= G |
| 0x082124a4 | 56 | 52 | 4 | 0x82124d8 | RESIDUE — shrink attempted, floor 56 > G' | G not an instruction boundary |
| 0x082131d4 | 84 | 76 | 8 | 0x8213220 | SHRINK — recovered, PLACED | relocation site 0000004c >= G |
| 0x082156e4 | 274 | 188 | 86 | 0x82157a0 | RESIDUE | G not an instruction boundary; relocation site 000000c4 >= G; relocation site 000000e0 >= G; relocation site 000000ec >= G; relocation site 000000fe >= G |
| 0x0821c274 | 186 | 104 | 82 | 0x821c2dc | RESIDUE | G not an instruction boundary; fallthrough into G (insn at 0x64: ldrb.w r1, [r9, #10]); relocation site 00000080 >= G; relocation site 000000a0 >= G; relocation site 000000ac >= G |
| 0x082383c8 | 64 | 60 | 4 | 0x8238404 | SHRINK — recovered, PLACED | G not an instruction boundary |
| 0x08239dc0 | 78 | 70 | 8 | 0x8239e06 | RESIDUE — shrink attempted, floor 78 > G' | G not an instruction boundary |
| 0x0823d220 | 70 | 56 | 14 | 0x823d258 | RESIDUE — shrink attempted, floor 64 > G' | fallthrough into G (insn at 0x34: movt r0, #2099	@ 0x833); relocation site 0000003e >= G |
| 0x0823f23c | 72 | 44 | 28 | 0x823f268 | RESIDUE | G not an instruction boundary |
| 0x08244bec | 84 | 52 | 32 | 0x8244c20 | RESIDUE | G not an instruction boundary; relocation site 00000048 >= G |
| 0x08248f90 | 124 | 76 | 48 | 0x8248fdc | RESIDUE | G not an instruction boundary; fallthrough into G (insn at 0x48: movt r1, #2084	@ 0x824); relocation site 00000052 >= G; relocation site 0000006a >= G |
| 0x0825a0fc | 138 | 76 | 62 | 0x825a148 | RESIDUE | fallthrough into G (insn at 0x48: strb.w r9, [sp, #1003]	@ 0x3eb); relocation site 0000004c >= G; relocation site 00000062 >= G; relocation site 0000007c >= G |
| 0x0825d288 | 96 | 80 | 16 | 0x825d2d8 | RESIDUE | G not an instruction boundary; relocation site 00000056 >= G |
| 0x0825ef5c | 52 | 2 | 50 | 0x825ef5e | RESIDUE | G not an instruction boundary; relocation site 0000001a >= G |
| 0x082609b8 | 104 | 88 | 16 | 0x8260a10 | RESIDUE — shrink attempted, floor 98 > G' | G not an instruction boundary; fallthrough into G (insn at 0x54: add.w r1, r5, #94	@ 0x5e); relocation site 00000064 >= G |
| 0x08264e64 | 158 | 96 | 62 | 0x8264ec4 | RESIDUE | G not an instruction boundary; relocation site 0000006c >= G; relocation site 0000007e >= G; relocation site 0000008e >= G |
| 0x08266a08 | 124 | 80 | 44 | 0x8266a58 | RESIDUE | fallthrough into G (insn at 0x4c: movt r0, #2098	@ 0x832); relocation site 0000005e >= G |
| 0x0826ef6c | 216 | 148 | 68 | 0x826f000 | RESIDUE | G not an instruction boundary; relocation site 000000be >= G; relocation site 000000cc >= G |
| 0x08270758 | 322 | 206 | 116 | 0x8270826 | RESIDUE | G not an instruction boundary; fallthrough into G (insn at 0xca: add.w r0, r0, #65536	@ 0x10000); relocation site 000000d4 >= G; relocation site 00000102 >= G; relocation site 00000116 >= G; relocation site 00000132 >= G |
| 0x0827d4c0 | 594 | 364 | 230 | 0x827d62c | RESIDUE | head branch into tail at 0x6a -> 0x248; head branch into tail at 0xa2 -> 0x1ba; relocation site 0000019e >= G; relocation site 000001b2 >= G; relocation site 000001d6 >= G; relocation site 000001f6 >= G; relocation site 0000020a >= G; relocation site 0000022a >= G; relocation site 0000023e >= G |
| 0x0827eeb0 | 202 | 140 | 62 | 0x827ef3c | RESIDUE | G not an instruction boundary; fallthrough into G (insn at 0x88: bl 0 <ext_081fc2e4>); relocation site 00000098 >= G; relocation site 000000a4 >= G |
| 0x082867b0 | 150 | 124 | 26 | 0x828682c | RESIDUE | G not an instruction boundary; relocation site 0000007e >= G; relocation site 0000008a >= G |
| 0x0828b604 | 242 | 180 | 62 | 0x828b6b8 | RESIDUE | G not an instruction boundary; TBB/TBH present; relocation site 000000b8 >= G; relocation site 000000d2 >= G; relocation site 000000ec >= G |
| 0x08290f52 | 88 | 50 | 38 | 0x8290f84 | RESIDUE | G not an instruction boundary |
| 0x08294bc0 | 114 | 68 | 46 | 0x8294c04 | RESIDUE | G not an instruction boundary; relocation site 00000058 >= G; relocation site 00000064 >= G |
| 0x08294ecc | 62 | 56 | 6 | 0x8294f04 | RESIDUE — shrink attempted, floor 62 > G' | G not an instruction boundary |
| 0x0829ed10 | 128 | 100 | 28 | 0x829ed74 | RESIDUE | fallthrough into G (insn at 0x60: movt r0, #2098	@ 0x832); relocation site 0000006e >= G |
| 0x0829f4e8 | 160 | 104 | 56 | 0x829f550 | RESIDUE | relocation site 0000006c >= G; relocation site 0000007c >= G; relocation site 00000090 >= G |
| 0x082a1484 | 62 | 42 | 20 | 0x82a14ae | RESIDUE | G not an instruction boundary; fallthrough into G (insn at 0x26: bl 0 <ext_082d0d90>); relocation site 00000032 >= G |
| 0x082a2698 | 122 | 108 | 14 | 0x82a2704 | RESIDUE | G not an instruction boundary; relocation site 0000006e >= G |
| 0x082a5498 | 222 | 164 | 58 | 0x82a553c | RESIDUE | relocation site 000000b2 >= G; relocation site 000000c2 >= G; relocation site 000000d0 >= G |
| 0x082a7b70 | 80 | 52 | 28 | 0x82a7ba4 | RESIDUE | relocation site 00000034 >= G; relocation site 00000040 >= G |
| 0x082a8278 | 88 | 68 | 20 | 0x82a82bc | RESIDUE | G not an instruction boundary |
| 0x082a9d28 | 100 | 60 | 40 | 0x82a9d64 | RESIDUE | G not an instruction boundary; relocation site 00000048 >= G; relocation site 00000054 >= G |
| 0x082b3e56 | 70 | 62 | 8 | 0x82b3e94 | RESIDUE | G not an instruction boundary |
| 0x082b8484 | 48 | 44 | 4 | 0x82b84b0 | RESIDUE | G not an instruction boundary |
| 0x082bef30 | 176 | 164 | 12 | 0x82befd4 | SHRINK — recovered, PLACED | G not an instruction boundary |
| 0x082c7ce8 | 288 | 176 | 112 | 0x82c7d98 | RESIDUE | G not an instruction boundary; relocation site 000000dc >= G; relocation site 000000ea >= G; relocation site 000000f6 >= G; relocation site 00000110 >= G |
| 0x082c84b0 | 104 | 84 | 20 | 0x82c8504 | RESIDUE | G not an instruction boundary; relocation site 00000060 >= G |
| 0x082d057c | 80 | 64 | 16 | 0x82d05bc | RESIDUE | G not an instruction boundary; fallthrough into G (insn at 0x3c: bl 0 <ext_082665c0>) |
| 0x082d890c | 118 | 90 | 28 | 0x82d8966 | RESIDUE | G not an instruction boundary |
| 0x082de19c | 184 | 160 | 24 | 0x82de23c | RESIDUE | fallthrough into G (insn at 0x9c: strb.w r8, [r1, #28]) |
| 0x082dec90 | 46 | 44 | 2 | 0x82decbc | SHRINK — recovered, PLACED | G not an instruction boundary; fallthrough into G (insn at 0x28: strh.w lr, [r2, #2]) |
| 0x082e28c4 | 72 | 56 | 16 | 0x82e28fc | RESIDUE — shrink attempted, floor 68 > G' | G not an instruction boundary |
| 0x082e6690 | 112 | 92 | 20 | 0x82e66ec | RESIDUE | G not an instruction boundary; fallthrough into G (insn at 0x58: bl 0 <ext_081fd344>); relocation site 0000006c >= G |
| 0x082e8370 | 188 | 176 | 12 | 0x82e8420 | RESIDUE | G not an instruction boundary; fallthrough into G (insn at 0xac: str.w r4, [r8]) |
| 0x082e8c66 | 52 | 42 | 10 | 0x82e8c90 | RESIDUE — shrink attempted, floor 52 > G' | G not an instruction boundary |
| 0x082ec2de | 196 | 126 | 70 | 0x82ec35c | RESIDUE | fallthrough into G (insn at 0x7a: movt r4, #62525	@ 0xf43d) |
| 0x082edcaa | 144 | 98 | 46 | 0x82edd0c | RESIDUE | G not an instruction boundary |
| 0x082fcbe4 | 138 | 84 | 54 | 0x82fcc38 | RESIDUE | relocation site 00000066 >= G |
| 0x0833bed8 | 136 | 84 | 52 | 0x833bf2c | RESIDUE | relocation site 00000054 >= G; relocation site 00000076 >= G |
| 0x0833cab0 | 124 | 80 | 44 | 0x833cb00 | RESIDUE | G not an instruction boundary; relocation site 00000056 >= G; relocation site 00000060 >= G |
| 0x0834a2cc | 54 | 52 | 2 | 0x834a300 | RESIDUE — shrink attempted, floor 54 > G' | G not an instruction boundary; fallthrough into G (insn at 0x30: ldr.w fp, [sp], #4) |
| 0x0834ab7c | 132 | 72 | 60 | 0x834abc4 | RESIDUE | G not an instruction boundary; relocation site 00000074 >= G |
| 0x08353534 | 188 | 156 | 32 | 0x83535d0 | RESIDUE | G not an instruction boundary |
| 0x0835833c | 282 | 192 | 90 | 0x83583fc | RESIDUE | G not an instruction boundary; relocation site 000000cc >= G; relocation site 000000dc >= G; relocation site 000000ea >= G |
| 0x0835b994 | 214 | 148 | 66 | 0x835ba28 | RESIDUE | G not an instruction boundary; relocation site 00000096 >= G |
| 0x0835f558 | 160 | 124 | 36 | 0x835f5d4 | RESIDUE | fallthrough into G (insn at 0x78: movw r0, #24232	@ 0x5ea8); relocation site 00000082 >= G; relocation site 00000098 >= G |
| 0x08360c94 | 304 | 252 | 52 | 0x8360d90 | RESIDUE | G not an instruction boundary; relocation site 0000011c >= G |
| 0x0836173c | 94 | 84 | 10 | 0x8361790 | RESIDUE — shrink attempted, floor 92 > G' | G not an instruction boundary |
| 0x08364062 | 62 | 50 | 12 | 0x8364094 | SHRINK — recovered, PLACED | G not an instruction boundary |

## 7. RESIDUE mechanism (71 records)

For every RESIDUE record the mechanism is the same shape,
named per record in §6: the port's own code is live across
G' (fallthrough and/or head branches/relocations into the
tail, or G' mid-instruction in the port's codegen), and
its audited size cannot be honestly restated to <= G' —
the remaining bytes are the function's own call sequences,
constant materialisation (movw/movt pairs for its own call
constants), frame prologue/epilogue, and loop bodies with
no repeated structure to fold. Notable extremes:
0x0825ef5c's first victim sits at offset 2 (an alternate
entry two bytes into the span; G' = 2, no placement of a
52-byte port can fit), and the large-overshoot records
(0x0827d4c0 +230, 0x08270758 +116, 0x082c7ce8 +112) are
big multi-callee bodies whose victims sit near mid-span.
No record was forced, no criterion was loosened, and no
waiver was issued; recovery for the residue is a UNIT case
proven per record or nothing, per the standing routes.

## 8. Ledger payload

adjudication-msg.json (delivered alongside this file, 6
rows) carries the restated rows for the six changed ports.
Ledger and census files untouched by MS-G.

## §gates

- (a) All counts re-derived from this run's own artefacts:
  classification.json (77 chain-recipe compiles),
  trunc-diag.json, gates/*.json, and the verification ON
  build's report.json.
- (b) Every changed port re-gated through the chain driver
  against the standing port measured fresh: all six are
  exact holds (comparable equal, 0 failures, full block
  coverage, tier C-semantic unchanged) — §3.
- (c) Daemon cross-validation before gating: §1 (digit-
  exact reproduction of MS2's recorded standing figures
  for 0x08296b54).
- (d) test_lw.py: ALL PASS on this tree (unchanged guard).
- (e) OFF build reproduces the standing segment sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
  byte-for-byte; ON confinement PASS.
- (f) Closing boot on the build's own placed set: §5,
  identical-or-explained vs stock.
- (g) Name scrub: RESULTS-MSG.md, adjudication-msg.json,
  the six edited .rs sources and the cwork/msg/ artefacts
  grepped against the pattern in ~/workspace/.scrub-name:
  0 hits.
- (h) Nothing published as a package, nothing flashed.
  The boot package is internal evidence only.
