/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_083606d8 — S605 CM4 image, flash 0x083606D8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_083606d8__083606d8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr.w r3, [r3, #0xb58]
 *   str r3, [r0]
 *   movw.w r3, #0x5555
 *   strh r3, [r0, #4]
 *   movs r3, #0x55
 *   strb r3, [r0, #6]
 *   movs r2, #5
 *   movs r1, #0xff
 *   adds r0, #0xc
 *   b.w ext_083624dc
 *   .word 0x04026c30  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083624dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083606d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)0x04026c30u + 0xb58);
    *(uint32_t *)(uintptr_t)a0 = r3;
    r3 = 0x5555u;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint16_t)r3;
    r3 = 0x55u;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6) = (uint8_t)r3;
    uint32_t r2 = 5;
    uint32_t r1 = 0xff;
    uint32_t r0 = a0 + 0xc;
    return ext_083624dc(r0, r1, r2, r3);
}
