/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827fd5c — S605 CM4 image, flash 0x0827FD5C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827fd5c__0827fd5c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x1c]
 *   mov r3, r0
 *   .L827fd62_0827fd5c:
 *   mov r0, r4
 *   ldr r4, [r4]
 *   cbz r4, .L827fd76_0827fd5c
 *   ldrh r2, [r4, #4]
 *   cmp r2, r3
 *   bne .L827fd62_0827fd5c
 *   cbz r1, .L827fd76_0827fd5c
 *   movs r1, #0
 *   bl ext_08280292
 *   .L827fd76_0827fd5c:
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14241044  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08280292(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827fd5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14241044u;
    uint32_t r3 = a0;
    uint32_t r1 = a1;
    uint32_t r2;
    uint32_t r0;

    for (;;) {
        r0 = r4;
        r4 = *(uint32_t *)(uintptr_t)r4;
        if (r4 == 0) {
            return r4;
        }
        r2 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 4);
        if (r2 != r3) {
            continue;
        }
        if (r1 == 0) {
            return r4;
        }
        r1 = 0;
        r0 = ext_08280292(r0, r1, r2, r3);
        return r4;
    }
}
