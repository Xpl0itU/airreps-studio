/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825d264 — S605 CM4 image, flash 0x0825D264, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825d264__0825d264.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   cbz r3, .L825d276_0825d264
 *   ldrb r2, [r3, #7]
 *   cmp r2, r0
 *   beq .L825d276_0825d264
 *   strb r0, [r3, #7]
 *   b.w ext_0825adc8
 *   .L825d276_0825d264:
 *   bx lr
 *   .word 0x1423aea0  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825adc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825d264(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423aea0;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3);
    if (r3 == 0) {
        return a0;
    }
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7);
    if (r2 == a0) {
        return a0;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7) = (uint8_t)a0;
    return ext_0825adc8(a0, a1, r2, r3);
}
