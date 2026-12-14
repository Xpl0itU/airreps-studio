/**
 * ASSUMPTION TRACK — labelled assumptions for the evidence-walled
 * Xtensa items (Task DH, authorised by the maintainer 2026-12-14:
 * "Authorise a labelled-assumption DSP track for optimisation,
 * verified track stays pure"; extended 2026-12-14 "as much as
 * needed" for newly-surfaced encodings, research first — Task DI
 * is that research, Task DJ applies it: A3/A4 revised, A5/A6 new).
 *
 * Everything in this file is an ASSUMPTION — not evidence. None of the
 * semantics below is proven; each is the census's best surviving
 * candidate, implemented so the DSP can run far enough to BENCHMARK
 * optimisations (relative before/after measurement). Assumption-track
 * runs must never be cited as audit evidence or as support for any
 * D-claim, and they change no verified pin: the switch is OFF by
 * default, and with it off the core is bit-identical to the verified
 * core (same decodes, same fail-loud faults at the same sites).
 *
 * The register of assumptions, candidates, tilts and settling
 * observations lives in dsp-emu/docs/assumption-track.md.
 */

/**
 * Candidate semantics for the Airoha TIE density-group sub-opcodes
 * r=8 / r=9. Task BG proved both are unary halfword-domain register
 * operations, `a_t := f(a_s)` (destination a_t, source a_s, neither
 * reads a_t's old value, neither is a load/store). The surviving
 * candidate set is the halfword-extension pair {sext16, zext16} and
 * the saturation pair {clamps16, clampu16}, in some assignment.
 * Recorded tilts (evidence-leaning, NOT proof): r=8 → sext16 (pair
 * symmetry with the settled signed/unsigned load pairing r=2/r=4,
 * and the boot site's signed-division-by-100 context), r=9 → zext16
 * (the file 0x36998 wrapper's consistent UNSIGNED unpacking of an
 * argument pair alongside an `extui` high halfword).
 */
export type XtensaDensExtension = "sext16" | "zext16" | "clamps16" | "clampu16";

/**
 * Candidate formulas for the stock FP Newton-step instruction
 * maddn.s (FP RRR row, op1=0xA, op2=6). Task CC: the encoding is
 * stock, its public description is only a role ("the multiply-add
 * step of the division and square-root sequences"), and every
 * corpus site has a dead result, so no formula is provable from
 * the corpus. Task DI (online research) found the only published
 * per-instruction formula — xspe's model of the RC-2010.1 ISA:
 *   "plus"     — fr := fr + fs·ft   (xspe; RNE, no FSR update)
 * QEMU instead treats maddn.s/divn.s as sequence NOPs (the real
 * arithmetic lives in the div/sqrt seed helpers). Local candidates
 * from Task CC, all with the opposite sign structure to xspe:
 *   "residual" — fr := fr − fs·ft   (the Newton residual step)
 *   "negsum"   — fr := −(fr + fs·ft)
 *   "diff"     — fr := fs·ft − fr
 *   "nop"      — fr unchanged       (the QEMU sequence model)
 * Default "plus" (Task DJ, per DI): xspe is the best-supported
 * reading. All readings are indistinguishable on corpus data:
 * the corpus contains no complete div/sqrt sequence and every
 * censused maddn.s result is dead at its site.
 */
export type XtensaMaddnFormula = "plus" | "residual" | "negsum" | "diff" | "nop";

