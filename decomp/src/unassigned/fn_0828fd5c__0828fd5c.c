/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828fd5c — S605 CM4 image, flash 0x0828FD5C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828fd5c__0828fd5c.c.
 *
 * Original disassembly:
 *   cbz r0, .L828fd74_0828fd5c
 *   movs r3, #1
 *   lsl.w r2, r3, r1
 *   ldrh r3, [r0, #0x24]
 *   add r1, r0
 *   bic.w r3, r3, r2
 *   strh r3, [r0, #0x24]
 *   movs r3, #0
 *   strb.w r3, [r1, #0x26]
 *   .L828fd74_0828fd5c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828fd5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0u) {
        return a0;
    }
    uint32_t r1 = a1;
    uint32_t r3 = 1u;
    uint32_t sh = r1 & 0xffu;
    uint32_t r2 = (sh < 32u) ? (r3 << sh) : 0u;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x24);
    r1 = r1 + a0;
    r3 = r3 & ~r2;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x24) = (uint16_t)r3;
    r3 = 0u;
    *(uint8_t *)((uint8_t *)(uintptr_t)r1 + 0x26) = (uint8_t)r3;
    return a0;
}
