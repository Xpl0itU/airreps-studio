/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082dbf2c — S705 CM4 image, flash 0x082DBF2C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082dbf2c__082dbf2c.c.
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
 *   .word 0x14241eec  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082dbf2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1, r2, r3;

    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0);
    r2 = 0x04025b98u;
    r0 = r0 + r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 1);
    *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x368) = r3;
    r2 = 0x14241eecu;
    r3 = r3 - 1;
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 3);
    if (r3 != 0) {
        r3 = 1;
    }
    r1 = (r1 & ~(1u << 2)) | ((r3 & 1u) << 2);
    *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 3) = r1;
    return r0;
}