export interface XtensaAssumptions {
  /** Density sub-opcode r=8 semantics (ASSUMPTION). Default "sext16" (tilt). */
  densR8: XtensaDensExtension;
  /** Density sub-opcode r=9 semantics (ASSUMPTION). Default "zext16" (tilt). */
  densR9: XtensaDensExtension;
  /** maddn.s formula (ASSUMPTION). Default "plus" (xspe, per Task DI). */
  maddnS: XtensaMaddnFormula;
  /**
   * divn.s, the sibling Newton-step op (FP RRR row, op1=0xA, op2=7):
   * no credible site exists in either corpus image (Task CC), so it
   * is implemented only as part of this step-family assumption.
   * Per Task DI, QEMU models divn.s as a sequence NOP (the real
   * arithmetic lives in the div/sqrt seed helpers, none of which
   * occur in the corpus), and no per-instruction formula is
   * published for it; the assumption therefore executes it as a
   * no-op. Default true (only reachable when the whole track is
   * enabled).
   */
  divnS: boolean;
  /**
   * The vendor TIE family in MAC16 encoding space (op2=6,
   * op1∈{0,2}, plus sibling op2=4/op1=0), word 0x601514 in the ANC
   * process kernel being its first boot-path site. Task AV: the
   * family is unallocated in the complete stock MAC16 map (Ghidra
   * Sleigh + LLVM TableGen + ISA tables); in every in-flow site the
   * s field is a pointer register and the op appears as a pre-loop
   * prime and at the loop bottom of MAC kernels — an LDINC-role
   * operation. ASSUMPTION implemented: `M[bits13:12] := *(u32 *)(a_s
   * + 4); a_s := a_s + 4` — load-from-[a_s+4] with the pointer
   * advanced by 4, matching the stock LDINC shape and the ANC
   * kernel's −4 pre-bias on the pointer. Selector position: Task DI
   * corroborated the LDINC shape from the stock op (xspe mac16:
   * `ldinc mw, as` = M[w] := mem32[a_s + 4], a_s += 4) and the
   * stock layout puts the M selector w at bits[13:12] — that is
   * the reading implemented (Task DJ). At the single reached site
   * (word 0x601514: bits[13:12] = 1, t field = 1) the stock
   * position and the earlier t-field reading select the same
   * register (M1), so they are indistinguishable there. NOT
   * pinned: the sibling word 0xFE860F in the kernel body — that is
   * assumption A5 below, not part of A4. Default true (only
   * reachable when the whole track is enabled).
   */
  macTieLdinc: boolean;
  /**
   * A5 — the FE82/FE86 vendor unary-op family (Task DJ; the
   * register's WEAKEST assumption). Words of the form 0xFE8s0F
   * (op0=0xF, r=8, t=0 constant; s = the single register operand)
   * occur across the main DSP image and DSOs 00/01/02/04/05/06
   * (Task DI byte-pattern census). The two instruction-boundary-
   * confirmed reached sites are the ANC kernel's 0xFE860F (s=6)
   * and the vivid module's 0xFE820F (s=2). At both sites a_s holds
   * a small integer (kernel: 1, set by the movi immediately before
   * the loop; vivid: 2 or 13, selected by a mode byte) — a
   * mode/index operand, not a pointer or data value.
   *
   * Data flow (Task DJ census): at the vivid site the result is
   * NOT observably consumed — the following instructions read the
   * M file, a9/a15/a4, never a2 — so an identity reading is
   * tolerated there. At the kernel site the result IS observably
   * consumed: the loop body's only store takes its base from a6,
   * a6 holds the constant 1, and nothing else in the body writes
   * a6 — under identity the store address is 1 and the body
   * faults at that store. A5 does NOT resolve this: Task AV's
   * store-addressing puzzle stands, and any stronger assumption
   * would have to invent an address computation from a single
   * small integer, which no evidence supports.
   *
   * ASSUMPTION implemented (least-committal): the op changes NO
   * architectural state (identity / no-op). It is the least
   * semantics that lets both continuations run to their next
   * independent stop, and it claims nothing about the kernel
   * body's correctness past its store. Default true (only
   * reachable when the whole track is enabled).
   */
  feVendor: boolean;
  /**
   * A6 — the trace-hook word 0x0B74A0 at RAM 0x046829E8 (Task DJ).
   * The word sits in the FP-compare row's one unallocated slot
   * (op1=0xB, op2=0; movra occupies op2=14 of the same row) inside
   * the RTOS port's task-switch trace hook. Task BZ + Task DJ
   * re-verification of the data flow: the destination field is
   * r=7; the preceding instruction writes a7 (round.s), the
   * following one writes f7 (moveqz.s); at the only dynamically
   * reached site all FP and branch registers are zero and neither
   * a7 nor f7 is ever read before the hook returns. The s/t
   * fields are sources by RRR format discipline (a10 is read as
   * the moveqz.s condition immediately after — a no-op leaves it
   * exactly as the stock code expects).
   *
   * ASSUMPTION implemented (least-committal): the op changes NO
   * architectural state (no-op). Move-class alternatives
   * (f7 := f4, a7 := a4, …) are indistinguishable at the reached
   * site and strictly more committal. Default true (only
   * reachable when the whole track is enabled).
   */
  traceHook: boolean;
}

export const DEFAULT_XTENSA_ASSUMPTIONS: XtensaAssumptions = {
  densR8: "sext16",
  densR9: "zext16",
  maddnS: "plus",
  divnS: true,
  macTieLdinc: true,
  feVendor: true,
  traceHook: true,
};

/**
 * Resolve a constructor argument into the active assumption set.
 * `undefined`/`null`/`false` → null (track OFF, verified behaviour).
 * `true` → the defaults. A partial object → defaults overridden per
 * field. This is the ONLY entry point the core uses, so the off
 * state cannot be reached accidentally with a half-filled config.
 */
export function resolveXtensaAssumptions(
  input?: Partial<XtensaAssumptions> | boolean | null,
): XtensaAssumptions | null {
  if (input === undefined || input === null || input === false) return null;
  if (input === true) return { ...DEFAULT_XTENSA_ASSUMPTIONS };
  return { ...DEFAULT_XTENSA_ASSUMPTIONS, ...input };
}

/** Apply an assumed density-extension semantics to a register value. */
export function xtensaDensExtend(kind: XtensaDensExtension, v: number): number {
  v = v >>> 0;
  switch (kind) {
    case "sext16": {
      const lo = v & 0xffff;
      return (lo & 0x8000 ? lo | 0xffff0000 : lo) >>> 0;
    }
    case "zext16":
      return v & 0xffff;
    case "clamps16": {
      const s = v | 0;
      return (s < -32768 ? -32768 : s > 32767 ? 32767 : s) >>> 0;
    }
    case "clampu16": {
      const s = v | 0;
      return (s < 0 ? 0 : s > 65535 ? 65535 : s) >>> 0;
    }
  }
}

/** Evaluate an assumed maddn.s formula on float32 operands. */
export function xtensaMaddnValue(formula: XtensaMaddnFormula, fr: number, fs: number, ft: number): number {
  switch (formula) {
    case "plus": return fr + fs * ft;
    case "residual": return fr - fs * ft;
    case "negsum": return -(fr + fs * ft);
    case "diff": return fs * ft - fr;
    case "nop": return fr;
  }
}
