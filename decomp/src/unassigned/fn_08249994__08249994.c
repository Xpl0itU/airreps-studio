/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08249994 — S605 CM4 image, flash 0x08249994, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08249994__08249994.c.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   bhi .L82499aa_08249994
 *   ldr r3, [pc, #0x14]
 *   movs r2, #0x4c
 *   mla.w r0, r2, r0, r3
 *   ldrb r0, [r0, #0x12]
 *   subs r3, r0, #3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L82499aa_08249994:
 *   movs r0, #0
 *   bx lr
 *   .word 0x1423a93c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08249994(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 > 2u) {
        return 0;
    }
    uint32_t r3 = 0x1423a93cu;
    uint32_t r2 = 0x4cu;
    uint32_t r0 = r2 * a0 + r3;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x12);
    r3 = r0 - 3u;
    r0 = 0u - r3;
    uint32_t carry = (r3 == 0u) ? 1u : 0u;
    r0 = r0 + r3 + carry;
    return r0;
}
