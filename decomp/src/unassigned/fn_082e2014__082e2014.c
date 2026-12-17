/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e2014 — S605 CM4 image, flash 0x082E2014, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e2014__082e2014.c.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   ldr r2, [pc, #0x18]
 *   add r3, r0
 *   mov.w r1, #0x24c
 *   ldrb r3, [r3, #4]
 *   mla.w r3, r1, r3, r2
 *   ldrb.w r3, [r3, #0xdc9]
 *   cbnz r3, .L82e202e_082e2014
 *   b.w ext_082e1fec
 *   .L82e202e_082e2014:
 *   bx lr
 *   .word 0x04026c30  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e1fec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e2014(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = *(uint16_t *)(uintptr_t)r0;
    uint32_t r2 = 0x04026c30u;
    r3 = r3 + r0;
    uint32_t r1 = 0x24cu;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = r1 * r3 + r2;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xdc9);
    if (r3 != 0) {
        return r0;
    }
    return ext_082e1fec(r0, r1, r2, r3);
}
