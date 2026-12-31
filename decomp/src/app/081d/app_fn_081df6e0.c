/*
 * app_fn_081DF6E0 -- S865 stock function at 0x081df6e0.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 *
 * PC Phase 3 (2026-12-31): restored at its standing path
 * from git history with the OC Phase 1 tail-call fix
 * applied (NX R1 F7, transcribed in RESULTS-OC-P1A; OC's
 * edit was reverted there as gate-blocked, OY's formed
 * model unblocked it). Stock exits are tail calls: the
 * in-range exit tail-calls 0x081df604 with (r0=a0, r1=a1,
 * r2=a2, r3=a0); the out-of-range exit, after the
 * 0x08309e10 report call, tail-calls the handler
 * 0x08267e20 with (r0=0x06011F28+0x40, r1=0x06011F28,
 * r2=0xFD, r3=a0). Register state byte-verified against
 * the stock disassembly (oc-p1a p1a/dis1.txt).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081df604(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081df6e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    if (a0 <= 0x6Bu && a1 <= 0x15u) return ext_081df604(a0, a1, a2, a0);
    ext_08309e10(0x08339318u, 0x06011EE8u, 2u, a0);
    return ext_08267e20(0x06011F28u + 0x40u, 0x06011F28u, 0xFDu, a0);
}
