/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_lsrs_movs_and_lsls__08364974 — S865 CM4 image, flash 0x08364974, 20 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08364974__08364974.c.
 *
 * Original disassembly:
 *   lsrs r2, r1, #3
 *   movs r3, #1
 *   and.w r1, r1, #7
 *   lsls r3, r1
 *   ldrb r1, [r0, r2]
 *   bic.w r1, r1, r3
 *   strb r1, [r0, r2]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_lsrs_movs_and_lsls__08364974(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1 >> 3;
    uint32_t r3 = 1;
    uint32_t r1 = a1 & 7u;

    r3 = r3 << (r1 & 0xff); /* lsls r3, r1 */
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2);
    r1 = r1 & ~r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2) = (uint8_t)r1;
    return a0;
}
