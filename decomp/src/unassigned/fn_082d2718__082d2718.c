/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d2718 — S605 CM4 image, flash 0x082D2718, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d2718__082d2718.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr.w r3, [r0, #0x2ac]
 *   ldr r3, [r3, #8]
 *   ldrh r0, [r3]
 *   bl ext_082aa324
 *   cbz r0, .L82d272e_082d2718
 *   bl ext_082aa004
 *   movs r0, #1
 *   .L82d272e_082d2718:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082aa004(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082aa324(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d2718(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x2ac);
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    uint32_t r0 = *(uint16_t *)(uintptr_t)r3;
    r0 = ext_082aa324(r0, a1, a2, r3);
    if (r0 != 0) {
        (void)ext_082aa004(r0, a1, a2, r3);
        r0 = 1;
    }
    return r0;
}
