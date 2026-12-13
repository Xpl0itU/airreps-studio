# P-code differential harness — test results (2026-12-13)

Image: `dsp0_s865_V310.1.865.10.CC.bin` (688,128 bytes, base 0).
All runs: `callinc=2`, sentinel `0x0BADF00D`, caller SP `0x84300000`,
caller patterns a0=`0xA0A0A0A0`, a2..a7=`0x22222222`..`0x77777777`,
a9=`0x99999999`, a12..a15=`0x12121212`..`0x15151515`. Every final state
below matched a hand computation from the disassembly before the run.

## 1. Coefficient setter 0x2B0D8 — PASS

Spec `specs/setter_2b0d8.spec`: a10 (callee a2) = index 3,
a11 (callee a3) = `0xAABBCCDD`; callee `0x0806DBF8` stubbed,
canned return `0x12345678`. Output `results/setter_2b0d8.json`:
termination `sentinel`, 10 steps, trace exactly the 10 instructions of
the function.

- Stub hit: target `0x0806dbf8`, arg0 (a10) = **`0x8428f304`**
  (= literal `0x8428F220` + 3 × 0x4C), arg1 (a11) = `0xaabbccdd`,
  return_to `0x0002b0ed`.
- Final registers: a0=`0xa0a0a0a0`, a1=`0x84300000` (caller window
  restored from the ENTRY stash), a2..a7 = caller patterns restored,
  a8=`0x8badf00d` (sentinel-encoded return address rotated back),
  a9=`0x842fffe0` (callee SP = caller SP − 0x20),
  **a10=`0x12345678`** (stub return value, rotated into the caller
  window by RETW), a11=`0xaabbccdd`, a12=`0x0000004c` (callee a4 =
  the 0x4C stride), a13=`0x13131313`, a14=`0x14141414`,
  a15=`0x15151515`. SRs: PS=`0x00006000`, SAR/LBEG/LEND/LCOUNT/
  WindowBase/WindowStart = 0.

## 2. Setter w4 0x2B148, guard set — PASS

Spec `specs/setter_w4_2b148_guard1.spec`: a10 = index 2,
a11 = `0x55667788`, word at guard pointer `0x8428F26C` := 1;
stubs `0x0803F068` and `0x0803EFF4` (return 0).
Output `results/setter_w4_2b148_guard1.json`: termination `sentinel`,
16 steps, **1 stub hit** — `0x0803f068` with arg0 = **`0x8428f2b8`**
(= `0x8428F220` + 2 × 0x4C), arg1 = `0x55667788`, return_to
`0x0002b15f`. The second setter was correctly skipped (trace goes
`beqz` at 0x2B16B → `retw.n` at 0x2B16D). Final a10=`0x8428f2b8`,
a11=`0x55667788`, **a12=`0x00000001`** (the guard word itself, loaded
into callee a4 and rotated back), a1=`0x84300000`, a9=`0x842fffe0`.
Memory dump confirms `0x8428F26C` = `01000000`.

## 3. Setter w4 0x2B148, guard clear — PASS

Spec `specs/setter_w4_2b148_guard0.spec`: identical except guard := 0.
Output `results/setter_w4_2b148_guard0.json`: termination `sentinel`,
18 steps, **2 stub hits** — `0x0803f068` then `0x0803eff4`, both with
arg0=`0x8428f2b8`, arg1=`0x55667788` (second return_to `0x0002b175`).
Final a12=`0x00000000`; memory dump `0x8428F26C` = `00000000`.

## Blocker evidence (stock framework), and the workaround

First run of the harness, built directly on `ghidra.pcode.emu.PcodeEmulator`
(whose threads are `BytesPcodeThread` → `ModifiedPcodeThread`, composing
`XtensaEmulateInstructionStateModifier`):

```
PCODE-DIFF function=0x0002b0d8 termination=exception steps=0 stubHits=0
error=ghidra.pcode.exec.PcodeExecutionException:
  rotateRegWindow: missing required CALLINC input
```

Root cause (verified in the 11.4.2 sources): the modifier's
`OpBehaviorOther`s expect the old `Emulate` CALLOTHER input array
including the userop-id constant at index 0 (`RotateRegWindow`:
length 2; `RestoreRegWindow`: length 1), but the new framework's
`PcodeUseropDefinition.execute` strips input 0
(`Arrays.asList(op.getInputs()).subList(1, op.getNumInputs())`) and
`ModifiedPcodeThread.ModifierUseropDefinition` forwards the stripped
list unchanged. `compose()` forbidding duplicate userop names rules
out shadowing. The delivered harness therefore uses
`AbstractPcodeMachine` + `DefaultPcodeThread` + its own userop library
porting the modifier's window semantics — after which all three tests
above pass. No Ghidra files and no `emulator/*.ts` files were modified.
