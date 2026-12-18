/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828132c — S605 CM4 image, flash 0x0828132C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828132c__0828132c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_08281314
 *   cbz r0, .L828133e_0828132c
 *   ldrh r0, [r4, #0xe]
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   .L828133e_0828132c:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281314(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828132c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_08281314(a0, a1, a2, a3);
    if (r0 == 0) {
        goto L828133e_0828132c;
    }
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0xe);
    uint32_t clz = 0;
    if (r0 == 0u) {
        clz = 32u;
    } else {
        while ((r0 & 0x80000000u) == 0u) {
            r0 <<= 1;
            clz++;
        }
    }
    r0 = clz >> 5;
L828133e_0828132c:
    return r0;
}
