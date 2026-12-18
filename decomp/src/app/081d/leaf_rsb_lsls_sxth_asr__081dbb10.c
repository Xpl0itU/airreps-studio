/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_rsb_lsls_sxth_asr__081dbb10 — S865 CM4 image, flash 0x081DBB10, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081dbb10__081dbb10.c.
 *
 * Original disassembly:
 *   rsb.w r0, r0, #0x10
 *   lsls r1, r0
 *   sxth r1, r1
 *   asr.w r0, r1, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_rsb_lsls_sxth_asr__081dbb10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x10 - a0;
    uint32_t r1 = a1 << (r0 & 0xff); /* lsls r1, r0 */

    r1 = (uint32_t)(int32_t)(int16_t)(uint16_t)r1; /* sxth r1, r1 */
    r0 = (uint32_t)((int32_t)r1 >> (r0 & 0xff)); /* asr.w r0, r1, r0 */
    return r0;
}
