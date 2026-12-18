/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_subs_uxth_lsls_itt__082d7c08 — S865 CM4 image, flash 0x082D7C08, 16 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082d7c08__082d7c08.c.
 *
 * Original disassembly:
 *   subs r2, r0, r1
 *   uxth r3, r2
 *   lsls r2, r2, #0x10
 *   itt mi
 *   submi r0, r1, r0
 *   uxthmi r3, r0
 *   mov r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_subs_uxth_lsls_itt__082d7c08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2 = a0 - a1;
    uint32_t r3 = r2 & 0xffffu; /* uxth r3, r2 */

    r2 = r2 << 0x10;
    if ((int32_t)r2 < 0) {
        r0 = a1 - a0;
        r3 = r0 & 0xffffu;
    }
    r0 = r3;
    return r0;
}
