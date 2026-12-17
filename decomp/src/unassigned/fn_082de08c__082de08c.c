/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082de08c — S605 CM4 image, flash 0x082DE08C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082de08c__082de08c.c.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   ldr r2, [pc, #0x1c]
 *   add r0, r3
 *   ldrb r3, [r0, #1]
 *   strb.w r3, [r2, #0x368]
 *   ldr r2, [pc, #0x14]
 *   subs r3, #1
 *   ldrb r1, [r2, #3]
 *   it ne
 *   movne r3, #1
 *   bfi.w r1, r3, #2, #1
 *   strb r1, [r2, #3]
 *   bx lr
 *   .word 0x04025b98  @ pool +0x20
 *   .word 0x14241ecc  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082de08c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = *(uint16_t *)(uintptr_t)r0;
    uint32_t r2 = 0x04025b98u;
    r0 = r0 + r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 1);
    *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x368) = (uint8_t)r3;
    r2 = 0x14241eccu;
    r3 = r3 - 1u;
    uint32_t r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 3);
    if (r3 != 0) {
        r3 = 1;
    }
    r1 = (r1 & ~(1u << 2)) | ((r3 & 1u) << 2);
    *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 3) = (uint8_t)r1;
    return r0;
}
