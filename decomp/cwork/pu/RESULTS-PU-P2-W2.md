# RESULTS-PU-P2-W2 — Phase 2, Q2: adjudication of the v8 mapped-boot UsageFault at 0x240

Task PU Phase 2, worker W2, 2027-01-01. Branch `pu-tooling`,
worktree `pu-wt`. Question (Phase 1 W2 §6 Q2): under the mapped
boot configuration, v8 faults at cycle 6,929,369 — execution
transfers to 0x240, inside the boot region's erased extent
[576, 12288), and executes 0xFFFFFFFF (UsageFault, exc 6).
Stock .10 and v7 under the identical configuration never do
this. What transfers execution to 0x240, and whose defect is it?

Blanket authorization on record (the maintainer, 2026-12-29):
"I authorize everything, there are no execution risks at all",
renewed 2027-01-01. No candidate bytes changed; no PR files,
no ledger, no boot-region model touched. Nothing flashed.

## Verdict (one line)

**(b) Candidate trajectory defect.** Record **0x081CF064**,
placed in v8 by Task OZ as a TRUNCATE in-span placement of the
Rust port `src/rust/fn_081cf064.rs`: its first 4 bytes
(`push {r7, lr}; mov r7, sp`) displace stock's single
instruction at that address, `bl 0x081CEF64`. The displaced
call never happens, the placed prologue's 8-byte frame is
never popped, and the caller's return pop reads a saved
register as its return address — PC becomes 0x8, execution
slides through the registry to 0x23E and falls into the
erased extent at 0x240. Mechanism in §2–§3; the boot-region
model hypothesis is tested and excluded in §4.

## 1. Reproduction and trace method

- Packages: stock .10 (sha256 47e72be0…), v7 Artefact B
  (7cc55944…), v8 (db039284…), as in Phase 1 §3. CM4 segment
  sha256 recomputed from the assembled raws: stock cc95be57…,
  v7 B 28310fdb…, v8 0c9f3406… — all match Phase 1.
- Raw regeneration without the FOTA keys: the gitignored
  `fota-keys.env` is absent from every worktree on this host
  in this session, so `fota_pack.unpack()` could not run.
  `p2-q2/gen_raw.py` instead assembles each raw exactly as
  `build_custom_firmware.py` does (stock DSP0 slice + the
  owning build's CM4 `segment.bin` + `nvdm_assemble` +
  `rofs_build`, OZ extended bounds and the v8 tag for v8,
  JV4 extended bounds and the v7 tag for v7 B) and verifies
  every slice against the shipped package's own mover
  SHA-256 table (package bytes [0x16E, 0x1EE)) — PASS for
  both candidates, all four segments. The emulator's
  `loadImage` re-verifies the same hashes before boot.
- Trace driver `p2-q2/trace_transfer.ts`: mapped boot
  (source-built `bootregion.bin`, sha256 f0860892…),
  untraced warm-up to cycle 6,900,000, then the core ring
  trace (`startTrace`) in 1,000-cycle chunks, stopping at
  the first fault event; breakpoints at 0x240, 0x081CF1F4
  and 0x081CF212 on the control runs.
- v8 fault reproduced exactly: {cycle 6,929,369, exc 6,
  addr 0x240, pc 0x240, "Undefined/unimplemented instruction
  at 0x240: ffff ffff"} — identical in every field to the
  Phase 1 trace (`w2/boot-v8.json`).

## 2. The transfer to 0x240 — sequential fallthrough, not a jump

The last 302 trace entries before the fault (window:
`p2-q2/trace-v8-window.json`, insns 3,389,000–3,389,400):

- insn 3,389,047, at **0x081CF212**: `pop {r3, r4, r5, pc}`
  (hw 0xBD38) executes with **SP = 0x0402FF68** and loads
  **PC = 0x00000008** from [SP+12] = 0x0402FF74.
- insns 3,389,048–3,389,328: PC runs **sequentially**
  0x8, 0xA, 0xC, … 0x23E through the registry extent. The
  registry bytes decode as a NOP slide: 0x0000
  (`movs r0, r0`) almost everywhere; at 0x210–0x217 the
  DUMMYEND terminator's ASCII (0x5544, 0x4D4D, 0x5945,
  0x4E44) decodes as harmless register ops and the slide
  continues unbranched (registers at the fault: r5 =
  0xFFFFFFFF, r6 = 0xA0, r12 = 0x081CF1F5, LR =
  0x081CF20F, SP = 0x0402FF78 — the slide touches nothing
  that branches).
