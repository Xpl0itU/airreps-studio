# RESULTS-PU-P1-W1 — Item 1(a): boot fault PC discrepancy reconciled

Task PU-P1-W1, 2027-01-01. Analysis + fresh runs only; no
emulator/build/test source changed (a scratch probe under
`emulator/` was used for two runs and deleted; the
`node_modules` symlink used to run vite-node/vitest was
removed after). Blanket authorization on record (the
maintainer, 2026-12-29): "I authorize everything, there are
no execution risks at all", renewed 2027-01-01.

## Verdict — (i), in a stronger form: there were never two PCs

**Same fault, same faulting instruction, in both
configurations. The acceptance leg's fault PC is
0x081E5A82 — the dissection's probe load. The rival value
0x081e50d2 is a decimal→hex transcription error in report
prose, propagated downstream; it appears in no machine
output.**

Deciding evidence, in one line each:

1. The acceptance harness emits the fault PC as a JSON
   **number**: `136206978` (fresh run below; identical in
   the held artefact `decomp/cwork/jv2/boot-stock.json:18`).
   `136206978 = 0x081E5A82`. `0x081e50d2 = 136204498` — a
   different number, present in no JSON artefact.
2. The garbled hex first appears in prose next to the
   correct decimal: `decomp/cwork/nx/RESULTS-NX-S1.md:31`
   "at PC `0x081e50d2` (136206978)" (also
   `decomp/cwork/RESULTS-JV2.md:139`), and propagates to
   RESULTS-LO.md:23,187 (which then rationalises it: record
   0x081e50ac's "return instruction at 0x081e50d2 is the PC
   of stock's own boot fault"), RESULTS-LX/MS1/MS4/MSF/
   MSG/MT3, RESULTS-OV §2.1 via P0A §1.1, and P0A §1.2/§8.1.
3. Fresh stacked-frame capture at the fault (below):
   stacked PC = **0x081e5a82**, stacked LR = **0x081e5c03**
   (the get_base wrapper's return address into the search) —
   record 0x081e50ac is not on the faulting stack at all.

## 1. Disassembly (stock .10, CM4 segment: raw offset = 0xA8000 + phys − 0x1CA000)

Search, entry 0x081E5A68 (descriptor at 0x04024694 via
literal at +0x50: r5 = desc[+4] = count, r6 = desc[+8] =
index base):

```
0x081e5a68: f8b5       push {r3, r4, r5, r6, r7, lr}
0x081e5a6c: 5d68       ldr r5, [r3, #4]        ; count
0x081e5a6e: 9e68       ldr r6, [r3, #8]        ; index base
0x081e5a70: 013d       subs r5, #1             ; hi = count-1
0x081e5a74: ab42       cmp r3, r5              ; lo vs hi
0x081e5a76: 10d8       bhi #0x81e5a9a
0x081e5a78: ec1a       subs r4, r5, r3
0x081e5a7a: 03eb5404   add.w r4, r3, r4, lsr #1  ; mid
0x081e5a7e: 06ebc40c   add.w ip, r6, r4, lsl #3  ; EA
0x081e5a82: 56f83470   ldr.w r7, [r6, r4, lsl #3]  ; <-- PROBE LOAD
0x081e5a86: 8742       cmp r7, r0              ; key
0x081e5aae: 04f1ff35   addhi.w r5, r4, #-1     ; hi = mid-1
0x081e5ab2: 631c       addls r3, r4, #1        ; lo = mid+1
```

Called from the wrapper at 0x081E5BF8:
`bl #0x81e5a68` at 0x081E5BFE, return address 0x081E5C03 —
exactly the stacked LR in §2.

Record 0x081E50AC (span 0x2A, ends at 0x081E50D6):

```
0x081e50ac: 07b5       push {r0, r1, r2, lr}
0x081e50ba: eaf73dfd   bl #0x81cfb38
0x081e50be: 6846       mov r0, sp
0x081e50c0: eaf794fc   bl #0x81cf9ec
0x081e50c6: eaf725fd   bl #0x81cfb14
0x081e50ca: 054b       ldr r3, [pc, #0x14]
0x081e50cc: 054a       ldr r2, [pc, #0x14]
0x081e50ce: 1a60       str r2, [r3]
0x081e50d0: 03b0       add sp, #0xc
0x081e50d2: 5df804fb   ldr pc, [sp], #4        ; <-- the "rival PC"
```

0x081E50D2 is a return-by-stack instruction: it **reads
the word at SP** (in the faulting context SP ≈ 0x402FF60,
mapped SYSRAM) and loads it into PC. It does not read
0x1C20B608 under any reading, and it is not executed on
the faulting path (§2 trace: the search is entered from
0x081E5BF8/0x081E5C03, no 0x081E50xx frame anywhere).

What holds 0x1C20B608 in the faulting account: **r12/IP**,
the effective address computed at 0x081E5A7E
(`add.w ip, r6, r4, lsl #3`), consumed by the probe load
at 0x081E5A82. Final divergent step (trace, §2):
r6 = 0x1420B610 (index base, RAM2 alias form),
r4 = 0x00FFFFFF (mid, after hi collapsed through the
all-0xFFFFFFFF keys), EA = 0x1420B610 + 0xFFFFFF×8 =
**0x1C20B608** (mod 2^32). The preceding divergent probe,
r4 = 0x01FFFFFF → EA 0x2420B608, did not fault (alias
window) and the loop continued — a detail the older
narratives (mid "explodes to 0x7FFFFFFF") did not record.

Side note on exception naming: both artefacts agree on
exception **5**. The emulator raises unmapped reads as
BusFault (`machine.ts:754`, kind "bus" → exc 5 in
`cm4.ts` handleFault; BFAR is set). fault-model.md's
"MemManage fault" prose is a naming loose end in that
document, not a second discrepancy: IPSR after entry is
5 in every run below.

## 2. Fresh run — acceptance leg, exactly as the acceptance suite runs it

Command (what `scripts/build_custom_firmware.py:445`
`boot_trace()` executes, stock .10 pkg + raw, default
50,000,000-cycle budget, no `setBootRegion()` anywhere):

```
vite-node emulator/cli.ts --pkg ../firmware/V310.1.865.10_fota.bin \
  --raw ../firmware/unpacked_V310.1.865.10_fota.bin.raw --json
```

Result verbatim (fields): reason `budget`, cycles
50000001, instructions 24002595, pc `0x4000920`,
sp `0x14241180`, ipsr 5, and the single fault event:

```json
{ "cycle": 6938006, "exc": 5, "addr": 471905800,
  "info": "Read from unmapped address 0x1c20b608",
  "pc": 136206978 }
```

471905800 = 0x1C20B608; **136206978 = 0x081E5A82**.

Stacked state at the fault (scratch probe: same machine,
no breaks, single-stepped from cycle 6,900,000 to the
fault; capture before any handler instruction ran —
MSP = exception frame base 0x0402FF40):

```
r0=0x3 (key)  r1=0x402ff78  r2=0x402ff7c  r3=0x0
r12=0x1c20b608 (the EA)     lr=0x81e5c03 (wrapper return)
pc=0x81e5a82 (FAULTING)     xpsr=0x21009000
```

Trace tail (registers are the pre-instruction snapshot;
regs order r0…r12, sp, lr):

```
insn=3392715 pc=0x81e5a7e hw=0xcc4eb06  r4=0xffffff r5=0x1fffffe r6=0x1420b610 r12=0x2420b608 lr=0x81e5c03
insn=3392716 pc=0x81e5a82 hw=0x7034f856 r4=0xffffff r5=0x1fffffe r6=0x1420b610 r12=0x1c20b608 lr=0x81e5c03
```

(0xF8567034 little-endian = `ldr.w r7, [r6, r4, lsl #3]`.)
After the step: cycles 6938018 (= 6938006 + 12 stacking),
pc 0x4000304 (BusFault vector), ipsr 5. The harness's
`faultEvents[].pc` is `core.pc` sampled in `onFault`
before exception entry (`machine.ts:357`) — i.e. the
faulting instruction itself, which is why it equals the
stacked PC here. There is no second, stacked-PC reading
anywhere in the harness: the "two readings" hypothesis
(i) in its frame-accounting form is excluded by
construction, and the transcription error is the whole
story.

## 3. Fresh run — dissection's own configuration (erased)

(a) `emulator/cm4.test.ts` AH4 tests, fresh:
`vitest run emulator/cm4.test.ts -t "AH4"` →
**4 passed** (65 skipped), including "furthest point
(pinned, AH4)": single fault event, info contains
0x1c20b608, 58,767,918 instructions at the 120M-cycle
budget, end pc 0x14201e06, ipsr 5, no assert. That test
pins the address but not the fault PC.

(b) The d1Closure WS1(b) erased configuration replicated
verbatim in the scratch probe (plain `loadImage`, no boot
region, `addBreak(HOST_INIT=0x04000120, 8)`, 1M-cycle
chunks): fault event **identical in every field** —
`{"cycle":6938006,"exc":5,"addr":471905800,"pc":136206978}`
— and the host-init break then hits once, at instruction
3,392,771, ipsr 5, cycle 6,938,112 (inside the handler,
+106 cycles after the fault), matching WS1(b)'s pinned
expectations (`pc: SEARCH + 0x1a` = 0x081E5A82, hi ipsr 5).

(c) Named non-reproductions, both skip-if-absent by
design, not failures: `emulator/d1Closure.test.ts` itself
skips in this worktree (all 5 tests) because
`decomp/build/bootregion/bootregion.bin` is absent (its
`haveAll` gate), and `emulator/bootregion.test.ts` skips
3/3 for the same missing build artefact. The erased half
of WS1(b) needs neither file and is covered by (b); the
mapped half was not re-run here.

## 4. Comparison

| | acceptance leg (cli.ts, 50M) | dissection erased (cm4 AH4 / d1-mode) |
|---|---|---|
| fault cycle | 6,938,006 | 6,938,006 |
| exception | 5 (BusFault) | 5 |
| fault address | 0x1C20B608 | 0x1C20B608 |
| fault PC (machine output) | 136206978 = **0x081E5A82** | 136206978 = **0x081E5A82** |
| faulting insn | `ldr.w r7, [r6, r4, lsl #3]` @0x081E5A82 | same |
| EA register | r12 = r6(0x1420B610) + r4(0xFFFFFF)×8 | same |
| call path | search(3) ← wrapper LR 0x081E5C03 | same (d1 header: init 0x08261B58 via wrapper 0x081E5BF8, key 3) |
| end state | budget, 24,002,595 insns, pc 0x4000920, ipsr 5 | budget-bound handler cycle, ipsr 5 |

Cycle counts also agree exactly — the configurations
are the same erased configuration; nothing about the
chunking, breakpoints or budget changes the fault.
Hypotheses (ii) and (iii) are excluded: one execution,
one fault, one PC. The AH4-era cycle 2,616,361 in
fault-model.md is an older model's trajectory and is
not the current pin in any case.

## 5. Recommended assertion for the re-pinned acceptance leg

In the erased (current, unwired) configuration, assert
the fault event **exactly**, in decimal as the JSON
carries it, with the hex as a comment:

```
faultEvents == [{ cycle: 6938006, exc: 5,
                  addr: 471905800,          # 0x1C20B608
                  pc:   136206978,          # 0x081E5A82
                  info: "Read from unmapped address 0x1c20b608" }]
```

i.e. the re-pinned leg asserts fault PC **0x081E5A82**
(the search probe load), never 0x081e50d2. Once
`setBootRegion()` is wired in (Item 1(b), separate task),
this fault must be **absent** — the successor pin is the
downstream NVDM-scan wall (0x08267E20), per
bootregion.test.ts's mapped configuration; do not carry
the 0x1C20B608 event forward as an expected event in the
wired leg.

Follow-up owed (not done here, prose only): correct the
garbled hex 0x081e50d2 → 0x081E5A82 in the downstream
reports that repeat it (RESULTS-JV2, RESULTS-LO §4.3 —
including its "on the stack" rationalisation of record
0x081e50ac — RESULTS-LX, RESULTS-MS1/MS4/MSF/MSG/MT3,
RESULTS-NX-S1, RESULTS-OV §2.1, RESULTS-PU-P0/P0A §1).
The underlying JSON artefacts were always correct.

Skipped: mapped-configuration re-run (bootregion.bin
absent in this worktree; covered by held bootregion.test
pins), no downstream prose corrections (out of scope).

Token-savers: rtk 18 calls, ctx 0 calls
