/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827fd80 — S605 CM4 image, flash 0x0827FD80, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827fd80__0827fd80.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3, #0x30]
 *   .L827fd84_0827fd80:
 *   mov r3, r2
 *   ldr r2, [r2]
 *   cbz r3, .L827fd90_0827fd80
 *   ldrh r1, [r3, #4]
 *   cmp r1, r0
 *   bne .L827fd84_0827fd80
 *   .L827fd90_0827fd80:
 *   add.w r0, r3, #0x22
 *   bx lr
 *   .word 0x14241014  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827fd80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241014u;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x30);
    uint32_t r1;

    for (;;) {
        r3 = r2;
        r2 = *(uint32_t *)(uintptr_t)r2;
        if (r3 == 0) {
            break;
        }
        r1 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 4);
        if (r1 == a0) {
            break;
        }
    }
    return r3 + 0x22;
}