- insn 3,389,329, PC = **0x240**: hw 0xFFFFFFFF, the first
  byte of the erased extent — UsageFault, exc 6, at cycle
  6,929,369. Exception entry then runs the handler at
  0x4000312 (break hit at 0x240 recorded once, before the
  faulting step: cycle 6,929,369, insn 3,389,329).

So 0x240 = 576 decimal being exactly the first erased byte
is not a computed target: nothing branches, returns or
vector-fetches to 0x240. Execution arrives there by falling
off 0x23E, having slid from 0x8. The question reduces to:
who set PC = 8 at 0x081CF212, and why is SP wrong there?

## 3. Whose defect — record 0x081CF064, TRUNCATE placement

The caller is stock code, byte-identical in v8 (verified
slice diff, §5): function **0x081CF1F4** (36 bytes, C twin
`src/app/081c/app_fn_081cf1f4.c`), entered from RAM2 code
(LR = 0x14200C8F) with SP = 0x0402FF80. Its prologue
`push {r3, r4, r5, lr}` (0x081CF1F4) sets the frame base
SP = 0x0402FF70, saved r4 (= 8, an argument) at 0x0402FF74,
saved LR at 0x0402FF7C. It then calls the record at
0x081CF064 twice and returns via the `pop {r3, r4, r5, pc}`
at 0x081CF212.

Stock form of the path (control run,
`p2-q2/trace-stock-fn-window.json`): at insn 3,388,711 the
caller executes `bl 0x081CF064` (0x081CF200) with
SP = 0x0402FF70; at 0x081CF064 stock's 4 bytes are the
single 32-bit instruction **`bl 0x081CEF64`** (hw 0xF7FF
0xBF7E), which calls 0x081CEF64 with LR = 0x081CF068 and
returns there; record 0x081CF068 (36 bytes, stock in v8)
runs its own balanced `push {r4, lr}` / `pop {r4, pc}`.
Stock's 0x081CF212 pop executes at cycle 7,069,005 with
**SP = 0x0402FF70** — balanced — and stock never executes
0x240 in the whole window to cycle 8,000,000
(break count 0). v7 B is the same: entry cycle 6,928,957,
pop at cycle 6,963,489 with SP = 0x0402FF70, no 0x240 hit,
no fault in the window.

v8 form of the path (`trace-v8-window.json`): the caller's
entry is identical (insn 3,389,017, same registers,
LR = 0x14200C8F, SP = 0x0402FF80; the trajectories are
stock-identical up to the `bl 0x081CF064` at insn
3,389,022). At 0x081CF064 v8's bytes are **80 B5 6F 46**
(stock: FF F7 7E BF — the only 4 differing bytes in
[0x081CF050, 0x081CF068)):

- insn 3,389,023, 0x081CF064: `push {r7, lr}` — SP drops
  0x0402FF70 → 0x0402FF68; LR (0x081CF205) is saved and
  never restored.
- insn 3,389,024, 0x081CF066: `mov r7, sp`; execution
  falls through into 0x081CF068, whose balanced
  push/pop pair now returns to 0x081CF204 with
  **SP = 0x0402FF68 — 8 low**. The stock `bl 0x081CEF64`
  never executes: the callee's work (in stock this call
  chain runs ~140,000 cycles before the caller returns)
  is skipped entirely.
- The caller's second call goes directly to 0x081CF068
  (`bl` at 0x081CF20A, insn 3,389,036) and is balanced,
  so the −8 stands. The final sequence writes a byte
  (0x081CF20E, `strb r4, [r5]`, r5 = 0x14206D5A) and
  reaches the return pop at 0x081CF212 with
  SP = 0x0402FF68: the pop reads the frame shifted by 8 —
  r3 ← [0x0402FF68], r4 ← [0x0402FF6C] = 0x081CF205,
  r5 ← [0x0402FF70] (the saved-r3 slot), **PC ←
  [0x0402FF74] = the saved r4 = 8**. Hence §2.

