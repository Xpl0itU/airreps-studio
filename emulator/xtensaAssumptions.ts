/**
 * ASSUMPTION TRACK — labelled assumptions for the four evidence-walled
 * Xtensa items (Task DH, authorised by the maintainer 2026-12-14:
 * "Authorise a labelled-assumption DSP track for optimisation,
 * verified track stays pure").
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
 * step of the division and square-root sequences"), the exact step
 * arithmetic is published in no reachable reference, and every
 * corpus site has a dead result, so no formula is provable from
 * evidence. Surviving candidates:
 *   "residual" — fr := fr − fs·ft   (the Newton residual step)
 *   "negsum"   — fr := −(fr + fs·ft)
 *   "diff"     — fr := fs·ft − fr
 * Default "residual": in the canonical reciprocal/division Newton
 * iteration the step computes the residual 1 − y·x into the
 * accumulator register, which is exactly fr := fr − fs·ft with fr
 * preloaded with 1.0.
 */
export type XtensaMaddnFormula = "residual" | "negsum" | "diff";

export interface XtensaAssumptions {
  /** Density sub-opcode r=8 semantics (ASSUMPTION). Default "sext16" (tilt). */
  densR8: XtensaDensExtension;
  /** Density sub-opcode r=9 semantics (ASSUMPTION). Default "zext16" (tilt). */
  densR9: XtensaDensExtension;
  /** maddn.s formula (ASSUMPTION). Default "residual". */
  maddnS: XtensaMaddnFormula;
  /**
   * divn.s, the sibling Newton-step op (FP RRR row, op1=0xA, op2=7):
   * no credible site exists in either corpus image (Task CC), so it
   * is implemented only as part of this step-family assumption, with
   * the division-step candidate fr := fr·fs + ft. Default true (only
   * reachable when the whole track is enabled).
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
   * operation. ASSUMPTION implemented: `M[t&3] := *(u32 *)(a_s + 4);
   * a_s := a_s + 4` — load-from-[a_s+4] with the pointer advanced by
   * 4, matching the stock LDINC shape and the ANC kernel's −4
   * pre-bias on the pointer; the M-register selector is the t field
   * (the kernel's in-loop pair carries t=0 then t=1, consistent with
   * two M-register loads per iteration). NOT pinned: the selector
   * reading (r&3, bits[15:14], bits[13:12] each fit some sites and
   * clash with others), and the sibling word 0xFE860F in the kernel
   * body is NOT covered by this assumption — it stays fail-loud.
   * Default true (only reachable when the whole track is enabled).
   */
  macTieLdinc: boolean;
}

export const DEFAULT_XTENSA_ASSUMPTIONS: XtensaAssumptions = {
  densR8: "sext16",
  densR9: "zext16",
  maddnS: "residual",
  divnS: true,
  macTieLdinc: true,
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
    case "residual": return fr - fs * ft;
    case "negsum": return -(fr + fs * ft);
    case "diff": return fs * ft - fr;
  }
}
