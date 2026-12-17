/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08260d0c — S605 CM4 image, flash 0x08260D0C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08260d0c__08260d0c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldrb r3, [r3]
 *   cbz r3, .L8260d1c_08260d0c
 *   strb r3, [r1]
 *   ldr r3, [pc, #0xc]
 *   ldrh r3, [r3]
 *   strh.w r3, [r1, #1]
 *   .L8260d1c_08260d0c:
 *   movs r0, #0
 *   bx lr
 *   .word 0x1423ffac  @ pool +0x14
 *   .word 0x1423ffcc  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08260d0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;
    uint32_t r3 = 0x1423ffacu;
    r3 = *(uint8_t *)(uintptr_t)r3;
    if (r3 != 0) {
        *(uint8_t *)(uintptr_t)r1 = (uint8_t)r3;
        r3 = 0x1423ffccu;
        r3 = *(uint16_t *)(uintptr_t)r3;
        *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 1) = (uint16_t)r3;
    }
    return 0;
}
