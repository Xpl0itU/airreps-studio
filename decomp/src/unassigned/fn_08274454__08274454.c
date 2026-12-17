/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08274454 — S605 CM4 image, flash 0x08274454, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08274454__08274454.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r0, r2
 *   mov r4, r2
 *   bl ext_08273bb4
 *   cbz r0, .L8274466_08274454
 *   movs r1, #3
 *   bl ext_08273994
 *   .L8274466_08274454:
 *   ldrh r0, [r4, #0x16]
 *   movs r1, #0x13
 *   bl ext_08274158
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08273994(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08273bb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274158(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08274454(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a2;
    uint32_t r0 = ext_08273bb4(a2, a1, a2, a3);
    if (r0 != 0) {
        r0 = ext_08273994(r0, 3, a2, a3);
    }
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x16);
    (void)ext_08274158(r0, 0x13, a2, a3);
    return 0;
}
