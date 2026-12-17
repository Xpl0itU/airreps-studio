/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082363cc — S605 CM4 image, flash 0x082363CC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082363cc__082363cc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x1c]
 *   movs r4, #0
 *   mov.w r2, #0x100
 *   strh r2, [r3, #6]
 *   ldr r0, [r3]
 *   strb r4, [r3, #8]
 *   mov.w r2, #0x1c00
 *   mov r1, r4
 *   bl ext_08264998
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14235880  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082363cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = 0x14235880u;
    uint32_t r4 = 0;
    r2 = 0x100;
    *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 6) = (uint16_t)r2;
    r0 = *(uint32_t *)(uintptr_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)r4;
    r2 = 0x1c00;
    r1 = r4;
    r0 = ext_08264998(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}
