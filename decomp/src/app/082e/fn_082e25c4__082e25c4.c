/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e25c4 — S605 CM4 image, flash 0x082E25C4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e25c4__082e25c4.c.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   ldr r2, [pc, #0x18]
 *   add r3, r0
 *   mov.w r1, #0x24c
 *   ldrb r3, [r3, #4]
 *   mla.w r3, r1, r3, r2
 *   movs r2, #1
 *   str.w r0, [r3, #0xd88]
 *   strb.w r2, [r3, #0xd8c]
 *   bx lr
 *   .word 0x04026c30  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e25c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r2 = 0x04026c30u;
    uint32_t r1;
    r3 = r3 + a0;
    r1 = 0x24cu;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = r1 * r3 + r2;
    r2 = 1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0xd88) = a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xd8c) = (uint8_t)r2;
    return a0;
}