The record: **0x081CF064, size 4** (ledger: Rust source
`src/rust/fn_081cf064.rs`). Its stock content is one BL
instruction — the census record is the tail call of the
preceding function, not a function body; its C twin
nevertheless models a full function (the port's header
describes a 2048-byte-frame body; JV4's recipe table
records this record's C form at 215,460 cycles). In v7
the record was placed RELOCATED at its standing pin
(RESULTS-RELOCATION-JV4: in-span bytes are the relocation
thunk, 56 F1 73 BD) and the path stays balanced. In v8,
RESULTS-OZ-P3B1 lists 0x081CF064 among the dual-route
(allowlist + rescue) placements, "in-span … as a TRUNCATE
placement": the first 4 bytes of the compiled Rust port —
its prologue — were written over the stock BL. A truncated
prologue with no body and no epilogue, entered by a BL
that expects a call: the −8 SP imbalance and the skipped
callee are both direct consequences.

Ownership: Task PR's candidate (the OZ v8 placed set), not
the emulator and not the boot-region model. The minimal
reproduction is the trace segment above: stock-identical
through the caller's `bl 0x081CF064` (v8 insn 3,389,022 /
stock insn 3,388,711), divergent from the very next
instruction. Any successor build that places 0x081CF064
must place a form whose execution is call-shaped (the
stock BL's semantics: invoke 0x081CEF64, return to
0x081CF068, SP unchanged) or not place it in-span at all;
that fix is PR's, not made here.

## 4. The boot-region model hypothesis — tested, excluded

- The erased extent [576, 12288) is capture-backed, not an
  assumption: `extents.json` declares it erased on the
  capture's evidence, and this run re-verified the
  corrected re-capture
  `firmware/bootregion_s865_V310.1.865.10_fixed.bin`
  byte-for-byte — capture[576:12288] is uniformly 0xFF,
  and the capture is byte-identical to the source-built
  `bootregion.bin` (sha256 f0860892…, both). There is no
  held evidence of any byte other than 0xFF at 0x240 on
  real hardware; no vector or pointer lives there for the
  model to populate.
- The transfer is not vectored or computed (§2): no
  exception entry, no stacked-PC/LR return and no branch
  targets 0x240; the vector fetch for the resulting
  UsageFault goes to the handler at 0x4000312, after the
  fault. Execution reaches 0x240 only because the slide
  from 0x8 runs off the registry's end — on real hardware
  the same corrupted return would slide identically and
  hit the same erased word.
- No model change is made or owed. The stock control
  under the unchanged model still reaches the pinned
  assert endpoint profile (Phase 1 re-pin); within this
  shard's window stock shows no fault and no 0x240 hit,
  and its 0x081CF1F4 invocation is balanced (§3).

## 5. Byte evidence (stock vs v8 CM4 segment)

- [0x081CF050, 0x081CF068): identical except exactly the
  4 bytes at 0x081CF064 (stock FF F7 7E BF; v8 80 B5 6F 46).
- Records 0x081CF068 (36 B) and 0x081CF1F4 (36 B):
  byte-identical stock vs v8 over their full spans.
- The consumed value (8 at 0x0402FF74) was written by the
  caller's own stock prologue (saved r4 argument) — no
  placed record wrote it; it becomes the return address
  only because the placed record at 0x081CF064 shifted
  the stack under the caller's epilogue.

## Artefacts

`decomp/cwork/pu/p2-q2/`: `gen_raw.py` (raw assembly +
mover-hash verification), `trace_transfer.ts` (trace
driver), `vite.empty.config.ts` (vite-node config shim —
this worktree has no node_modules in this session; the
driver ran under jv4-wt's vite-node with this config),
`trace-v8-window.json` (the decisive trace window),
`trace-stock-fn-window.json` (stock control window),
`trace-stock-summary.json`, `trace-v7b-summary.json`
(break counts/hits for the full windows). Raws are
regenerable via `gen_raw.py` and are not committed.

---

**Verdict class: (b) candidate trajectory defect.**
Mechanism (≤5 lines): v8's TRUNCATE in-span placement of
record 0x081CF064 writes `push {r7,lr}; mov r7,sp` over
stock's `bl 0x081CEF64`; the call is skipped and SP returns
8 low to caller 0x081CF1F4, whose `pop {r3,r4,r5,pc}` at
0x081CF212 then loads PC = saved r4 = 0x8; execution slides
0x8→0x23E through the registry and falls into erased 0x240.
Exact numbers: fault {cycle 6,929,369, exc 6, addr 0x240,
pc 0x240}; faulting insn 3,389,329; pop insn 3,389,047 at
0x081CF212, SP 0x0402FF68 (stock: 0x0402FF70, pop at cycle
7,069,005; v7 B pop cycle 6,963,489, SP 0x0402FF70);
divergence insn: v8 3,389,023 at 0x081CF064 (stock
3,388,712, `bl 0x081CEF64`); record 0x081CF064, 4 bytes,
stock FF F7 7E BF vs v8 80 B5 6F 46; stock/v7 B hits at
0x240 in [6.9M, 8M] cycles: 0.

Token-savers: rtk 4 calls, ctx 0 calls
